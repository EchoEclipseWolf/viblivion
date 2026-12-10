// Included by the Win64 guest host. Commands and records use the AAV 1.0
// runtime ABI. No engine pointers cross the worker boundary.
static ParamInfo* const GuestAAVParams = kCommandInfo_ModAVModC.params;
static ParamInfo GuestAAVTokenParams[] = {
    {"avToken", kParamType_InventoryObject, 0},
    {"avMod", kParamType_String, 0},
    {"value", kParamType_Float, 0}
};
static OBSESerializationInterface* aavSerialization = nullptr;
static PluginHandle aavHandle = kPluginHandle_Invalid;
static bool aavStateAvailable = false;

struct AAVRecord
{
    UInt32 type, version;
    std::string bytes;
};

// A valid legacy save may also contain dynamic AVs or NPC records. Preserve
// that plugin block verbatim if the worker cannot interpret the whole block.
static std::vector<AAVRecord> aavLastRecords;
static Handle aavSpill;
static UInt32 aavSpillRecords = 0;
static constexpr UInt32 aavHEAD = 0x48454144, aavPCAV = 0x50434156;
static constexpr UInt32 aavVersion = 0x0100ff00;
static constexpr size_t aavMaxSupportedBytes = 44 + (0x800 - 0x100) * 28;

static bool CallAAVModifier(TESObjectREFR* ref, UInt32 id, const char* modifier, float delta, UInt32 tokenID, double& result)
{
    if (!aavStateAvailable || !ref || ref != pPlayer || id < 0x100 || id >= 0x800 ||
        _stricmp(modifier, "max") != 0 || !std::isfinite(delta)) {
        _WARNING("AAV guest: unsupported modifier call (ref %08X, id %08X, modifier %.32s)",
                 ref ? ref->GetFormID() : 0, id, modifier);
        return true;
    }
    const auto request = tokenID ? std::format("CALL\t16390\t{}\t{}\t{}\t{}", ref->GetFormID(), tokenID, id, delta)
                                 : std::format("CALL\t16387\t{}\t{}\t{}", ref->GetFormID(), id, delta);
    std::string response;
    if (!GuestRequest(request, response) || !response.starts_with("VALUE\t")) {
        _WARNING("AAV guest: modifier request failed: %.200s", response.c_str());
        return false;
    }
    const char* end = response.data() + response.size();
    double value = 0;
    auto parsed = std::from_chars(response.data() + 6, end, value);
    if (parsed.ec != std::errc{} || parsed.ptr != end || !std::isfinite(value)) {
        _WARNING("AAV guest: invalid numeric response");
        return false;
    }
    result = value;
    return true;
}

static bool GuestPlayerModifier(std::initializer_list<NativeMods::ScriptCommandField> args, double& result)
{
    using Field = NativeMods::ScriptCommandField;
    UInt32 id = 0, ref = 0;
    float delta = 0;
    const char* modifier = nullptr;
    bool add = false;
    for (const auto& field : args) {
        const std::string_view name(field.name);
        if (field.type == Field::Type::Text) {
            if (name == "action") add = field.text && !std::strcmp(field.text, "add");
            if (name == "modifier") modifier = field.text;
        } else if (name == "code") id = UInt32(field.number);
        else if (name == "refId") ref = UInt32(field.number);
        else if (name == "value") delta = float(field.number);
    }
    return add && modifier && pPlayer && ref == pPlayer->GetFormID() &&
        CallAAVModifier(pPlayer, id, modifier, delta, 0, result);
}

static bool GuestModAV(COMMAND_ARGS)
{
    return kCommandInfo_ModAVModC.execute(PASS_COMMAND_ARGS);
}

static bool GuestModAVToken(COMMAND_ARGS)
{
    TESForm* form = nullptr;
    // Vanilla ParseParameters copies a signed 16-bit string length and a terminator.
    char modifier[0x8000];
    modifier[0] = 0;
    float delta = 0;
    result = 0;
    if (!ExtractArgs(PASS_EXTRACT_ARGS, &form, modifier, &delta)) return true;
    // In AAV, MISC records carrying both the Border Region and Turn Off Fire
    // flags store their actor-value code in the item's value component.
    constexpr UInt32 tokenFlags = 0x40 | 0x80;
    if (!form || form->GetFormType() != MISC_ID || (form->GetFormFlags() & tokenFlags) != tokenFlags ||
        !form->GetFormID() || form->IsCloned()) {
        _WARNING("AAV guest: ModActorValueModF requires a file-backed AAV MISC token");
        return true;
    }
    UInt32 id = static_cast<TESObjectMISC*>(form)->GetFormValue();
    return CallAAVModifier(thisObj, id, modifier, delta, form->GetFormID(), result);
}

