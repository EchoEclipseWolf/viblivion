#include "../../../sdk/native/include/viblivion_overlay.h"
#include "../../../sdk/native/include/viblivion_world_map.h"
#include "../../../sdk/native/include/viblivion_activity.h"
#include "../../../sdk/native/include/viblivion_actor_details.h"
#include "Runtime.h"
#include "../ScriptCommands.h"
#include "../EspRecords.h"
#include "Framework.h"
#include "../../../sdk/native/include/viblivion_records.h"
#include "../../../sdk/native/include/viblivion_mod_page.h"
#include <deque>
#include <vector>
#include "../../../sdk/native/include/viblivion_actions.h"
#include "../../../sdk/native/include/viblivion_gameplay.h"
#include "../../../sdk/native/include/viblivion_settings.h"
#include "../../../sdk/native/include/viblivion_world.h"
#include "../../../sdk/native/include/viblivion_navigation.h"
#include "../../../sdk/native/include/viblivion_world_draw.h"
#include "../../../sdk/native/include/viblivion_effects.h"
#include "Luau/Compiler.h"
#include "lua.h"
#include "lualib.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace NativeMods {
namespace {
namespace fs = std::filesystem;
using Clock = std::chrono::steady_clock;
constexpr size_t VmBytes = 16 * 1024 * 1024;
constexpr size_t MaxSource = 128 * 1024;
constexpr size_t TotalSource = 1024 * 1024;
constexpr size_t MaxModules = 64;
constexpr int Loading = LUA_NOREF;
constexpr int Failed = -3;

struct Module {
    std::string source;
    int result = LUA_REFNIL;
};

struct SettingField {
    lua_State* vm;
    int table;
    std::string key;
};

struct Instance {
    CommandReply* commandContext = nullptr;
    double commandSequence = 0, currentCommand = 0;
    const VibHost* host;
    const VibActionsService* actions = nullptr;
    std::string messageEdit;
    int actionRefs[VIB_ACTION_HOOK_COUNT]{};
    bool magicNames[3]{}, magicActions = false;
    const VibMagicQuery* currentQuery = nullptr;
    const VibMagicEffectContext* currentMagic = nullptr;
    double magicGeneration = 0, currentMagicGeneration = 0;
    std::vector<VibEffectEdit> effectEdits;
    const VibActorService* actors;
    const VibActorService11* actorQueries;
    uint64_t sampleSequence = UINT64_MAX;
    const VibActivityService* activity = nullptr;
    const VibActorDetailsService* details = nullptr;
    const VibOverlayService* overlay = nullptr;
    const VibNavigationService* navigation = nullptr;
    const VibNavigationEditService* navEdit = nullptr;
    const VibWorldDrawService* worldDraw = nullptr;
    const VibEffectsService* effects = nullptr;
    const VibEffectsService11* effects11 = nullptr;
    const VibSceneParticlesService* particles = nullptr;
    const VibSceneParticlesService11* particles11 = nullptr;
    std::map<std::string, int> effectRefs;
    const VibShortcutService* shortcuts = nullptr;
    const VibShortcutService11* shortcuts11 = nullptr;
    const VibWorldMapService* worldMap = nullptr;
    const VibWorldMapService11* worldMap11 = nullptr;
    const VibWorldMapService12* worldMap12 = nullptr;
    std::vector<VibMapIcon> mapIcons;
    const VibWorldService* world;
    const VibWorldService11* world11;
    const VibGameplayService* gameplay;
    const VibRecordsService* records;
    const VibSettingsService* settings;
    const VibSettingsService11* settings11;
    const VibSettingsService12* settings12;
    std::map<std::string, SettingField> settingFields;
    const VibModPageService* page;
    const VibModPageService12* page12 = nullptr;
    lua_State* vm = nullptr;
    size_t allocated = 0;
    std::map<std::string, Module> modules;
    int callback = LUA_NOREF;
    int frameCallback = LUA_NOREF;
    int scriptCommand = LUA_NOREF;
    const EspRecord* reading = nullptr;
    double recordGeneration = 0;
    int disableCallback = LUA_NOREF;
    bool starting = true;
    bool timedOut = false;
    unsigned logs = 0;
    Clock::time_point deadline, actionLimit;
    ~Instance() { if (vm) lua_close(vm); }
};

void* allocate(void* context, void* ptr, size_t oldSize, size_t size)
{
    auto& used = static_cast<Instance*>(context)->allocated;
    if (!ptr) oldSize = 0;
    if (!size) { std::free(ptr); used -= oldSize; return nullptr; }
    if (size > VmBytes - (used - oldSize)) return nullptr;
    void* result = std::realloc(ptr, size);
    if (result) used = used - oldSize + size;
    return result;
}

Instance& instance(lua_State* L) { return *static_cast<Instance*>(lua_callbacks(L)->userdata); }

void interrupt(lua_State* L, int gc)
{
    if (gc >= 0) return;
    auto& s = instance(L);
    if (Clock::now() < s.deadline) return;
    s.timedOut = true;
    luaL_error(L, "script execution deadline exceeded");
}

bool linked(const fs::path& path)
{
#ifdef _WIN32
    const auto flags = GetFileAttributesW(path.c_str());
    return flags == INVALID_FILE_ATTRIBUTES || (flags & FILE_ATTRIBUTE_REPARSE_POINT);
#else
    return fs::is_symlink(fs::symlink_status(path));
#endif
}

// Index the package's own source files once. require() never opens an author-supplied path.
void readSources(Instance& s, const fs::path& root)
{
    if (linked(root) || !fs::is_directory(root)) throw std::runtime_error("expected a regular res directory");
    size_t total = 0, entries = 0;
    for (const auto& entry : fs::recursive_directory_iterator(root)) {
        if (++entries > 1024) throw std::runtime_error("too many resource entries");
        if (linked(entry.path())) throw std::runtime_error("linked resources are unsupported");
        if (entry.path().extension() != ".luau") continue;
        if (!entry.is_regular_file()) throw std::runtime_error("expected a regular Luau file");
        const auto size = entry.file_size();
        if (size > MaxSource || size > TotalSource - total || s.modules.size() >= MaxModules)
            throw std::runtime_error("package source limit exceeded");
        std::string source(static_cast<size_t>(size), '\0');
        std::ifstream file(entry.path(), std::ios::binary);
        if (!file.read(source.data(), static_cast<std::streamsize>(size)) || file.peek() != std::ifstream::traits_type::eof())
            throw std::runtime_error("could not read Luau source");
        total += static_cast<size_t>(size);
        auto path = entry.path().lexically_relative(root);
        s.modules.emplace(path.replace_extension().generic_u8string(), Module{std::move(source)});
    }
}

uint32_t integer(lua_State* L, int index)
{
    const double n = luaL_checknumber(L, index);
    if (!(n >= 0 && n <= UINT32_MAX && n == std::floor(n))) luaL_argerror(L, index, "expected uint32");
    return static_cast<uint32_t>(n);
}

const char* textArg(lua_State* L, int i, size_t limit)
{
    size_t size;
    const char* value = luaL_checklstring(L, i, &size);
    if (size > limit || std::char_traits<char>::length(value) != size) luaL_argerror(L, i, "invalid text");
    return value;
}

int log(lua_State* L)
{
    auto& s = instance(L);
    const char* value = textArg(L, 1, 2048);
    if (++s.logs > 32) luaL_error(L, "log limit exceeded");
    s.host->log(s.host->context, value);
    return 0;
}

int config(lua_State* L)
{
    const auto* host = instance(L).host;
    lua_pushstring(L, host->get_config(host->context, textArg(L, 1, 96), textArg(L, 2, 96)));
    return 1;
}

void uintField(lua_State* L, const char* key, uint32_t value)
{
    lua_pushunsigned(L, value);
    lua_setfield(L, -2, key);
}

int lookupForm(lua_State* L)
{
    VibForm form{};
    if (!instance(L).host->lookup_form(textArg(L, 1, 255), integer(L, 2), &form)) { lua_pushnil(L); return 1; }
    lua_createtable(L, 0, 2);
    uintField(L, "id", form.id);
    uintField(L, "type", form.type);
    return 1;
}

int readActor(lua_State* L)
{
    VibActorSnapshot actor{};
    if (!instance(L).actors->read(integer(L, 1), &actor)) { lua_pushnil(L); return 1; }
    lua_createtable(L, 0, 4);
    uintField(L, "baseId", actor.base_id);
    uintField(L, "cellId", actor.cell_id);
    lua_pushnumber(L, actor.health);
    lua_setfield(L, -2, "health");
    lua_pushstring(L, actor.name);
    lua_setfield(L, -2, "name");
    return 1;
}

constexpr int ActorViewTag = 1; // Private to the host's Luau VMs.

const VibActorView& activeView(lua_State* L)
{
    auto* view = static_cast<VibActorView*>(lua_touserdatatagged(L, 1, ActorViewTag));
    if (!view) luaL_typeerror(L, 1, "viblivion.actorView");
    auto& s = instance(L);
    if (view->generation != (s.world ? s.world->current_generation() : s.actorQueries->current_generation())) luaL_error(L, "actor view expired");
    return *view;
}

int viewCount(lua_State* L) { lua_pushunsigned(L, activeView(L).count); return 1; }

const VibActiveActor& viewRow(lua_State* L)
{
    const auto& view = activeView(L);
    const uint32_t i = integer(L, 2);
    if (!i || i > view.count) luaL_argerror(L, 2, "index outside actor view");
    return view.rows[i - 1];
}

int viewId(lua_State* L) { lua_pushunsigned(L, viewRow(L).id); return 1; }

const char* const levels[] = {"High", "MiddleHigh", "MiddleLow", "Low", nullptr};
const char* const kinds[] = {"Any", "NPC", "Creature", nullptr};
const char* const nearbyKinds[] = {"Any", "NPC", "Creature", "Enemy", "Actor", nullptr};

int viewRowValues(lua_State* L)
{
    const auto& row = viewRow(L);
    lua_pushunsigned(L, row.id);
    lua_pushunsigned(L, row.base_id);
    lua_pushunsigned(L, row.cell_id);
    lua_pushstring(L, row.process_level <= VIB_PROCESS_LOW ? levels[row.process_level] : "None");
    lua_pushstring(L, row.kind ? kinds[row.kind] : "Object");
    lua_pushnumber(L, row.x);
    lua_pushnumber(L, row.y);
    lua_pushnumber(L, row.z);
    char signature[4];
    for (unsigned i = 0; i < 4; ++i) signature[i] = char(row.record_type >> (i*8));
    lua_pushlstring(L, signature, row.record_type ? 4 : 0);
    return 9;
}

int queryActors(lua_State* L)
{
    VibActorQuery query{};
    query.min_process = luaL_checkoption(L, 1, "Low", levels);
    if (!lua_isnoneornil(L, 2)) {
        luaL_checktype(L, 2, LUA_TTABLE);
        lua_getfield(L, 2, "kind");
        query.kind = luaL_checkoption(L, -1, "Any", kinds);
        lua_pop(L, 1);
        lua_getfield(L, 2, "baseId");
        if (!lua_isnil(L, -1)) query.base_id = integer(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, 2, "cellId");
        if (!lua_isnil(L, -1)) query.cell_id = integer(L, -1);
        lua_pop(L, 1);
    }
    VibActorView view{};
    if (!instance(L).actorQueries->query(&query, &view)) { lua_pushnil(L); return 1; }
    *static_cast<VibActorView*>(lua_newuserdatataggedwithmetatable(L, sizeof(view), ActorViewTag)) = view;
    return 1;
}

int nearby(lua_State* L)
{
    VibNearbyQuery q{};
    q.radius = float(luaL_checknumber(L, 1));
    if (!std::isfinite(q.radius) || q.radius < 0) luaL_argerror(L, 1, "expected nonnegative finite range");
    q.min_process = VIB_PROCESS_ANY;
    if (!lua_isnoneornil(L, 2)) {
        luaL_checktype(L, 2, LUA_TTABLE);
        lua_getfield(L, 2, "kind");
        q.kind = luaL_checkoption(L, -1, "Any", nearbyKinds);
        lua_pop(L, 1);
        lua_getfield(L, 2, "minProcess");
        if (!lua_isnil(L, -1)) q.min_process = luaL_checkoption(L, -1, nullptr, levels);
        lua_pop(L, 1);
        lua_getfield(L, 2, "type");
        if (!lua_isnil(L, -1)) {
            size_t n;
            const char* t = luaL_checklstring(L, -1, &n);
            if (n != 4) luaL_error(L, "expected a four-character record signature");
            q.record_type = VIB_RECORD(t[0],t[1],t[2],t[3]);
        }
        lua_pop(L, 1);
        lua_getfield(L, 2, "centerId");
        if (!lua_isnil(L, -1)) q.center_id = integer(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, 2, "baseId");
        if (!lua_isnil(L, -1)) q.base_id = integer(L, -1);
        lua_pop(L, 1);
    }
    VibActorView view{};
    if (!instance(L).world->nearby(&q, &view)) { lua_pushnil(L); return 1; }
    *static_cast<VibActorView*>(lua_newuserdatataggedwithmetatable(L, sizeof(view), ActorViewTag)) = view;
    return 1;
}

int activateReference(lua_State* L)
{
    const auto id = integer(L, 1);
    const auto base = lua_isnoneornil(L, 2) ? 0u : integer(L, 2);
    lua_pushboolean(L, instance(L).world11->activate(id, base));
    return 1;
}

int notify(lua_State* L)
{
    const char* text = textArg(L, 1, 2048);
    lua_pushboolean(L, instance(L).world11->notify(text, float(luaL_optnumber(L, 2, 0))));
    return 1;
}

int playShader(lua_State* L)
{
    lua_pushboolean(L, instance(L).world11->play_shader(integer(L, 1), integer(L, 2), float(luaL_checknumber(L, 3))));
    return 1;
}

int addScale(lua_State* L)
{
    const std::string channel = textArg(L, 1, 40);
    uint32_t target;
    if (channel == "playerSpellCost") target = VIB_PLAYER_SPELL_COST;
    else if (channel == "playerStrengthCapacity") target = VIB_PLAYER_STRENGTH_CAPACITY;
    else luaL_argerror(L, 1, "unknown gameplay target");
    luaL_checktype(L, 2, LUA_TTABLE);
    auto field = [&](const char* key) { lua_getfield(L, 2, key); return lua_gettop(L); };
    VibScaleOption option{};
    option.label = textArg(L, field("label"), 96);
    option.suffix = textArg(L, field("suffix"), 12);
    auto bounded = [&](const char* key) {
        auto n = integer(L, field(key));
        if (n > 100000) luaL_error(L, "option value out of range");
        return static_cast<int32_t>(n);
    };
    option.minimum = bounded("minimum");
    option.maximum = bounded("maximum");
    option.step = bounded("step");
    option.initial = bounded("initial");
    option.factor_at_minimum = static_cast<float>(luaL_checknumber(L, field("factorAtMinimum")));
    option.factor_at_maximum = static_cast<float>(luaL_checknumber(L, field("factorAtMaximum")));
    auto& s = instance(L);
    lua_pushboolean(L, s.gameplay->add_scale(s.host->context, target, &option));
    return 1;
}

int addSetting(lua_State* L)
{
    const char* key = textArg(L, 1, 96);
    luaL_checktype(L, 2, LUA_TTABLE);
    auto field = [&](const char* name) { lua_getfield(L, 2, name); return lua_gettop(L); };
    auto number = [&](const char* name) {
        double n = luaL_checknumber(L, field(name));
        if (!(n >= -100000 && n <= 100000 && n == std::floor(n))) luaL_error(L, "invalid integer setting");
        return static_cast<int32_t>(n);
    };
    VibSettingOption opt{};
    opt.key = key;
    opt.label = textArg(L, field("label"), 96);
    opt.suffix = lua_isnil(L, field("suffix")) ? "" : textArg(L, -1, 12);
    opt.minimum = number("minimum");
    opt.maximum = number("maximum");
    opt.step = number("step");
    opt.initial = number("initial");
    auto& s = instance(L);
    lua_pushboolean(L, s.settings->add(s.host->context, &opt));
    return 1;
}

int getSetting(lua_State* L)
{
    int32_t value;
    auto& s = instance(L);
    if (s.settings->get(s.host->context, textArg(L, 1, 96), &value)) lua_pushinteger(L, value);
    else lua_pushnil(L);
    return 1;
}

int toggleSetting(lua_State* L)
{
    auto& s = instance(L);
    lua_pushboolean(L, s.settings11->toggle(s.host->context, textArg(L, 1, 96)));
    return 1;
}

struct FieldAccess { SettingField& field; int32_t& value; bool write; };

int accessField(lua_State* L)
{
    auto& call = *static_cast<FieldAccess*>(lua_touserdata(L, 1));
    lua_getref(L, call.field.table);
    lua_pushstring(L, call.field.key.c_str());
    if (call.write) {
        lua_pushinteger(L, call.value);
        lua_rawset(L, -3);
    } else {
        lua_rawget(L, -2);
        double n = luaL_checknumber(L, -1);
        if (!(n >= -100000 && n <= 100000 && n == std::floor(n))) luaL_error(L, "invalid setting value");
        call.value = static_cast<int32_t>(n);
    }
    return 0;
}

int VIB_MOD_CALL accessSettingField(void* user, int write, int32_t* value)
{
    auto& field = *static_cast<SettingField*>(user);
    FieldAccess call{field, *value, write != 0};
    if (!lua_cpcall(field.vm, accessField, &call)) return 1;
    lua_pop(field.vm, 1);
    return 0;
}

int bindSetting(lua_State* L)
{
    auto& s = instance(L);
    const char* key = textArg(L, 1, 96);
    luaL_checktype(L, 2, LUA_TTABLE);
    if (!s.starting || s.settingFields.count(key)) { lua_pushboolean(L, false); return 1; }
    auto it = s.settingFields.emplace(key, SettingField{L, lua_ref(L, 2), key}).first;
    bool ok = s.settings12->bind(s.host->context, key, accessSettingField, &it->second);
    if (!ok) {
        lua_unref(L, it->second.table);
        s.settingFields.erase(it);
    }
    lua_pushboolean(L, ok);
    return 1;
}

int readSave(lua_State* L)
{
    const auto* host = instance(L).host;
    VibSaveData record{};
    if (!host->get_save_data(host->context, &record)) { lua_pushnil(L); return 1; }
    lua_pushunsigned(L, record.schema);
    lua_pushlstring(L, reinterpret_cast<const char*>(record.data), record.size);
    return 2;
}

int writeSave(lua_State* L)
{
    const auto* host = instance(L).host;
    const uint32_t schema = integer(L, 1);
    size_t size = 0;
    const void* data = nullptr;
    uint32_t unchanged = 0;
    if (lua_type(L, 2) == LUA_TBUFFER)
    {
        data = luaL_checkbuffer(L, 2, &size);
        if (!lua_isnoneornil(L, 3))
        {
            const auto length = integer(L, 3);
            if (length > size)
                luaL_argerror(L, 3, "length exceeds buffer size");
            size = length;
        }
        if (!lua_isnoneornil(L, 4))
        {
            unchanged = integer(L, 4);
            if (unchanged > size)
                luaL_argerror(L, 4, "unchanged prefix exceeds record size");
        }
    }
    else if (!lua_isnoneornil(L, 2))
    {
        data = luaL_checklstring(L, 2, &size);
    }
    const bool incremental = unchanged && host->size >= sizeof(VibHost) && host->set_save_buffer;
    lua_pushboolean(
        L, size <= static_cast<size_t>(VIB_MOD_MAX_SAVE_BYTES) &&
               (incremental ? host->set_save_buffer(host->context, schema, data, static_cast<uint32_t>(size), unchanged)
                            : host->set_save_data(host->context, schema, data, static_cast<uint32_t>(size))));
    return 1;
}

void pushModule(lua_State* L, const std::string& key)
{
    auto& s = instance(L);
    auto found = s.modules.find(key);
    if (found == s.modules.end()) luaL_error(L, "unknown module %s", key.c_str());
    auto& mod = found->second;
    if (mod.result == Loading) luaL_error(L, "cyclic require of %s", key.c_str());
    if (mod.result == Failed) luaL_error(L, "module previously failed: %s", key.c_str());
    if (mod.result > LUA_REFNIL) { lua_getref(L, mod.result); return; }
    if (!s.starting) luaL_error(L, "import modules during activation: %s", key.c_str());
    mod.result = Loading;
    try {
        const std::string chunk = "@" + key;
        const auto bytecode = Luau::compile(mod.source);
        if (luau_load(L, chunk.c_str(), bytecode.data(), bytecode.size(), 0)) lua_error(L);
        lua_call(L, 0, 1);
        if (lua_isnil(L, -1)) luaL_error(L, "module must return a value: %s", key.c_str());
        mod.result = lua_ref(L, -1);
    } catch (...) {
        mod.result = Failed;
        throw;
    }
}

bool run(Instance&, lua_CFunction, void*, std::chrono::milliseconds);
#include "Effects.inl"
#include "Display.inl"
const char* const actionNames[] = {"BeforeCast",
                                   "OnCast",
                                   "AfterCast",
                                   "BeforeDamage",
                                   "OnDamage",
                                   "AfterDamage",
                                   "BeforeDeath",
                                   "OnDeath",
                                   "AfterDeath",
                                   "BeforeConsume",
                                   "OnConsume",
                                   "AfterConsume",
                                   "BeforePickup",
                                   "OnPickup",
                                   "AfterPickup",
                                   "OnSpellCostCalculation",
                                   "OnCarryCapacityCalculation",
                                   "OnSkillUseGain",
                                   "OnFatigueRecovery",
                                   "BeforeEffect",
                                   "OnEffect",
                                   "AfterEffect",
                                   "BeforeEquip",
                                   "OnEquip",
                                   "AfterEquip",
                                   "BeforeUnequip",
                                   "OnUnequip",
                                   "AfterUnequip",
                                   "OnBarterPriceCalculation",
                                   "OnResolveMagicEffect",
                                   "AfterActivate",
                                   "OnMessage",
                                   nullptr};
static_assert(sizeof(actionNames) / sizeof(*actionNames) == VIB_ACTION_HOOK_COUNT + 1);
template<class Call>
bool runWithBudget(Instance& s, std::chrono::milliseconds budget, Call call);

#include "MagicActions.inl"

struct ActionCall { const VibAction& event; VibActionResult& result; bool handled; };

int callActionHandler(lua_State* L)
{
    auto& call = *static_cast<ActionCall*>(lua_touserdata(L, 1));
    auto& result = call.result;
    const auto& e = call.event;
    lua_call(L, 1, 1);
    if (lua_isnil(L, -1)) return 0;
    luaL_checktype(L, -1, LUA_TTABLE);
    if (e.hook == VIB_ON_RESOLVE_MAGIC_EFFECT) {
        lua_getfield(L, -1, "value");
        if (!lua_isnil(L, -1)) {
            double n = luaL_checknumber(L, -1);
            if (!(n >= INT32_MIN && n <= UINT32_MAX && n == std::floor(n))) luaL_error(L, "invalid effect property value");
            result.effect_value = static_cast<int64_t>(n);
        }
        return 0;
    }
    if (e.hook == VIB_ON_MESSAGE)
    {
        lua_getfield(L, -1, "text");
        if (!lua_isnil(L, -1))
        {
            luaL_checktype(L, -1, LUA_TSTRING);
            auto& text = instance(L).messageEdit;
            text = textArg(L, -1, 2048);
            result.text = text.c_str();
        }
        lua_pop(L, 1);
    }
    for (auto field : {"amount", "health"}) {
        lua_getfield(L, -1, field);
        if (!lua_isnil(L, -1)) {
            luaL_checktype(L, -1, LUA_TNUMBER);
            (field[0] == 'a' ? result.amount : result.health) = lua_tonumber(L, -1);
        }
        lua_pop(L, 1);
    }
    if (e.hook == VIB_BEFORE_EFFECT || e.hook == VIB_ON_EFFECT) {
        lua_getfield(L, -1, "duration");
        if (!lua_isnil(L, -1)) { luaL_checktype(L, -1, LUA_TNUMBER); result.duration = lua_tonumber(L, -1); }
        lua_pop(L, 1);
    }
    if (e.hook == VIB_ON_EFFECT && instance(L).currentMagic)
        readEffectResponse(L, result);
    lua_getfield(L, -1, "count");
    if (!lua_isnil(L, -1)) result.count = luaL_checkinteger(L, -1);
    lua_pop(L, 1);
    lua_getfield(L, -1, "cancel");
    if (!lua_isnil(L, -1)) {
        luaL_checktype(L, -1, LUA_TBOOLEAN);
        result.cancel = lua_toboolean(L, -1);
    }
    return 0;
}

int invokeAction(lua_State* L)
{
    auto& call = *static_cast<ActionCall*>(lua_touserdata(L, 1));
    const auto& e = call.event;
    auto& result = call.result;
    lua_pushcfunction(L, callActionHandler, "actionHandler");
    lua_pushlightuserdata(L, &call);
    lua_getref(L, instance(L).actionRefs[e.hook]);
    lua_createtable(L, 0, 30);
    const bool effectPhase = e.hook >= VIB_BEFORE_EFFECT && e.hook <= VIB_AFTER_EFFECT;
    textField(L, "kind", effectPhase && instance(L).magicNames[e.hook - VIB_BEFORE_EFFECT]
        ? magicNames[e.hook - VIB_BEFORE_EFFECT] : actionNames[e.hook]);
    uintField(L, "selfId", e.self_id);
    uintField(L, "targetId", e.target_id);
    uintField(L, "sourceId", e.source_id);
    uintField(L, "itemId", e.item_id);
    uintField(L, "spellId", e.spell_id);
    if (e.hook == VIB_ON_MESSAGE)
    {
        textField(L, "text", result.text);
        textField(L, "setting", e.setting);
        textField(L, "argument", e.argument);
        numberField(L, "duration", result.duration);
        lua_pushboolean(L, e.is_notice);
        lua_setfield(L, -2, "isNotice");
        lua_pushboolean(L, result.cancel);
        lua_setfield(L, -2, "cancel");
    }
    else if (e.hook == VIB_AFTER_ACTIVATE)
    {
        textField(L, "recordType", e.record_type);
        lua_pushboolean(L, e.self_is_player);
        lua_setfield(L, -2, "selfIsPlayer");
    }
    else if (e.hook == VIB_ON_RESOLVE_MAGIC_EFFECT)
    {
        uintField(L, "effectId", e.effect_id);
        uintField(L, "spellType", e.spell_type);
        lua_pushboolean(L, e.self_is_player); lua_setfield(L, -2, "selfIsPlayer");
        pushMagicQuery(L, *e.magic_query, result.effect_value);
    }
    else
    {
        uintField(L, "skill", e.skill);
        uintField(L, "spellType", e.spell_type);
        static const char* const origins[] = {"unknown", "game", "magic", "script", "ground", "transfer", "buy", "sell", "takeAll"};
        uintField(L, "origin", e.origin);
        textField(L, "originName", e.origin < sizeof(origins) / sizeof(*origins) ? origins[e.origin] : "unknown");
        uintField(L, "effectId", e.effect_id);
        uintField(L, "delivery", e.delivery);
        if (e.hook >= VIB_BEFORE_EFFECT && e.hook <= VIB_AFTER_EFFECT) {
            const char* outcomes[] = {"pending", "applied", "canceled", "reflected", "absorbed", "resisted", "rejected"};
            textField(L, "outcome", e.outcome <= VIB_EFFECT_REJECTED ? outcomes[e.outcome] : "unknown");
            numberField(L, "duration", result.duration);
            numberField(L, "baseDuration", e.base_duration);
            numberField(L, "resistance", e.resistance);
            if (instance(L).currentMagic) pushMagicContext(L, result);
        }
        if (e.hook >= VIB_BEFORE_EQUIP && e.hook <= VIB_AFTER_UNEQUIP) {
            uintField(L, "instanceId", e.instance_id);
            uintField(L, "stackCount", e.stack_count);
            numberField(L, "instanceHealth", e.instance_health);
            numberField(L, "instanceCharge", e.instance_charge);
            uintField(L, "instancePoison", e.instance_poison);
            lua_pushboolean(L, e.has_instance); lua_setfield(L, -2, "hasInstance");
            lua_pushboolean(L, e.worn_left); lua_setfield(L, -2, "wornLeft");
            lua_pushboolean(L, e.forced); lua_setfield(L, -2, "forced");
        }
        numberField(L, "casterMagicka", e.caster_magicka);
        numberField(L, "count", result.count);
        numberField(L, "baseAmount", e.base_amount);
        numberField(L, "amount", result.amount);
        numberField(L, "skillValue", e.skill_value);
        numberField(L, "healthBefore", e.health_before);
        numberField(L, "healthAfter", e.health_after);
        numberField(L, "health", result.health);
        lua_pushboolean(L, e.self_is_player); lua_setfield(L, -2, "selfIsPlayer");
        lua_pushboolean(L, result.cancel); lua_setfield(L, -2, "cancel");
    }
    lua_setreadonly(L, -1, true);
    // Charge the 4 ms gameplay budget to the script and the host methods it calls.
    // Building an immutable event table on behalf of the engine can also trigger GC.
    // Resolution is independently bounded even when triggered by an outer effect snapshot.
    call.handled = runWithBudget(instance(L), std::chrono::milliseconds(4), [&] {
        return lua_pcall(L, 3, 0, 0);
    });
    return 0;
}

int VIB_MOD_CALL actionCallback(void* user, const VibAction* e, VibActionResult* result)
{
    auto& s = *static_cast<Instance*>(user);
    ActionCall call{*e, *result, false};
    int top = lua_gettop(s.vm);
    auto* previousQuery = s.currentQuery;
    s.currentQuery = e->hook == VIB_ON_RESOLVE_MAGIC_EFFECT ? e->magic_query : nullptr;
    auto* previousMagic = s.currentMagic;
    double previousGeneration = s.currentMagicGeneration;
    s.currentMagic = s.magicActions && e->hook >= VIB_BEFORE_EFFECT && e->hook <= VIB_AFTER_EFFECT ? e->magic : nullptr;
    s.currentMagicGeneration = ++s.magicGeneration;
    // Detach nested resolvers before entering runWithBudget. The inner 4 ms
    // script limit is then capped only by this query's own 100 ms host limit.
    const auto outerDeadline = s.deadline;
    const auto outerLimit = s.actionLimit;
    const auto start = Clock::now();
    if (e->magic_query) s.deadline = {};
    s.actionLimit = start + std::chrono::milliseconds(100);
    bool ok = run(s, invokeAction, &call, std::chrono::milliseconds(100)) && call.handled;
    s.actionLimit = outerLimit;
    s.deadline = outerDeadline;
    // A resolver called while building an effect snapshot has its own budget.
    // Exclude its time from the caller's script limit, retaining the outer wall limit.
    if (e->magic_query && outerLimit != Clock::time_point{} && outerDeadline > start)
        s.deadline = (std::min)(outerLimit, outerDeadline + (Clock::now() - start));
    s.currentQuery = previousQuery;
    s.currentMagic = previousMagic;
    s.currentMagicGeneration = previousGeneration;
    if (!ok) s.host->log(s.host->context, actionNames[e->hook]);
    lua_settop(s.vm, top);
    return ok;
}

int subscribe(lua_State* L)
{
    auto& s = instance(L);
    const char* name = luaL_checkstring(L, 1);
    unsigned alias = 0;
    while (alias < 3 && strcmp(name, magicNames[alias])) ++alias;
    unsigned hook = alias < 3 ? VIB_BEFORE_EFFECT + alias : luaL_checkoption(L, 1, nullptr, actionNames);
    luaL_checktype(L, 2, LUA_TFUNCTION);
    if (!s.starting || !s.actions->subscribe(s.host->context, hook, actionCallback, &s))
        luaL_error(L, "register each gameplay hook once during initialization");
    if (alias < 3) s.magicNames[alias] = true;
    s.actionRefs[hook] = lua_ref(L, 2);
    return 0;
}

#include "Framework.inl"
#include "ModPage.inl"
#include "Records.inl"

int requireModule(lua_State* L)
{
    std::string name = textArg(L, 1, 256);
    if ((name == VIB_RECORDS_SERVICE_ID && instance(L).records) ||
        (name == VIB_MOD_PAGE_SERVICE_ID && instance(L).page) ||
        (name == VIB_ACTIONS_SERVICE_ID && instance(L).actions) || name == "viblivion.host" ||
        (name == "viblivion.actors" && instance(L).actors) ||
        (name == VIB_ACTIVITY_SERVICE_ID && instance(L).activity) ||
        (name == VIB_ACTOR_DETAILS_SERVICE_ID && instance(L).details) ||
        (name == VIB_OVERLAY_SERVICE_ID && instance(L).overlay) ||
        (name == VIB_WORLD_MAP_SERVICE_ID && instance(L).worldMap) ||
        (name == VIB_NAVIGATION_SERVICE_ID && instance(L).navigation) ||
        (name == VIB_NAVIGATION_EDIT_SERVICE_ID && instance(L).navEdit) ||
        (name == VIB_WORLD_DRAW_SERVICE_ID && instance(L).worldDraw) ||
        (name == VIB_EFFECTS_SERVICE_ID && instance(L).effects) ||
        (name == VIB_SCENE_PARTICLES_SERVICE_ID && instance(L).particles) ||
        (name == VIB_SHORTCUTS_SERVICE_ID && instance(L).shortcuts) ||
        (name == VIB_WORLD_SERVICE_ID && instance(L).world) ||
        (name == VIB_GAMEPLAY_SERVICE_ID && instance(L).gameplay) ||
        (name == VIB_SETTINGS_SERVICE_ID && instance(L).settings))
    {
        lua_getfield(L, LUA_REGISTRYINDEX, name.c_str());
        return 1;
    }
    if (name.rfind("./", 0) != 0 && name.rfind("../", 0) != 0) return requireFramework(L, name);
    if (name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789./_-") != std::string::npos)
        luaL_error(L, "invalid module path");
    lua_Debug caller{};
    // A protected import may have pcall between require and its source module.
    for (int level = 1; ; ++level) {
        if (!lua_getinfo(L, level, "s", &caller)) luaL_error(L, "require needs a Luau caller");
        if (caller.source && *caller.source == '@') break;
    }
    const auto path = (fs::u8path(caller.source + 1).parent_path() / name).lexically_normal();
    const auto key = path.generic_u8string();
    if (key.empty() || key == ".." || key.rfind("../", 0) == 0) luaL_error(L, "import outside package");
    pushModule(L, key);
    return 1;
}

int initialize(lua_State* L)
{
    auto& s = instance(L);
    luaL_openlibs(L);
    for (const char* global : {"os", "debug", "getfenv", "setfenv", "collectgarbage", "newproxy", "print", "coroutine"}) {
        lua_pushnil(L);
        lua_setglobal(L, global);
    }
    bindDisplay(L);
    if (s.page) bindModPage(L);
    if (s.records) bindRecords(L);
    const luaL_Reg host[] = {{"log", log}, {"config", config}, {"lookupForm", lookupForm},
                             {"readSave", readSave}, {"writeSave", writeSave}, {nullptr, nullptr}};
    lua_newtable(L);
    luaL_register(L, nullptr, host);
    lua_setreadonly(L, -1, true);
    lua_setfield(L, LUA_REGISTRYINDEX, "viblivion.host");
    if (s.settings) {
        const luaL_Reg settings[] = {{"add", addSetting}, {"get", getSetting}, {nullptr, nullptr}};
        lua_newtable(L);
        luaL_register(L, nullptr, settings);
        if (s.settings12) {
            lua_pushcfunction(L, bindSetting, "bind");
            lua_setfield(L, -2, "bind");
        }
        if (s.settings11) {
            lua_pushcfunction(L, toggleSetting, "toggle");
            lua_setfield(L, -2, "toggle");
        }
        lua_setreadonly(L, -1, true);
        lua_setfield(L, LUA_REGISTRYINDEX, VIB_SETTINGS_SERVICE_ID);
    }
    if (s.actions) {
        lua_newtable(L);
        lua_pushcfunction(L, subscribe, "on");
        lua_setfield(L, -2, "on");
        lua_setreadonly(L, -1, true);
        lua_setfield(L, LUA_REGISTRYINDEX, VIB_ACTIONS_SERVICE_ID);
    }
    if (s.gameplay) {
        lua_newtable(L);
        lua_pushcfunction(L, addScale, "addScale");
        lua_setfield(L, -2, "addScale");
        lua_setreadonly(L, -1, true);
        lua_setfield(L, LUA_REGISTRYINDEX, VIB_GAMEPLAY_SERVICE_ID);
    }
    if (s.world || s.actorQueries) {
        lua_newtable(L);
        const luaL_Reg methods[] = {{"count", viewCount}, {"__len", viewCount}, {"id", viewId},
                           {"get", viewRowValues}, {nullptr, nullptr}};
        luaL_register(L, nullptr, methods);
        lua_pushvalue(L, -1);
        lua_setfield(L, -2, "__index");
        lua_pushboolean(L, false);
        lua_setfield(L, -2, "__metatable");
        lua_setreadonly(L, -1, true);
        lua_setuserdatametatable(L, ActorViewTag);
    }
    if (s.world) {
        lua_newtable(L);
        lua_pushcfunction(L, nearby, "nearby");
        lua_setfield(L, -2, "nearby");
        if (s.world11)
        {
            lua_pushcfunction(L, activateReference, "activate");
            lua_setfield(L, -2, "activate");
            lua_pushcfunction(L, notify, "notify");
            lua_setfield(L, -2, "notify");
            lua_pushcfunction(L, playShader, "playShader");
            lua_setfield(L, -2, "playShader");
        }
        lua_setreadonly(L, -1, true);
        lua_setfield(L, LUA_REGISTRYINDEX, VIB_WORLD_SERVICE_ID);
    }
    if (s.actors) {
        lua_newtable(L);
        if (s.actorQueries) {
            lua_pushcfunction(L, queryActors, "query");
            lua_setfield(L, -2, "query");
        }
        lua_pushcfunction(L, readActor, "read");
        lua_setfield(L, -2, "read");
        lua_setreadonly(L, -1, true);
        lua_setfield(L, LUA_REGISTRYINDEX, "viblivion.actors");
    }
    lua_pushcfunction(L, requireModule, "require");
    lua_setglobal(L, "require");
    luaL_sandbox(L);
    pushModule(L, "main");
    if (!lua_istable(L, -1)) luaL_error(L, "main must return a table");
    lua_rawgetfield(L, -1, "onEvent");
    if (!lua_isnil(L, -1)) {
        if (!lua_isfunction(L, -1)) luaL_error(L, "onEvent must be a function");
        s.callback = lua_ref(L, -1);
    }
    lua_pop(L, 1);
    lua_rawgetfield(L, -1, "onFrame");
    if (!lua_isnil(L, -1)) {
        if (!lua_isfunction(L, -1)) luaL_error(L, "onFrame must be a function");
        s.frameCallback = lua_ref(L, -1);
    }
    lua_pop(L, 1);
    lua_rawgetfield(L, -1, "onDisable");
    if (!lua_isnil(L, -1)) {
        if (!lua_isfunction(L, -1)) luaL_error(L, "onDisable must be a function");
        s.disableCallback = lua_ref(L, -1);
    }
    lua_pop(L, 1);
    lua_rawgetfield(L, -1, "onScriptCommand");
    if (!lua_isnil(L, -1)) {
        if (!lua_isfunction(L, -1)) luaL_error(L, "onScriptCommand must be a function");
        s.scriptCommand = lua_ref(L, -1);
    }
    return 0;
}

struct ScriptInvocation {
    uint32_t opcode;
    const ScriptCommandField* fields;
    size_t count;
    uint32_t saveGeneration;
    CommandReply* reply;
    const std::vector<ScriptCommandField>* record;
    double result{};
    bool handled{};
};

void pushCommandFields(lua_State* L, const ScriptCommandField* fields, size_t count)
{
    lua_createtable(L, 0, static_cast<int>(count + 1));
    for (size_t i = 0; i < count; ++i) {
        const auto& field = fields[i];
        if (field.type == ScriptCommandField::Type::Number) lua_pushnumber(L, field.number);
        else if (field.text) lua_pushstring(L, field.text);
        else continue;
        lua_setfield(L, -2, field.name);
    }
}

int callGame(lua_State* L)
{
    auto& s = instance(L);
    auto* ctx = s.commandContext;
    if (!ctx || !ctx->invoke || lua_tonumber(L, lua_upvalueindex(1)) != s.currentCommand ||
        lua_gettop(L) > 17 || lua_type(L, 1) != LUA_TSTRING) return 0;
    GameCall call;
    call.name = textArg(L, 1, 63);
    call.owner = ctx->owner;
    for (int i = 2; i <= lua_gettop(L); ++i) {
        if (lua_type(L, i) == LUA_TNUMBER && std::isfinite(lua_tonumber(L, i)) &&
            std::abs(lua_tonumber(L, i)) <= 3.4028234e38) call.input.emplace_back(double(lua_tonumber(L, i)));
        else if (lua_type(L, i) == LUA_TSTRING) call.input.emplace_back(std::string(textArg(L, i, 16384)));
        else return 0;
    }
    ctx->invoke(call);
    if (call.table) {
        lua_createtable(L, int(call.rows.size()), 0);
        int i = 0;
        for (const auto& row : call.rows) {
            lua_createtable(L, 0, int(row.size()));
            for (auto& [key, value] : row) uintField(L, key.c_str(), value);
            lua_rawseti(L, -2, ++i);
        }
        return 1;
    }
    for (auto& value : call.output) {
        if (auto* text = std::get_if<std::string>(&value)) lua_pushlstring(L, text->data(), text->size());
        else lua_pushnumber(L, std::get<double>(value));
    }
    return int(call.output.size());
}

int invokeScriptCommand(lua_State* L)
{
    auto& call = *static_cast<ScriptInvocation*>(lua_touserdata(L, 1));
    lua_getref(L, instance(L).scriptCommand);
    lua_pushunsigned(L, call.opcode);
    pushCommandFields(L, call.fields, call.count);
    uintField(L, "saveGeneration", call.saveGeneration);
    if (call.reply && call.reply->invoke) {
        lua_pushnumber(L, instance(L).currentCommand);
        lua_pushcclosure(L, callGame, "command.call", 1);
        lua_setfield(L, -2, "call");
    }
    if (call.record) pushCommandFields(L, call.record->data(), call.record->size());
    lua_call(L, call.record ? 3 : 2, call.reply ? 2 : 1);
    const int value = call.reply ? -2 : -1;
    if (call.reply && call.reply->formArray) {
        if (!lua_istable(L, value)) return 0;
        const int size = lua_objlen(L, value);
        if (size > 16384) return 0;
        for (int i = 1; i <= size; ++i) {
            lua_rawgeti(L, value, i);
            if (lua_type(L,-1) == LUA_TNUMBER) call.reply->forms.emplace_back(integer(L,-1));
            else if (lua_istable(L,-1)) {
                auto& row = std::get<GameCall::Row>(call.reply->forms.emplace_back(GameCall::Row{}));
                lua_pushnil(L);
                while (lua_next(L,-2)) {
                    if (row.size() >= 16 || lua_type(L,-2) != LUA_TSTRING) return 0;
                    row[textArg(L,-2,63)] = integer(L,-1);
                    lua_pop(L,1);
                }
            } else return 0;
            lua_pop(L,1);
        }
    } else if (call.reply && call.reply->stringResult) {
        if (lua_type(L, value) != LUA_TSTRING) return 0;
        call.reply->text = textArg(L, value, 4096);
    } else {
        if (lua_type(L, value) != LUA_TNUMBER) return 0;
        call.result = lua_tonumber(L, value);
        if (!std::isfinite(call.result)) return 0;
    }
    if (call.reply && !lua_isnil(L, -1)) {
        if (!call.record || !lua_istable(L, -1)) return 0;
        lua_pushnil(L);
        while (lua_next(L, -2)) {
            if (lua_type(L, -2) != LUA_TSTRING || call.reply->edit.size() >= 16) return 0;
            const char* key = textArg(L, -2, 63);
            if (lua_type(L, -1) == LUA_TNUMBER) call.reply->edit[key] = integer(L, -1);
            else if (lua_type(L, -1) == LUA_TSTRING) call.reply->edit[key] = std::string(textArg(L, -1, 4096));
            else return 0;
            lua_pop(L, 1);
        }
    }
    call.handled = true;
    return 0;
}

int dispatch(lua_State* L)
{
    auto* event = static_cast<const VibEvent*>(lua_touserdata(L, 1));
    lua_getref(L, instance(L).callback);
    lua_createtable(L, 0, 4);
    const char* kind = event->kind == VIB_EVENT_NEW_GAME ? "newGame" :
                       event->kind == VIB_EVENT_GAME_LOADED ? "gameLoaded" : "healthDamage";
    lua_pushstring(L, kind);
    lua_setfield(L, -2, "kind");
    if (event->kind == VIB_EVENT_HEALTH_DAMAGE) {
        uintField(L, "actorId", event->actor_id);
        uintField(L, "attackerId", event->attacker_id);
        lua_pushnumber(L, event->damage);
        lua_setfield(L, -2, "damage");
    }
    lua_call(L, 1, 0);
    return 0;
}

template<class Call>
bool runWithBudget(Instance& s, std::chrono::milliseconds budget, Call call)
{
    // A host query can synchronously dispatch another calculation into this same VM.
    const auto previousDeadline = s.deadline;
    const auto previousLogs = s.logs;
    const bool previousTimeout = s.timedOut;
    s.logs = 0;
    s.timedOut = false;
    s.deadline = Clock::now() + budget;
    if (previousDeadline != Clock::time_point{} && previousDeadline < s.deadline) s.deadline = previousDeadline;
    const int status = call();
    const bool timedOut = s.timedOut || Clock::now() >= s.deadline;
    s.deadline = previousDeadline;
    s.logs = previousLogs;
    s.timedOut = previousTimeout;
    if (status == 0 && !timedOut) return true;
    size_t length = 0;
    const char* error = status && lua_type(s.vm, -1) == LUA_TSTRING ? lua_tolstring(s.vm, -1, &length) : nullptr;
    std::string message = timedOut ? "script execution deadline exceeded" :
                          error ? std::string(error, (std::min)(length, size_t{2048})) : "script error";
    s.host->log(s.host->context, message.c_str());
    return false;
}

bool run(Instance& s, lua_CFunction function, void* data, std::chrono::milliseconds budget)
{
    return runWithBudget(s, budget, [&] { return lua_cpcall(s.vm, function, data); });
}

void* VIB_MOD_CALL create(const VibHost* host, const char* resources)
{
    try {
        auto s = std::make_unique<Instance>();
        s->host = host;
        s->actions = static_cast<const VibActionsService*>(host->import_service(host->context, VIB_ACTIONS_SERVICE_ID, 1, 0, sizeof(VibActionsService)));
        s->magicActions = host->import_service(host->context, VIB_ACTIONS_SERVICE_ID, 1, 2, sizeof(VibActionsService)) != nullptr;
        s->records = static_cast<const VibRecordsService*>(host->import_service(host->context, VIB_RECORDS_SERVICE_ID, 1, 0, sizeof(VibRecordsService)));
        s->page = static_cast<const VibModPageService*>(host->import_service(host->context, VIB_MOD_PAGE_SERVICE_ID, 1, 0, sizeof(VibModPageService)));
        s->page12 = static_cast<const VibModPageService12*>(host->import_service(host->context, VIB_MOD_PAGE_SERVICE_ID, 1, 2, sizeof(VibModPageService12)));
        s->settings = static_cast<const VibSettingsService*>(host->import_service(host->context, VIB_SETTINGS_SERVICE_ID, 1, 0, sizeof(VibSettingsService)));
        s->settings12 = static_cast<const VibSettingsService12*>(host->import_service(host->context, VIB_SETTINGS_SERVICE_ID, 1, 2, sizeof(VibSettingsService12)));
        s->settings11 = static_cast<const VibSettingsService11*>(host->import_service(host->context, VIB_SETTINGS_SERVICE_ID, 1, 1, sizeof(VibSettingsService11)));
        s->gameplay = static_cast<const VibGameplayService*>(host->import_service(host->context, VIB_GAMEPLAY_SERVICE_ID, 1, 0, sizeof(VibGameplayService)));
        s->actors = static_cast<const VibActorService*>(host->import_service(host->context, VIB_ACTORS_SERVICE_ID, 1, 0, sizeof(VibActorService)));
        s->actorQueries = static_cast<const VibActorService11*>(host->import_service(host->context,
            VIB_ACTORS_SERVICE_ID, 1, 1, sizeof(VibActorService11)));
        s->activity = static_cast<const VibActivityService*>(host->import_service(host->context,
            VIB_ACTIVITY_SERVICE_ID, 1, 0, sizeof(VibActivityService)));
        s->details = static_cast<const VibActorDetailsService*>(host->import_service(host->context,
            VIB_ACTOR_DETAILS_SERVICE_ID, 1, 0, sizeof(VibActorDetailsService)));
        s->navigation = static_cast<const VibNavigationService*>(host->import_service(host->context,
            VIB_NAVIGATION_SERVICE_ID, 1, 0, sizeof(VibNavigationService)));
        s->navEdit = static_cast<const VibNavigationEditService*>(host->import_service(host->context,
            VIB_NAVIGATION_EDIT_SERVICE_ID, 1, 0, sizeof(VibNavigationEditService)));
        s->worldDraw = static_cast<const VibWorldDrawService*>(host->import_service(host->context,
            VIB_WORLD_DRAW_SERVICE_ID, 1, 0, sizeof(VibWorldDrawService)));
        s->effects = static_cast<const VibEffectsService*>(host->import_service(host->context,
            VIB_EFFECTS_SERVICE_ID, 1, 0, sizeof(VibEffectsService)));
        s->effects11 = static_cast<const VibEffectsService11*>(
            host->import_service(host->context, VIB_EFFECTS_SERVICE_ID, 1, 1, sizeof(VibEffectsService11)));
        s->particles = static_cast<const VibSceneParticlesService*>(host->import_service(host->context,
            VIB_SCENE_PARTICLES_SERVICE_ID, 1, 0, sizeof(VibSceneParticlesService)));
        s->particles11 = static_cast<const VibSceneParticlesService11*>(host->import_service(
            host->context, VIB_SCENE_PARTICLES_SERVICE_ID, 1, 1, sizeof(VibSceneParticlesService11)));
        s->overlay = static_cast<const VibOverlayService*>(host->import_service(host->context,
            VIB_OVERLAY_SERVICE_ID, 1, 0, sizeof(VibOverlayService)));
        s->shortcuts = static_cast<const VibShortcutService*>(host->import_service(host->context,
            VIB_SHORTCUTS_SERVICE_ID, 1, 0, sizeof(VibShortcutService)));
        s->shortcuts11 = static_cast<const VibShortcutService11*>(
            host->import_service(host->context, VIB_SHORTCUTS_SERVICE_ID, 1, 1, sizeof(VibShortcutService11)));
        s->worldMap = static_cast<const VibWorldMapService*>(
            host->import_service(host->context, VIB_WORLD_MAP_SERVICE_ID, 1, 0, sizeof(VibWorldMapService)));
        s->worldMap11 = static_cast<const VibWorldMapService11*>(
            host->import_service(host->context, VIB_WORLD_MAP_SERVICE_ID, 1, 1, sizeof(VibWorldMapService11)));
        s->worldMap12 = static_cast<const VibWorldMapService12*>(
            host->import_service(host->context, VIB_WORLD_MAP_SERVICE_ID, 1, 2, sizeof(VibWorldMapService12)));
        s->world = static_cast<const VibWorldService*>(host->import_service(host->context,
            VIB_WORLD_SERVICE_ID, 1, 0, sizeof(VibWorldService)));
        s->world11 = static_cast<const VibWorldService11*>(
            host->import_service(host->context, VIB_WORLD_SERVICE_ID, 1, 1, sizeof(VibWorldService11)));
        readSources(*s, fs::u8path(resources));
        s->vm = lua_newstate(allocate, s.get());
        if (!s->vm) throw std::runtime_error("could not allocate Luau VM");
        lua_callbacks(s->vm)->userdata = s.get();
        lua_callbacks(s->vm)->interrupt = interrupt;
        if (!run(*s, initialize, nullptr, std::chrono::seconds(2))) return nullptr;
        s->starting = false;
        for (auto& entry : s->modules) std::string().swap(entry.second.source);
        return s.release();
    } catch (const std::exception& e) {
        host->log(host->context, e.what());
        return nullptr;
    }
}

int VIB_MOD_CALL onEvent(void* context, const VibEvent* event)
{
    auto& s = *static_cast<Instance*>(context);
    if (!LuauHandles(context,*event)) return 1;
    return run(s, dispatch, const_cast<VibEvent*>(event), std::chrono::milliseconds(100));
}

void VIB_MOD_CALL destroy(void* context) { delete static_cast<Instance*>(context); }
}

bool LuauHandles(void* context, const VibEvent& event)
{
    return static_cast<Instance*>(context)->callback != LUA_NOREF &&
        (event.kind == VIB_EVENT_NEW_GAME || event.kind == VIB_EVENT_GAME_LOADED ||
         event.kind == VIB_EVENT_HEALTH_DAMAGE);
}

bool LuauHasFrame(void* context) { return static_cast<Instance*>(context)->frameCallback != LUA_NOREF; }

#include "EspReader.inl"

bool LuauHasScriptCommand(void* context) { return static_cast<Instance*>(context)->scriptCommand != LUA_NOREF; }

bool LuauScriptCommand(void* context, uint32_t opcode, const ScriptCommandField* fields, size_t count, uint32_t saveGeneration, double& result, CommandReply* reply, const std::vector<ScriptCommandField>* record)
{
    if (!context || count > 32 || (count && !fields)) return false;
    for (size_t i = 0; i < count; ++i) {
        const auto& f = fields[i];
        if (!f.name || !*f.name || std::strlen(f.name) > 63 || std::strcmp(f.name, "saveGeneration") == 0) return false;
        for (size_t j = 0; j < i; ++j)
            if (std::strcmp(fields[j].name, f.name) == 0) return false;
        if (f.type == ScriptCommandField::Type::Number) {
            if (!std::isfinite(f.number)) return false;
        } else if (f.type != ScriptCommandField::Type::Text || (f.text && std::strlen(f.text) > 16384)) return false;
    }
    auto& s = *static_cast<Instance*>(context);
    if (s.scriptCommand == LUA_NOREF) return false;
    ScriptInvocation call{opcode, fields, count, saveGeneration, reply, record};
    const int top = lua_gettop(s.vm);
    auto* previous = s.commandContext;
    double previousId = s.currentCommand;
    s.commandContext = reply;
    s.currentCommand = ++s.commandSequence;
    const bool ok = run(s, invokeScriptCommand, &call, std::chrono::milliseconds(100));
    lua_settop(s.vm, top);
    s.commandContext = previous;
    s.currentCommand = previousId;
    if (!ok || !call.handled) return false;
    result = call.result;
    return true;
}

bool LuauHasDisable(void* context) { return static_cast<Instance*>(context)->disableCallback != LUA_NOREF; }

CleanupResult LuauDisable(void* context, bool worldChanged)
{
    auto& s = *static_cast<Instance*>(context);
    const int top = lua_gettop(s.vm);
    const bool ok = runWithBudget(s, std::chrono::milliseconds(100), [&] {
        lua_getref(s.vm, s.disableCallback);
        lua_pushboolean(s.vm, worldChanged);
        return lua_pcall(s.vm, 1, 1, 0);
    });
    const bool retry = ok && lua_isboolean(s.vm, -1) && !lua_toboolean(s.vm, -1);
    lua_settop(s.vm, top);
    return !ok ? CleanupResult::Failed : retry ? CleanupResult::Retry : CleanupResult::Done;
}

bool LuauFrame(void* context)
{
    auto& s = *static_cast<Instance*>(context);
    return runWithBudget(s, std::chrono::milliseconds(100), [&] {
        lua_getref(s.vm, s.frameCallback);
        return lua_pcall(s.vm, 0, 0, 0);
    });
}

const VibRuntimeService* LuauRuntime()
{
    static const VibRuntimeService service{create, onEvent, destroy};
    return &service;
}
}
