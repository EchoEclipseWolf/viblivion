#include "NativeMods.h"

#include <map>
#include <string>
#include <vector>

namespace NativeMods {
namespace {
bool validId(const std::string& id)
{
    return !id.empty() && id.size() <= MaxPackageId && id.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789._-") == std::string::npos;
}

struct SaveRecord {
    uint32_t schema;
    std::vector<uint8_t> data;
};
std::map<std::string, SaveRecord> worldRecords, pendingRecords;
}

void WriteRecords(SaveWriter writer)
{
    for (const auto& entry : worldRecords) {
        const auto& record = entry.second;
        writer(entry.first.c_str(), record.schema, record.data.data(), static_cast<uint32_t>(record.data.size()));
    }
}

bool StageRecord(uint32_t schema, const uint8_t* record, uint32_t length)
{
    if (!schema || !record || length < 3 || length > MaxRecordLength) return false;
    const uint32_t offset = 1u + record[0];
    if (offset >= length || length - offset > VIB_MOD_MAX_SAVE_BYTES) return false;
    std::string id(reinterpret_cast<const char*>(record + 1), record[0]);
    if (!validId(id) || pendingRecords.count(id)) return false;
    pendingRecords.emplace(id, SaveRecord{schema, {record + offset, record + length}});
    return true;
}

void ClearPendingRecords() { pendingRecords.clear(); }

void FinishLoad(bool success)
{
    if (success) worldRecords.swap(pendingRecords);
    pendingRecords.clear();
}
}

#if defined(TES4_PTR64) && !defined(__SWITCH__)
#include <algorithm>
#include <atomic>
#include <filesystem>
#include <fstream>
#include <set>
#include <thread>
#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
#endif