static bool AAVRecordShape(size_t index, UInt32 type, UInt32 version, UInt32 length)
{
    return version == aavVersion && (index == 0 ? type == aavHEAD && length == 32 :
                                                  type == aavPCAV && length == 16);
}

static std::string EncodeAAVRecords(const std::vector<AAVRecord>& records)
{
    static constexpr char hex[] = "0123456789abcdef";
    std::string out = "LOAD\t";
    auto append = [&](const char* data, size_t size) {
        for (size_t i = 0; i < size; i++) {
            unsigned char byte = static_cast<unsigned char>(data[i]);
            out.push_back(hex[byte >> 4]);
            out.push_back(hex[byte & 15]);
        }
    };
    for (const auto& r : records) {
        const UInt32 header[] = {r.type, r.version, static_cast<UInt32>(r.bytes.size())};
        append(reinterpret_cast<const char*>(header), sizeof(header));
        append(r.bytes.data(), r.bytes.size());
    }
    return out;
}

static bool DecodeAAVSave(const std::string& response, std::vector<AAVRecord>& records)
{
    if (!response.starts_with("DATA\t") || response.size() <= 5 ||
        (response.size() - 5) % 2 || response.size() - 5 > 2 * aavMaxSupportedBytes)
        return false;
    std::string bytes;
    bytes.reserve((response.size() - 5) / 2);
    for (size_t pos = 5; pos < response.size(); pos += 2) {
        unsigned int byte;
        const char* pair = response.data() + pos;
        auto parsed = std::from_chars(pair, pair + 2, byte, 16);
        if (parsed.ec != std::errc{} || parsed.ptr != pair + 2) return false;
        bytes.push_back(static_cast<char>(byte));
    }
    for (size_t pos = 0; pos < bytes.size(); ) {
        UInt32 header[3];
        if (bytes.size() - pos < sizeof(header)) return false;
        std::memcpy(header, bytes.data() + pos, sizeof(header));
        pos += sizeof(header);
        if (header[2] > bytes.size() - pos ||
            !AAVRecordShape(records.size(), header[0], header[1], header[2]))
            return false;
        records.push_back({header[0], header[1], bytes.substr(pos, header[2])});
        pos += header[2];
    }
    return true;
}

static void ClearAAVArchive()
{
    aavLastRecords.clear();
    aavSpill.reset();  // FILE_FLAG_DELETE_ON_CLOSE
    aavSpillRecords = 0;
}

static bool WriteAAVSpill(const void* data, DWORD length)
{
    DWORD written = 0;
    return WriteFile(aavSpill.value, data, length, &written, nullptr) && written == length;
}

static bool ReadAAVSpill(void* data, DWORD length)
{
    DWORD count = 0;
    return ReadFile(aavSpill.value, data, length, &count, nullptr) && count == length;
}

// Switch to a sequential archive as soon as the input stops fitting the
// supported profile. Keeping original framed records on disk also bounds
// memory when a plugin block contains many empty chunks.
static bool StartAAVSpill()
{
    wchar_t dir[MAX_PATH + 1], path[MAX_PATH + 1];
    DWORD chars = GetTempPathW(MAX_PATH + 1, dir);
    if (!chars || chars > MAX_PATH || !GetTempFileNameW(dir, L"aav", 0, path))
        return false;
    aavSpill.reset(CreateFileW(path, GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING,
                              FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, nullptr));
    if (!aavSpill.valid()) {
        DeleteFileW(path);
        return false;
    }
    for (const auto& r : aavLastRecords) {
        const UInt32 header[] = {r.type, r.version, static_cast<UInt32>(r.bytes.size())};
        if (!WriteAAVSpill(header, sizeof(header)) || !WriteAAVSpill(r.bytes.data(), header[2]))
            return false;
        ++aavSpillRecords;
    }
    aavLastRecords.clear();
    return true;
}

static bool ArchiveAAVChunk(UInt32 type, UInt32 version, UInt32 length)
{
    const UInt32 header[] = {type, version, length};
    if (!WriteAAVSpill(header, sizeof(header))) return false;
    char buf[32768];
    while (length) {
        UInt32 n = (std::min)(length, static_cast<UInt32>(sizeof(buf)));
        if (aavSerialization->ReadRecordData(buf, n) != n || !WriteAAVSpill(buf, n))
            return false;
        length -= n;
    }
    ++aavSpillRecords;
    return true;
}

