#include "NativeMods.h"

#include <map>
#include <string>
#include <vector>
#include <utility>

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
#include "Luau/Runtime.h"
#include "ModSettings.h"
#include <charconv>
#include <cstring>
#include <algorithm>
#include <memory>
#include <atomic>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <set>
#include <thread>
#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#include <unistd.h>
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

using ServiceKey = std::pair<std::string, uint32_t>; // stable service ID and ABI major
struct Package;

struct Dependency {
    Version version;
    bool optional;
};

struct Import {
    uint32_t minMinor;
    bool optional;
    const Package* provider = nullptr;
};

struct Service {
    uint32_t minor;
    const void* table;
    uint32_t bytes;
};

struct ScaleOption {
    MenuOption menu;
    float low, high;
};

enum class State { Disabled, Waiting, Checking, Ready, Loading, Active, Rejected };

struct Package {
    fs::path directory;
    std::string id;
    Version version;
    std::string name, reason;
    bool modifierOnly = false, enabled = true;
    std::map<uint32_t, ScaleOption> options;
    std::map<std::string, Dependency> packageDeps; // ABI 1 package-qualified imports
    std::map<ServiceKey, Import> imports;
    std::map<ServiceKey, uint32_t> exports;
    std::set<ServiceKey> runtimeExports;
    ServiceKey runtimeImport;
    const VibRuntimeService* runtime = nullptr;
    std::set<std::string> requiredProviders, optionalProviders;
    std::map<std::pair<std::string, std::string>, std::string> config;
    State state = State::Waiting;
    VibHost host{};
    VibCallbacks callbacks{};
    std::map<ServiceKey, Service> services;
    std::unique_ptr<void, void (VIB_MOD_CALL *)(void*)> instance{nullptr, nullptr};
};

// Host services are already active when package dependency ordering begins.
Package engine;
std::vector<MenuPackage> invalidPackages;
const char* const scaleKeys[VIB_SCALE_COUNT] = {"spell-cost", "strength-capacity"};
std::atomic<float> scales[VIB_SCALE_COUNT] = {1.f, 1.f};
fs::path preferencesPath;
using Preferences = std::map<std::string, std::map<std::string, int>>;
Preferences preferences;
std::map<std::string, Package> packages;
std::vector<Package*> listeners;
std::atomic<bool> hasListeners{false};
std::thread::id mainThread;
thread_local bool inEvent = false;
Log writeLog;
LookupForm lookupForm;
ReadActor readGameActor;

void report(const std::string& owner, const std::string& message)
{
    writeLog(("[native mods] " + owner + ": " + message).c_str());
}

std::string trim(const std::string& text)
{
    const auto first = text.find_first_not_of(" \t\r\n");
    return first == std::string::npos ? "" : text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
}

void readPreferences()
{
    std::ifstream file(preferencesPath);
    std::string line, id;
    while (std::getline(file, line)) {
        line = trim(line);
        if (line.size() >= 2 && line.front() == '[' && line.back() == ']') {
            id = line.substr(1, line.size() - 2);
            if (!validId(id)) id.clear();
            continue;
        }
        const auto pos = line.find('=');
        if (id.empty() || pos == std::string::npos) continue;
        const auto key = trim(line.substr(0, pos)), value = trim(line.substr(pos + 1));
        int n = 0;
        const auto parsed = std::from_chars(value.data(), value.data() + value.size(), n);
        if (validId(key) && parsed.ec == std::errc{} && parsed.ptr == value.data() + value.size())
            preferences[id][key] = n;
    }
}

void savePreferences()
{
#ifdef _WIN32
    const auto pid = GetCurrentProcessId();
#else
    const auto pid = getpid();
#endif
    fs::path tmp = preferencesPath;
    tmp += ".tmp." + std::to_string(pid);
    std::ofstream file(tmp, std::ios::trunc);
    for (const auto& [id, values] : preferences) {
        if (values.empty()) continue;
        file << '[' << id << "]\n";
        for (const auto& [key, value] : values) file << key << '=' << value << '\n';
    }
    file.close();
    std::error_code ec;
    if (file) fs::rename(tmp, preferencesPath, ec);
    if (!file || ec) {
        report("settings", "applied for this session, unable to save preferences");
        fs::remove(tmp, ec);
    }
}

