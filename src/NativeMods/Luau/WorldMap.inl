int mapFrame(lua_State* L)
{
    VibMapFrame f{};
    if (!instance(L).worldMap->frame(&f))
    {
        lua_pushnil(L);
        return 1;
    }
    lua_createtable(L, 0, 12);
    uintField(L, "frame", f.frame);
    uintField(L, "worldId", f.world_id);
    uintField(L, "parentId", f.parent_id);
    uintField(L, "mapId", f.map_id);
    numberField(L, "x", f.x);
    numberField(L, "y", f.y);
    numberField(L, "dt", f.seconds);
    uintField(L, "buttons", f.buttons);
    lua_pushboolean(L, f.paused);
    lua_setfield(L, -2, "paused");
    lua_pushboolean(L, f.gamepad);
    lua_setfield(L, -2, "gamepad");
    if (f.gamepad)
    {
        lua_pushstring(L, f.gamepad == VIB_MAP_PAD_TRIANGLE ? "L3" : "LS");
        lua_setfield(L, -2, "stickKey");
        lua_pushstring(L, f.gamepad == VIB_MAP_PAD_TRIANGLE ? "Triangle" : f.gamepad == VIB_MAP_PAD_X ? "X" : "Y");
        lua_setfield(L, -2, "faceKey");
    }
    return 1;
}

int mapPlaybackUI(lua_State* L)
{
    auto& s = instance(L);
    if (!s.worldMap11)
        return 0;
    VibMapPlayback state{};
    state.title = textArg(L, 1, 48);
    state.expanded = lua_toboolean(L, 2);
    state.playing = lua_toboolean(L, 3);
    state.position_ms = integer(L, 4);
    state.duration_ms = integer(L, 5);
    state.speed = float(luaL_checknumber(L, 6));
    float seek = 0;
    int action = s.worldMap11->playback(s.host->context, &state, &seek);
    static const char* names[] = {"", "toggle", "play", "slower", "faster", "seek"};
    if (action < VIB_MAP_TOGGLE || action > VIB_MAP_SEEK)
        return 0;
    lua_pushstring(L, names[action]);
    lua_pushnumber(L, seek);
    return 2;
}

int drawMap(lua_State* L)
{
    // Keep the buffer and all borrowed strings on the stack until submission.
    static_assert(sizeof(VibMapPoint) == 8, "map points must be packed");
    luaL_checktype(L, 1, LUA_TTABLE);
    VibMapLayer layer{};
    lua_rawgetfield(L, 1, "mapId");
    layer.map_id = integer(L, -1);
    lua_rawgetfield(L, 1, "points");
    size_t size;
    layer.points = static_cast<const VibMapPoint*>(luaL_checkbuffer(L, -1, &size));
    lua_rawgetfield(L, 1, "count");
    layer.count = integer(L, -1);
    if (layer.count > size / sizeof(VibMapPoint))
        luaL_error(L, "map point count exceeds buffer");
    lua_rawgetfield(L, 1, "color");
    layer.rgb = integer(L, -1);
    auto number = [L](const char* key, float fallback) {
        lua_rawgetfield(L, 1, key);
        float value = float(luaL_optnumber(L, -1, fallback));
        lua_pop(L, 1);
        return value;
    };
    layer.units = number("units", 1);
    layer.width = number("width", 2);
    layer.opacity = number("opacity", 1);
    layer.progress = number("progress", 1);
    lua_rawgetfield(L, 1, "padChords");
    layer.pad_chords = lua_toboolean(L, -1);
    lua_pop(L, 1);
    lua_rawgetfield(L, 1, "marker");
    if (!lua_isnil(L, -1))
    {
        const auto* marker = luaL_checkvector(L, -1);
        layer.marker = 1;
        layer.marker_x = marker[0];
        layer.marker_y = marker[1];
    }
    lua_rawgetfield(L, 1, "title");
    if (!lua_isnil(L, -1))
        layer.title = textArg(L, -1, 64);
    lua_rawgetfield(L, 1, "status");
    if (!lua_isnil(L, -1))
        layer.status = textArg(L, -1, 128);
    lua_rawgetfield(L, 1, "hints");
    VibMapHint hints[6]{};
    if (!lua_isnil(L, -1))
    {
        luaL_checktype(L, -1, LUA_TTABLE);
        const int index = lua_gettop(L);
        layer.hint_count = lua_objlen(L, index);
        if (layer.hint_count > 6)
            luaL_error(L, "expected up to six map hints");
        luaL_checkstack(L, 19, "map hints");
        for (unsigned i = 0; i < layer.hint_count; ++i)
        {
            lua_rawgeti(L, index, i + 1);
            luaL_checktype(L, -1, LUA_TTABLE);
            lua_rawgeti(L, -1, 1);
            hints[i].key = textArg(L, -1, 48);
            lua_rawgeti(L, -2, 2);
            hints[i].action = textArg(L, -1, 48);
        }
        layer.hints = hints;
    }
    auto& s = instance(L);
    lua_pushboolean(L, s.worldMap->draw(s.host->context, &layer));
    return 1;
}
