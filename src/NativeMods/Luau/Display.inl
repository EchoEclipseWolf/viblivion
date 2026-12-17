void numberField(lua_State* L, const char* key, double value)
{
    lua_pushnumber(L, value);
    lua_setfield(L, -2, key);
}

void textField(lua_State* L, const char* key, const char* value)
{
    lua_pushstring(L, value);
    lua_setfield(L, -2, key);
}

int sampleActivity(lua_State* L)
{
    VibActivitySample sample{};
    if (!instance(L).activity->sample(&sample)) {
        lua_pushnil(L);
        return 1;
    }
    // One immutable Luau copy per completed interval per subscribed VM.
    if (sample.sequence == instance(L).sampleSequence) {
        lua_getfield(L, LUA_REGISTRYINDEX, "activitySample");
        if (!lua_isnil(L, -1)) return 1;
        lua_pop(L, 1);
    }
    lua_createtable(L, 0, 2);
    numberField(L, "seconds", sample.seconds);
    lua_createtable(L, sample.count, 0);
    for (unsigned i = 0; i < sample.count; ++i) {
        const auto& row = sample.rows[i];
        lua_createtable(L, 0, 5);
        numberField(L, "kind", row.kind);
        numberField(L, "formId", row.form_id);
        numberField(L, "calls", double(row.calls));
        numberField(L, "selfNs", double(row.self_ns));
        textField(L, "name", row.name);
        lua_setreadonly(L, -1, true);
        lua_rawseti(L, -2, i + 1);
    }
    lua_setreadonly(L, -1, true);
    lua_setfield(L, -2, "rows");
    lua_setreadonly(L, -1, true);
    lua_pushvalue(L, -1);
    lua_setfield(L, LUA_REGISTRYINDEX, "activitySample");
    instance(L).sampleSequence = sample.sequence;
    return 1;
}

int inspectActor(lua_State* L)
{
    VibActorDetails details{};
    if (!instance(L).details->inspect(integer(L, 1), &details)) {
        lua_pushnil(L);
        return 1;
    }
    lua_createtable(L, 0, 8);
    textField(L, "name", details.actor.name);
    numberField(L, "level", details.level);
    numberField(L, "health", details.actor.health);
    numberField(L, "magicka", details.magicka);
    numberField(L, "fatigue", details.fatigue);
    const char* names[] = {"strength", "intelligence", "willpower",   "agility",
                           "speed",    "endurance",    "personality", "luck"};
    lua_createtable(L, 0, 8);
    for (unsigned i = 0; i < 8; ++i)
        numberField(L, names[i], details.attributes[i]);
    lua_setfield(L, -2, "attributes");
    numberField(L, "packageId", details.package_id);
    textField(L, "packageName", details.package_name);
    textField(L, "packageType", details.package_type);
    return 1;
}

int anchorActor(lua_State* L)
{
    float x, y, z;
    if (!instance(L).details->anchor(integer(L, 1), &x, &y, &z)) {
        lua_pushnil(L);
        return 1;
    }
    lua_pushnumber(L, x);
    lua_pushnumber(L, y);
    lua_pushnumber(L, z);
    return 3;
}

int projectPoint(lua_State* L)
{
    float x, y;
    if (!instance(L).overlay->project(luaL_checknumber(L, 1), luaL_checknumber(L, 2), luaL_checknumber(L, 3),
                                      &x, &y)) {
        lua_pushnil(L);
        return 1;
    }
    lua_pushnumber(L, x);
    lua_pushnumber(L, y);
    return 2;
}

int showPanel(lua_State* L)
{
    // panel(id, x, y, abovePoint, title, caption, {{label,value,fraction}, ...})
    VibPanelLine lines[32];
    auto id = integer(L, 1);
    float x = float(luaL_checknumber(L, 2)), y = float(luaL_checknumber(L, 3));
    luaL_checktype(L, 4, LUA_TBOOLEAN);
    const char* title = textArg(L, 5, 192);
    const char* caption = textArg(L, 6, 192);
    luaL_checktype(L, 7, LUA_TTABLE);
    unsigned count = lua_objlen(L, 7);
    if (count > 32) luaL_error(L, "expected up to 32 lines");
    for (unsigned i = 0; i < count; ++i) {
        lua_rawgeti(L, 7, i + 1);
        luaL_checktype(L, -1, LUA_TTABLE);
        lua_rawgeti(L, -1, 1);
        luaL_checktype(L, -1, LUA_TSTRING);
        lines[i].label = textArg(L, -1, 192);
        lua_pop(L, 1);
        lua_rawgeti(L, -1, 2);
        luaL_checktype(L, -1, LUA_TSTRING);
        lines[i].value = textArg(L, -1, 192);
        lua_pop(L, 1);
        lua_rawgeti(L, -1, 3);
        lines[i].fraction = float(luaL_optnumber(L, -1, -1));
        lua_pop(L, 2);
    }
    VibPanel panel{id, uint32_t(lua_toboolean(L, 4)), x, y, title, caption, count, lines};
    lua_pushboolean(L, instance(L).overlay->panel(instance(L).host->context, &panel));
    return 1;
}

