// Borrowed ABI trees live only for one call. Bound both input and output before allocating.
struct ValueArena {
    std::deque<std::vector<VibLuauValue>> blocks;
    std::deque<std::string> strings;
    size_t nodes = 0, bytes = 0;
    VibLuauValue* allocate(size_t count) {
        if (!count || count > 256 - nodes) return nullptr;
        nodes += count;
        return blocks.emplace_back(count).data();
    }
    bool string(VibLuauValue& v, const char* data, size_t size) {
        if ((!data && size) || size > 65536 - bytes) return false;
        bytes += size;
        v = {VIB_LUAU_STRING, uint32_t(size), 0, strings.emplace_back(data ? data : "", size).data()};
        return true;
    }
};

bool readValue(lua_State* L, int index, VibLuauValue& v, ValueArena& arena, unsigned depth)
{
    switch (lua_type(L, index)) {
    case LUA_TNIL: return true;
    case LUA_TBOOLEAN: v = {VIB_LUAU_BOOL, 0, double(lua_toboolean(L, index))}; return true;
    case LUA_TNUMBER:
        v = {VIB_LUAU_NUMBER, 0, lua_tonumber(L, index)};
        return std::isfinite(v.number);
    case LUA_TSTRING: {
        size_t size;
        const char* data = lua_tolstring(L, index, &size);
        return arena.string(v, data, size);
    }
    case LUA_TTABLE: break;
    default: return false;
    }
    if (depth >= 8 || !lua_checkstack(L, 4)) return false;
    index = lua_absindex(L, index);
    unsigned count = 0, keys = 0;
    const int length = lua_objlen(L, index);
    lua_pushnil(L);
    while (lua_next(L, index)) {
        if (++count > 256) return false;
        if (lua_type(L, -2) == LUA_TSTRING) ++keys;
        else if (lua_type(L, -2) == LUA_TNUMBER) {
            double n = lua_tonumber(L, -2);
            if (!(n >= 1 && n <= length && std::floor(n) == n)) return false;
        } else return false;
        lua_pop(L, 1);
    }
    if ((keys && keys != count) || (!keys && int(count) != length)) return false;
    unsigned entries = count + keys;
    auto* items = arena.allocate(entries);
    if (entries && !items) return false;
    v = {uint32_t(keys ? VIB_LUAU_RECORD : VIB_LUAU_ARRAY), entries, 0, nullptr, items};
    if (keys) {
        unsigned i = 0;
        lua_pushnil(L);
        while (lua_next(L, index)) {
            if (!readValue(L, -2, items[i++], arena, depth + 1) ||
                !readValue(L, -1, items[i++], arena, depth + 1)) return false;
            lua_pop(L, 1);
        }
    } else {
        for (unsigned i = 0; i < count; ++i) {
            lua_rawgeti(L, index, i + 1);
            if (!readValue(L, -1, items[i], arena, depth + 1)) return false;
            lua_pop(L, 1);
        }
    }
    return true;
}

bool copyValue(const VibLuauValue& src, VibLuauValue& dst, ValueArena& arena, unsigned depth)
{
    dst = src;
    switch (src.kind) {
    case VIB_LUAU_NIL: return true;
    case VIB_LUAU_BOOL: return src.number == 0 || src.number == 1;
    case VIB_LUAU_NUMBER: return std::isfinite(src.number);
    case VIB_LUAU_STRING: return arena.string(dst, src.string, src.count);
    case VIB_LUAU_RECORD: if (src.count % 2) return false; break;
    case VIB_LUAU_ARRAY: break;
    default: return false;
    }
    if (depth >= 8) return false;
    auto* items = arena.allocate(src.count);
    if (src.count && (!src.items || !items)) return false;
    dst.items = items;
    for (unsigned i = 0; i < src.count; ++i) {
        if (src.kind == VIB_LUAU_RECORD && !(i % 2) && src.items[i].kind != VIB_LUAU_STRING) return false;
        if (!copyValue(src.items[i], items[i], arena, depth + 1)) return false;
    }
    return true;
}