int VIB_MOD_CALL addScale(void* context, uint32_t target, const VibScaleOption* value)
{
    if (!context || !value || target >= VIB_SCALE_COUNT) return 0;
    auto& p = *static_cast<Package*>(context);
    if (!p.modifierOnly || p.state != State::Loading || !value->label || !*value->label ||
        !value->suffix || std::strlen(value->label) > 96 || std::strlen(value->suffix) > 12) return 0;
    const int lo = value->minimum, hi = value->maximum, step = value->step, initial = value->initial;
    if (lo < 0 || hi > 100000 || lo >= hi || step <= 0 || (hi - lo) % step ||
        initial < lo || initial > hi || (initial - lo) % step) return 0;
    const float low = value->factor_at_minimum, high = value->factor_at_maximum;
    if (!(low >= 0 && low <= 1000 && high >= 0 && high <= 1000)) return 0;
    const auto& prefs = preferences[p.id];
    const auto saved = prefs.find(scaleKeys[target]);
    int current = initial;
    if (saved != prefs.end() && saved->second >= lo && saved->second <= hi && (saved->second - lo) % step == 0)
        current = saved->second;
    return p.options.emplace(target, ScaleOption{{target, value->label, value->suffix, lo, hi, step, current}, low, high}).second;
}

unsigned updateScales()
{
    double factors[VIB_SCALE_COUNT] = {1, 1};
    for (const auto& entry : packages) {
        const auto& p = entry.second;
        if (p.state != State::Active || !p.enabled) continue;
        for (const auto& [target, option] : p.options) {
            const auto& m = option.menu;
            const double t = double(m.value - m.minimum) / (m.maximum - m.minimum);
            const double factor = option.low * (1.0 - t) + option.high * t;
            factors[target] = factor == 0 ? 0 : factors[target] * factor;
        }
    }
    unsigned changed = 0;
    for (unsigned i = 0; i < VIB_SCALE_COUNT; ++i) {
        const float factor = static_cast<float>((std::min)(1000.0, factors[i]));
        if (scales[i].exchange(factor) != factor) changed |= 1u << i;
    }
    return changed;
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
            if (key == "name" && p.name.empty() && !value.empty() && value.size() <= 96) {
                p.name = value;
                continue;
            }
            if (key == "live" && !p.modifierOnly && value == "modifiers") {
                p.modifierOnly = true;
                continue;
            }
            if (key == "id" && p.id.empty() && validId(value)) {
                p.id = value;
                continue;
            }
            if (key == "version" && !hasVersion && version(value, p.version)) {
                hasVersion = true;
                continue;
            }
            const auto at = value.find('@');
            const auto name = value.substr(0, at);
            Version wanted;
            if (at != std::string::npos && validId(name) && version(value.substr(at + 1), wanted)) {
                const ServiceKey service{name, wanted.major};
                if (key == "runtime" && p.runtimeImport.first.empty() &&
                    p.imports.emplace(service, Import{wanted.minor, false}).second) {
                    p.runtimeImport = service;
                    continue;
                }
                if ((key == "provides" || key == "provides_runtime") && p.exports.emplace(service, wanted.minor).second) {
                    if (key == "provides_runtime") p.runtimeExports.insert(service);
                    continue;
                }
                if ((key == "requires_service" || key == "optional_service") &&
                    p.imports.emplace(service, Import{wanted.minor, key == "optional_service"}).second) continue;
                if ((key == "requires" || key == "optional") &&
                    p.packageDeps.emplace(name, Dependency{wanted, key == "optional"}).second) continue;
            }
        }
        error = "invalid or repeated manifest entry on line " + std::to_string(lineNumber);
        return false;
    }
    if (file.bad() || p.id.empty() || !hasVersion) { error = "mod.ini needs a readable id and version"; return false; }
    if (p.modifierOnly && !p.exports.empty()) { error = "live modifier packages cannot export services"; return false; }
    if (!p.runtimeImport.first.empty()) {
        if (!p.exports.empty()) { error = "script packages cannot export native tables"; return false; }
        for (const char* binary : {"windows-x64.dll", "linux-x64.so", "linux-arm64.so", "macos-x64.dylib", "macos-arm64.dylib"}) {
            std::error_code ec;
            if (fs::exists(p.directory / binary, ec)) { error = "runtime package also contains a native binary"; return false; }
            if (ec) { error = "cannot inspect runtime package: " + ec.message(); return false; }
        }
    }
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
    if (p.state != State::Loading || p.modifierOnly || !name || !validId(name) || !table || !bytes) return 0;
    return p.services.emplace(ServiceKey{name, major}, Service{minor, table, bytes}).second;
}

