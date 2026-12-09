int addPageRow(lua_State* L)
{
    auto& s = instance(L);
    const char* key = textArg(L, 1, 96);
    unsigned kind = lua_tounsigned(L, lua_upvalueindex(1));
    const char* label = kind == VIB_PAGE_OPTION || kind == VIB_PAGE_STATUS ? "" : textArg(L, 2, 96);
    const char* text = "";
    double fraction = 0;
    if (kind == VIB_PAGE_STATUS) text = textArg(L, 2, 1024);
    if (kind == VIB_PAGE_TEXT && !lua_isnoneornil(L, 3)) text = textArg(L, 3, 128);
    if (kind == VIB_PAGE_PROGRESS) fraction = luaL_optnumber(L, 3, 0);
    lua_pushboolean(L, s.page->add(s.host->context, key, kind, label, text, fraction));
    return 1;
}

int updatePage(lua_State* L)
{
    auto& s = instance(L);
    lua_pushboolean(L, s.page->update(s.host->context, textArg(L, 1, 96), textArg(L, 2, 1024), luaL_optnumber(L, 3, 0)));
    return 1;
}

int pagePressed(lua_State* L)
{
    auto& s = instance(L);
    lua_pushboolean(L, s.page->pressed(s.host->context, textArg(L, 1, 96)));
    return 1;
}

int pageText(lua_State* L)
{
    auto& s = instance(L);
    lua_pushstring(L, s.page->text(s.host->context, textArg(L, 1, 96)));
    return 1;
}

int pageSlider(lua_State* L)
{
    auto& s = instance(L);
    lua_pushboolean(L, s.page12->control(s.host->context, textArg(L, 1, 96), nullptr, 0));
    return 1;
}

int pageSegments(lua_State* L)
{
    auto& s = instance(L);
    const char* key = textArg(L, 1, 96);
    luaL_checktype(L, 2, LUA_TTABLE);
    const int count = lua_objlen(L, 2);
    if (count < 2 || count > 8) luaL_argerror(L, 2, "expected 2 to 8 segment labels");
    const char* labels[8];
    for (int i = 0; i < count; ++i) {
        lua_rawgeti(L, 2, i + 1);
        labels[i] = textArg(L, -1, 64);
    }
    lua_pushboolean(L, s.page12->control(s.host->context, key, labels, count));
    return 1;
}

void bindModPage(lua_State* L)
{
    const luaL_Reg methods[] = {{"update", updatePage}, {"pressed", pagePressed}, {"getText", pageText}, {nullptr, nullptr}};
    const char* names[] = {"option", "section", "status", "progress", "button", "textField"};
    lua_newtable(L);
    luaL_register(L, nullptr, methods);
    if (instance(L).page12) {
        const luaL_Reg controls[] = {{"slider", pageSlider}, {"segments", pageSegments}, {nullptr, nullptr}};
        luaL_register(L, nullptr, controls);
    }
    for (unsigned i = 0; i < sizeof(names) / sizeof(*names); ++i) {
        lua_pushunsigned(L, i);
        lua_pushcclosure(L, addPageRow, names[i], 1);
        lua_setfield(L, -2, names[i]);
    }
    lua_setreadonly(L, -1, true);
    lua_setfield(L, LUA_REGISTRYINDEX, VIB_MOD_PAGE_SERVICE_ID);
}
