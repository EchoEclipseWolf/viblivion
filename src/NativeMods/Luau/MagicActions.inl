const char* const magicNames[] = {"BeforeMagicEffect", "OnMagicEffect", "AfterMagicEffect"};

const VibMagicEffectContext& currentMagic(lua_State* L)
{
    auto& s = instance(L);
    if (!s.currentMagic || lua_tonumber(L, lua_upvalueindex(1)) != s.currentMagicGeneration)
        luaL_error(L, "magic effect callback has ended");
    return *s.currentMagic;
}

void pushMetadata(lua_State* L, const VibMagicMetadata& data)
{
    lua_createtable(L,0,int(data.count));
    for (uint32_t i = 0; i < data.count && i < 8; ++i) uintField(L, data.entries[i].name, data.entries[i].value);
    lua_setreadonly(L,-1,true);
    lua_setfield(L,-2,"metadata");
}

void pushEffectInfo(lua_State* L, const VibMagicEffectInfo& e)
{
    lua_createtable(L, 0, 17);
    uintField(L, "effectId", e.effect_id);
    uintField(L, "spellId", e.spell_id);
    uintField(L, "spellType", e.spell_type);
    uintField(L, "enchantmentType", e.enchantment_type);
    uintField(L, "settingFlags", e.setting_flags);
    pushMetadata(L, e.metadata);
    uintField(L, "associatedItem", e.associated_item);
    uintField(L, "hostility", e.hostility);
    lua_pushboolean(L, e.extended); lua_setfield(L, -2, "extended");
    lua_pushboolean(L, e.worn); lua_setfield(L, -2, "worn");
    lua_pushboolean(L, e.has_duration); lua_setfield(L, -2, "hasDuration");
    lua_pushboolean(L, e.has_magnitude); lua_setfield(L, -2, "hasMagnitude");
    numberField(L, "magnitude", e.magnitude);
    numberField(L, "duration", e.duration);
    numberField(L, "elapsed", e.elapsed);
    numberField(L, "baseCost", e.base_cost);
    lua_setreadonly(L, -1, true);
}

int activeMagicEffects(lua_State* L)
{
    const auto& view = currentMagic(L);
    uint32_t count = 0;
    const auto* rows = view.active_effects(view.context, &count);
    lua_createtable(L, count, 0);
    for (uint32_t i = 0; i < count; ++i) {
        pushEffectInfo(L, rows[i]);
        lua_rawseti(L, -2, i + 1);
    }
    lua_setreadonly(L, -1, true);
    return 1;
}

int magicCost(lua_State* L)
{
    const auto& view = currentMagic(L);
    double base = luaL_checknumber(L, 1);
    if (!(base >= 0 && base <= (std::numeric_limits<float>::max)())) luaL_argerror(L, 1, "invalid base cost");
    int args[3];
    for (int i = 0; i < 3; ++i) {
        double n = luaL_checknumber(L, i + 2);
        if (!(n >= 0 && n <= INT32_MAX)) luaL_argerror(L, i + 2, "invalid cost input");
        args[i] = static_cast<int>(n);
    }
    lua_pushnumber(L, view.effect_cost(float(base), args[0], args[1], args[2], lua_toboolean(L, 5)));
    return 1;
}

int magicFloatSetting(lua_State* L)
{
    const auto& view = currentMagic(L);
    float value;
    if (view.float_setting(textArg(L, 1, 128), &value)) lua_pushnumber(L, value);
    else lua_pushnil(L);
    return 1;
}

void pushMagicContext(lua_State* L, const VibActionResult& result)
{
    auto& s = instance(L);
    pushEffectInfo(L, s.currentMagic->incoming);
    lua_setfield(L, -2, "effect");
    lua_pushboolean(L, result.handled); lua_setfield(L, -2, "handled");
    auto method = [&](const char* name, lua_CFunction fn) {
        lua_pushnumber(L, s.currentMagicGeneration);
        lua_pushcclosure(L, fn, name, 1);
        lua_setfield(L, -2, name);
    };
    method("activeEffects", activeMagicEffects);
    method("effectCost", magicCost);
    method("floatSetting", magicFloatSetting);
}

int queryGlobalValue(lua_State* L)
{
    auto& s = instance(L);
    if (!s.currentQuery || lua_tonumber(L, lua_upvalueindex(1)) != s.currentMagicGeneration)
        luaL_error(L, "magic property callback has ended");
    float value;
    if (s.currentQuery->global_value(integer(L, 1), &value)) lua_pushnumber(L, value);
    else lua_pushnil(L);
    return 1;
}

void pushMagicQuery(lua_State* L, const VibMagicQuery& q, int64_t value)
{
    static const char* const fields[] = {"beneficial", "factory", "scriptId", "actorValue",
                                         "modifierPart", "limitGroup", "limit"};
    textField(L, "property", fields[q.property]);
    numberField(L, "value", double(value));
    uintField(L, "settingFlags", q.setting_flags);
    pushMetadata(L, q.metadata);
    uintField(L, "associatedItem", q.associated_item);
    uintField(L, "itemActorValue", q.item_actor_value);
    if (q.has_script) uintField(L, "itemScriptId", q.script_id);
    lua_pushboolean(L, q.extended); lua_setfield(L, -2, "extended");
    lua_pushnumber(L, instance(L).currentMagicGeneration);
    lua_pushcclosure(L, queryGlobalValue, "globalValue", 1);
    lua_setfield(L, -2, "globalValue");
}

void readEffectResponse(lua_State* L, VibActionResult& result)
{
    lua_getfield(L, -1, "handled");
    if (!lua_isnil(L, -1)) {
        luaL_checktype(L, -1, LUA_TBOOLEAN);
        result.handled = lua_toboolean(L, -1);
    }
    lua_pop(L, 1);
    lua_getfield(L, -1, "edits");
    if (!lua_isnil(L, -1)) {
        luaL_checktype(L, -1, LUA_TTABLE);
        auto& s = instance(L);
        const int count = lua_objlen(L, -1);
        uint32_t available = 0;
        s.currentMagic->active_effects(s.currentMagic->context, &available);
        if (uint32_t(count) > available) luaL_error(L, "too many effect edits");
        s.effectEdits.clear();
        const char* const kinds[] = {"remove", "duration", "magnitude", nullptr};
        for (int i = 1; i <= count; ++i) {
            lua_rawgeti(L, -1, i);
            luaL_checktype(L, -1, LUA_TTABLE);
            lua_getfield(L, -1, "handle");
            auto handle = integer(L, -1);
            lua_pop(L, 1);
            lua_getfield(L, -1, "kind");
            auto kind = uint32_t(luaL_checkoption(L, -1, nullptr, kinds));
            lua_pop(L, 1);
            lua_getfield(L, -1, "value");
            double value = kind == VIB_REMOVE_EFFECT ? 0 : luaL_checknumber(L, -1);
            s.effectEdits.push_back({handle, kind, value});
            lua_pop(L, 2);
        }
        result.edit_count = uint32_t(count);
        result.edits = s.effectEdits.data();
    }
    lua_pop(L, 1);
}