const void* serviceTable(const Package& provider, const ServiceKey& key, uint32_t minMinor, uint32_t bytes)
{
    if (provider.state != State::Active) return nullptr;
    const auto s = provider.services.find(key);
    if (s == provider.services.end() || s->second.minor < minMinor || s->second.bytes < bytes) return nullptr;
    return s->second.table;
}

const void* VIB_MOD_CALL findService(void* context, const char* provider, const char* name,
                                     uint32_t major, uint32_t minor, uint32_t bytes)
{
    if (!provider || !name) return nullptr;
    const auto& consumer = *static_cast<Package*>(context);
    const auto dep = consumer.packageDeps.find(provider);
    if (dep == consumer.packageDeps.end() || (dep->second.optional && !consumer.optionalProviders.count(provider))) return nullptr;
    const auto p = packages.find(provider);
    if (p == packages.end() || !dep->second.version.accepts(p->second.version)) return nullptr;
    return serviceTable(p->second, {name, major}, minor, bytes);
}

const void* VIB_MOD_CALL importService(void* context, const char* id, uint32_t major, uint32_t minor, uint32_t bytes)
{
    if (!id) return nullptr;
    const auto& consumer = *static_cast<Package*>(context);
    const auto imp = consumer.imports.find({id, major});
    if (imp == consumer.imports.end() || !imp->second.provider) return nullptr;
    const Package& provider = *imp->second.provider;
    if (&provider != &engine && imp->second.optional && !consumer.optionalProviders.count(provider.id)) return nullptr;
    return serviceTable(provider, imp->first, (std::max)(minor, imp->second.minMinor), bytes);
}

int VIB_MOD_CALL lookup(const char* file, uint32_t id, VibForm* out)
{
    return inEvent && file && *file && id <= 0xffffff && out && lookupForm(file, id, out);
}

int VIB_MOD_CALL readActor(uint32_t id, VibActorSnapshot* out)
{
    if (!out) return 0;
    *out = {};
    return inEvent && id && readGameActor(id, out);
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
    p.reason = reason;
    p.instance.reset();
    p.options.clear();
    p.state = State::Rejected;
    p.services.clear();
    report(p.id, reason);
}

void activate(Package& p)
{
    std::string error;
    if (!readConfig(p, error)) { reject(p, error); return; }
    p.state = State::Loading;
    p.host = {sizeof(VibHost), VIB_MOD_ABI, &p, modLog, publish, findService, lookup, getConfig, getSaveData, setSaveData, importService};
    if (!p.runtimeImport.first.empty()) {
        const auto& key = p.runtimeImport;
        const Package* provider = p.imports.at(key).provider;
        if (!provider || !provider->runtimeExports.count(key)) { reject(p, "service is not a script runtime"); return; }
        p.runtime = static_cast<const VibRuntimeService*>(importService(&p, key.first.c_str(), key.second, 0, sizeof(VibRuntimeService)));
        if (!p.runtime || !p.runtime->create || !p.runtime->on_event || !p.runtime->destroy) {
            reject(p, "incompatible runtime table"); return;
        }
        void* instance = p.runtime->create(&p.host, (p.directory / "res").u8string().c_str());
        if (!instance) { reject(p, "script initialization failed"); return; }
        p.instance = decltype(p.instance)(instance, p.runtime->destroy);
    } else {
        auto init = entryPoint(p, error);
        if (!init) { reject(p, error); return; }
        p.callbacks.size = sizeof(VibCallbacks);
        if (!init(&p.host, &p.callbacks)) { reject(p, "initialization failed"); return; }
    }
    for (const auto& [key, minor] : p.exports) {
        const auto actual = p.services.find(key);
        if (actual == p.services.end() || actual->second.minor != minor) {
            reject(p, "did not publish declared service " + key.first + "@" + Version{key.second, minor}.text());
            return;
        }
    }
    if (p.modifierOnly && (p.options.empty() || p.callbacks.on_event)) { reject(p, "expected a modifier-only initializer"); return; }
    p.state = State::Active;
    if (p.modifierOnly) p.instance.reset(); // The host copied the declarations during startup.
    else if (p.callbacks.on_event || p.instance) listeners.push_back(&p);
    report(p.id, "active " + p.version.text());
}

// Read exports before loading any DLL so the graph depends only on the service ABI.
using Providers = std::map<ServiceKey, std::vector<Package*>>;

