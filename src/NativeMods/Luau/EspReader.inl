namespace {
int openEspReader(lua_State* L)
{
    const char* module = static_cast<const char*>(lua_touserdata(L, 1));
    luaL_openlibs(L);
    for (const char* name : {"os","debug","getfenv","setfenv","collectgarbage","newproxy","print","coroutine"}) {
        lua_pushnil(L);
        lua_setglobal(L, name);
    }
    lua_pushcfunction(L, log, "log");
    lua_setglobal(L, "log");
    luaL_sandbox(L);
    pushModule(L, module);
    luaL_checktype(L, -1, LUA_TFUNCTION);
    instance(L).callback = lua_ref(L, -1);
    return 0;
}

uint32_t espUInt(lua_State* L, const char* key, bool required = false)
{
    lua_rawgetfield(L, -1, key);
    const uint32_t value = !required && lua_isnil(L, -1) ? 0 : integer(L, -1);
    lua_pop(L, 1);
    return value;
}

bool espText(lua_State* L, const char* key, std::string& value)
{
    lua_rawgetfield(L, -1, key);
    const bool present = !lua_isnil(L, -1);
    if (present) value = textArg(L, -1, 4096);
    lua_pop(L, 1);
    return present;
}

bool espBool(lua_State* L, const char* key)
{
    lua_rawgetfield(L, -1, key);
    if (!lua_isnil(L, -1)) luaL_checktype(L, -1, LUA_TBOOLEAN);
    bool result = lua_toboolean(L, -1);
    lua_pop(L, 1);
    return result;
}

int espResolveForm(lua_State* L)
{
    auto& s = instance(L);
    if (!s.reading || !s.reading->resolveForm || lua_tonumber(L, lua_upvalueindex(1)) != s.recordGeneration)
        luaL_error(L, "ESP record callback has ended");
    lua_pushunsigned(L, s.reading->resolveForm(s.reading->file, integer(L, 1)));
    return 1;
}

void readEspEffects(lua_State* L, const EspRecord& input, EspEdits& edits)
{
    luaL_checktype(L, -1, LUA_TTABLE);
    const int count = lua_objlen(L, -1);
    if (size_t(count) > input.chunks.size()) luaL_error(L, "too many effect entries");
    uint32_t previous = 0;
    for (int i = 1; i <= count; ++i) {
        lua_rawgeti(L, -1, i);
        luaL_checktype(L, -1, LUA_TTABLE);
        auto first = espUInt(L, "first", true), last = espUInt(L, "last", true);
        if (first <= previous || last < first || last > input.chunks.size()) luaL_error(L, "invalid effect chunk span");
        previous = last;
        auto& e = edits.effects[input.chunks[first - 1].offset];
        e.lastOffset = input.chunks[last - 1].offset;
        e.chunkCount = last - first + 1;
        e.code = espUInt(L, "code");
        e.magnitude = espUInt(L, "magnitude");
        e.area = espUInt(L, "area");
        e.duration = espUInt(L, "duration");
        e.range = espUInt(L, "range");
        if (e.range > 2) luaL_error(L, "invalid magic effect range");
        e.actorValue = espUInt(L, "actorValue");
        e.scriptData = espBool(L, "scriptData");
        e.scriptName = espBool(L, "scriptName");
        lua_rawgetfield(L, -1, "properties");
        if (!lua_isnil(L, -1)) {
            luaL_checktype(L, -1, LUA_TTABLE);
            e.hasProperties = true;
            auto& p = e.properties;
            p.hostile = espBool(L,"hostile");
            p.beneficial = espBool(L,"beneficial");
            lua_rawgetfield(L,-1,"overrides");
            if (!lua_isnil(L,-1)) {
                luaL_checktype(L,-1,LUA_TTABLE);
                for (const auto& [name, bit] : std::initializer_list<std::pair<const char*, MagicField>>{
                    {"hostile", Hostile}, {"beneficial", Beneficial}, {"script", ScriptID}, {"school", School},
                    {"name", Name}, {"visual", Visual}, {"cost", Cost}, {"resistance", Resist}, {"icon", Icon}})
                    if (espBool(L,name)) p.mask |= bit;
            }
            lua_pop(L,1);
            p.script = espUInt(L,"script"); p.school = espUInt(L,"school");
            p.visual = espUInt(L,"visual"); p.resist = espUInt(L,"resistance");
            lua_rawgetfield(L,-1,"cost");
            p.cost = lua_isnil(L,-1) ? 0.f : float(luaL_checknumber(L,-1));
            if (!std::isfinite(p.cost)) luaL_error(L, "invalid effect cost");
            lua_pop(L,1);
            espText(L,"name",p.name);
            espText(L,"icon",p.icon);
        }
        lua_pop(L, 2);
    }
}

int invokeEspReader(lua_State* L)
{
    auto& s = instance(L);
    const auto& input = *s.reading;
    auto& out = *static_cast<EspEdits*>(lua_touserdata(L, 1));
    lua_getref(L, s.callback);
    lua_createtable(L, 0, 7);
    if (input.event) {
        lua_pushstring(L, input.event); lua_setfield(L,-2,"event");
        lua_pushstring(L, input.filename); lua_setfield(L,-2,"name");
        lua_pushstring(L, input.description ? input.description : ""); lua_setfield(L,-2,"description");
        uintField(L,"functionId",input.function);
        uintField(L,"argument",input.argument);
        uintField(L,"value",input.value);
        if (auto* m = input.placement) {
            lua_pushstring(L,m->world); lua_setfield(L,-2,"world");
            lua_pushstring(L,m->model); lua_setfield(L,-2,"model");
            numberField(L,"cellX",m->x); numberField(L,"cellY",m->y);
            uintField(L,"count",m->count);
            numberField(L,"x",m->position[0]); numberField(L,"y",m->position[1]); numberField(L,"z",m->position[2]);
            numberField(L,"rx",m->rotation[0]); numberField(L,"ry",m->rotation[1]); numberField(L,"rz",m->rotation[2]);
            numberField(L,"scale",m->scale);
        }
        lua_call(L,1,1);
        if (lua_isnil(L,-1)) return 0;
        luaL_checktype(L,-1,LUA_TTABLE);
        out.formReference = espBool(L,"formReference");
        espText(L,"alias",out.alias);
        out.acceptModel = espBool(L,"acceptModel");
        auto slot = espUInt(L,"assetSlot");
        if (slot > 0 && slot < 255) out.assetSlot = slot;
        if (espBool(L,"compilerErrors")) out.diagnostics |= DiagnosticSupport::Errors;
        if (espBool(L,"compilerWarnings")) out.diagnostics |= DiagnosticSupport::Warnings;
        return 0;
    }
    lua_pushlstring(L, reinterpret_cast<const char*>(&input.type), 4); lua_setfield(L, -2, "type");
    lua_pushstring(L, input.filename); lua_setfield(L, -2, "filename");
    uintField(L,"formId",input.formId);
    uintField(L,"slot",input.slot);
    lua_pushnumber(L,s.recordGeneration);
    lua_pushcclosure(L,espResolveForm,"resolveForm",1); lua_setfield(L,-2,"resolveForm");
    lua_createtable(L, int(input.masters.size()), 0);
    for (size_t i = 0; i < input.masters.size(); ++i) {
        lua_pushunsigned(L, input.masters[i]); lua_rawseti(L,-2,int(i + 1));
    }
    lua_setfield(L,-2,"masters");
    lua_createtable(L, int(input.chunks.size()), 0);
    for (size_t i = 0; i < input.chunks.size(); ++i) {
        const auto& c = input.chunks[i];
        lua_createtable(L, 0, 2);
        lua_pushlstring(L, reinterpret_cast<const char*>(&c.tag), 4); lua_setfield(L,-2,"tag");
        auto* bytes = lua_newbuffer(L, c.bytes.size());
        if (!c.bytes.empty()) std::memcpy(bytes, c.bytes.data(), c.bytes.size());
        lua_setfield(L,-2,"data"); lua_rawseti(L,-2,int(i + 1));
    }
    lua_setfield(L,-2,"chunks");
    lua_call(L,1,1);
    if (lua_isnil(L,-1)) return 0;
    luaL_checktype(L,-1,LUA_TTABLE);
    lua_rawgetfield(L,-1,"skill");
    if (!lua_isnil(L,-1)) {
        luaL_checktype(L,-1,LUA_TTABLE);
        auto& skill = out.skill;
        skill.first = espUInt(L,"first",true);
        skill.last = espUInt(L,"last",true);
        skill.key = espUInt(L,"key");
        skill.aliasForm = espUInt(L,"aliasForm");
        skill.nameForm = espUInt(L,"nameForm");
        espText(L,"name",skill.name);
        if (!skill.first || skill.first > skill.last || skill.last >= UINT8_MAX ||
            skill.aliasForm == UINT32_MAX || skill.nameForm == UINT32_MAX)
            luaL_error(L,"invalid skill binding");
    }
    lua_pop(L,1);
    lua_rawgetfield(L,-1,"magicSetting");
    if (!lua_isnil(L,-1)) {
        luaL_checktype(L,-1,LUA_TTABLE);
        auto& d = out.setting;
        d.code = espUInt(L,"code",true);
        if (!d.code || d.code == UINT32_MAX) luaL_error(L,"invalid magic setting code");
        lua_rawgetfield(L,-1,"metadata");
        if (!lua_isnil(L,-1)) {
            luaL_checktype(L,-1,LUA_TTABLE);
            lua_pushnil(L);
            while (lua_next(L,-2)) {
                if (d.properties.metadata.size() >= 8 || lua_type(L,-2) != LUA_TSTRING)
                    luaL_error(L,"invalid setting metadata");
                auto* name = textArg(L,-2,31);
                if (!*name) luaL_error(L,"empty setting metadata key");
                d.properties.metadata[name] = integer(L,-1);
                lua_pop(L,1);
            }
        }
        lua_pop(L,1);
        auto optionalField = [&](const char* key, uint32_t& field) {
            lua_rawgetfield(L,-1,key);
            const bool present = !lua_isnil(L,-1);
            if (present) field = integer(L,-1);
            lua_pop(L,1);
            return present;
        };
        d.hasFlags = optionalField("flags", d.flags);
        d.properties.resolvedAssociated = optionalField("associatedItem", d.associated);
        d.hasResistance = optionalField("resistance", d.resistance);
        lua_rawgetfield(L,-1,"beneficial");
        d.properties.hasBeneficial = !lua_isnil(L,-1);
        lua_pop(L,1);
        d.properties.beneficial = espBool(L,"beneficial");
        d.hasEditorId = espText(L,"editorId",d.editorId);
    }
    lua_pop(L,1);
    lua_rawgetfield(L,-1,"effectCodes");
    if (!lua_isnil(L,-1)) {
        luaL_checktype(L,-1,LUA_TTABLE);
        lua_pushnil(L);
        while (lua_next(L,-2)) {
            if (out.effectCodes.size() >= 65536) luaL_error(L,"too many effect codes");
            out.effectCodes[integer(L,-2)] = integer(L,-1);
            lua_pop(L,1);
        }
    }
    lua_pop(L,1);
    lua_rawgetfield(L,-1,"effects");
    if (!lua_isnil(L,-1)) readEspEffects(L,input,out);
    return 0;
}
}

void* CreateEspReader(const VibHost* host, const char* resources, const char* module)
{
    try {
        auto s = std::make_unique<Instance>();
        s->host = host;
        readSources(*s, fs::u8path(resources));
        s->vm = lua_newstate(allocate, s.get());
        if (!s->vm) throw std::runtime_error("could not allocate ESP reader");
        lua_callbacks(s->vm)->userdata = s.get();
        lua_callbacks(s->vm)->interrupt = interrupt;
        if (!run(*s,openEspReader,const_cast<char*>(module),std::chrono::seconds(2))) return nullptr;
        s->modules.clear();
        return s.release();
    } catch (const std::exception& e) { host->log(host->context,e.what()); return nullptr; }
}
void DestroyEspReader(void* reader) { delete static_cast<Instance*>(reader); }
bool RunEspReader(void* reader, const EspRecord& input, EspEdits& edits)
{
    auto& s = *static_cast<Instance*>(reader);
    const int top = lua_gettop(s.vm);
    s.reading = &input;
    ++s.recordGeneration;
    const bool ok = run(s,invokeEspReader,&edits,std::chrono::milliseconds(100));
    s.reading = nullptr;
    lua_settop(s.vm,top);
    return ok;
}