static bool ReplayAAVSpill()
{
    LARGE_INTEGER start{};
    if (!SetFilePointerEx(aavSpill.value, start, nullptr, FILE_BEGIN)) return false;
    char buf[32768];
    for (UInt32 i = 0; i < aavSpillRecords; ++i) {
        UInt32 header[3];
        if (!ReadAAVSpill(header, sizeof(header)) || !aavSerialization->OpenRecord(header[0], header[1]))
            return false;
        UInt32 length = header[2];
        while (length) {
            UInt32 n = (std::min)(length, static_cast<UInt32>(sizeof(buf)));
            if (!ReadAAVSpill(buf, n) || !aavSerialization->WriteRecordData(buf, n)) return false;
            length -= n;
        }
    }
    return true;
}

static void GuestSaveAAV(void*)
{
    if (!aavSerialization) return;
    if (aavSpill.valid()) {
        if (!ReplayAAVSpill())
            _ERROR("AAV guest: I/O error copying archived co-save data");
        return;
    }
    if (aavStateAvailable) {
        std::string response;
        std::vector<AAVRecord> current;
        if (GuestRequest("SAVE", response) && DecodeAAVSave(response, current)) {
            aavLastRecords.swap(current);
        } else {
            _WARNING("AAV guest: save failed; retaining last complete record set");
        }
    }
    for (const AAVRecord& r : aavLastRecords) {
        if (!aavSerialization->WriteRecord(r.type, r.version, r.bytes.data(), static_cast<UInt32>(r.bytes.size()))) {
            _ERROR("AAV guest: failed to write co-save record %08X", r.type);
            return;
        }
    }
}

static void GuestLoadAAV(void*)
{
    if (!aavSerialization) return;
    aavStateAvailable = false;
    ClearAAVArchive();
    size_t total = 0;
    UInt32 type, version, length;
    while (aavSerialization->GetNextRecordInfo(&type, &version, &length)) {
        if (aavSpill.valid() || total + 12 + length > aavMaxSupportedBytes ||
            !AAVRecordShape(aavLastRecords.size(), type, version, length)) {
            if ((!aavSpill.valid() && !StartAAVSpill()) || !ArchiveAAVChunk(type, version, length)) {
                _ERROR("AAV guest: failed to archive input co-save record %08X (truncation or I/O failure)", type);
                ClearAAVArchive();
                return;
            }
            continue;
        }
        total += 12 + length;
        AAVRecord r{type, version, std::string(length, '\0')};
        if (length && aavSerialization->ReadRecordData(r.bytes.data(), length) != length) {
            _ERROR("AAV guest: truncated co-save record %08X", type);
            aavLastRecords.clear();
            return;
        }
        aavLastRecords.push_back(std::move(r));
    }
    if (aavSpill.valid()) {
        _WARNING("AAV guest: retained unsupported co-save in a temporary archive; guest values disabled");
        return;
    }
    std::string response;
    if (GuestRequest(EncodeAAVRecords(aavLastRecords), response) && response == "OK") {
        aavStateAvailable = true;
    } else {
        _WARNING("AAV guest: preserved unsupported co-save without activating its values: %.160s", response.c_str());
    }
}

static void GuestNewGameAAV(void*)
{
    ClearAAVArchive();
    std::string response;
    aavStateAvailable = GuestRequest("NEW", response) && response == "OK";
    if (!aavStateAvailable)
        _WARNING("AAV guest: new-game reset failed");
}

static void GuestRegisterSerialization(const OBSEInterface* obse, PluginHandle handle)
{
    aavSerialization = static_cast<OBSESerializationInterface*>(obse->QueryInterface(kInterface_Serialization));
    if (!aavSerialization) return;
    aavHandle = handle;
    aavSerialization->SetSaveCallback(handle, GuestSaveAAV);
    aavSerialization->SetLoadCallback(handle, GuestLoadAAV);
    aavSerialization->SetNewGameCallback(handle, GuestNewGameAAV);
    aavStateAvailable = true;
    RegisterProviderHook("actor.value", GuestPlayerModifier);
}

static void UnregisterCallbacks()
{
    if (!aavSerialization) return;
    aavSerialization->SetSaveCallback(aavHandle, nullptr);
    aavSerialization->SetLoadCallback(aavHandle, nullptr);
    aavSerialization->SetNewGameCallback(aavHandle, nullptr);
}

static void GuestResetAAV()
{
    aavSerialization = nullptr;
    aavHandle = kPluginHandle_Invalid;
    aavStateAvailable = false;
    ClearAAVArchive();
}