int addShortcut(lua_State* L)
{
    auto& s = instance(L);
    lua_pushboolean(L, s.shortcuts->add(s.host->context, textArg(L, 1, 96), textArg(L, 2, 96), integer(L, 3)));
    return 1;
}

int shortcutPressed(lua_State* L)
{
    auto& s = instance(L);
    lua_pushboolean(L, s.shortcuts->pressed(s.host->context, textArg(L, 1, 96)));
    return 1;
}

int shortcutHeld(lua_State* L)
{
    auto& s = instance(L);
    lua_pushboolean(L, s.shortcuts11->held(s.host->context, textArg(L, 1, 96)));
    return 1;
}

int shortcutLabel(lua_State* L)
{
    auto& s = instance(L);
    lua_pushstring(L, s.shortcuts11->label(s.host->context, textArg(L, 1, 96)));
    return 1;
}

#include "WorldDraw.inl"
#include "WorldMap.inl"

void bindDisplay(lua_State* L)
{
    auto expose = [L](const char* id, const luaL_Reg* lib) {
        lua_newtable(L);
        luaL_register(L, nullptr, lib);
        lua_setreadonly(L, -1, true);
        lua_setfield(L, LUA_REGISTRYINDEX, id);
    };
    const luaL_Reg activity[] = {{"sample", sampleActivity}, {nullptr, nullptr}};
    const luaL_Reg details[] = {{"inspect", inspectActor}, {"anchor", anchorActor}, {nullptr, nullptr}};
    const luaL_Reg overlay[] = {{"project", projectPoint}, {"panel", showPanel}, {nullptr, nullptr}};
    auto& s = instance(L);
    const luaL_Reg inputs[] = {{"add", addShortcut},
                               {"pressed", shortcutPressed},
                               {s.shortcuts11 ? "held" : nullptr, shortcutHeld},
                               {"label", shortcutLabel},
                               {nullptr, nullptr}};
    const luaL_Reg map[] = {{"frame", mapFrame},         {"draw", drawMap},
                            {"playback", mapPlaybackUI}, {s.worldMap12 ? "snapshot" : nullptr, readMapIcons},
                            {"replay", replayMapIcons},  {nullptr, nullptr}};
    if (s.worldMap)
        expose(VIB_WORLD_MAP_SERVICE_ID, map);
    const luaL_Reg nav[] = {{"cells", pathCells}, {"read", pathRead}, {nullptr, nullptr}};
    const luaL_Reg edit[] = {{"setEdge", pathSetEdge}, {nullptr, nullptr}};
    const luaL_Reg draw[] = {{"group", drawGroup}, {"line", drawLine}, {"triangle", drawTriangle}, {nullptr, nullptr}};
    if (s.navigation) expose(VIB_NAVIGATION_SERVICE_ID, nav);
    if (s.navEdit) expose(VIB_NAVIGATION_EDIT_SERVICE_ID, edit);
    if (s.worldDraw) expose(VIB_WORLD_DRAW_SERVICE_ID, draw);
    const luaL_Reg effects[] = {{"register", addEffectHandler}, {"configure", changeEffect}, {"winner", winnerOfEffect},
                                 {"emit", emitEffectSlot}, {nullptr, nullptr}};
    const luaL_Reg particles[] = {{"sprite", effectSprite},
                                  {"cast", effectCast},
                                  {s.particles11 ? "blizzard" : nullptr, effectBlizzard},
                                  {nullptr, nullptr}};
    if (s.effects) expose(VIB_EFFECTS_SERVICE_ID, effects);
    if (s.particles) expose(VIB_SCENE_PARTICLES_SERVICE_ID, particles);
    if (s.activity) expose(VIB_ACTIVITY_SERVICE_ID, activity);
    if (s.details) expose(VIB_ACTOR_DETAILS_SERVICE_ID, details);
    if (s.overlay) expose(VIB_OVERLAY_SERVICE_ID, overlay);
    if (s.shortcuts) expose(VIB_SHORTCUTS_SERVICE_ID, inputs);
}
