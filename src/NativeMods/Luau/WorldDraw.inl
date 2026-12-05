int pathCells(lua_State* L)
{
    const VibPathCell* cells = nullptr;
    unsigned count = instance(L).navigation->cells(&cells);
    lua_createtable(L, count, 0);
    for (unsigned i=0; i<count; ++i) {
        lua_createtable(L, 0, 3);
        uintField(L, "id", cells[i].id);
        uintField(L, "gridId", cells[i].grid_id);
        uintField(L, "pointSlots", cells[i].point_slots);
        uintField(L, "revision", cells[i].revision);
        lua_rawseti(L, -2, i+1);
    }
    return 1;
}

template<class T> void pathPosition(lua_State* L, const T& row)
{
    lua_pushvector(L, row.x, row.y, row.z);
    lua_setfield(L, -2, "position");
}
int pathRead(lua_State* L)
{
    VibPathGraph graph{};
    if (!instance(L).navigation->read(integer(L, 1), &graph)) { lua_pushnil(L); return 1; }
    // A page includes its source points and their outgoing links with world-space endpoints.
    uint32_t first = lua_isnoneornil(L, 2) ? 1 : integer(L, 2);
    if (!first) luaL_argerror(L, 2, "expected a one-based point slot");
    uint32_t count = lua_isnoneornil(L, 3) ? UINT32_MAX : integer(L, 3);
    auto inPage = [first,count](uint32_t i) { return i >= first-1 && i-(first-1) < count; };
    lua_createtable(L, 0, 3);
    lua_createtable(L, (std::min)(count, graph.point_count), 0);
    for (unsigned i=0; i<graph.point_count; ++i) {
        const auto& p = graph.points[i];
        if (!inPage(p.index)) continue;
        lua_createtable(L, 0, 3);
        pathPosition(L, p);
        lua_pushboolean(L, p.flags & VIB_PATH_PREFERRED);
        lua_setfield(L, -2, "preferred");
        lua_pushboolean(L, p.flags & VIB_PATH_DISABLED);
        lua_setfield(L, -2, "disabled");
        lua_rawseti(L, -2, p.index+1);
    }
    lua_setfield(L, -2, "points");
    lua_createtable(L, count < graph.point_count ? 0 : graph.edge_count, 0);
    unsigned row = 0;
    for (unsigned i=0; i<graph.edge_count; ++i) {
        const auto& e = graph.edges[i];
        if (!inPage(e.from)) continue;
        lua_createtable(L, 0, 4);
        uintField(L, "from", e.from+1);
        uintField(L, "to", e.to+1);
        uintField(L, "toCell", e.to_cell);
        pathPosition(L, e);
        lua_rawseti(L, -2, ++row);
    }
    lua_setfield(L, -2, "edges");
    lua_createtable(L, count < graph.point_count ? 0 : graph.reference_count, 0);
    row = 0;
    for (unsigned i=0; i<graph.reference_count; ++i) {
        const auto& r = graph.references[i];
        if (!inPage(r.point)) continue;
        lua_createtable(L, 0, 3);
        uintField(L, "point", r.point+1);
        uintField(L, "id", r.ref_id);
        pathPosition(L, r);
        lua_rawseti(L, -2, ++row);
    }
    lua_setfield(L, -2, "references");
    return 1;
}
int pathSetEdge(lua_State* L)
{
    auto from = integer(L, 2), to = integer(L, 4);
    luaL_checktype(L, 5, LUA_TBOOLEAN);
    lua_pushboolean(L, from && to && instance(L).navEdit->set_edge(integer(L,1), from-1,
                    integer(L,3), to-1, lua_toboolean(L,5)));
    return 1;
}
int drawGroup(lua_State* L)
{
    auto& s = instance(L);
    double key = luaL_checknumber(L, 1);
    if (!(key >= 0 && key <= 9007199254740991.0 && key == std::floor(key)))
        luaL_argerror(L, 1, "expected a nonnegative exact integer key");
    bool build = !lua_isnoneornil(L, 3);
    if (build) luaL_checktype(L, 3, LUA_TFUNCTION);
    int state = s.worldDraw->begin(s.host->context, uint64_t(key), integer(L, 2));
    if (state == 2 && !build) {
        s.worldDraw->cancel(s.host->context);
        state = 0;
    }
    if (state == 2) {
        lua_pushvalue(L,3);
        if (lua_pcall(L, 0, 0, 0) != LUA_OK) {
            s.worldDraw->cancel(s.host->context);
            lua_error(L);
        }
        state = s.worldDraw->finish(s.host->context);
    }
    lua_pushboolean(L, state != 0);
    return 1;
}
int drawPrimitive(lua_State* L, unsigned count)
{
    auto& s = instance(L);
    auto color = integer(L, count+1);
    VibDrawVertex vertices[3];
    for (unsigned i=0; i<count; ++i) {
        const auto* p = luaL_checkvector(L, i+1);
        vertices[i] = {p[0], p[1], p[2], color};
    }
    if (!s.worldDraw->append(s.host->context, count == 2 ? VIB_LINES : VIB_TRIANGLES, vertices, count))
        luaL_error(L, "invalid world primitive or group vertex limit exceeded");
    return 0;
}
int drawLine(lua_State* L) { return drawPrimitive(L, 2); }
int drawTriangle(lua_State* L) { return drawPrimitive(L, 3); }