Providers indexExports()
{
    Providers providers;
    for (const auto& ex : engine.exports) providers[ex.first].push_back(&engine);
    for (auto& entry : packages) {
        auto& p = entry.second;
        if (p.state != State::Waiting) continue;
        for (const auto& ex : p.exports) {
            if (engine.exports.count(ex.first)) {
                reject(p, "service already provided by the game: " + ex.first.first + "@" + std::to_string(ex.first.second));
                break;
            }
        }
        if (p.state != State::Rejected)
            for (const auto& ex : p.exports) providers[ex.first].push_back(&p);
    }
    for (const auto& [key, owners] : providers) {
        if (owners.size() == 1) continue;
        std::string ids;
        for (const Package* p : owners) ids += " " + p->id;
        for (Package* p : owners)
            reject(*p, "duplicate providers for " + key.first + "@" + std::to_string(key.second) + ":" + ids);
    }
    return providers;
}

void bindDependencies(Package& p, const Providers& providers, std::set<std::string>& optional)
{
    if (p.state != State::Waiting) return;
    for (const auto& dep : p.packageDeps) {
        const auto it = packages.find(dep.first);
        if (it == packages.end() || !dep.second.version.accepts(it->second.version)) {
            if (dep.second.optional) continue;
            const std::string reason = it == packages.end() ? "missing" : "found " + it->second.version.text();
            reject(p, "requires " + dep.first + "@" + dep.second.version.text() + " (" + reason + ")");
            return;
        }
        (dep.second.optional ? optional : p.requiredProviders).insert(dep.first);
    }
    for (auto& [key, imp] : p.imports) {
        const auto it = providers.find(key);
        std::string reason;
        if (it == providers.end()) reason = "missing";
        else if (it->second.size() != 1) reason = "ambiguous providers";
        else {
            const Package& provider = *it->second.front();
            const auto minor = provider.exports.at(key);
            if (minor < imp.minMinor) reason = "found " + Version{key.second, minor}.text();
            else {
                imp.provider = &provider;
                if (&provider != &engine) (imp.optional ? optional : p.requiredProviders).insert(provider.id);
            }
        }
        if (!reason.empty() && !imp.optional) {
            reject(p, "requires service " + key.first + "@" + Version{key.second, imp.minMinor}.text() + " (" + reason + ")");
            return;
        }
    }
}

