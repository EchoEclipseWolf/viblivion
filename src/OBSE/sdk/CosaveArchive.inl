// Historical DLL records and the Luau package's native-mod record have different
// formats. Keep the former intact when a user resumes a legacy save with Luau.
namespace Serialization { extern PluginHandle s_currentPlugin; }
namespace CosaveArchive {
struct LegacyBlock {
    std::vector<char> bytes;
    std::FILE* file = nullptr;
    std::string path;
    UInt32 records = 0;

    ~LegacyBlock() {
        if (file) std::fclose(file);
        if (!path.empty()) std::remove(path.c_str());
    }

    bool Append(const void* data, size_t length, const char* savePath) {
        constexpr size_t memoryLimit = 64 * 1024;
        auto* begin = static_cast<const char*>(data);
        if (!file && length <= memoryLimit - bytes.size()) {
            bytes.insert(bytes.end(), begin, begin + length);
            return true;
        }
        if (!file) {
            file = std::tmpfile();
            // Some platforms lack a writable system temp directory. The save's
            // own directory is a second location. Exclusive creation protects
            // another instance's archive.
            for (int i = 0; !file && savePath && i < 16; ++i) {
                auto unique = std::chrono::steady_clock::now().time_since_epoch().count();
                std::string candidate = std::string(savePath) + ".cosave-" + std::to_string(unique) + "-" + std::to_string(i) + ".tmp";
                file = std::fopen(candidate.c_str(), "w+bx");
                if (file) path = std::move(candidate);
            }
            if (!file || std::fwrite(bytes.data(), 1, bytes.size(), file) != bytes.size()) return false;
            bytes.clear();
        }
        return std::fwrite(data, 1, length, file) == length;
    }

    bool Read(void* buffer, size_t length, size_t& pos) const {
        if (file) return std::fread(buffer, 1, length, file) == length;
        if (length > bytes.size() - pos) return false;
        std::memcpy(buffer, bytes.data() + pos, length);
        pos += length;
        return true;
    }
};

struct Archive {
    std::unique_ptr<LegacyBlock> current, pending;
    bool failed = false, pendingFailed = false;
};
std::map<PluginHandle, Archive> archives;

void LoadLegacy(void* path) {
    auto& archive = archives.at(Serialization::s_currentPlugin);
    auto& pendingLegacy = archive.pending;
    archive.pendingFailed = true;
    pendingLegacy.reset();
    UInt32 header[3];
    auto pending = std::make_unique<LegacyBlock>();
    char buffer[32 * 1024];
    while (Serialization::GetNextRecordInfo(&header[0], &header[1], &header[2])) {
        if (!pending->Append(header, sizeof(header), static_cast<const char*>(path))) {
            _ERROR("Could not archive a legacy co-save record");
            return;
        }
        for (UInt32 left = header[2]; left;) {
            UInt32 count = (std::min)(left, static_cast<UInt32>(sizeof(buffer)));
            if (Serialization::ReadRecordData(buffer, count) != count ||
                !pending->Append(buffer, count, static_cast<const char*>(path))) {
                _ERROR("Could not read or retain legacy co-save data");
                return;
            }
            left -= count;
        }
        ++pending->records;
    }
    if (pending->file && std::fflush(pending->file)) {
        _ERROR("Could not flush retained co-save data");
        return;
    }
    if (pending->records) pendingLegacy = std::move(pending);
    archive.pendingFailed = false;
}

void SaveLegacy(void*) {
    auto& archive = archives.at(Serialization::s_currentPlugin);
    if (archive.failed) {
        _ERROR("Cannot safely save after a co-save archive failure");
        Serialization::AbortSave();
        return;
    }
    auto& currentLegacy = archive.current;
    if (!currentLegacy) return;
    if (currentLegacy->file && std::fseek(currentLegacy->file, 0, SEEK_SET)) {
        Serialization::AbortSave();
        _ERROR("Could not rewind retained legacy co-save data");
        return;
    }
    size_t pos = 0;
    char buffer[32 * 1024];
    for (UInt32 i = 0; i < currentLegacy->records; ++i) {
        UInt32 header[3];
        if (!currentLegacy->Read(header, sizeof(header), pos) || !Serialization::OpenRecord(header[0], header[1])) {
            Serialization::AbortSave();
            _ERROR("Could not write the retained legacy co-save header");
            return;
        }
        for (UInt32 left = header[2]; left;) {
            UInt32 count = (std::min)(left, static_cast<UInt32>(sizeof(buffer)));
            if (!currentLegacy->Read(buffer, count, pos) || !Serialization::WriteRecordData(buffer, count)) {
                Serialization::AbortSave();
                _ERROR("Could not write the retained legacy co-save record");
                return;
            }
            left -= count;
        }
    }
}

void Register(PluginHandle handle) {
    archives.try_emplace(handle);
    Serialization::SetLoadCallback(handle, LoadLegacy);
    Serialization::SetSaveCallback(handle, SaveLegacy);
}
void Reset() {
    for (auto& entry : archives) {
        Serialization::SetLoadCallback(entry.first, nullptr);
        Serialization::SetSaveCallback(entry.first, nullptr);
    }
    archives.clear();
}
void Notify(OperationEvent event) {
    for (auto& [handle, archive] : archives) {
        if (event == OperationEvent::LoadSucceeded) {
            archive.current = std::move(archive.pending);
            archive.failed = archive.pendingFailed;
        }
        if (event == OperationEvent::BeginLoad) archive.pendingFailed = false;
        if (event == OperationEvent::BeginLoad || event == OperationEvent::LoadFailed) archive.pending.reset();
    }
}
}
