#include "NativeMods.h"
#include "Actions.h"
#if defined(VIBLIVION) && !defined(__SWITCH__)
#include "Catalog/Catalog.h"
#endif
class BaseExtraList;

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
uint32_t saveGeneration = 0;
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
    if (success) {
        worldRecords.swap(pendingRecords);
        ++saveGeneration;
    }
    pendingRecords.clear();
}
}

#if defined(VIBLIVION)
#include "Luau/Runtime.h"
#include "ScriptCommands.h"
#include "EspRecords.h"
#include "Luau/Framework.h"
#include "Records.h"
#include "ActorQueries.h"
#include "Activity.h"
#include "Shortcuts.h"
#include <bitset>
#include "NearbyQueries.h"
#include "Navigation.h"
#include <cmath>
#include "ModSettings.h"
#include "AssetOverrides.h"
#include "../../sdk/native/include/viblivion_settings.h"
#include <deque>
#include <mutex>
#include <charconv>
#include <sstream>
#include <chrono>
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
#include <unistd.h>
#ifndef __SWITCH__
#include <dlfcn.h>
#endif
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
#endif

#include "Activity.inl"

namespace NativeMods {
namespace {
const DisplayHooks* display;
bool replaySubmitted = false;
bool replayActive = false;
std::vector<unsigned> chords;
std::bitset<2048> pendingKeys, frameKeys;
thread_local bool inFrame = false;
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
    bool operator==(const Import& other) const { return minMinor == other.minMinor && optional == other.optional; }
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

struct NativeLibrary {
    void* handle = nullptr;
    fs::path image;
    ~NativeLibrary() {
        if (handle) {
#ifdef _WIN32
            FreeLibrary(static_cast<HMODULE>(handle));
#elif !defined(__SWITCH__)
            dlclose(handle);
#endif
        }
        std::error_code ec;
        if (!image.empty()) fs::remove(image, ec);
    }
};

struct ActionSubscription { VibActionCallback call; void* user; };
struct EffectHandler { int32_t priority; unsigned mode; VibEffectCallback call; void* user; };
struct ModPage {
    std::vector<MenuOption> rows;
    std::map<std::string, size_t> indices;
    std::map<std::string, unsigned> presses;
    uint64_t revision = 0;
    MenuOption* find(const std::string& key) {
        auto it = indices.find(key);
        return it == indices.end() ? nullptr : &rows[it->second];
    }
};
using RecordLayer = std::map<std::pair<uint32_t, unsigned>, double>;
struct RegisteredSetting : MenuOption {
    RegisteredSetting(MenuOption option) : MenuOption(std::move(option)) {}
    VibSettingAccess access = nullptr;
    void* user = nullptr;
    bool valid(int32_t n) const { return n >= minimum && n <= maximum && (n - minimum) % step == 0; }
    int current() const {
        int32_t n = value;
        return access && access(user, 0, &n) && valid(n) ? n : value;
    }
    bool write(int32_t n) {
        if (!valid(n) || (access && (!access(user, 1, &n) || !valid(n)))) return false;
        value = n;
        return true;
    }
};
struct Package {
    std::map<std::string, EffectHandler> effects;
    RecordLayer records;
    ModPage page;
    std::map<ServiceKey, FrameworkMethods> methods;
    std::map<unsigned, ActionSubscription> actions;
    CommandPlugin scriptPlugin;
    std::string readerModule;
    std::set<uint32_t> readerTypes;
    std::set<std::pair<uint32_t, uint32_t>> conditions;
    std::shared_ptr<std::atomic<bool>> readerActive;
    fs::path directory;
    std::string id;
    Version version;
    std::string name, reason, author, description;
    std::map<std::string, RegisteredSetting> settings;
    bool managed = false;
    std::unique_ptr<NativeLibrary> library;
    bool modifierOnly = false, assetsOnly = false, suspendCallbacks = false, enabled = true;
    bool unloadOnDisable = false;
    // These packages participate in form loading or publish opcodes retained by compiled scripts.
    bool startupBindings() const { return !readerModule.empty() || !scriptPlugin.name.empty(); }
    bool liveToggle() const { return assetsOnly || modifierOnly || suspendCallbacks; }
    bool running() const { return state == State::Active && (enabled || !liveToggle()); }
    std::map<std::string, std::string> assets;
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
    bool receivingFrames = false;
    void suspendFrames() {
        if (receivingFrames && callbacks.on_suspend) callbacks.on_suspend();
        receivingFrames = false;
    }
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
std::map<std::string, std::map<std::string, std::string>> textPreferences;
std::map<std::string, Package> packages;
std::vector<Package*> listeners, frameListeners, activationOrder;
// Only disabled packages waiting to undo a world edit enter this list.
std::set<Package*, std::less<>> pendingCleanup;
// A key polled before Enable may still be owed to another package this frame.
std::map<const Package*, std::bitset<2048>> keysBeforeEnable;
std::chrono::steady_clock::time_point nextCleanup;
std::vector<Package*> actionListeners[VIB_ACTION_HOOK_COUNT];
std::atomic<unsigned> actionMask{0};
std::atomic<bool> hasListeners{false};
std::thread::id mainThread;
thread_local bool inEvent = false;
thread_local unsigned activeActions = 0;
Log writeLog;
LookupForm lookupForm;
ReadActor readGameActor;
ScanActors scanGameActors;
ActorQueries actorQueries;
NearbyQueries nearbyQueries;
ScanWorld scanWorldObjects;
IsEnemy isGameEnemy;

std::mutex logMutex;
std::map<std::string, std::deque<std::string>> logHistory;

void report(const std::string& owner, const std::string& message)
{
    {
        std::lock_guard<std::mutex> lock(logMutex);
        auto& lines = logHistory[owner];
        if (lines.size() == 100) lines.pop_front();
        lines.push_back(message.substr(0, 2048));
    }
    writeLog(("[native mods] " + owner + ": " + message).c_str());
}

std::string trim(const std::string& text)
{
    const auto first = text.find_first_not_of(" \t\r\n");
    return first == std::string::npos ? "" : text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
}

struct AssetSource {
    std::string owner, path;
};
struct AssetIndex {
    bool preferMods = true;
    std::map<std::string, AssetSource> files;
};
std::shared_ptr<const AssetIndex> assetIndex;
std::atomic<bool> hasAssets{false};
bool preferMods = true;
std::set<std::string> changedAssets;

bool linkOrJunction(const fs::path& path, fs::file_status status)
{
#ifdef _WIN32
    const auto attributes = GetFileAttributesW(path.c_str());
    return attributes == INVALID_FILE_ATTRIBUTES || (attributes & FILE_ATTRIBUTE_REPARSE_POINT);
#else
    return fs::is_symlink(status);
#endif
}

void scanAssets(Package& p)
{
    const auto root = p.directory / "assets";
    std::map<std::string, std::string> found;
    std::error_code ec;
    const auto rootStatus = fs::symlink_status(root, ec);
    if (ec == std::errc::no_such_file_or_directory) ec.clear();
    if (fs::is_directory(rootStatus) && !linkOrJunction(root, rootStatus)) {
        for (fs::recursive_directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
            const auto status = it->symlink_status(ec);
            if (ec) break;
            const auto& file = it->path();
            if (linkOrJunction(file, status)) { it.disable_recursion_pending(); continue; }
            if (!fs::is_regular_file(status)) continue;
            auto key = AssetKey(file.lexically_relative(root).generic_u8string().c_str());
            if (key.empty()) continue;
            try {
                auto path = file.string(); // BSFile takes a narrow native path.
                if (path.size() >= 260) { report(p.id, "asset path exceeds the game path limit: " + key); continue; }
                auto entry = found.emplace(key, path);
                if (!entry.second && entry.first->second > path) entry.first->second = std::move(path);
            } catch (const fs::filesystem_error&) {
                report(p.id, "asset path cannot be opened by the game: " + key);
            }
        }
    }
    if (ec) { report(p.id, "could not scan assets: " + ec.message()); return; }
    p.assets.swap(found);
}

void publishAssets(const std::set<std::string>& reloaded)
{
    auto next = std::make_shared<AssetIndex>();
    next->preferMods = preferMods;
    // packages is ordered by manifest ID. The first eligible package wins each path.
    for (const auto& [id, p] : packages) {
        if (!p.running()) continue;
        for (const auto& [key, path] : p.assets) next->files.emplace(key, AssetSource{id, path});
    }
    const auto old = std::atomic_load(&assetIndex);
    for (const auto& [key, source] : next->files) {
        if (old && old->preferMods == preferMods && !reloaded.count(source.owner)) {
            const auto prior = old->files.find(key);
            if (prior != old->files.end() && prior->second.path == source.path) continue;
        }
        changedAssets.insert(key);
    }
    if (old) for (const auto& entry : old->files)
        if (!next->files.count(entry.first)) changedAssets.insert(entry.first);
    std::atomic_store(&assetIndex, std::shared_ptr<const AssetIndex>(next));
    hasAssets.store(!next->files.empty(), std::memory_order_release);
}

#include "ModPage.inl"
#include "Records.inl"

void readPreferences()
{
    std::ifstream file(preferencesPath);
#ifdef __SWITCH__
    // A power interruption during a FAT rename can leave the previous file here.
    if (!file) file.open(preferencesPath.string() + ".bak");
#endif
    std::string line, id;
    while (std::getline(file, line)) {
        line = trim(line);
        if (line.size() >= 2 && line.front() == '[' && line.back() == ']') {
            id = line.substr(1, line.size() - 2);
            if (id != "@host" && !validId(id)) id.clear();
            continue;
        }
        const auto pos = line.find('=');
        if (id.empty() || pos == std::string::npos) continue;
        const auto key = trim(line.substr(0, pos)), value = trim(line.substr(pos + 1));
        if (key.compare(0, 5, "text.") == 0 && validId(key.substr(5))) {
            std::string decoded;
            if (decodeText(value, decoded)) {
                preferences.try_emplace(id);
                textPreferences[id][key.substr(5)] = std::move(decoded);
            }
            continue;
        }
        int n = 0;
        const auto parsed = std::from_chars(value.data(), value.data() + value.size(), n);
        if ((validId(key) || (key.compare(0, 7, "option.") == 0 && validId(key.substr(7)))) && parsed.ec == std::errc{} && parsed.ptr == value.data() + value.size())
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
    std::error_code ec;
    fs::create_directories(preferencesPath.parent_path(), ec);
    fs::path tmp = preferencesPath;
    tmp += ".tmp." + std::to_string(pid);
    std::ofstream file(tmp, std::ios::trunc);
    for (const auto& [id, values] : preferences) {
        auto texts = textPreferences.find(id);
        if (values.empty() && texts == textPreferences.end()) continue;
        file << '[' << id << "]\n";
        for (const auto& [key, value] : values) file << key << '=' << value << '\n';
        if (texts != textPreferences.end())
            for (const auto& field : texts->second) file << "text." << field.first << '=' << encodeText(field.second) << '\n';
    }
    file.close();
    if (file) fs::rename(tmp, preferencesPath, ec);
#ifdef __SWITCH__
    // Horizon cannot rename over an existing file. Retain the old preferences
    // until the replacement is installed, including across an interrupted save.
    if (file && ec) {
        std::error_code status;
        if (fs::is_regular_file(preferencesPath, status)) {
            const fs::path backup = preferencesPath.string() + ".bak";
            fs::remove(backup, ec);
            if (!ec) fs::rename(preferencesPath, backup, ec);
            if (!ec) {
                fs::rename(tmp, preferencesPath, ec);
                if (ec) fs::rename(backup, preferencesPath, status);
                else fs::remove(backup, status);
            }
        }
    }
#endif
    if (!file || ec) {
        report("settings", "applied for this session, unable to save preferences");
        fs::remove(tmp, ec);
    }
}

int VIB_MOD_CALL addScale(void* context, uint32_t target, const VibScaleOption* value)
{
    if (!context || !value || target >= VIB_SCALE_COUNT) return 0;
    auto& p = *static_cast<Package*>(context);
    if (!p.modifierOnly || p.state != State::Loading || p.page.indices.count(scaleKeys[target]) || !value->label || !*value->label ||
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

int VIB_MOD_CALL addSetting(void* context, const VibSettingOption* opt)
{
    if (!context || !opt || !opt->key || !validId(opt->key) || !opt->label || !*opt->label ||
        !opt->suffix || std::strlen(opt->label) > 96 || std::strlen(opt->suffix) > 12) return 0;
    auto& p = *static_cast<Package*>(context);
    const int lo = opt->minimum, hi = opt->maximum, step = opt->step;
    if (p.state != State::Loading || p.page.indices.count(opt->key) || lo < -100000 || hi > 100000 || lo >= hi || step <= 0 ||
        (hi - lo) % step || opt->initial < lo || opt->initial > hi || (opt->initial - lo) % step) return 0;
    auto value = opt->initial;
    const auto& prefs = preferences[p.id];
    auto saved = prefs.find(std::string("option.") + opt->key);
    if (saved == prefs.end() && (std::string(opt->key) == scaleKeys[VIB_PLAYER_SPELL_COST] ||
        std::string(opt->key) == scaleKeys[VIB_PLAYER_STRENGTH_CAPACITY])) saved = prefs.find(opt->key);
    if (saved != prefs.end() && saved->second >= lo && saved->second <= hi && (saved->second - lo) % step == 0)
        value = saved->second;
    return p.settings.emplace(opt->key, MenuOption{0, opt->label, opt->suffix, lo, hi, step, value, opt->key}).second;
}

int VIB_MOD_CALL readSetting(void* context, const char* key, int32_t* value)
{
    if (!context || !key || !value || std::this_thread::get_id() != mainThread) return 0;
    const auto& settings = static_cast<Package*>(context)->settings;
    const auto found = settings.find(key);
    if (found == settings.end()) return 0;
    *value = found->second.current();
    return 1;
}

int VIB_MOD_CALL bindSetting(void* context, const char* key, VibSettingAccess access, void* user)
{
    if (!context || !key || !access) return 0;
    auto& p = *static_cast<Package*>(context);
    auto it = p.settings.find(key);
    if (p.state != State::Loading || it == p.settings.end() || it->second.binding || it->second.access) return 0;
    auto& setting = it->second;
    int32_t initial = setting.value;
    if (!access(user, 1, &initial) || !setting.valid(initial)) return 0;
    setting.value = initial;
    setting.access = access;
    setting.user = user;
    setting.liveValue = true;
    return 1;
}

int VIB_MOD_CALL toggleSetting(void* context, const char* key)
{
    if (!context || !key || std::this_thread::get_id() != mainThread || !inFrame) return 0;
    auto& p = *static_cast<Package*>(context);
    auto it = p.settings.find(key);
    if (it == p.settings.end()) return 0;
    auto& option = it->second;
    if (option.minimum != 0 || option.maximum != 1 || option.step != 1 || option.binding) return 0;
    if (!option.write(!option.current())) return 0;
    preferences[p.id]["option." + option.key] = option.value;
    savePreferences();
    return 1;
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

#include "ScriptCommandManifest.inl"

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
            if (key == "esp_reader" && p.readerModule.empty()) {
                std::istringstream words(value);
                std::string tag;
                if (!(words >> p.readerModule) || !validId(p.readerModule) || p.readerModule.find('.') != std::string::npos) {
                    error = "invalid ESP reader module"; return false;
                }
                while (words >> tag) {
                    static const std::map<std::string, FileQuery> queries = {
                        {"@condition", FileQuery::Condition}, {"@asset", FileQuery::Asset},
                        {"@model", FileQuery::Model}, {"@alias", FileQuery::Alias}, {"@compiler", FileQuery::Compiler}
                    };
                    if (auto q = queries.find(tag); q != queries.end()) {
                        p.readerTypes.insert(uint32_t(q->second));
                        continue;
                    }
                    auto colon = tag.find(':');
                    if (colon != std::string::npos && p.readerTypes.count(uint32_t(FileQuery::Condition))) {
                        uint32_t fn = 0, arg = 0;
                        if (!commandNumber(tag.substr(0,colon),fn) || !commandNumber(tag.substr(colon+1),arg) || arg > 1) {
                            error = "invalid condition filter"; return false;
                        }
                        p.conditions.emplace(fn, arg);
                        continue;
                    }
                    if (tag == "GRUP" || tag == "TES4" || tag.size() != 4 || tag.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ_0123456789") != std::string::npos) {
                        error = "expected a four-byte ESP record type"; return false;
                    }
                    uint32_t type;
                    std::memcpy(&type,tag.data(),4);
                    p.readerTypes.insert(type);
                }
                if (p.readerTypes.empty()) { error = "ESP reader needs record types"; return false; }
                continue;
            }
            if (key == "obse_plugin" && readCommandPlugin(p.scriptPlugin, value)) continue;
            if (key == "obse_hook" && readCommandHook(p.scriptPlugin, value)) continue;
            if (key == "obse_preserve" && value == "true" && !p.scriptPlugin.preserve) { p.scriptPlugin.preserve = true; continue; }
            if (key == "obse_command" && readCommand(p.scriptPlugin, value)) continue;
            if (key == "name" && p.name.empty() && !value.empty() && value.size() <= 96) {
                p.name = value;
                continue;
            }
            if (key == "author" && p.author.empty() && !value.empty() && value.size() <= 96) {
                p.author = value;
                continue;
            }
            if (key == "description" && p.description.empty() && !value.empty() && value.size() <= 1024) {
                p.description = value;
                continue;
            }
            if (key == "type" && !p.assetsOnly && value == "assets") {
                p.assetsOnly = true;
                continue;
            }
            if (key == "suspend" && !p.suspendCallbacks && (value == "callbacks" || value == "unload")) {
                p.suspendCallbacks = true;
                p.unloadOnDisable = value == "unload";
                continue;
            }
            if (key == "live" && !p.modifierOnly && !p.managed && value == "framework") {
                p.managed = true;
                continue;
            }
            if (key == "live" && !p.managed && !p.modifierOnly && value == "modifiers") {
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
    if ((!p.scriptPlugin.name.empty() || !p.scriptPlugin.commands.empty() || !p.scriptPlugin.hooks.empty() || p.scriptPlugin.preserve) &&
        (p.runtimeImport.first != "viblivion.luau" || p.scriptPlugin.name.empty() || p.scriptPlugin.commands.empty() || p.liveToggle())) {
        error = "OBSE commands require a startup Luau package with obse_plugin and obse_command entries";
        return false;
    }
    if (!p.readerModule.empty() && (p.runtimeImport.first != "viblivion.luau" || p.liveToggle())) {
        error = "ESP readers require a startup Luau package";
        return false;
    }
    p.scriptPlugin.package = p.id;
    if (p.unloadOnDisable && p.runtimeImport.first != "viblivion.luau") {
        error = "suspend=unload requires the Luau runtime"; return false;
    }
    if (p.suspendCallbacks && (p.modifierOnly || p.assetsOnly || !p.exports.empty() ||
        (!p.runtimeImport.first.empty() && p.runtimeImport.first != "viblivion.luau"))) {
        error = "suspend=callbacks requires a native or Luau package without service exports"; return false;
    }
    if (p.assetsOnly && (p.modifierOnly || !p.exports.empty() || !p.runtimeImport.first.empty())) {
        error = "asset packages cannot declare code or export services"; return false;
    }
    if (p.managed && (p.assetsOnly || !p.runtimeImport.first.empty())) {
        error = "live=framework requires a native module"; return false;
    }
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

int VIB_MOD_CALL setSaveBuffer(void* context, uint32_t schema, const void* data, uint32_t size, uint32_t unchanged)
{
    if (!unchanged)
        return setSaveData(context, schema, data, size);
    if (!inEvent || !context || !data || !schema || unchanged > size || size > VIB_MOD_MAX_SAVE_BYTES)
        return 0;
    auto it = worldRecords.find(static_cast<Package*>(context)->id);
    if (it == worldRecords.end() || it->second.schema != schema || it->second.data.size() < unchanged)
        return 0;
    auto& record = it->second.data;
    // The input spans the complete new record. A previous borrowed view can
    // therefore only alias the destination on an equal-size or shrinking write.
    if (size > record.size())
        record.resize(size);
    std::memmove(record.data() + unchanged, static_cast<const uint8_t*>(data) + unchanged, size - unchanged);
    record.resize(size);
    return 1;
}

int VIB_MOD_CALL publish(void* context, const char* name, uint32_t major, uint32_t minor, const void* table, uint32_t bytes)
{
    auto& p = *static_cast<Package*>(context);
    if (p.state != State::Loading || p.modifierOnly || p.suspendCallbacks || !name || !validId(name) || !table || !bytes) return 0;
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

int VIB_MOD_CALL addFrameworkMethod(void* context, const char* service, uint32_t major, const char* method,
                                    VibLuauMethod call, void* user)
{
    if (!context || !service || !method || !*method || !call || std::strlen(method) > 96) return 0;
    const std::string name(method);
    if (name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_") != std::string::npos ||
        (name.front() >= '0' && name.front() <= '9')) return 0;
    auto& p = *static_cast<Package*>(context);
    const ServiceKey key{service, major};
    if (p.state != State::Loading || !p.exports.count(key)) return 0;
    auto& methods = p.methods[key];
    return methods.size() < 128 && methods.emplace(name, FrameworkMethod{call, user}).second;
}

int VIB_MOD_CALL lookup(const char* file, uint32_t id, VibForm* out)
{
    return inEvent && file && *file && id <= 0xffffff && out && lookupForm(file, id, out);
}

uint64_t VIB_MOD_CALL actorGeneration()
{
    return inEvent ? actorQueries.current() : 0;
}

int VIB_MOD_CALL queryActors(const VibActorQuery* query, VibActorView* out)
{
    if (!out) return 0;
    *out = {};
    return inEvent && query && actorQueries.query(scanGameActors, *query, *out);
}

int VIB_MOD_CALL nearby(const VibNearbyQuery* query, VibActorView* out)
{
    if (!out) return 0;
    *out = {};
    return inEvent && query && nearbyQueries.query(scanWorldObjects, isGameEnemy, actorQueries.current(), *query, *out);
}

#include "WorldDraw.inl"
#include "Effects.inl"

// Cleanup also has frame access to read the world. Only an actual frame
// callback may start new game actions, and never from a nested action hook.
bool canActInWorld() { return inFrame && drawingPackage && !activeActions; }

int VIB_MOD_CALL setPathEdge(uint32_t cell, uint32_t point, uint32_t other, uint32_t target, int enabled)
{
    return inFrame && display->setPathEdge(cell, point, other, target, enabled != 0);
}

int VIB_MOD_CALL sampleActivity(VibActivitySample* out)
{
    if (!out || !inFrame) return 0;
    *out = requestSample();
    return 1;
}

int VIB_MOD_CALL registerShortcut(void* context, const char* key, const char* label, uint32_t chord)
{
    if (chordLabel(chord).empty()) return 0;
    VibSettingOption option{key, label, "", 0, 2047, 1, int32_t(chord)};
    if (!addSetting(context, &option)) return 0;
    auto& saved = static_cast<Package*>(context)->settings.at(key);
    saved.binding = true;
    if (chordLabel(saved.value).empty()) saved.value = chord;
    return 1;
}

uint32_t shortcutChord(void* context, const char* key)
{
    if (!inFrame || drawingPackage != context || !context || !key) return 0;
    const auto* p = static_cast<Package*>(context);
    const auto found = p->settings.find(key);
    return found != p->settings.end() && found->second.binding ? found->second.value : 0;
}

int VIB_MOD_CALL shortcutPressed(void* context, const char* key)
{
    const auto chord = shortcutChord(context, key);
    if (!chord || !frameKeys.test(chord))
        return 0;
    const auto* p = static_cast<Package*>(context);
    const auto ignored = keysBeforeEnable.find(p);
    return ignored == keysBeforeEnable.end() || !ignored->second.test(chord);
}

int VIB_MOD_CALL shortcutHeld(void* context, const char* key)
{
    const auto chord = shortcutChord(context, key);
    return chord && display->held(chord);
}

const char* VIB_MOD_CALL shortcutLabel(void* context, const char* key)
{
    static thread_local std::string label;
    label = chordLabel(shortcutChord(context, key));
    return label.c_str();
}

int VIB_MOD_CALL readMapFrame(VibMapFrame* out)
{
    if (!inFrame || !drawingPackage || !out)
        return 0;
    *out = {};
    return display->mapFrame(*out) && std::isfinite(out->seconds) && out->seconds >= 0 && std::isfinite(out->x) &&
           std::isfinite(out->y);
}

int VIB_MOD_CALL drawMapLayer(void* context, const VibMapLayer* layer)
{
    if (!inFrame || !context || drawingPackage != context || !layer || !layer->map_id ||
        layer->count > VIB_MAP_MAX_POINTS || (layer->count && !layer->points) ||
        !(layer->units > 0 && layer->units <= 4096 && layer->width >= .5f && layer->width <= 8 && layer->opacity >= 0 &&
          layer->opacity <= 1 && layer->progress >= 0 && layer->progress <= 1) ||
        layer->rgb > 0xffffff || layer->hint_count > 6 || (layer->hint_count && !layer->hints) ||
        (layer->marker && !(std::abs(layer->marker_x) <= 1.e8f && std::abs(layer->marker_y) <= 1.e8f)))
        return 0;
    return display->mapDraw(*layer);
}

int VIB_MOD_CALL mapPlayback(void* context, const VibMapPlayback* state, float* seek)
{
    if (!inFrame || !context || drawingPackage != context || !state || !seek || !state->title || !*state->title ||
        std::strlen(state->title) > 48 || state->position_ms > state->duration_ms ||
        !(state->speed > 0 && state->speed <= 4096))
        return VIB_MAP_NONE;
    return display->mapPlayback(*state, *seek);
}

int VIB_MOD_CALL mapSnapshot(VibMapIcon* out)
{
    return inFrame && drawingPackage && out ? display->mapSnapshot(out) : -1;
}

uint32_t VIB_MOD_CALL mapTravel() { return inFrame && drawingPackage ? display->mapTravel() : 0; }

int VIB_MOD_CALL mapReplay(void* context, const VibMapReplay* state)
{
    if (!inFrame || !context || drawingPackage != context || replaySubmitted || !state || !state->map_id ||
        state->count > VIB_MAP_MAX_ICONS || (state->count && !state->icons) ||
        !(state->pulse_phase <= 1 && std::abs(state->pulse_x) <= 1.e8f && std::abs(state->pulse_y) <= 1.e8f))
        return 0;
    for (uint32_t i = 0; i < state->count; ++i)
    {
        const auto& icon = state->icons[i];
        if ((icon.type >= 90 && icon.type != VIB_MAP_QUEST) || icon.state < 1 || icon.state > 2)
            return 0;
    }
    replaySubmitted = display->mapReplay(state);
    return replaySubmitted;
}

int VIB_MOD_CALL submitPanel(void* context, const VibPanel* panel)
{
    if (!inFrame || !context || !panel || panel->anchor > VIB_PANEL_ABOVE_POINT ||
        !(panel->x >= 0 && panel->x <= 1 && panel->y >= 0 && panel->y <= 1) ||
        panel->count > 32 || (panel->count && !panel->lines)) return 0;
    display->panel(static_cast<Package*>(context)->id.c_str(), *panel);
    return 1;
}

int VIB_MOD_CALL project(float x, float y, float z, float* sx, float* sy)
{
    return inFrame && sx && sy && display->project(x,y,z,sx,sy);
}

int VIB_MOD_CALL inspectActor(uint32_t id, VibActorDetails* out)
{
    if (!out) return 0;
    *out = {};
    return inEvent && display->details.inspect(id,out);
}

int VIB_MOD_CALL actorAnchor(uint32_t id, float* x, float* y, float* z)
{
    return inEvent && x && y && z && display->details.anchor(id,x,y,z);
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
#elif defined(__SWITCH__)
    // Horizon sets the working directory to the SD game directory before startup.
    return "native-mods";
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

VibModInit entryPoint(Package& p, std::string& error, NativeLibrary& lease)
{
#ifdef __SWITCH__
    error = "native libraries are unsupported on Switch";
    return nullptr;
#else
#ifdef _WIN32
    const char* filename = "windows-x64.dll";
#elif defined(__APPLE__) && defined(__aarch64__)
    const char* filename = "macos-arm64.dylib";
#elif defined(__APPLE__) && defined(__x86_64__)
    const char* filename = "macos-x64.dylib";
#elif defined(__linux__) && defined(__x86_64__)
    const char* filename = "linux-x64.so";
#elif defined(__linux__) && defined(__aarch64__)
    const char* filename = "linux-arm64.so";
#else
    const char* filename = nullptr;
    error = "unsupported native module architecture";
    return nullptr;
#endif
    auto path = p.directory / filename;
    if (p.managed || p.modifierOnly) {
        // Distinct image paths give candidates independent static storage and keep the
        // author-facing binary replaceable on Windows. Private dependencies stay adjacent.
        static uint64_t sequence;
        const auto nonce = std::chrono::steady_clock::now().time_since_epoch().count();
        auto copy = p.directory / (".vib-" + std::to_string(nonce) + "-" + std::to_string(++sequence) + "-" + filename);
        std::error_code ec;
        if (!fs::copy_file(path, copy, fs::copy_options::none, ec)) { error = "cannot stage module: " + ec.message(); return nullptr; }
        lease.image = copy;
        path = copy;
    }
#ifdef _WIN32
    HMODULE module = LoadLibraryExW(path.c_str(), nullptr,
        LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32 | LOAD_LIBRARY_SEARCH_USER_DIRS);
    if (!module) { error = "cannot load windows-x64.dll (Win32 " + std::to_string(GetLastError()) + ")"; return nullptr; }
    auto entry = reinterpret_cast<VibModInit>(GetProcAddress(module, "viblivion_mod_init_v1"));
#else
    void* module = dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL);
    if (!module) { error = dlerror(); return nullptr; }
    auto entry = reinterpret_cast<VibModInit>(dlsym(module, "viblivion_mod_init_v1"));
#endif
    if (p.managed || p.modifierOnly || !entry) lease.handle = module;
    if (!entry) error = "missing viblivion_mod_init_v1";
    return entry;
#endif
}

void reject(Package& p, const std::string& reason)
{
    p.reason = reason;
    if (!p.records.empty()) { p.records.clear(); recordsDirty = true; }
    p.page = {};
    p.methods.clear();
    p.actions.clear();
    if (!p.effects.empty()) effectChainsDirty = true;
    p.effects.clear();
    p.instance.reset();
    p.options.clear();
    p.settings.clear();
    if (p.readerActive) p.readerActive->store(false);
    p.state = State::Rejected;
    p.services.clear();
    report(p.id, reason);
}

// Preserve the F11 controls while releasing all references into this package's VM.
void unloadSuspendedScript(Package& p)
{
    if (!p.suspendCallbacks || !p.unloadOnDisable || !p.instance) return;
    for (auto& [key, option] : p.settings) {
        option.value = option.current();
        option.access = nullptr;
        option.user = nullptr;
    }
    p.actions.clear();
    p.effects.clear();
    p.instance.reset();
}

void activate(Package& p)
{
    std::string error;
    NativeLibrary temporary;
    if (!readConfig(p, error)) { reject(p, error); return; }
    p.state = State::Loading;
    p.host = {sizeof(VibHost), VIB_MOD_ABI, &p,          modLog,      publish,       findService,
              lookup,          getConfig,   getSaveData, setSaveData, importService, setSaveBuffer};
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
    } else if (!p.assetsOnly) {
        if (p.managed || p.modifierOnly) p.library = std::make_unique<NativeLibrary>();
        auto init = entryPoint(p, error, p.library ? *p.library : temporary);
        if (!init) { reject(p, error); return; }
        p.callbacks.size = sizeof(VibCallbacks);
        if (!init(&p.host, &p.callbacks)) { reject(p, "initialization failed"); return; }
    }
    if (p.managed && !p.callbacks.on_unload) { reject(p, "live framework needs on_unload"); return; }
    for (const auto& [key, minor] : p.exports) {
        const auto actual = p.services.find(key);
        if (actual == p.services.end() || actual->second.minor != minor) {
            reject(p, "did not publish declared service " + key.first + "@" + Version{key.second, minor}.text());
            return;
        }
    }
    if (p.modifierOnly) {
        bool scriptCallbacks = p.runtime == LuauRuntime() && p.instance &&
            (LuauHasFrame(p.instance.get()) || LuauHandles(p.instance.get(), {sizeof(VibEvent), VIB_EVENT_GAME_LOADED}));
        if ((p.records.empty() && p.options.empty() && p.actions.empty()) || p.callbacks.on_event || p.callbacks.on_frame || scriptCallbacks) {
            reject(p, "expected a modifier-only initializer");
            return;
        }
    }
    p.state = State::Active;
    if (p.modifierOnly) {
        if (p.actions.empty()) { p.instance.reset(); p.library.reset(); }
    }
    else if ((p.callbacks.on_event || p.instance) && std::find(listeners.begin(), listeners.end(), &p) == listeners.end()) listeners.push_back(&p);
    report(p.id, (p.running() ? "active " : "initialized while disabled ") + p.version.text());
    if (!p.enabled) unloadSuspendedScript(p);
}

int VIB_MOD_CALL subscribeAction(void* owner, uint32_t hook, VibActionCallback call, void* user)
{
    if (!owner || !call || hook >= VIB_ACTION_HOOK_COUNT) return 0;
    auto& p = *static_cast<Package*>(owner);
    return p.state == State::Loading && p.actions.emplace(hook, ActionSubscription{call, user}).second;
}

void updateFrameListeners()
{
    rebuildEffectChains();
    unsigned mask = 0;
    for (auto& chain : actionListeners) chain.clear();
    for (auto* p : activationOrder) {
        if (!p->running()) continue;
        for (const auto& entry : p->actions) {
            actionListeners[entry.first].push_back(p);
            mask |= 1u << entry.first;
        }
    }
    actionMask.store(mask, std::memory_order_release);
    publishRecords();
    chords.clear();
    for (const auto& pair : packages) {
        const auto& p = pair.second;
        if (!p.running()) continue;
        for (const auto& entry : p.settings)
            if (entry.second.binding && entry.second.value) chords.push_back(entry.second.value);
    }
    frameListeners.clear();
    for (auto& entry : packages) {
        auto& p = entry.second;
        if (p.running() && (p.callbacks.on_frame ||
            (p.runtime == LuauRuntime() && p.instance && LuauHasFrame(p.instance.get()))))
            frameListeners.push_back(&p);
    }
}

std::vector<Package*> frameworkGroup(const Package& root)
{
    std::set<std::string> affected{root.id};
    std::vector<Package*> group;
    for (auto* p : activationOrder) {
        if (p->state != State::Active) continue;
        const auto inGroup = [&](const std::string& id) { return affected.count(id) != 0; };
        if (p != &root && !std::any_of(p->requiredProviders.begin(), p->requiredProviders.end(), inGroup) &&
            !std::any_of(p->optionalProviders.begin(), p->optionalProviders.end(), inGroup)) continue;
        if (!p->managed) return {};
        affected.insert(p->id);
        group.push_back(p);
    }
    return group;
}

bool canReload(const Package& p)
{
    if (p.startupBindings()) return false;
    if (p.managed) return !frameworkGroup(p).empty();
    return p.state == State::Active && (p.assetsOnly || p.modifierOnly || p.runtimeImport.first == "viblivion.luau");
}

// Keep the previous registrations and images alive while every candidate initializes.
// Package addresses and their VibHost contexts remain stable on both success and rollback.
struct Registration {
    RecordLayer records;
    ModPage page;
    decltype(Package::methods) methods;
    decltype(Package::actions) actions;
    decltype(Package::effects) effects;
    decltype(Package::options) options;
    decltype(Package::settings) settings;
    decltype(Package::config) config;
    decltype(Package::services) services;
    std::unique_ptr<NativeLibrary> library;
    VibCallbacks callbacks{};
    bool receivingFrames = false;
    void exchange(Package& p) {
        std::swap(receivingFrames, p.receivingFrames);
        records.swap(p.records);
        std::swap(page, p.page);
        methods.swap(p.methods);
        actions.swap(p.actions);
        effects.swap(p.effects);
        options.swap(p.options); settings.swap(p.settings); config.swap(p.config);
        services.swap(p.services); library.swap(p.library); std::swap(callbacks, p.callbacks);
    }
    void retire(Package& package) {
        // The old module may clear its edits on unload. Its context address is also
        // used by the replacement, so expose only the retiring layer during cleanup.
        records.swap(package.records);
        if (library && callbacks.on_unload) callbacks.on_unload();
        library.reset();
        records.swap(package.records);
    }
};

bool reloadFramework(Package& root, std::set<std::string>& reloaded)
{
    auto group = frameworkGroup(root);
    if (inEvent || group.empty()) return false;
    const auto oldListeners = listeners;
    std::vector<Registration> old(group.size());
    size_t staged = 0;
    for (auto* member : group) {
        old[staged++].exchange(*member);
        activate(*member);
        if (member->state == State::Active) continue;
        while (staged) {
            const auto i = --staged;
            auto& p = *group[i];
            old[i].exchange(p); // restore the old image before releasing the failed candidate
            old[i].retire(p);
            p.reason.clear();
            p.state = State::Active;
        }
        listeners = oldListeners;
        report(root.id, "reload failed; previous framework and consumers retained");
        return false;
    }
    for (size_t i = old.size(); i > 0; --i) old[i - 1].retire(*group[i - 1]);
    for (auto* member : group) {
        releaseGeometry(member);
        releaseEffectMeshes(member);
        reloaded.insert(member->id);
        scanAssets(*member);
        report(member->id, "reloaded with framework " + root.id);
    }
    listeners.clear();
    for (auto* member : activationOrder)
        if (member->state == State::Active && (member->instance || member->callbacks.on_event)) listeners.push_back(member);
    hasListeners.store(!listeners.empty(), std::memory_order_release);
    return true;
}

CleanupResult cleanUpScript(const Package& p, bool worldChanged = false)
{
    if (p.runtime != LuauRuntime() || !p.instance || !LuauHasDisable(p.instance.get())) return CleanupResult::Done;
    // F11 runs between frames. Give cleanup a fresh attached-world view with the
    // same read/edit permissions as a frame, without drawing or delivering input.
    const bool previousFrame = inFrame, previousEvent = inEvent;
    inFrame = inEvent = !worldChanged;
    auto result = LuauDisable(p.instance.get(), worldChanged);
    inFrame = previousFrame;
    inEvent = previousEvent;
    return result;
}

void retryCleanup(bool worldChanged)
{
    if (pendingCleanup.empty()) return;
    const auto now = std::chrono::steady_clock::now();
    if (!worldChanged && now < nextCleanup) return;
    nextCleanup = now + std::chrono::milliseconds(500);
    if (!worldChanged) navigation.nextFrame(); // All pending cleanups share one snapshot.
    for (auto it = pendingCleanup.begin(); it != pendingCleanup.end();) {
        auto& p = **it;
        auto result = cleanUpScript(p, worldChanged);
        if (!worldChanged && result == CleanupResult::Retry) { ++it; continue; }
        if (result == CleanupResult::Failed) report(p.id, "disable cleanup failed");
        else report(p.id, worldChanged ? "discarded cleanup from previous world" : "disable cleanup finished");
        unloadSuspendedScript(p);
        it = pendingCleanup.erase(it);
    }
}

bool reload(Package& p)
{
    navigation.nextFrame();
    const auto cleanup = cleanUpScript(p);
    if (cleanup != CleanupResult::Done) {
        report(p.id, cleanup == CleanupResult::Retry ? "reload skipped until previous edits can be restored" : "reload skipped because cleanup failed");
        return false;
    }
    // Keep the old VM and declarations until the new code initializes against the same host context.
    RecordLayer oldRecords;
    oldRecords.swap(p.records);
    ModPage oldPage;
    std::swap(oldPage, p.page);
    auto actions = std::move(p.actions);
    auto effects = std::move(p.effects);
    auto library = std::move(p.library);
    auto options = std::move(p.options);
    auto settings = std::move(p.settings);
    auto config = std::move(p.config);
    auto instance = std::move(p.instance);
    p.options.clear();
    p.settings.clear();
    p.config.clear();
    p.callbacks = {};
    activate(p);
    if (p.state == State::Active) {
        releaseGeometry(&p);
        releaseEffectMeshes(&p);
        report(p.id, "reloaded");
        return true;
    }
    p.records = std::move(oldRecords);
    p.page = std::move(oldPage);
    p.actions = std::move(actions);
    p.effects = std::move(effects);
    p.library = std::move(library);
    p.options = std::move(options);
    p.settings = std::move(settings);
    p.config = std::move(config);
    p.instance = std::move(instance);
    p.callbacks = {};
    p.state = State::Active;
    p.reason.clear();
    report(p.id, "reload failed; kept previous version");
    return false;
}

// Read exports before loading any DLL so the graph depends only on the service ABI.
using Providers = std::map<ServiceKey, std::vector<Package*>>;

Providers indexExports()
{
    Providers providers;
    for (const auto& ex : engine.exports) providers[ex.first].push_back(&engine);
    for (auto& entry : packages) {
        auto& p = entry.second;
        if (p.state == State::Active) {
            for (const auto& ex : p.exports) providers[ex.first].push_back(&p);
            continue;
        }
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
            if (p->state != State::Active)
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
    if (p.state != State::Waiting) return p.state == State::Ready || p.state == State::Active;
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
    if (p.state == State::Active) activationOrder.push_back(&p);
    else if (p.library) {
        if (p.callbacks.on_unload) p.callbacks.on_unload();
        p.library.reset();
    }
}

void resolve(std::set<std::string>* retryDependencies = nullptr, bool prepareOnly = false)
{
    std::vector<Package*> waiting;
    if (retryDependencies)
        for (auto& [id, p] : packages)
            if (p.state == State::Waiting) waiting.push_back(&p);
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
            if (provider.state != State::Ready && provider.state != State::Active) continue;
            std::set<std::string> visited;
            if (dependsOn(provider, p.id, visited)) report(p.id, "skipping optional cycle through " + id);
            else p.optionalProviders.insert(id);
        }
    }
    if (retryDependencies)
        for (auto* p : waiting)
            if (p->state == State::Rejected) retryDependencies->insert(p->id);
    if (!prepareOnly) for (auto& entry : packages) activateDependencies(entry.second);
}

unsigned menuTargets(const Package& p)
{
    unsigned mask = 0;
    if (p.actions.count(VIB_ON_SPELL_COST_CALCULATION)) mask |= 1u << VIB_PLAYER_SPELL_COST;
    if (p.actions.count(VIB_ON_CARRY_CAPACITY)) mask |= 1u << VIB_PLAYER_STRENGTH_CAPACITY;
    if (p.actions.count(VIB_ON_BARTER_PRICE)) mask |= RefreshBarter;
    return mask;
}

enum class Replacement { Applied, Restart, Failed };

Replacement replaceDownload(Package& current, const Package& next)
{
    // Keep the same host context and bound services. An ABI change or a running
    // consumer of this package needs a fresh dependency graph at startup.
    if (!canReload(current) || pendingCleanup.count(&current) || !current.exports.empty() ||
        !next.exports.empty() || !current.packageDeps.empty() || !next.packageDeps.empty() ||
        current.imports != next.imports || current.runtimeImport != next.runtimeImport ||
        current.assetsOnly != next.assetsOnly || current.modifierOnly != next.modifierOnly ||
        current.managed != next.managed || current.suspendCallbacks != next.suspendCallbacks ||
        current.unloadOnDisable != next.unloadOnDisable)
        return Replacement::Restart;
    for (const auto* p : activationOrder)
        if (p->requiredProviders.count(current.id) || p->optionalProviders.count(current.id)) return Replacement::Restart;
    auto oldDir = current.directory;
    auto oldVersion = current.version;
    current.directory = next.directory;
    current.version = next.version;
    std::set<std::string> reloaded;
    if (!(current.managed ? reloadFramework(current, reloaded) : reload(current))) {
        current.directory = std::move(oldDir);
        current.version = oldVersion;
        return Replacement::Failed;
    }
    current.name = next.name;
    current.author = next.author;
    current.description = next.description;
    return Replacement::Applied;
}

std::string applyDownloads(const std::map<std::string, fs::path>& downloads, unsigned& refresh,
                           std::set<std::string>& failedReplacements)
{
    static std::set<std::string> retryDependencies;
    auto candidates = downloads;
    for (const auto& id : retryDependencies) candidates.emplace(id, packages.at(id).directory);
    std::set<std::string> accepted, fresh;
    std::string status;
    auto note = [&](const std::string& id, const std::string& message) {
        if (!status.empty()) status += "\n";
        status += id + ": " + message;
        report(id, message);
    };
    for (const auto& [id, directory] : candidates) {
        Package p;
        p.directory = directory;
        std::string error;
        if (!readManifest(p, error) || p.id != id) {
            note(id, error.empty() ? "Installed package ID mismatch" : error);
            if (downloads.count(id)) failedReplacements.insert(id);
            continue;
        }
        if (p.startupBindings()) {
            note(id, "Installed. Restart to register commands and ESP readers.");
            continue;
        }
        auto it = packages.find(id);
        if (it != packages.end() && !retryDependencies.count(id)) {
            if (it->second.directory == directory && it->second.state == State::Active) {
                note(id, "Already loaded");
                continue;
            }
            auto before = menuTargets(it->second);
            const auto result = replaceDownload(it->second, p);
            if (result == Replacement::Failed) {
                failedReplacements.insert(id);
                note(id, "Update failed. Previous package kept. See the mod log for details.");
                continue;
            }
            if (result == Replacement::Restart) {
                note(id, "Installed. Restart to switch the loaded package.");
                continue;
            }
            refresh |= before;
            accepted.insert(id);
            continue;
        }
        const auto& prefs = preferences[id];
        p.enabled = !prefs.count("enabled") || prefs.at("enabled") != 0;
        packages.insert_or_assign(id, std::move(p));
        fresh.insert(id);
    }
    retryDependencies.clear();
    for (const auto& id : fresh) {
        auto& p = packages.at(id);
        for (const auto& dep : p.packageDeps) {
            auto provider = packages.find(dep.first);
            if (provider == packages.end() || !provider->second.suspendCallbacks) continue;
            if (provider->second.state == State::Active && !provider->second.enabled) {
                reject(p, "Restart to bind the disabled provider " + dep.first);
                break;
            }
            provider->second.suspendCallbacks = false;
        }
    }
    for (const auto& id : fresh) {
        auto& p = packages.at(id);
        if (p.state == State::Waiting && !p.enabled && !p.liveToggle()) p.state = State::Disabled;
    }
    if (!fresh.empty()) resolve(&retryDependencies);
    for (const auto& id : fresh) {
        const auto& p = packages.at(id);
        if (p.state == State::Active) accepted.insert(id);
        else note(id, p.state == State::Disabled ? "Installed and disabled" : p.reason);
    }
    for (const auto& id : accepted) {
        auto& p = packages.at(id);
        scanAssets(p);
        if (p.running()) refresh |= menuTargets(p);
        note(id, p.running() ? "Active" : "Installed and disabled");
    }
    if (!accepted.empty()) {
        recordsDirty = true;
        updateFrameListeners();
        hasListeners.store(!listeners.empty(), std::memory_order_release);
        publishAssets(accepted);
        refresh |= updateScales();
    }
    if (!fresh.empty() || !accepted.empty()) refresh |= RefreshModList;
    return status;
}
}

unsigned PollCatalog()
{
#ifdef __SWITCH__
    return 0;
#else
    if (std::this_thread::get_id() != mainThread || inEvent || inFrame) return 0;
    ModCatalog::Poll();
    return ModCatalog::ApplyPending(applyDownloads);
#endif
}

namespace {
struct StackTokens {
    std::mutex mutex;
    std::map<const void*, uint32_t> ids;
    uint32_t next = 0;
};
StackTokens& stackTokens() { static auto* tokens = new StackTokens; return *tokens; }
std::atomic<bool> trackingStacks{false};
}
unsigned StackToken(const ::BaseExtraList* stack)
{
    auto& tokens = stackTokens();
    std::lock_guard<std::mutex> lock(tokens.mutex);
    trackingStacks.store(true, std::memory_order_release);
    auto& id = tokens.ids[stack];
    if (!id) id = ++tokens.next;
    return id;
}
void ForgetStack(const ::BaseExtraList* stack)
{
    if (!trackingStacks.load(std::memory_order_acquire)) return;
    auto& tokens = stackTokens();
    std::lock_guard<std::mutex> lock(tokens.mutex);
    tokens.ids.erase(stack);
}

bool HasRecordField(unsigned field) { return (recordMask.load(std::memory_order_acquire) & (1u << field)) != 0; }
bool FindRecordEdit(uint32_t id, unsigned field, double& value)
{
    auto snapshot = std::atomic_load(&effectiveRecords);
    if (!snapshot) return false;
    auto it = snapshot->find({id, field});
    if (it == snapshot->end()) return false;
    value = it->second;
    return true;
}

const FrameworkMethods* ImportedMethods(void* context, const char* service, uint32_t major)
{
    if (!importService(context, service, major, 0, 1)) return nullptr;
    const auto& imp = static_cast<const Package*>(context)->imports.at({service, major});
    const auto& methods = imp.provider->methods;
    auto it = methods.find({service, major});
    return it == methods.end() ? nullptr : &it->second;
}

#include "EspReaderHost.inl"

static bool startupDeferred = false;
static void finishStartup()
{
    mainThread = std::this_thread::get_id();
    for (auto& entry : packages) activateDependencies(entry.second);
    for (auto& entry : packages)
        if (entry.second.state == State::Active) scanAssets(entry.second);
    publishAssets({});
    updateScales();
    // Release script instances while their subject and provider contexts are still alive.
    std::atexit([] {
        hasListeners.store(false, std::memory_order_release);
        for (auto it = activationOrder.rbegin(); it != activationOrder.rend(); ++it) {
            auto& p = **it;
            p.instance.reset();
            if (p.library && p.callbacks.on_unload) p.callbacks.on_unload();
            p.library.reset();
        }
    });
    hasListeners.store(!listeners.empty(), std::memory_order_release);
    updateFrameListeners();
}

void Start(Log log, LookupForm formLookup, ReadActor actorLookup, ScanActors scan, ScanWorld worldScan, IsEnemy enemy, const DisplayHooks* hooks, const RecordHooks* records, bool beforeRecords)
{
    if (writeLog) {
        if (startupDeferred && !beforeRecords) { startupDeferred = false; finishStartup(); }
        return;
    }
    writeLog = log;
    display = hooks;
    auto provide = [](const char* id, const auto& table, unsigned minor = 0) {
        ServiceKey key{id, 1};
        engine.exports.emplace(key, minor);
        engine.services.emplace(key, Service{minor, &table, sizeof(table)});
    };
    recordHooks = records;
    if (records) {
        static const VibRecordsService service{listRecords, readRecord, setRecord, clearRecord};
        provide(VIB_RECORDS_SERVICE_ID, service);
    }
    static const VibModPageService12 page{{addPageRow, updatePageRow, takePagePress, pageText}, addPageControl};
    provide(VIB_MOD_PAGE_SERVICE_ID, page, 2);
    static const VibLuauBindingsService bindings{addFrameworkMethod};
    provide(VIB_LUAU_BINDINGS_SERVICE_ID, bindings);
    static const VibActivityService activity{sampleActivity};
    provide(VIB_ACTIVITY_SERVICE_ID, activity);
    static const VibEffectsService11 effects{{addEffect, configureEffect, effectWinner, emitEffect}, readWeatherWind};
    provide(VIB_EFFECTS_SERVICE_ID, effects, 1);
    if (display) {
        if (display->updateSprites && display->castSegment && display->dropGeometry) {
            static const VibSceneParticlesService11 particles{{submitSprite, castSegment}, submitBlizzard};
            if (display->blizzard)
                provide(VIB_SCENE_PARTICLES_SERVICE_ID, particles, 1);
            else
                provide(VIB_SCENE_PARTICLES_SERVICE_ID, particles.v10);
        }
        static const VibShortcutService11 shortcuts{{registerShortcut, shortcutPressed}, shortcutHeld, shortcutLabel};
        static const VibOverlayService overlay{project, submitPanel};
        static const VibActorDetailsService11 details{{inspectActor, actorAnchor},
            [](uint32_t id, VibActorProfile* out) {
                if (!out) return 0;
                *out = {};
                return int(inEvent && display->profile && display->profile(id, out));
            },
            [](uint32_t id, float* out) {
                return int(inEvent && out && display->skills && display->skills(id, out));
            }};
        if (display->held)
            provide(VIB_SHORTCUTS_SERVICE_ID, shortcuts, 1);
        else
            provide(VIB_SHORTCUTS_SERVICE_ID, shortcuts.v10);
        if (display->mapFrame && display->mapDraw)
        {
            static const VibWorldMapService12 map{
                {{readMapFrame, drawMapLayer}, mapPlayback}, mapSnapshot, mapTravel, mapReplay};
            if (display->mapPlayback && display->mapSnapshot && display->mapTravel && display->mapReplay)
                provide(VIB_WORLD_MAP_SERVICE_ID, map, 2);
            else if (display->mapPlayback)
                provide(VIB_WORLD_MAP_SERVICE_ID, map.v11, 1);
            else
                provide(VIB_WORLD_MAP_SERVICE_ID, map.v11.v10);
        }
        provide(VIB_OVERLAY_SERVICE_ID, overlay);
        if (display->scanNavigation) {
            static const VibNavigationService nav{listPathCells, readPathCell};
            provide(VIB_NAVIGATION_SERVICE_ID, nav);
        }
        if (display->setPathEdge) {
            static const VibNavigationEditService edit{setPathEdge};
            provide(VIB_NAVIGATION_EDIT_SERVICE_ID, edit);
        }
        if (display->buildGeometry && display->dropGeometry) {
            static const VibWorldDrawService draw{beginGroup, appendVertices, finishGroup, cancelGroup};
            provide(VIB_WORLD_DRAW_SERVICE_ID, draw);
        }
        provide(VIB_ACTOR_DETAILS_SERVICE_ID, details, display->profile && display->skills ? 1 : 0);
        if (display->geography) {
            static const VibGeographyService11 geography{{
                [](uint32_t id, VibCellInfo* out) {
                    if (!out) return 0;
                    *out = {};
                    return int(inEvent && display->geography->cell(id, out));
                },
                [](uint32_t id, VibWorldInfo* out) {
                    if (!out) return 0;
                    *out = {};
                    return int(inEvent && display->geography->world(id, out));
                },
                [](uint32_t id, VibDoorLink* out, uint32_t n) {
                    return inEvent ? display->geography->doors(id, out, n) : 0u;
                },
                [](uint32_t id, uint8_t* out, uint32_t n) {
                    return inEvent ? display->geography->map_texture(id, out, n) : 0u;
                }},
                [](uint32_t id, VibActorPose* out) {
                    if (!out) return 0;
                    *out = {};
                    return int(inEvent && display->actorPose && display->actorPose(id, out));
                }};
            provide(VIB_GEOGRAPHY_SERVICE_ID, geography, display->actorPose ? 1 : 0);
        }
    }
    lookupForm = formLookup;
    readGameActor = actorLookup;
    scanGameActors = scan;
    scanWorldObjects = worldScan;
    isGameEnemy = enemy;
    if (worldScan) {
        static const VibWorldService11 world{
            {nearby, actorGeneration},
            [](uint32_t id, uint32_t base) { return int(canActInWorld() && id && display->activate(id, base)); },
            [](const char* text, float seconds) {
                return int(canActInWorld() && text && *text && std::strlen(text) <= 2048 && std::isfinite(seconds) &&
                           seconds >= 0 && display->notify(text, seconds));
            },
            [](uint32_t id, uint32_t shader, float seconds) {
                return int(canActInWorld() && id && shader && std::isfinite(seconds) && seconds > 0 &&
                           display->playShader(id, shader, seconds));
            }};
        if (display && display->activate && display->notify && display->playShader)
            provide(VIB_WORLD_SERVICE_ID, world, 1);
        else
            provide(VIB_WORLD_SERVICE_ID, world.base);
    }
    static const VibSettingsService12 settings{{{addSetting, readSetting}, toggleSetting}, bindSetting};
    provide(VIB_SETTINGS_SERVICE_ID, settings, 2);
    static const VibActionsService actions{subscribeAction};
    provide(VIB_ACTIONS_SERVICE_ID, actions, 4);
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
        static const VibActorService11 actors{{readActor}, queryActors, actorGeneration};
        const ServiceKey key{VIB_ACTORS_SERVICE_ID, 1};
        const uint32_t minor = scan ? 1 : 0;
        engine.exports.emplace(key, minor);
        const uint32_t bytes = scan ? sizeof(actors) : sizeof(VibActorService);
        engine.services.emplace(key, Service{minor, &actors, bytes});
    }
    mainThread = std::this_thread::get_id();
    auto root = modsDirectory();
    if (root.empty()) { report("discovery", "cannot determine the executable directory"); return; }
    std::error_code ec;
    preferencesPath = root / "preferences.ini";
    readPreferences();
    const auto pref = preferences["@host"].find("prefer-mod-assets");
    preferMods = pref == preferences["@host"].end() || pref->second != 0;
#ifdef __SWITCH__
    const std::map<fs::path, std::string> managed;
#else
    ModCatalog::Initialize(root.parent_path() / "mod-catalog");
    const auto managed = ModCatalog::InstalledPaths();
#endif
    fs::directory_iterator it(root, ec), end;
    if (ec == std::errc::no_such_file_or_directory) {
        ec.clear();
    }
    std::vector<fs::path> dirs;
    while (!ec && it != end) {
        std::error_code entryError;
        if (it->is_directory(entryError)) dirs.push_back(it->path());
        if (entryError) report(it->path().filename().u8string(), entryError.message());
        it.increment(ec);
    }
    if (ec) { report("discovery", ec.message()); return; }
    std::sort(dirs.begin(), dirs.end());
    // Managed installations shadow an existing manual copy only after its replacement validates.
    for (const auto& entry : managed) dirs.insert(dirs.begin(), entry.first);
    std::set<std::string> managedIds;
    for (const auto& dir : dirs) {
        Package p;
        p.directory = dir;
        std::string error;
        if (!readManifest(p, error)) {
            const auto name = dir.filename().u8string();
            report(name, error);
            invalidPackages.push_back({{}, name, {}, {}, error});
            invalidPackages.back().logKey = name;
            continue;
        }
        if (auto managedDir = managed.find(dir); managedDir != managed.end()) {
            if (p.id != managedDir->second) { report(p.id, "installed catalog ID mismatch"); continue; }
            managedIds.insert(p.id);
        } else if (managedIds.count(p.id)) continue;
        const auto& prefs = preferences[p.id];
        const auto enabled = prefs.find("enabled");
        p.enabled = enabled == prefs.end() || enabled->second != 0;
        const std::string id = p.id;
        auto inserted = packages.emplace(id, std::move(p));
        if (!inserted.second)
            reject(inserted.first->second, "duplicate id in " + inserted.first->second.directory.filename().u8string() + " and " + dir.filename().u8string());
    }
    // Legacy package-qualified imports may hold undeclared service pointers or rely
    // on a provider's events. Preserve the startup contract for those providers.
    for (const auto& entry : packages)
        for (const auto& dep : entry.second.packageDeps)
            if (auto provider = packages.find(dep.first); provider != packages.end())
                provider->second.suspendCallbacks = false;
    for (auto& entry : packages) {
        auto& p = entry.second;
        if (p.state == State::Waiting && !p.enabled && !p.liveToggle()) p.state = State::Disabled;
    }
    resolve(nullptr, true);
    prepareEspReaders();
    if (beforeRecords) startupDeferred = true;
    else finishStartup();
}

std::string AssetKey(const char* logicalPath)
{
    if (!logicalPath || !*logicalPath) return {};
    std::string path(logicalPath);
    for (auto& c : path) {
        if (c == '\\') c = '/';
        else if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
    }
    if (path.compare(0, 2, "./") == 0) path.erase(0, 2);
    if (path.compare(0, 5, "data/") == 0) path.erase(0, 5);
    if (path.size() < 3 || path.size() >= 260 || path.back() == '/' || path.find(':') != path.npos ||
        path.find("//") != path.npos || path.find("/../") != path.npos || path.find("/./") != path.npos ||
        path.compare(path.size() - 3, 3, "/..") == 0 || path.compare(path.size() - 2, 2, "/.") == 0) return {};
    for (const auto* root : {"textures/", "meshes/", "sound/", "music/", "menus/", "trees/", "fonts/", "distantlod/"})
        if (path.compare(0, std::strlen(root), root) == 0) return path;
    return {};
}

bool HasAssetOverrides() { return hasAssets.load(std::memory_order_acquire); }

AssetMatch FindAsset(const char* logicalPath, char (&physicalPath)[260])
{
    if (!HasAssetOverrides()) return AssetMatch::None;
    const auto snapshot = std::atomic_load(&assetIndex);
    auto found = snapshot->files.find(AssetKey(logicalPath));
    if (found == snapshot->files.end()) return AssetMatch::None;
    std::memcpy(physicalPath, found->second.path.c_str(), found->second.path.size() + 1);
    return snapshot->preferMods ? AssetMatch::PackageFirst : AssetMatch::GameFirst;
}

bool PreferModAssets() { return preferMods; }

bool HasChangedAssets() { return !changedAssets.empty(); }

std::set<std::string> TakeChangedAssets()
{
    std::set<std::string> paths;
    paths.swap(changedAssets);
    return paths;
}

float GameplayScale(uint32_t target)
{
    return target < VIB_SCALE_COUNT ? scales[target].load(std::memory_order_relaxed) : 1.f;
}

std::vector<MenuPackage> MenuPackages(const std::vector<MenuPackage>& edits)
{
    std::vector<MenuPackage> rows;
    std::map<std::string, const MenuPackage*> previous;
    for (const auto& row : edits) previous.emplace(row.id, &row);
    auto append = [&](const Package& p) {
        const auto& id = p.id;
        const bool live = p.liveToggle() && p.state == State::Active;
        const auto status = p.state == State::Rejected ? p.reason :
            p.state == State::Disabled ? "Disabled at startup" : live && !p.enabled ? "Off" : "Active";
        MenuPackage row{id, p.name.empty() ? id : p.name, p.version.text(),
                        p.assetsOnly ? "Assets" : p.runtimeImport.first.empty() ? "C++" : p.runtimeImport.first, status, p.enabled, live};
        row.author = p.author;
        row.originalEnabled = p.enabled;
        row.description = p.description;
        row.logKey = id;
        row.cleanupPending = pendingCleanup.count(&p) != 0;
        std::error_code ec;
        const auto icon = p.directory / "icon.png";
        if (fs::is_regular_file(fs::symlink_status(icon, ec))) row.iconPath = icon.u8string();
        row.reloadable = canReload(p);
        row.customPage = !p.page.rows.empty();
        row.pageRevision = p.page.revision;
        for (const auto& item : p.page.rows) {
            if (item.kind != VIB_PAGE_OPTION) row.options.push_back(item);
            else if (auto it = p.settings.find(item.key); it != p.settings.end()) row.options.push_back(it->second);
            else if (live) for (const auto& entry : p.options)
                if (item.key == scaleKeys[entry.first]) row.options.push_back(entry.second.menu);
        }
        for (const auto& setting : p.settings)
            if (!p.page.indices.count(setting.first)) row.options.push_back(setting.second);
        if (live) for (const auto& entry : p.options)
            if (!p.page.indices.count(scaleKeys[entry.first])) row.options.push_back(entry.second.menu);
        for (auto& option : row.options) {
            if (option.liveValue) option.value = p.settings.at(option.key).current();
            option.originalValue = option.value;
            if (option.kind == VIB_PAGE_TEXT) option.originalText = option.text;
        }
        // Keep uncommitted edits by setting identity, including when a new build rearranges its page.
        if (auto it = previous.find(id); it != previous.end()) {
            const auto& old = *it->second;
            if (!old.live && old.enabled != old.originalEnabled) row.enabled = old.enabled;
            row.reload = row.reloadable && row.enabled && old.reload;
            for (const auto& edit : old.options) {
                const bool number = edit.kind == VIB_PAGE_OPTION && !edit.liveValue && edit.value != edit.originalValue;
                const bool text = edit.kind == VIB_PAGE_TEXT && edit.text != edit.originalText;
                if (!number && !text) continue;
                auto opt = std::find_if(row.options.begin(), row.options.end(), [&](const MenuOption& o) {
                    return o.kind == edit.kind && o.key == edit.key && o.target == edit.target && o.binding == edit.binding;
                });
                if (opt == row.options.end()) continue;
                if (text) opt->text = edit.text;
                else if (!opt->liveValue) opt->value = std::clamp(edit.value, opt->minimum, opt->maximum);
            }
        }
        rows.push_back(std::move(row));
    };
    std::set<const Package*> displayed;
    for (auto* p : activationOrder) {
        append(*p);
        displayed.insert(p);
    }
    for (const auto& entry : packages)
        if (!displayed.count(&entry.second)) append(entry.second);
    rows.insert(rows.end(), invalidPackages.begin(), invalidPackages.end());
    return rows;
}

bool RefreshPage(MenuPackage& snapshot)
{
    auto it = packages.find(snapshot.id);
    if (it == packages.end()) return false;
    const auto& p = it->second;
    const bool pending = pendingCleanup.count(&p) != 0;
    bool changed = pending != snapshot.cleanupPending;
    snapshot.cleanupPending = pending;
    for (auto& row : snapshot.options) {
        if (row.kind == VIB_PAGE_TEXT && row.text == row.originalText) {
            if (auto* source = it->second.page.find(row.key); source && source->text != row.text) {
                row.originalText = row.text = source->text;
                changed = true;
            }
        }
        if (row.kind != VIB_PAGE_OPTION || row.value != row.originalValue) continue;
        int value = row.value;
        if (auto setting = p.settings.find(row.key); setting != p.settings.end()) value = setting->second.current();
        else if (auto scale = p.options.find(row.target); row.key.empty() && scale != p.options.end()) value = scale->second.menu.value;
        changed |= row.value != value;
        row.value = row.originalValue = value;
    }
    if (p.page.revision == snapshot.pageRevision) return changed;
    auto& page = it->second.page;
    snapshot.pageRevision = page.revision;
    for (auto& row : snapshot.options) {
        if (row.kind == VIB_PAGE_BUTTON) {
            if (auto* source = page.find(row.key)) row.label = source->label;
            continue;
        }
        if (row.kind != VIB_PAGE_STATUS && row.kind != VIB_PAGE_PROGRESS) continue;
        if (auto* source = page.find(row.key)) { row.text = source->text; row.fraction = source->fraction; }
    }
    return true;
}

bool SetLiveOption(const std::string& id, const std::string& key, int value)
{
    auto found = packages.find(id);
    if (found == packages.end() || found->second.state != State::Active) return false;
    auto it = found->second.settings.find(key);
    if (it == found->second.settings.end() || !it->second.liveValue || !it->second.write(value)) return false;
    preferences[id]["option." + key] = it->second.value;
    savePreferences();
    return true;
}

bool PressPageButton(const std::string& id, const std::string& key)
{
    auto it = packages.find(id);
    if (it == packages.end() || !it->second.running()) return false;
    auto& page = it->second.page;
    auto* row = page.find(key);
    if (!row || row->kind != VIB_PAGE_BUTTON) return false;
    auto& presses = page.presses[key];
    if (presses >= 255) return false;
    ++presses;
    return true;
}

std::vector<std::string> PackageLog(const std::string& key)
{
    std::lock_guard<std::mutex> lock(logMutex);
    auto it = logHistory.find(key);
    if (it == logHistory.end()) return {};
    return {it->second.begin(), it->second.end()};
}

unsigned ApplyMenu(const std::vector<MenuPackage>& edited, bool preferModAssets)
{
    unsigned refresh = 0;
    bool assetsChanged = preferMods != preferModAssets;
    bool dirty = assetsChanged, reloaded = false;
    std::set<std::string> reloadedPackages, frameworkRequests;
    if (assetsChanged) preferences["@host"]["prefer-mod-assets"] = preferMods = preferModAssets;
    for (const auto& row : edited) {
        auto found = packages.find(row.id);
        if (found == packages.end()) continue;
        auto& p = found->second;
        auto& prefs = preferences[p.id];
        const auto targets = menuTargets(p);
        if (p.enabled != row.enabled) {
            if (p.liveToggle()) {
                assetsChanged |= !p.assets.empty();
                refresh |= targets;
                if (!row.enabled) {
                    p.suspendFrames();
                    releaseGeometry(&p);
                    releaseEffectMeshes(&p);
                    p.page.presses.clear();
                    navigation.nextFrame();
                    auto result = cleanUpScript(p);
                    if (result == CleanupResult::Retry) {
                        pendingCleanup.insert(&p);
                        report(p.id, "disabled; waiting for world data to finish cleanup");
                    } else if (result == CleanupResult::Failed) {
                        report(p.id, "disable cleanup failed");
                    }
                    if (result != CleanupResult::Retry) unloadSuspendedScript(p);
                } else {
                    pendingCleanup.erase(&p);
                    if (p.unloadOnDisable && !p.instance) {
                        p.enabled = true;
                        if (!reload(p)) {
                            p.enabled = false;
                            report(p.id, "enable failed; fix the package and enable again");
                            continue;
                        }
                    }
                    if (pendingKeys.any()) keysBeforeEnable[&p] = pendingKeys;
                }
            }
            p.enabled = row.enabled;
            prefs["enabled"] = p.enabled;
            if (!p.liveToggle()) report(p.id, p.enabled ? "enabled for next startup" : "disabled for next startup");
            else report(p.id, p.enabled ? "enabled by user" : "disabled by user");
            dirty = true;
        }
        for (const auto& m : row.options) {
            if (m.kind != VIB_PAGE_OPTION) {
                if (m.kind == VIB_PAGE_TEXT && validPageText(m.text, 128)) {
                    auto* field = p.page.find(m.key);
                    if (field && field->kind == VIB_PAGE_TEXT && field->text != m.text) {
                        textPreferences[p.id][m.key] = field->text = m.text;
                        dirty = true;
                    }
                }
                continue;
            }
            if (m.liveValue && m.value == m.originalValue) continue;
            if (!m.key.empty()) {
                auto it = p.settings.find(m.key);
                if (it == p.settings.end()) continue;
                auto& setting = it->second;
                if (m.value != setting.current() && setting.write(m.value)) {
                    if (!p.modifierOnly || p.enabled) refresh |= targets;
                    prefs["option." + m.key] = setting.value;
                    dirty = true;
                }
                continue;
            }
            auto it = p.options.find(m.target);
            if (it == p.options.end()) continue;
            auto& option = it->second.menu;
            if (m.value == option.value || m.value < option.minimum || m.value > option.maximum ||
                (m.value - option.minimum) % option.step) continue;
            option.value = m.value;
            prefs[scaleKeys[m.target]] = m.value;
            dirty = true;
        }
        if (!row.reload || !p.enabled || reloadedPackages.count(p.id) || !canReload(p)) continue;
        if (p.managed) {
            frameworkRequests.insert(p.id);
        } else if (reload(p)) {
            refresh |= targets | menuTargets(p);
            scanAssets(p);
            reloadedPackages.insert(p.id);
            reloaded = assetsChanged = true;
        }
    }
    for (auto* provider : activationOrder) {
        if (!frameworkRequests.count(provider->id) || reloadedPackages.count(provider->id)) continue;
        auto group = frameworkGroup(*provider);
        unsigned previous = 0;
        for (const auto* p : group) previous |= menuTargets(*p);
        if (reloadFramework(*provider, reloadedPackages)) {
            refresh |= previous;
            for (const auto* p : group) refresh |= menuTargets(*p);
            reloaded = assetsChanged = true;
        }
    }
    if (!dirty && !reloaded) return 0;
    recordsDirty = true;
    updateFrameListeners();
    if (assetsChanged) publishAssets(reloadedPackages);
    if (dirty) savePreferences();
    return updateScales() | refresh;
}

bool SetLiveEnabled(const std::string& id, bool enabled, unsigned& refresh)
{
    auto it = packages.find(id);
    if (it == packages.end() || it->second.state != State::Active || !it->second.liveToggle() ||
        std::this_thread::get_id() != mainThread || inEvent || inFrame) return false;
    MenuPackage row{};
    row.id = id;
    row.enabled = enabled;
    refresh = ApplyMenu({row}, preferMods);
    return it->second.enabled == enabled;
}

bool HasActions(unsigned first, unsigned last)
{
    static_assert(VIB_ACTION_HOOK_COUNT <= 32, "widen action mask");
    const unsigned bits = ((2u << last) - 1u) & ~((1u << first) - 1u);
    return (actionMask.load(std::memory_order_acquire) & bits) && std::this_thread::get_id() == mainThread;
}

static bool validMagicValue(unsigned property, int64_t value)
{
    switch (property) {
    case VIB_MAGIC_BENEFICIAL: return value == 0 || value == 1;
    case VIB_MAGIC_FACTORY: return value >= VIB_FACTORY_BOUND && value <= int64_t(UINT32_MAX);
    case VIB_MAGIC_MODIFIER_PART: return value >= VIB_PART_DEFAULT && value <= VIB_PART_BASE;
    case VIB_MAGIC_LIMIT: return (value >= INT32_MIN && value <= INT32_MAX) || value == int64_t(UINT32_MAX);
    default: return value >= 0 && value <= int64_t(UINT32_MAX);
    }
}

static bool validEffectEdits(const VibMagicEffectContext* context, const VibActionResult& edit)
{
    if (!edit.edit_count) return true;
    if (!context || !edit.edits) return false;
    uint32_t count = 0;
    context->active_effects(context->context, &count);
    if (edit.edit_count > count) return false;
    for (unsigned i = 0; i < edit.edit_count; ++i) {
        const auto& change = edit.edits[i];
        if (!change.handle || change.handle > count || change.kind > VIB_SET_EFFECT_MAGNITUDE ||
            !(change.value >= 0 && change.value <= 2147483647.0)) return false;
    }
    return true;
}

bool RunAction(const VibAction& event, VibActionResult& result, std::vector<VibEffectEdit>* changes,
               std::string* replacement)
{
    if (event.hook >= VIB_ACTION_HOOK_COUNT || !HasActions(event.hook, event.hook)) return true;
    const unsigned bit = 1u << event.hook;
    if (activeActions & bit)
        return false;
    bool success = true;
    activeActions |= bit;
    const bool outer = inEvent;
    inEvent = true;
    const bool calculation = (event.hook >= VIB_ON_SPELL_COST_CALCULATION && event.hook <= VIB_ON_FATIGUE_RECOVERY) ||
        event.hook == VIB_ON_BARTER_PRICE;
    const bool effect = event.hook == VIB_BEFORE_EFFECT || event.hook == VIB_ON_EFFECT;
    const bool observation = (event.hook < VIB_ON_SPELL_COST_CALCULATION && event.hook % 3 == 2) ||
                             event.hook == VIB_AFTER_EFFECT || event.hook == VIB_AFTER_EQUIP ||
                             event.hook == VIB_AFTER_UNEQUIP || event.hook == VIB_AFTER_ACTIVATE;
    for (auto* p : actionListeners[event.hook]) {
        auto it = p->actions.find(event.hook);
        if (p->state != State::Active || it == p->actions.end()) continue;
        VibActionResult edit = result;
        ActivityScope measure(p->instance ? VIB_ACTIVITY_LUAU : VIB_ACTIVITY_NATIVE, p, 0, p->id.c_str());
        bool accepted = false;
        try { accepted = it->second.call(it->second.user, &event, &edit) != 0; }
        catch (...) { /* Discard partial edits from an unwinding native callback. */ }
        const bool changedText = event.hook == VIB_ON_MESSAGE && edit.text != result.text;
        if (!accepted || (changedText && (!replacement || !edit.text || std::strlen(edit.text) > 2048)) ||
            (event.magic_query && !validMagicValue(event.magic_query->property, edit.effect_value)) ||
            (changes && !validEffectEdits(event.magic, edit)) ||
            (effect && !(edit.duration >= 0 && edit.duration <= 2147483647.0)) || !std::isfinite(edit.amount) ||
            !std::isfinite(edit.health) || edit.amount < 0 || edit.amount > 2147483647.0 || edit.health < 0 ||
            edit.health > 2147483647.0)
        {
            success = false;
            if (event.magic_query) {
                report(p->id, "skipped a failed magic query");
                continue;
            }
            report(p->id, "disabled a failed gameplay callback");
            p->actions.erase(it);
            continue;
        }
        if (event.magic_query) {
            result.effect_value = edit.effect_value;
            continue;
        }
        if (observation) continue;
        if (changedText)
        {
            *replacement = edit.text;
            result.text = replacement->c_str();
        }
        if (changes) {
            if (edit.handled) result.handled = 1;
            if (edit.edit_count)
                changes->insert(changes->end(), edit.edits, edit.edits + edit.edit_count);
        }
        if (effect) result.duration = edit.duration;
        if (calculation || effect || event.hook <= VIB_ON_DAMAGE ||
            event.hook == VIB_BEFORE_CONSUME || event.hook == VIB_ON_CONSUME) result.amount = edit.amount;
        if (event.hook == VIB_BEFORE_DEATH || event.hook == VIB_ON_DEATH) result.health = edit.health;
        if ((event.hook == VIB_BEFORE_PICKUP || event.hook == VIB_ON_PICKUP) &&
            (event.origin == VIB_ORIGIN_BUY || event.origin == VIB_ORIGIN_SELL || event.origin == VIB_ORIGIN_TRANSFER) &&
            edit.count >= 1 && edit.count <= event.count) result.count = edit.count;
        if (!calculation && edit.cancel) result.cancel = 1;
    }
    inEvent = outer;
    activeActions &= ~bit;
    return success;
}

void PollShortcuts()
{
    for (auto chord : chords)
        if (display->pressed(chord)) pendingKeys.set(chord);
}

void InvalidateActorViews()
{
    sweepEffectVisuals(true, true);
    ClearEffectVisuals();
    sweepGeometry(true);
    navigation.clear();
    pendingKeys.reset();
    actorQueries.invalidate();
    resetActivity();
    if (display) display->clear();
}

void ClearEffectVisuals()
{
    sweepEffectVisuals(false, true);
}

bool HasEffectHandlers() { return !effectChains.empty() || !effectMeshes.empty() || effectChainsDirty; }

uint32_t RunEffectPass(const EffectInput* inputs, unsigned count, const VibEffectFrame& context,
                       const VibEffectPoint* wind)
{
    if (std::this_thread::get_id() != mainThread || inEvent || count > 32) return 0;
    if (effectChainsDirty) rebuildEffectChains();
    if (effectChains.empty() && effectMeshes.empty()) return 0;
    inEvent = true;
    weatherWind = wind && finitePoint(*wind) ? wind : nullptr;
    uint32_t processed = 0, replaced = 0;
    for (unsigned i = 0; i < count; ++i) {
        if (!inputs[i].slot || (processed & (1u << i))) continue;
        auto chain = effectChains.find(inputs[i].slot);
        if (chain == effectChains.end()) continue;
        auto frame = context;
        frame.intensity = 0;
        uint32_t mask = 0;
        for (unsigned j = i; j < count; ++j) {
            if (!inputs[j].slot || std::strcmp(inputs[i].slot, inputs[j].slot)) continue;
            mask |= 1u << j;
            frame.intensity += inputs[j].intensity;
        }
        processed |= mask;
        if (!(frame.intensity > 0)) continue;
        frame.intensity = (std::min)(frame.intensity, 1.f);
        if (drawEffect(chain->second, inputs[i].slot, frame, nullptr)) replaced |= mask;
    }
    weatherWind = nullptr;
    inEvent = false;
    sweepEffectVisuals(false, false);
    return replaced;
}

static void finishMapReplay()
{
    if (replayActive && !replaySubmitted && display && display->mapReplay)
        display->mapReplay(nullptr);
    replayActive = replaySubmitted;
    replaySubmitted = false;
}

void Frame(bool worldReady)
{
    if (std::this_thread::get_id() != mainThread || inFrame) return;
    publishRecords();
    actorQueries.invalidate();
    if (display) display->clear();
    frameKeys = pendingKeys;
    pendingKeys.reset();
    if (worldReady) retryCleanup(false);
    navigationUsed = false;
    navigation.nextFrame();
    if (!worldReady || frameListeners.empty()) {
        finishMapReplay();
        if (!worldReady) {
            for (auto* p : frameListeners) p->suspendFrames();
            ClearEffectVisuals();
        }
        sweepEffectVisuals(true, true);
        keysBeforeEnable.clear();
        sweepGeometry(true);
        navigation.clear();
        resetActivity();
        return;
    }
    publishActivity();
    inFrame = true;
    const bool outer = inEvent;
    inEvent = true;
    for (auto* p : frameListeners) {
        if (p->state != State::Active) continue;
        ActivityScope measure(p->instance ? VIB_ACTIVITY_LUAU : VIB_ACTIVITY_NATIVE,
                              p, 0, p->id.c_str());
        drawingPackage = p;
        ownerEmissions = 0;
        if (p->callbacks.on_frame) {
            p->receivingFrames = true;
            p->callbacks.on_frame();
        }
        else if (p->instance && !LuauFrame(p->instance.get()))
            reject(*p, "script frame callback disabled for this session");
        if (p->state != State::Active) releaseGeometry(p);
        drawingPackage = nullptr;
        builder.open = false;
    }
    inFrame = false;
    finishMapReplay();
    if (effectChainsDirty) rebuildEffectChains();
    for (const auto& [slot, emission] : emissions) {
        auto it = effectChains.find(slot);
        if (it != effectChains.end() && emission.source->running() && emission.frame.intensity > 0)
            drawEffect(it->second, slot.c_str(), emission.frame, emission.source);
    }
    emissions.clear();
    sweepEffectVisuals(true, false);
    inEvent = outer;
    keysBeforeEnable.clear();
    sweepGeometry(false);
    if (!navigationUsed) navigation.clear();
    if (!requested) resetActivity();
}

static Package* scriptCommandPackage(const char* id)
{
    if (!id || std::this_thread::get_id() != mainThread) return nullptr;
    const auto it = packages.find(id);
    if (it == packages.end()) return nullptr;
    auto& p = it->second;
    return p.running() && p.runtime == LuauRuntime() && p.instance ? &p : nullptr;
}

std::vector<CommandPlugin> DeclaredCommandPlugins()
{
    std::vector<CommandPlugin> result;
    for (const auto* p : activationOrder) {
        const auto& commands = p->scriptPlugin.commands;
        if (commands.empty() || !scriptCommandPackage(p->id.c_str())) continue;
        if (!LuauHasScriptCommand(p->instance.get()) && std::any_of(commands.begin(), commands.end(),
            [](const DeclaredCommand& c) { return c.forward.empty(); })) {
            report(p->id, "OBSE command declaration requires onScriptCommand");
            continue;
        }
        result.push_back(p->scriptPlugin);
    }
    return result;
}

bool IsCommandProviderActive(const char* packageId) { return scriptCommandPackage(packageId) != nullptr; }

bool InvokeScriptCommand(const char* packageId, uint32_t opcode, const ScriptCommandField* fields, size_t count, double& result)
{
    return InvokeScriptCommand(packageId, opcode, fields, count, result, nullptr, nullptr);
}

bool InvokeScriptCommand(const char* packageId, uint32_t opcode, const ScriptCommandField* fields, size_t count, double& result, CommandReply* reply, const std::vector<ScriptCommandField>* record)
{
    auto* p = scriptCommandPackage(packageId);
    if (!p) return false;
    ActivityScope measure(VIB_ACTIVITY_LUAU, p, 0, p->id.c_str());
    struct EventScope {
        bool previous = inEvent;
        EventScope() { inEvent = true; }
        ~EventScope() { inEvent = previous; }
    } eventScope;
    return LuauScriptCommand(p->instance.get(), opcode, fields, count, saveGeneration, result, reply, record);
}

void Dispatch(const VibEvent& event)
{
    if (!hasListeners.load(std::memory_order_acquire) || std::this_thread::get_id() != mainThread) return;
    if (event.kind == VIB_EVENT_GAME_LOADED || event.kind == VIB_EVENT_NEW_GAME) retryCleanup(true);
    const bool outer = inEvent;
    inEvent = true;
    for (Package* p : listeners) {
        if (!p->running() || (p->runtime == LuauRuntime() && p->instance && !LuauHandles(p->instance.get(),event))) continue;
        ActivityScope measure(p->instance ? VIB_ACTIVITY_LUAU : VIB_ACTIVITY_NATIVE,
                              p, 0, p->id.c_str());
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