namespace NativeMods {
namespace {
namespace fs = std::filesystem;

struct Version {
    uint32_t major = 0, minor = 0;
    bool accepts(Version actual) const { return actual.major == major && actual.minor >= minor; }
    std::string text() const { return std::to_string(major) + "." + std::to_string(minor); }
};

struct Service {
    Version version;
    const void* table;
    uint32_t bytes;
};

enum class State { Waiting, Checking, Ready, Loading, Active, Rejected };

struct Package {
    fs::path directory;
    std::string id;
    Version version;
    std::map<std::string, Version> requiresPackages;
    std::map<std::string, Version> optionalPackages;
    std::vector<std::string> optionalProviders;
    std::map<std::pair<std::string, std::string>, std::string> config;
    State state = State::Waiting;
    VibHost host{};
    VibCallbacks callbacks{};
    std::map<std::string, Service> services;
};

std::map<std::string, Package> packages;
std::vector<void (VIB_MOD_CALL *)(const VibEvent*)> listeners;
std::atomic<bool> hasListeners{false};
std::thread::id mainThread;
thread_local bool inEvent = false;
Log writeLog;
LookupForm lookupForm;

void report(const std::string& owner, const std::string& message)
{
    writeLog(("[native mods] " + owner + ": " + message).c_str());
}

std::string trim(const std::string& text)
{
    const auto first = text.find_first_not_of(" \t\r\n");
    return first == std::string::npos ? "" : text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
}

bool number(const std::string& text, uint32_t& out)
{
    if (text.empty() || text.size() > 5 || text.find_first_not_of("0123456789") != std::string::npos)
        return false;
    out = static_cast<uint32_t>(std::stoul(text));
    return out <= 65535;
}

bool version(const std::string& text, Version& out)
{
    const auto dot = text.find('.');
    return dot != std::string::npos && number(text.substr(0, dot), out.major) && number(text.substr(dot + 1), out.minor);
}

bool readManifest(Package& p, std::string& error)
{
    std::ifstream file(p.directory / "mod.ini", std::ios::binary);
    if (!file) { error = "cannot read mod.ini"; return false; }
    bool hasVersion = false;
    std::string line;
    unsigned lineNumber = 0;
    while (std::getline(file, line)) {
        ++lineNumber;
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        const auto split = line.find('=');
        if (split != std::string::npos) {
            const auto key = trim(line.substr(0, split));
            const auto value = trim(line.substr(split + 1));
            if (key == "id" && p.id.empty() && validId(value)) {
                p.id = value;
                continue;
            }
            if (key == "version" && !hasVersion && version(value, p.version)) {
                hasVersion = true;
                continue;
            }
            if (key == "requires" || key == "optional") {
                const auto at = value.find('@');
                Version wanted;
                const auto name = value.substr(0, at);
                if (at != std::string::npos && validId(name) && version(value.substr(at + 1), wanted)
                    && !p.requiresPackages.count(name) && !p.optionalPackages.count(name)) {
                    (key == "requires" ? p.requiresPackages : p.optionalPackages).emplace(name, wanted);
                    continue;
                }
            }
        }
        error = "invalid or repeated manifest entry on line " + std::to_string(lineNumber);
        return false;
    }
    if (file.bad() || p.id.empty() || !hasVersion) { error = "mod.ini needs a readable id and version"; return false; }
    return true;
}

void VIB_MOD_CALL modLog(void* context, const char* text)
{
    if (text) report(static_cast<Package*>(context)->id, text);
}

bool readConfig(Package& p, std::string& error)
{
    const auto path = p.directory / "config.ini";
    std::error_code ec;
    if (!fs::exists(path, ec) && !ec) return true;
    std::ifstream file(path, std::ios::binary);
    if (!file) { error = "cannot read config.ini"; return false; }
    std::string line, section;
    unsigned lineNumber = 0;
    while (std::getline(file, line)) {
        ++lineNumber;
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        if (line.front() == '[' && line.back() == ']') {
            section = trim(line.substr(1, line.size() - 2));
            if (validId(section)) continue;
        } else {
            const auto split = line.find('=');
            const auto key = trim(line.substr(0, split));
            if (!section.empty() && split != std::string::npos && validId(key) && line.find('\0') == std::string::npos
                && p.config.emplace(std::make_pair(section, key), trim(line.substr(split + 1))).second) continue;
        }
        error = "invalid or repeated config.ini entry on line " + std::to_string(lineNumber);
        return false;
    }
    if (file.bad()) { error = "cannot read config.ini"; return false; }
    return true;
}

const char* VIB_MOD_CALL getConfig(void* context, const char* section, const char* key)
{
    if (!section || !key) return nullptr;
    const auto& config = static_cast<Package*>(context)->config;
    const auto value = config.find({section, key});
    return value == config.end() ? nullptr : value->second.c_str();
}

int VIB_MOD_CALL getSaveData(void* context, VibSaveData* result)
{
    if (!inEvent || !result) return 0;
    const auto it = worldRecords.find(static_cast<Package*>(context)->id);
    if (it == worldRecords.end()) { *result = {}; return 0; }
    const auto& r = it->second;
    *result = {r.schema, static_cast<uint32_t>(r.data.size()), r.data.data()};
    return 1;
}

int VIB_MOD_CALL setSaveData(void* context, uint32_t schema, const void* data, uint32_t size)
{
    if (!inEvent) return 0;
    const auto& id = static_cast<Package*>(context)->id;
    if (!schema && !data && !size) { worldRecords.erase(id); return 1; }
    if (!schema || !data || !size || size > VIB_MOD_MAX_SAVE_BYTES) return 0;
    const auto* begin = static_cast<const uint8_t*>(data);
    worldRecords[id] = SaveRecord{schema, {begin, begin + size}};
    return 1;
}

int VIB_MOD_CALL publish(void* context, const char* name, uint32_t major, uint32_t minor, const void* table, uint32_t bytes)
{
    auto& p = *static_cast<Package*>(context);
    if (p.state != State::Loading || !name || !validId(name) || !table || !bytes) return 0;
    return p.services.emplace(name, Service{{major, minor}, table, bytes}).second;
}

const void* VIB_MOD_CALL findService(void* context, const char* provider, const char* name,
                                     uint32_t major, uint32_t minor, uint32_t bytes)
{
    auto& consumer = *static_cast<Package*>(context);
    if (!provider || !name) return nullptr;
    if (!consumer.requiresPackages.count(provider) &&
        std::find(consumer.optionalProviders.begin(), consumer.optionalProviders.end(), provider) == consumer.optionalProviders.end()) return nullptr;
    auto p = packages.find(provider);
    if (p == packages.end() || p->second.state != State::Active) return nullptr;
    auto s = p->second.services.find(name);
    if (s == p->second.services.end() || !Version{major, minor}.accepts(s->second.version) || s->second.bytes < bytes)
        return nullptr;
    return s->second.table;
}

int VIB_MOD_CALL lookup(const char* file, uint32_t id, VibForm* out)
{
    return inEvent && file && *file && id <= 0xffffff && out && lookupForm(file, id, out);
}

fs::path modsDirectory()
{
#ifdef _WIN32
    wchar_t exe[32768];
    const DWORD n = GetModuleFileNameW(nullptr, exe, 32768);
    if (!n || n >= 32768) return {};
    return fs::path(exe).parent_path() / "native-mods";
#else
    std::error_code ec;
#ifdef __APPLE__
    uint32_t size = 0;
    _NSGetExecutablePath(nullptr, &size);
    std::vector<char> path(size);
    if (!size || _NSGetExecutablePath(path.data(), &size)) return {};
    auto exe = fs::canonical(path.data(), ec);
#else
    auto exe = fs::read_symlink("/proc/self/exe", ec);
#endif
    return ec ? fs::path{} : exe.parent_path() / "native-mods";
#endif
}

VibModInit entryPoint(Package& p, std::string& error)
{
#ifdef _WIN32
    const auto path = p.directory / "windows-x64.dll";
    // Exact absolute path. Resolve private dependencies in the package directory and the game's normal DLL directories.
    HMODULE module = LoadLibraryExW(path.c_str(), nullptr,
        LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32 | LOAD_LIBRARY_SEARCH_USER_DIRS);
    if (!module) { error = "cannot load windows-x64.dll (Win32 " + std::to_string(GetLastError()) + ")"; return nullptr; }
    auto entry = reinterpret_cast<VibModInit>(GetProcAddress(module, "viblivion_mod_init_v1"));
#else
#if defined(__APPLE__) && defined(__aarch64__)
    const char* filename = "macos-arm64.dylib";
#elif defined(__APPLE__) && defined(__x86_64__)
    const char* filename = "macos-x64.dylib";
#elif defined(__linux__) && defined(__x86_64__)
    const char* filename = "linux-x64.so";
#elif defined(__linux__) && defined(__aarch64__)
    const char* filename = "linux-arm64.so";
#else
    error = "unsupported native module architecture";
    return nullptr;
#endif
#if defined(__aarch64__) || defined(__x86_64__)
    void* module = dlopen((p.directory / filename).c_str(), RTLD_NOW | RTLD_LOCAL);
    if (!module) { error = dlerror(); return nullptr; }
    auto entry = reinterpret_cast<VibModInit>(dlsym(module, "viblivion_mod_init_v1"));
#else
    VibModInit entry = nullptr;
#endif
#endif
    // Modules stay resident for the session. Only successful initializers become visible to other mods.
    if (!entry) error = "missing viblivion_mod_init_v1";
    return entry;
}

void reject(Package& p, const std::string& reason)
{
    p.state = State::Rejected;
    p.services.clear();
    report(p.id, reason);
}

void activate(Package& p)
{
    std::string error;
    if (!readConfig(p, error)) { reject(p, error); return; }
    auto init = entryPoint(p, error);
    if (!init) { reject(p, error); return; }
    p.state = State::Loading;
    p.host = {sizeof(VibHost), VIB_MOD_ABI, &p, modLog, publish, findService, lookup, getConfig, getSaveData, setSaveData};
    p.callbacks.size = sizeof(VibCallbacks);
    if (!init(&p.host, &p.callbacks)) { reject(p, "initialization failed"); return; }
    p.state = State::Active;
    if (p.callbacks.on_event) listeners.push_back(p.callbacks.on_event);
    report(p.id, "active " + p.version.text());
}

bool validateRequired(Package& p)
{
    if (p.state == State::Checking) reject(p, "required dependency cycle");
    if (p.state != State::Waiting) return p.state == State::Ready;
    p.state = State::Checking;
    for (const auto& req : p.requiresPackages) {
        auto it = packages.find(req.first);
        std::string reason;
        if (it == packages.end()) reason = "missing";
        else if (!req.second.accepts(it->second.version)) reason = "found " + it->second.version.text();
        else if (!validateRequired(it->second)) reason = "unavailable";
        if (!reason.empty()) {
            if (p.state != State::Rejected) reject(p, "requires " + req.first + "@" + req.second.text() + " (" + reason + ")");
            return false;
        }
    }
    p.state = State::Ready;
    return true;
}

bool dependsOn(const Package& p, const std::string& target, std::set<std::string>& visited)
{
    if (p.id == target) return true;
    if (!visited.insert(p.id).second) return false;
    for (const auto& req : p.requiresPackages)
        if (dependsOn(packages.at(req.first), target, visited)) return true;
    for (const auto& id : p.optionalProviders)
        if (dependsOn(packages.at(id), target, visited)) return true;
    return false;
}

void activateDependencies(Package& p)
{
    if (p.state != State::Ready) return;
    for (const auto& req : p.requiresPackages) {
        auto& provider = packages.at(req.first);
        activateDependencies(provider);
        if (provider.state != State::Active) {
            reject(p, "requires " + req.first + "@" + req.second.text() + " (unavailable)");
            return;
        }
    }
    for (const auto& id : p.optionalProviders) activateDependencies(packages.at(id));
    activate(p);
}

void resolve()
{
    for (auto& entry : packages) validateRequired(entry.second);
    // Consider optional edges in stable ID order. Required edges always take precedence.
    for (auto& entry : packages) {
        auto& p = entry.second;
        if (p.state != State::Ready) continue;
        for (const auto& optional : p.optionalPackages) {
            const auto it = packages.find(optional.first);
            if (it == packages.end() || it->second.state != State::Ready || !optional.second.accepts(it->second.version)) continue;
            std::set<std::string> visited;
            if (dependsOn(it->second, p.id, visited)) report(p.id, "skipping optional cycle through " + optional.first);
            else p.optionalProviders.push_back(optional.first);
        }
    }
    for (auto& entry : packages) activateDependencies(entry.second);
}
}

void Start(Log log, LookupForm formLookup)
{
    if (writeLog) return;
    writeLog = log;
    lookupForm = formLookup;
    mainThread = std::this_thread::get_id();
    auto root = modsDirectory();
    if (root.empty()) { report("discovery", "cannot determine the executable directory"); return; }
    std::error_code ec;
    fs::directory_iterator it(root, ec), end;
    if (ec == std::errc::no_such_file_or_directory) return;
    std::vector<fs::path> dirs;
    while (!ec && it != end) {
        std::error_code entryError;
        if (it->is_directory(entryError)) dirs.push_back(it->path());
        if (entryError) report(it->path().filename().u8string(), entryError.message());
        it.increment(ec);
    }
    if (ec) { report("discovery", ec.message()); return; }
    std::sort(dirs.begin(), dirs.end());
    for (const auto& dir : dirs) {
        Package p;
        p.directory = dir;
        std::string error;
        if (!readManifest(p, error)) { report(dir.filename().u8string(), error); continue; }
        const std::string id = p.id;
        auto inserted = packages.emplace(id, std::move(p));
        if (!inserted.second)
            reject(inserted.first->second, "duplicate id in " + inserted.first->second.directory.filename().u8string() + " and " + dir.filename().u8string());
    }
    resolve();
    hasListeners.store(!listeners.empty(), std::memory_order_release);
}

void Dispatch(const VibEvent& event)
{
    if (!hasListeners.load(std::memory_order_acquire) || std::this_thread::get_id() != mainThread) return;
    const bool outer = inEvent;
    inEvent = true;
    for (auto callback : listeners) callback(&event);
    inEvent = outer;
}
}
#endif
