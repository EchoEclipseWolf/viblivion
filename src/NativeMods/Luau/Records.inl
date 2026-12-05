const char* const recordFields[] = {"weight", "value", "weaponDamage", "spellCost", nullptr};

int listRecords(lua_State* L)
{
    auto& s = instance(L);
    const char* t = textArg(L, 1, 4);
    if (std::strlen(t) != 4) luaL_error(L, "expected a four-letter record type");
    const uint32_t* ids;
    unsigned count = s.records->list(s.host->context, VIB_RECORD(t[0], t[1], t[2], t[3]), &ids);
    lua_createtable(L, count, 0);
    for (unsigned i = 0; i < count; ++i) { lua_pushunsigned(L, ids[i]); lua_rawseti(L, -2, i + 1); }
    return 1;
}

int readRecord(lua_State* L)
{
    auto& s = instance(L);
    VibRecord record{};
    if (!s.records->read(s.host->context, integer(L, 1), &record)) { lua_pushnil(L); return 1; }
    lua_newtable(L);
    uintField(L, "id", record.id);
    char type[4];
    for (int i = 0; i < 4; ++i) type[i] = char(record.type >> (i * 8));
    lua_pushlstring(L, type, 4); lua_setfield(L, -2, "type");
    for (unsigned i = 0; i < VIB_RECORD_FIELD_COUNT; ++i)
        if (record.fields & (1u << i)) numberField(L, recordFields[i], record.values[i]);
    return 1;
}

int editRecord(lua_State* L)
{
    auto& s = instance(L);
    auto id = integer(L, 1);
    auto field = luaL_checkoption(L, 2, nullptr, recordFields);
    int ok = lua_toboolean(L, lua_upvalueindex(1)) ? s.records->clear(s.host->context, id, field) :
        s.records->set(s.host->context, id, field, luaL_checknumber(L, 3));
    lua_pushboolean(L, ok);
    return 1;
}

void bindRecords(lua_State* L)
{
    lua_newtable(L);
    lua_pushcfunction(L, listRecords, "list"); lua_setfield(L, -2, "list");
    lua_pushcfunction(L, readRecord, "read"); lua_setfield(L, -2, "read");
    for (bool clear : {false, true}) {
        const char* name = clear ? "clear" : "set";
        lua_pushboolean(L, clear); lua_pushcclosure(L, editRecord, name, 1); lua_setfield(L, -2, name);
    }
    lua_setreadonly(L, -1, true);
    lua_setfield(L, LUA_REGISTRYINDEX, VIB_RECORDS_SERVICE_ID);
}
