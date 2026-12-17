const char* const effectModes[] = {"replace", "append", "fallback", nullptr};
struct ScriptEffect { const char* slot; const VibEffectFrame* frame; };

int dispatchEffect(lua_State* L)
{
    const auto& call = *static_cast<ScriptEffect*>(lua_touserdata(L, 1));
    const auto& frame = *call.frame;
    auto& s = instance(L);
    lua_getref(L, s.effectRefs.at(call.slot));
    lua_createtable(L, 0, 7);
    lua_pushstring(L, call.slot); lua_setfield(L, -2, "slot");
    lua_pushvector(L, frame.anchor.x, frame.anchor.y, frame.anchor.z); lua_setfield(L, -2, "anchor");
    uintField(L, "worldId", frame.world_id);
    lua_pushnumber(L, frame.seconds); lua_setfield(L, -2, "dt");
    lua_pushnumber(L, frame.intensity); lua_setfield(L, -2, "intensity");
    lua_pushboolean(L, frame.restarted); lua_setfield(L, -2, "restarted");
    VibEffectPoint wind;
    if (s.effects11 && s.effects11->wind(s.host->context, &wind))
    {
        lua_pushvector(L, wind.x, wind.y, wind.z);
        lua_setfield(L, -2, "wind");
    }
    lua_call(L, 1, 0);
    return 0;
}

int VIB_MOD_CALL scriptEffect(void* user, const char* slot, const VibEffectFrame* frame)
{
    auto& s = *static_cast<Instance*>(user);
    ScriptEffect call{slot, frame};
    int top = lua_gettop(s.vm);
    bool ok = run(s, dispatchEffect, &call, std::chrono::milliseconds(100));
    lua_settop(s.vm, top);
    return ok;
}

int32_t effectPriority(lua_State* L)
{
    double n = luaL_checknumber(L, 2);
    if (!(n >= INT32_MIN && n <= INT32_MAX && n == std::floor(n))) luaL_argerror(L, 2, "expected int32 priority");
    return int32_t(n);
}
int addEffectHandler(lua_State* L)
{
    auto& s = instance(L);
    const char* slot = textArg(L, 1, 193);
    luaL_checktype(L, 4, LUA_TFUNCTION);
    bool ok = s.starting && s.effects->add(s.host->context, slot, effectPriority(L),
        luaL_checkoption(L, 3, nullptr, effectModes), scriptEffect, &s);
    if (ok) s.effectRefs.emplace(slot, lua_ref(L, 4));
    lua_pushboolean(L, ok);
    return 1;
}
int changeEffect(lua_State* L)
{
    auto& s = instance(L);
    lua_pushboolean(L, s.effects->configure(s.host->context, textArg(L, 1, 193), effectPriority(L),
                                           luaL_checkoption(L, 3, nullptr, effectModes)));
    return 1;
}
int winnerOfEffect(lua_State* L)
{
    auto& s = instance(L);
    lua_pushstring(L, s.effects->winner(s.host->context, textArg(L, 1, 193), lua_toboolean(L, 2)));
    return 1;
}
VibEffectPoint effectPoint(lua_State* L, int index)
{
    const auto* v = luaL_checkvector(L, index);
    return {v[0], v[1], v[2]};
}
int emitEffectSlot(lua_State* L)
{
    auto& s = instance(L);
    VibEffectFrame frame{effectPoint(L, 2), integer(L, 3), float(luaL_checknumber(L, 4)),
                         float(luaL_optnumber(L, 5, 1)), 0};
    lua_pushboolean(L, s.effects->emit(s.host->context, textArg(L, 1, 96), &frame));
    return 1;
}
int effectSprite(lua_State* L)
{
    auto& s = instance(L);
    VibSceneSprite sprite{effectPoint(L, 2), float(luaL_checknumber(L, 3)),
                          float(luaL_optnumber(L, 5, 1)), integer(L, 4),
                          float(luaL_optnumber(L, 6, 0)), float(luaL_optnumber(L, 7, 0)),
                          float(luaL_optnumber(L, 8, 1)), float(luaL_optnumber(L, 9, 1))};
    lua_pushboolean(L, s.particles->sprite(s.host->context, textArg(L, 1, 240), &sprite));
    return 1;
}
int effectCast(lua_State* L)
{
    auto& s = instance(L);
    VibEffectPoint hit;
    if (!s.particles->cast(s.host->context, effectPoint(L, 1), effectPoint(L, 2), &hit)) lua_pushnil(L);
    else lua_pushvector(L, hit.x, hit.y, hit.z);
    return 1;
}

int effectBlizzard(lua_State* L)
{
    auto& s = instance(L);
    luaL_checktype(L, 1, LUA_TTABLE);
    auto option = [L](const char* key) -> uint32_t {
        lua_getfield(L, 1, key);
        uint32_t value = integer(L, -1);
        lua_pop(L, 1);
        return value;
    };
    uint32_t thousands = option("particles");
    VibBlizzardSettings config{thousands <= 200 ? thousands * 1000u : 0u,
                               option("distance"),
                               option("simulation"),
                               option("collision"),
                               option("quality"),
                               option("budget"),
                               option("height"),
                               option("walltime"),
                               option("view"),
                               option("wind"),
                               option("gusts"),
                               option("density"),
                               option("powder")};
    lua_pushboolean(L, s.particles11->blizzard(s.host->context, &config));
    return 1;
}
