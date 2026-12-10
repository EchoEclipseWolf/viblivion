// Development-only bridge for a guest x86 OBSE plugin running in a separate interpreter.
#include <charconv>
#include <filesystem>
#include <string_view>
#include <utility>
#include "TESShared/TESObjectMISC.h"

namespace LegacyGuest {

struct Handle {
    HANDLE value = nullptr;
    Handle() = default;
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
    ~Handle() { reset(); }
    bool valid() const { return value && value != INVALID_HANDLE_VALUE; }
    void reset(HANDLE replacement = nullptr) {
        if (valid()) CloseHandle(value);
        value = replacement;
    }
};

struct AAVBinding {
    const char* kind;
    UInt32 opcode;
    const char* name;
    const char* alias;
    ParamInfo* params;
    Cmd_Execute execute;
};

struct Command {
    UInt32 opcode;
    std::string name;
    std::string alias;
    const AAVBinding* aav;
};

static Handle input, output, process, job;
static std::string buffered, pluginName;
static std::vector<Command> commands;
static UInt32 pluginVersion, opcodeBase;
static bool published = false;
constexpr size_t maxCommands = 128;
constexpr size_t maxLine = 2 * 1024 * 1024 + 128;  // hex-encoded co-save plus framing

static void CloseWorker()
{
    job.reset();  // kill the worker and any Python venv launcher descendants
    process.reset();
    input.reset();
    output.reset();
    buffered.clear();
}

static std::wstring Environment(const wchar_t* name)
{
    DWORD size = GetEnvironmentVariableW(name, nullptr, 0);
    if (!size) return {};
    std::wstring value(size, L'\0');
    DWORD length = GetEnvironmentVariableW(name, value.data(), size);
    if (!length || length >= size) return {};
    value.resize(length);
    return value;
}

// The parent end uses overlapped I/O so both a stalled reader and a stalled
// writer can be disconnected. Only the explicitly listed child ends are inherited.
static bool MakePipe(bool parentReads, Handle& parent, Handle& child)
{
    static unsigned serial = 0;
    const auto name = L"\\\\.\\pipe\\viblivion-obse-" + std::to_wstring(GetCurrentProcessId())
        + L"-" + std::to_wstring(++serial);
    parent.reset(CreateNamedPipeW(name.c_str(), FILE_FLAG_FIRST_PIPE_INSTANCE | FILE_FLAG_OVERLAPPED |
        (parentReads ? PIPE_ACCESS_INBOUND : PIPE_ACCESS_OUTBOUND),
        PIPE_TYPE_BYTE | PIPE_WAIT | PIPE_REJECT_REMOTE_CLIENTS, 1, 65536, 65536, 0, nullptr));
    if (!parent.valid()) return false;
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
    child.reset(CreateFileW(name.c_str(), parentReads ? GENERIC_WRITE : GENERIC_READ, 0, &sa,
                            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
    return child.valid();
}

static bool StartWorker(PluginHandle handle)
{
    const auto python = Environment(L"VIBLIVION_OBSE_GUEST_PYTHON");
    const auto worker = Environment(L"VIBLIVION_OBSE_GUEST_WORKER");
    const auto dll = Environment(L"VIBLIVION_OBSE_GUEST_DLL");
    for (auto path : {&python, &worker, &dll}) {
        if (!std::filesystem::path(*path).is_absolute() || path->find(L'"') != path->npos) return false;
        const DWORD attributes = GetFileAttributesW(path->c_str());
        if (attributes == INVALID_FILE_ATTRIBUTES || (attributes & FILE_ATTRIBUTE_DIRECTORY)) return false;
    }
    // All three paths are absolute file names and cannot contain a quote or end in a separator.
    std::wstring argv = L"\"" + python + L"\" -u \"" + worker + L"\" \"" + dll + L"\" " + std::to_wstring(handle);
    Handle childInput, childOutput, nullError;
    if (!MakePipe(false, input, childInput) || !MakePipe(true, output, childOutput)) return false;
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
    nullError.reset(CreateFileW(L"NUL", GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                                &sa, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
    if (!nullError.valid()) return false;
    job.reset(CreateJobObjectW(nullptr, nullptr));
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
    limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    if (!job.valid() || !SetInformationJobObject(job.value, JobObjectExtendedLimitInformation, &limits, sizeof(limits)))
        return false;
    STARTUPINFOEXW si{};
    si.StartupInfo.cb = sizeof(si);
    si.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
    si.StartupInfo.hStdInput = childInput.value;
    si.StartupInfo.hStdOutput = childOutput.value;
    si.StartupInfo.hStdError = nullError.value;
    SIZE_T size = 0;
    InitializeProcThreadAttributeList(nullptr, 1, 0, &size);
    if (!size) return false;
    std::vector<unsigned char> storage(size);
    si.lpAttributeList = reinterpret_cast<PPROC_THREAD_ATTRIBUTE_LIST>(storage.data());
    if (!InitializeProcThreadAttributeList(si.lpAttributeList, 1, 0, &size)) return false;
    HANDLE inherited[] = {childInput.value, childOutput.value, nullError.value};
    PROCESS_INFORMATION pi{};
    const bool created = UpdateProcThreadAttribute(si.lpAttributeList, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST,
        inherited, sizeof(inherited), nullptr, nullptr) && CreateProcessW(python.c_str(), argv.data(),
        nullptr, nullptr, TRUE, EXTENDED_STARTUPINFO_PRESENT | CREATE_SUSPENDED | CREATE_NO_WINDOW,
        nullptr, nullptr, &si.StartupInfo, &pi);
    DeleteProcThreadAttributeList(si.lpAttributeList);
    if (!created) return false;
    process.reset(pi.hProcess);
    Handle thread;
    thread.reset(pi.hThread);
    if (AssignProcessToJobObject(job.value, process.value) && ResumeThread(thread.value) != DWORD(-1))
        return true;
    TerminateProcess(process.value, 1);
    return false;
}

static bool Transfer(HANDLE pipe, bool reading, void* data, DWORD size, DWORD& done, ULONGLONG deadline)
{
    const ULONGLONG now = GetTickCount64();
    if (now >= deadline) return false;
    Handle event;
    event.reset(CreateEventW(nullptr, TRUE, FALSE, nullptr));
    if (!event.valid()) return false;
    OVERLAPPED operation{};
    operation.hEvent = event.value;
    const BOOL immediate = reading ? ReadFile(pipe, data, size, &done, &operation)
                                   : WriteFile(pipe, data, size, &done, &operation);
    if (immediate) return done > 0;
    if (GetLastError() != ERROR_IO_PENDING) return false;
    if (WaitForSingleObject(event.value, DWORD(deadline - now)) != WAIT_OBJECT_0) {
        CancelIoEx(pipe, &operation);
        GetOverlappedResult(pipe, &operation, &done, TRUE);  // retire before the stack buffer expires
        return false;
    }
    return GetOverlappedResult(pipe, &operation, &done, FALSE) && done > 0;
}

static bool ReadLine(std::string& line, ULONGLONG deadline)
{
    size_t searched = 0;
    for (;;) {
        const size_t end = buffered.find('\n', searched);
        if (end != std::string::npos) {
            if (end > maxLine) return false;
            line.assign(buffered, 0, end);
            buffered.erase(0, end + 1);
            if (!line.empty() && line.back() == '\r') line.pop_back();
            return true;
        }
        if (buffered.size() > maxLine) return false;
        searched = buffered.size();
        char chunk[8192];
        DWORD n = 0;
        if (!Transfer(output.value, true, chunk, sizeof(chunk), n, deadline)) return false;
        buffered.append(chunk, n);
    }
}

static bool GuestRequest(const std::string& request, std::string& response)
{
    if (!process.valid() || request.size() > maxLine || request.find_first_of("\r\n") != request.npos)
        return false;
    std::string frame = request + "\n";
    const auto deadline = GetTickCount64() + 10000;
    size_t sent = 0;
    while (sent < frame.size()) {
        DWORD n = 0;
        if (!Transfer(input.value, false, frame.data() + sent, DWORD(frame.size() - sent), n, deadline)) break;
        sent += n;
    }
    if (sent == frame.size() && ReadLine(response, deadline))
        return response != "ERR" && response.compare(0, 4, "ERR\t") != 0;
    _WARNING("Legacy OBSE guest stopped responding");
    CloseWorker();
    return false;
}

#include "LegacyGuestAAV.inl"

static const AAVBinding aavBindings[] = {
    {"AAV_MOD", 0x4003, "ModActorValueModC", "ModAVModC", GuestAAVParams, GuestModAV},
    {"AAV_TOKEN_MOD", 0x4006, "ModActorValueModF", "ModAVModF", GuestAAVTokenParams, GuestModAVToken},
};

template <size_t Slot>
static bool ZeroArgumentCommand(COMMAND_ARGS)
{
    result = 0;
    std::string response;
    if (!GuestRequest("CALL\t" + std::to_string(commands[Slot].opcode), response) ||
        response.compare(0, 6, "VALUE\t") != 0) return false;
    double value = 0;
    const char* end = response.data() + response.size();
    auto conversion = std::from_chars(response.data() + 6, end, value);
    if (conversion.ec != std::errc{} || conversion.ptr != end) return false;
    result = value;
    return true;
}

template <size_t... Slot>
constexpr std::array<Cmd_Execute, sizeof...(Slot)> ZeroHandlers(std::index_sequence<Slot...>)
{
    return {ZeroArgumentCommand<Slot>...};
}

static std::vector<std::string> Fields(const std::string& line)
{
    std::vector<std::string> fields;
    size_t start = 0;
    for (;;) {
        size_t end = line.find('\t', start);
        fields.push_back(line.substr(start, end - start));
        if (end == line.npos) return fields;
        start = end + 1;
    }
}

static bool Number(const std::string& field, UInt32& out)
{
    const char* end = field.data() + field.size();
    auto parsed = std::from_chars(field.data(), end, out);
    return parsed.ec == std::errc{} && parsed.ptr == end;
}

static bool ValidName(const std::string& name, bool allowSpace = false)
{
    if (name.empty() || name.size() > 255) return false;
    for (const unsigned char ch : name)
        if (!(ch >= 'A' && ch <= 'Z') && !(ch >= 'a' && ch <= 'z') &&
            !(ch >= '0' && ch <= '9') && ch != '_' && !(allowSpace && ch >= ' ' && ch <= '~')) return false;
    return true;
}

static bool ReadManifest()
{
    const auto deadline = GetTickCount64() + 45000;
    std::string line;
    if (!ReadLine(line, deadline) || line.size() > 1024) return false;
    auto header = Fields(line);
    UInt32 version, base;
    if (header.size() != 4 || header[0] != "READY" || !ValidName(header[1], true) ||
        !Number(header[2], version) || !Number(header[3], base) ||
        base < kObseOpCodeStart || base > 0xffff ||
        g_pluginManager.LookupHandleFromName(header[1].c_str()) != kPluginHandle_Invalid ||
        g_pluginManager.LookupHandleFromBaseOpcode(base) != kPluginHandle_Invalid) return false;
    if (published && (pluginName != header[1] || pluginVersion != version || opcodeBase != base)) return false;
    std::vector<Command> pending;
    std::set<std::string> names;
    while (ReadLine(line, deadline) && line.size() <= 1024) {
        if (line == "END") {
            if (pending.empty()) return false;
            // CommandTable retains pointers into these strings, even across a
            // manager DeInit. Reuse the published manifest for a matching restart.
            if (published) return pending.size() == commands.size();
            pluginName = header[1];
            pluginVersion = version;
            opcodeBase = base;
            commands = std::move(pending);
            return true;
        }
        auto fields = Fields(line);
        Command c{};
        if (fields.size() != 5 || fields[0] != "CMD" || !Number(fields[1], c.opcode) ||
            c.opcode < base || c.opcode > 0xffff || pending.size() >= maxCommands ||
            (!pending.empty() && c.opcode <= pending.back().opcode)) return false;
        c.name = fields[2];
        c.alias = fields[3];
        if (!ValidName(c.name) || (!c.alias.empty() && !ValidName(c.alias))) return false;
        if (fields[4] != "ZERO") {
            if (header[1] != "AddActorValues" || base != 0x4000 || version != aavVersion) return false;
            for (const AAVBinding& binding : aavBindings) {
                if (fields[4] == binding.kind && c.opcode == binding.opcode && c.name == binding.name &&
                    (c.alias.empty() || c.alias == binding.alias)) c.aav = &binding;
            }
            if (!c.aav) return false;
        }
        const Command* previous = nullptr;
        if (published) {
            if (pending.size() >= commands.size()) return false;
            previous = &commands[pending.size()];
            if (previous->opcode != c.opcode || previous->aav != c.aav ||
                previous->name != c.name || previous->alias != c.alias) return false;
        }
        auto* occupied = g_scriptCommands.GetByOpcode(c.opcode);
        const bool ownSlot = occupied && previous && occupied->pFunctionName == previous->name.c_str();
        if (occupied && occupied->pFunctionName && occupied->pFunctionName[0] && !ownSlot) return false;
        for (auto field : {&c.name, &c.alias}) {
            if (field->empty()) continue;
            auto* named = g_scriptCommands.GetByName(field->c_str());
            // Retail AAV intentionally shares an alias with this particular core opcode.
            if (named && !(ownSlot && named == occupied) &&
                !(c.aav && c.opcode == 0x4003 && field == &c.alias && UInt32(named->eOutput) == 0x196e &&
                  named->pExecuteFunction == kCommandInfo_ModAVModC.execute)) return false;
            std::string lower = *field;
            for (auto& ch : lower) if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
            if (!names.insert(lower).second) return false;
        }
        pending.push_back(std::move(c));
    }
    return false;
}

static bool Query(const OBSEInterface* api, PluginInfo* info)
{
    if (published && (g_pluginManager.GetInfoByName(pluginName.c_str()) ||
        Environment(L"VIBLIVION_OBSE_GUEST_DLL").empty())) return false;
    if (!StartWorker(api->GetPluginHandle()) || !ReadManifest()) {
        _WARNING("Legacy OBSE guest could not start or gave an incompatible command manifest");
        CloseWorker();
        return false;
    }
    *info = {PluginInfo::kInfoVersion, pluginName.c_str(), pluginVersion};
    return true;
}

static bool Load(const OBSEInterface* api)
{
    // Query preflights the complete manifest. This manager's RegisterCommand always
    // succeeds for a valid definition during Load. Keep the base for co-save routing
    // while selecting individual sparse command slots.
    const UInt32 originalCursor = g_scriptCommands.GetCurID();
    api->SetOpcodeBase(opcodeBase);
    static constexpr auto handlers = ZeroHandlers(std::make_index_sequence<maxCommands>{});
    bool aav = false;
    for (size_t i = 0; i < commands.size(); ++i) {
        const Command& c = commands[i];
        g_scriptCommands.PadTo(c.opcode);
        CommandInfo def{c.name.c_str(), c.alias.c_str(), c.opcode, "", UInt16(c.aav != nullptr), UInt16(c.aav ? 3 : 0),
            c.aav ? c.aav->params : nullptr, c.aav ? c.aav->execute : handlers[i], nullptr, nullptr, 0};
        api->RegisterCommand(&def);
        aav |= c.aav != nullptr;
    }
    g_scriptCommands.SetCurID((std::max)(originalCursor, g_scriptCommands.GetCurID()));
    if (aav) GuestRegisterSerialization(api, api->GetPluginHandle());
    published = true;
    return true;
}

static void Unload();

static void RegisterIfConfigured()
{
    if (Environment(L"VIBLIVION_OBSE_GUEST_DLL").empty()) return;
    static bool registered = false;
    if (registered) return;
    static OBSEExtension extension(Query, Load);
    extension.unload = Unload;
    // OBSEExtension prepends itself. Run the guest last so collision checks
    // see the command tables, identities and bases of all linked extensions.
    if (extension.next) {
        OBSEExtension::s_head = extension.next;
        auto* tail = extension.next;
        while (tail->next) tail = tail->next;
        tail->next = &extension;
        extension.next = nullptr;
    }
    registered = true;
}

static void StopWorker()
{
    GuestResetAAV();
    CloseWorker();
}

}  // namespace LegacyGuest