bool validateRequired(Package& p)
{
    if (p.state == State::Checking) reject(p, "required dependency cycle");
    if (p.state != State::Waiting) return p.state == State::Ready;
    p.state = State::Checking;
    for (const auto& id : p.requiredProviders) {
        if (!validateRequired(packages.at(id))) {
            if (p.state != State::Rejected) reject(p, "required provider " + id + " unavailable");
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
    for (const auto& id : p.requiredProviders)
        if (dependsOn(packages.at(id), target, visited)) return true;
    for (const auto& id : p.optionalProviders)
        if (dependsOn(packages.at(id), target, visited)) return true;
    return false;
}

void activateDependencies(Package& p)
{
    if (p.state != State::Ready) return;
    for (const auto& id : p.requiredProviders) {
        auto& provider = packages.at(id);
        activateDependencies(provider);
        if (provider.state != State::Active) {
            reject(p, "required provider " + id + " failed to activate");
            return;
        }
    }
    for (const auto& id : p.optionalProviders) activateDependencies(packages.at(id));
    activate(p);
}

void resolve()
{
    const Providers providers = indexExports();
    std::map<std::string, std::set<std::string>> optional;
    for (auto& entry : packages) bindDependencies(entry.second, providers, optional[entry.first]);
    for (auto& entry : packages) validateRequired(entry.second);
    // Consider optional edges in stable ID order. Required edges always take precedence.
    for (auto& entry : packages) {
        auto& p = entry.second;
        if (p.state != State::Ready) continue;
        for (const auto& id : optional.at(p.id)) {
            const auto& provider = packages.at(id);
            if (provider.state != State::Ready) continue;
            std::set<std::string> visited;
            if (dependsOn(provider, p.id, visited)) report(p.id, "skipping optional cycle through " + id);
            else p.optionalProviders.insert(id);
        }
    }
    for (auto& entry : packages) activateDependencies(entry.second);
}
}

void Start(Log log, LookupForm formLookup, ReadActor actorLookup)
{
    if (writeLog) return;
    writeLog = log;
    lookupForm = formLookup;
    readGameActor = actorLookup;
    static const VibGameplayService gameplay{addScale};
    const ServiceKey gameplayKey{VIB_GAMEPLAY_SERVICE_ID, 1};
    engine.exports.emplace(gameplayKey, 0);
    engine.services.emplace(gameplayKey, Service{0, &gameplay, sizeof(gameplay)});
    const ServiceKey luau{"viblivion.luau", 1};
    engine.runtimeExports.insert(luau);
    engine.exports.emplace(luau, 0);
    engine.services.emplace(luau, Service{0, LuauRuntime(), sizeof(VibRuntimeService)});
    engine.state = State::Active;
    if (readGameActor) {
        static const VibActorService actors{readActor};
        const ServiceKey key{VIB_ACTORS_SERVICE_ID, 1};
        engine.exports.emplace(key, 0);
        engine.services.emplace(key, Service{0, &actors, sizeof(actors)});
    }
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
    preferencesPath = root / "preferences.ini";
    readPreferences();
    for (const auto& dir : dirs) {
        Package p;
        p.directory = dir;
        std::string error;
        if (!readManifest(p, error)) {
            const auto name = dir.filename().u8string();
            report(name, error);
            invalidPackages.push_back({{}, name, {}, {}, error});
            continue;
        }
        const auto& prefs = preferences[p.id];
        const auto enabled = prefs.find("enabled");
        p.enabled = enabled == prefs.end() || enabled->second != 0;
        if (!p.enabled && !p.modifierOnly) p.state = State::Disabled;
        const std::string id = p.id;
        auto inserted = packages.emplace(id, std::move(p));
        if (!inserted.second)
            reject(inserted.first->second, "duplicate id in " + inserted.first->second.directory.filename().u8string() + " and " + dir.filename().u8string());
    }
    resolve();
    updateScales();
    // Release script instances while their subject and provider contexts are still alive.
    std::atexit([] {
        hasListeners.store(false, std::memory_order_release);
        for (auto it = listeners.rbegin(); it != listeners.rend(); ++it) (*it)->instance.reset();
    });
    hasListeners.store(!listeners.empty(), std::memory_order_release);
}

float GameplayScale(uint32_t target)
{
    return target < VIB_SCALE_COUNT ? scales[target].load(std::memory_order_relaxed) : 1.f;
}

std::vector<MenuPackage> MenuPackages()
{
    std::vector<MenuPackage> rows;
    for (const auto& [id, p] : packages) {
        const bool live = p.modifierOnly && p.state == State::Active;
        const auto status = p.state == State::Rejected ? p.reason :
            p.state == State::Disabled ? "Disabled at startup" : live && !p.enabled ? "Off" : "Active";
        MenuPackage row{id, p.name.empty() ? id : p.name, p.version.text(),
                        p.runtimeImport.first.empty() ? "C++" : p.runtimeImport.first, status, p.enabled, live};
        if (live) for (const auto& entry : p.options) row.options.push_back(entry.second.menu);
        rows.push_back(std::move(row));
    }
    std::stable_partition(rows.begin(), rows.end(), [](const MenuPackage& row) { return row.live; });
    rows.insert(rows.end(), invalidPackages.begin(), invalidPackages.end());
    return rows;
}

unsigned ApplyMenu(const std::vector<MenuPackage>& edited)
{
    bool dirty = false;
    for (const auto& row : edited) {
        auto found = packages.find(row.id);
        if (found == packages.end()) continue;
        auto& p = found->second;
        auto& prefs = preferences[p.id];
        if (p.enabled != row.enabled) {
            p.enabled = row.enabled;
            prefs["enabled"] = p.enabled;
            dirty = true;
        }
        for (const auto& m : row.options) {
            auto it = p.options.find(m.target);
            if (it == p.options.end()) continue;
            auto& option = it->second.menu;
            if (m.value == option.value || m.value < option.minimum || m.value > option.maximum ||
                (m.value - option.minimum) % option.step) continue;
            option.value = m.value;
            prefs[scaleKeys[m.target]] = m.value;
            dirty = true;
        }
    }
    if (!dirty) return 0;
    savePreferences();
    return updateScales();
}

void Dispatch(const VibEvent& event)
{
    if (!hasListeners.load(std::memory_order_acquire) || std::this_thread::get_id() != mainThread) return;
    const bool outer = inEvent;
    inEvent = true;
    for (Package* p : listeners) {
        if (p->callbacks.on_event) p->callbacks.on_event(&event);
        else if (p->instance && !p->runtime->on_event(p->instance.get(), &event)) {
            p->instance.reset();
            reject(*p, "script callbacks disabled for this session");
        }
    }
    inEvent = outer;
}
}
#endif