struct FrameworkResults {
    ValueArena arena;
    std::vector<VibLuauValue> values;
    bool valid = true;
};

int VIB_MOD_CALL emitFrameworkResult(void* output, const VibLuauValue* value)
{
    auto& out = *static_cast<FrameworkResults*>(output);
    if (!out.valid) return 0;
    out.valid = value && out.values.size() < 16 && copyValue(*value, out.values.emplace_back(), out.arena, 0);
    return out.valid;
}

void pushValue(lua_State* L, const VibLuauValue& v)
{
    switch (v.kind) {
    case VIB_LUAU_NIL: lua_pushnil(L); break;
    case VIB_LUAU_NUMBER: lua_pushnumber(L, v.number); break;
    case VIB_LUAU_BOOL: lua_pushboolean(L, v.number != 0); break;
    case VIB_LUAU_STRING: lua_pushlstring(L, v.string, v.count); break;
    case VIB_LUAU_ARRAY:
        lua_createtable(L, v.count, 0);
        for (unsigned i = 0; i < v.count; ++i) { pushValue(L, v.items[i]); lua_rawseti(L, -2, i + 1); }
        break;
    case VIB_LUAU_RECORD:
        lua_createtable(L, 0, v.count / 2);
        for (unsigned i = 0; i < v.count; i += 2) {
            pushValue(L, v.items[i]); pushValue(L, v.items[i + 1]); lua_rawset(L, -3);
        }
    }
}

int callFramework(lua_State* L)
{
    const char* service = lua_tostring(L, lua_upvalueindex(1));
    auto* methods = ImportedMethods(instance(L).host->context, service, lua_tounsigned(L, lua_upvalueindex(2)));
    if (!methods) luaL_error(L, "framework unavailable: %s", service);
    auto it = methods->find(lua_tostring(L, lua_upvalueindex(3)));
    if (it == methods->end()) luaL_error(L, "framework method unavailable");
    int count = lua_gettop(L);
    if (count > 16) luaL_error(L, "too many framework arguments");
    ValueArena input;
    auto* args = input.allocate(count);
    for (int i = 0; i < count; ++i)
        if (!readValue(L, i + 1, args[i], input, 0)) luaL_error(L, "unsupported or oversized framework argument #%d", i + 1);
    FrameworkResults result;
    if (!it->second.call(it->second.user, args, count, emitFrameworkResult, &result) || !result.valid)
        luaL_error(L, "framework call failed: %s.%s", service, it->first.c_str());
    luaL_checkstack(L, 40, "framework results");
    for (const auto& v : result.values) pushValue(L, v);
    return int(result.values.size());
}

int requireFramework(lua_State* L, const std::string& service)
{
    uint32_t major = lua_isnoneornil(L, 2) ? 1 : integer(L, 2);
    auto* methods = ImportedMethods(instance(L).host->context, service.c_str(), major);
    if (!methods) luaL_error(L, "unknown host module or non-relative import: %s", service.c_str());
    const std::string cache = "framework:" + service + "@" + std::to_string(major);
    lua_getfield(L, LUA_REGISTRYINDEX, cache.c_str());
    if (!lua_isnil(L, -1)) return 1;
    lua_pop(L, 1);
    lua_createtable(L, 0, int(methods->size()));
    for (const auto& entry : *methods) {
        lua_pushlstring(L, service.data(), service.size());
        lua_pushunsigned(L, major);
        lua_pushlstring(L, entry.first.data(), entry.first.size());
        lua_pushcclosure(L, callFramework, "framework method", 3);
        lua_setfield(L, -2, entry.first.c_str());
    }
    lua_setreadonly(L, -1, true);
    lua_pushvalue(L, -1);
    lua_setfield(L, LUA_REGISTRYINDEX, cache.c_str());
    return 1;
}
