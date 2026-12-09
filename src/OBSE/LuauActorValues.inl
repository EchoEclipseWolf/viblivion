// Included after the OBSE modifier helpers in Commands_ActorValue.cpp.
namespace LuauActorValues {
namespace {
constexpr const char* package = "add-actor-values";
bool registered = false;
bool indexed = false;
std::map<UInt32, UInt32> staticTokens;

TESObjectMISC* Token(TESForm* form)
{
    if (!form || form->GetFormType() != MISC_ID || form->GetDeleted() ||
        !form->GetInitialized() || !form->GetFormID() || (form->GetFormFlags() & 0xc0) != 0xc0) return nullptr;
    return static_cast<TESObjectMISC*>(form);
}

UInt32 TokenCode(TESObjectMISC* token)
{
    UInt32 stored = static_cast<UInt32>(token->GetFormValue());
    return stored >= 0x800 ? token->GetFormID() : stored;
}

TESObjectMISC* FindToken(UInt32 code)
{
    UInt32 id = code;
    if (code < 0x800) {
        if (!indexed) {
#ifdef TES4_PTR64
            TESForm::ScopedAllFormsLock lock;
#endif
            for (NiTMapIterator pos = TESForm::allForms.GetFirstPos(); pos;) {
                TESForm* form = nullptr;
                unsigned int formID;
                TESForm::allForms.GetNext(pos, formID, form);
                if (auto* token = Token(form)) {
                    UInt32 stored = TokenCode(token);
                    if (stored < 0x800) {
                        auto& slot = staticTokens[stored];
                        if (!slot || formID > slot) slot = formID;
                    }
                }
            }
            indexed = true;
        }
        auto found = staticTokens.find(code);
        if (found == staticTokens.end()) return nullptr;
        id = found->second;
    }
    auto* token = Token(LookupFormByID(id));
    return token && TokenCode(token) == code ? token : nullptr;
}

std::string FormKey(UInt32 formID)
{
    if (!formID) return {};
    auto key = PluginFormID::Decode(formID);
    if (PluginFormID::IsCreated(formID)) return "@created:" + std::to_string(key.local);
    std::string file = GetNthModName(key.slot);
    if (file.empty()) return {};
    for (char& ch : file)
        if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
    return file + ":" + std::to_string(key.local);
}

double CalculatedAdd(Actor* actor, UInt32 code, TESObjectMISC* token)
{
    Script* script = token ? token->GetFormScript() : nullptr;
    if (!script || !PluginAPI::IsUserFunction(script)) return 0;
    // OBSE function headers encode the argument count in one byte.
    UInt8 types[256];
    if (UserFunctionManager::GetFunctionParamTypes(script, types) != 3 ||
        types[0] != Script::eVarType_Integer || types[1] != Script::eVarType_Integer ||
        types[2] != Script::eVarType_Float) return 0;

    // An event handler may query other values, including another scripted AV.
    // Break cycles by actor/value pair without suppressing unrelated nested reads.
    using Key = std::pair<UInt32, UInt32>;
    static thread_local std::vector<Key> active;
    Key key{actor->GetFormID(), code};
    if (std::find(active.begin(), active.end(), key) != active.end() || active.size() >= 30) return 0;
    active.push_back(key);
    struct Pop { std::vector<Key>& stack; ~Pop() { stack.pop_back(); } } pop{active};
    OBSEArrayVarInterface::Element value;
    // InternalFunctionCaller reads pointer-sized argument slots. The last slot
    // contains the bits of the original calculated additive factor (0.0f).
    if (PluginAPI::CallFunctionScript(script, actor, nullptr, &value, 3,
            reinterpret_cast<void*>(uintptr_t(code)), reinterpret_cast<void*>(uintptr_t(4)), static_cast<void*>(nullptr)) &&
        value.GetType() == OBSEArrayVarInterface::Element::kType_Numeric && std::isfinite(value.Number()))
        return value.Number();
    return 0;
}

bool Builtin(Actor* actor, UInt32 op, UInt32 code, const char* part, float amount, double& result)
{
    const auto av = static_cast<ActorValue::Index>(code);
    auto* base = actor->GetActorBase(false);
    if (op == CurrentC || op == CurrentF) result = actor->GetActorFloatValue(av);
    else if (op == BaseCalcC || op == BaseCalcF) result = actor->GetBaseActorFloatValue(av);
    else if (op == MaxC || op == MaxF)
        result = actor->GetBaseActorFloatValue(av) + (std::max)(0.f, GetAVModifier(actor, kAVModifier_Max, code));
    else {
        bool write = op == ModC || op == ModF || op == SetC || op == SetF;
        bool set = op == SetC || op == SetF;
        if (!_stricmp(part, "base")) {
            if (base) {
                if (write) actor->ModActorBaseValue(av, set ? amount - base->GetActorFloatValue(av) : amount);
                result = base->GetActorFloatValue(av);
            }
        } else if (!_stricmp(part, "calcadd") || !_stricmp(part, "calcmult")) {
            float add = 0, mult = 1;
            if (!write) {
                if (actor == pPlayer) actor->GetDerivedAttributeValues(av, add, mult);
                result = !_stricmp(part, "calcadd") ? add : mult;
            }
        } else {
            eAVModifier modifier = !_stricmp(part, "offset") ? kAVModifier_Offset : GetAVModifierForString(part);
            if (modifier == kAVModifier_Invalid) return true;
            if (write) {
                if (set) amount -= GetAVModifier(actor, modifier, code);
                if (modifier == kAVModifier_Max) actor->MagicModActorValue(av, amount, nullptr);
                if (modifier == kAVModifier_Offset) actor->ScriptModActorValue(av, amount, nullptr);
                if (modifier == kAVModifier_Damage) actor->GameModActorValue(av, amount, nullptr);
            }
            result = GetAVModifier(actor, modifier, code);
        }
    }
    return true;
}

bool Invoke(Actor* actor, UInt32 op, UInt32 code, TESObjectMISC* token, const char* part, float amount, double& result)
{
    result = 0;
    if (!registered || !NativeMods::HasScriptCommands(package) || !actor || !std::isfinite(amount)) return false;
    if (op == DumpC || op == DumpF) {
        double base = 0, maximum = 0, current = 0;
        Invoke(actor, BaseCalcC, code, token, "", 0, base);
        Invoke(actor, MaxC, code, token, "", 0, maximum);
        Invoke(actor, CurrentC, code, token, "", 0, current);
        Console_Print("AAV %08X on %08X: calculated base %g, maximum %g, current %g", code, actor->GetFormID(), base, maximum, current);
        return true;
    }
    if (code < kActorVal_OblivionMax) return Builtin(actor, op, code, part, amount, result);
    if (code == kActorVal_OblivionMax || code == kActorVal_NoActorValue_Proper) return false;
    if (!token) token = FindToken(code);
    if (code >= 0x800 && !token) return false;
    const std::string valueKey = code < 0x800 ? std::to_string(code) : FormKey(token->GetFormID());
    const std::string actorKey = FormKey(actor->GetFormID());
    TESActorBase* base = actor->GetActorBase(false);
    const std::string baseKey = base ? FormKey(base->GetFormID()) : "";
    if (valueKey.empty() || actorKey.empty()) return false;
    const bool calculate = op >= BaseCalcC || ((op == GetModC || op == GetModF) && !_stricmp(part, "calcadd"));
    NativeMods::ScriptCommandField fields[] = {
        {"actorId", double(actor->GetFormID())}, {"tokenId", double(token ? token->GetFormID() : 0)},
        {"valueId", double(code)}, {"actorKey", actorKey.c_str()}, {"actorBaseKey", baseKey.c_str()},
        {"valueKey", valueKey.c_str()}, {"modifier", part}, {"value", double(amount)},
        {"base", calculate ? CalculatedAdd(actor, code, token) : 0.0}
    };
    return NativeMods::InvokeScriptCommand(package, op, fields, std::size(fields), result);
}

template<Opcode op>
bool Command(COMMAND_ARGS)
{
    result = 0;
    if (!thisObj || !thisObj->IsActor()) return true;
    UInt32 code = 0;
    TESForm* form = nullptr;
    constexpr bool byForm = op == DumpF || (op >= GetModF && op <= SetF) || op == BaseCalcF || op == MaxF || op == CurrentF;
    char part[0x8000]{};
    float value = 0;
    // ExtractArgs reads only the declared parameter count from the argument list.
    if (!ExtractArgs(PASS_EXTRACT_ARGS, byForm ? static_cast<void*>(&form) : static_cast<void*>(&code), part, &value)) return true;
    auto* token = Token(form);
    if (byForm && !token) return true;
    Invoke(static_cast<Actor*>(thisObj), op, byForm ? TokenCode(token) : code, token, part, value, result);
    return true;
}

ParamInfo numeric[] = {{"avCode", kParamType_Integer, 0}, {"avMod", kParamType_String, 0}, {"value", kParamType_Float, 0}};
ParamInfo forms[] = {{"avToken", kParamType_InventoryObject, 0}, {"avMod", kParamType_String, 0}, {"value", kParamType_Float, 0}};
CommandInfo commands[] = {
    {"DumpActorValueC", "DumpAVc", DumpC, "", 1, 1, numeric, Command<DumpC>},
    {"DumpActorValueF", "DumpAVf", DumpF, "", 1, 1, forms, Command<DumpF>},
    {"GetActorValueModC", "GetAVModC", GetModC, "", 1, 2, numeric, Command<GetModC>},
    {"ModActorValueModC", "ModAVModC", ModC, "", 1, 3, numeric, Command<ModC>},
    {"SetActorValueModC", "SetAVModC", SetC, "", 1, 3, numeric, Command<SetC>},
    {"GetActorValueModF", "GetAVModF", GetModF, "", 1, 2, forms, Command<GetModF>},
    {"ModActorValueModF", "ModAVModF", ModF, "", 1, 3, forms, Command<ModF>},
    {"SetActorValueModF", "SetAVModF", SetF, "", 1, 3, forms, Command<SetF>},
    {"GetActorValueBaseCalcC", "GetAVBaseCalcC", BaseCalcC, "", 1, 1, numeric, Command<BaseCalcC>},
    {"GetActorValueBaseCalcF", "GetAVBaseCalcF", BaseCalcF, "", 1, 1, forms, Command<BaseCalcF>},
    {"GetActorValueMaxC", "GetAVMaxC", MaxC, "", 1, 1, numeric, Command<MaxC>},
    {"GetActorValueMaxF", "GetAVMaxF", MaxF, "", 1, 1, forms, Command<MaxF>},
    {"GetActorValueCurrentC", "GetAVCurrentC", CurrentC, "", 1, 1, numeric, Command<CurrentC>},
    {"GetActorValueCurrentF", "GetAVCurrentF", CurrentF, "", 1, 1, forms, Command<CurrentF>}
};
}

bool CanRegister()
{
    if (registered || !NativeMods::HasScriptCommands(package)) return false;
    for (const auto& cmd : commands) {
        auto* existing = g_scriptCommands.GetByOpcode(cmd.opcode);
        if (existing && existing->pFunctionName && *existing->pFunctionName && existing->pExecuteFunction != cmd.execute) return false;
        auto* named = g_scriptCommands.GetByName(cmd.longName);
        if (named && named != existing) return false;
        auto* alias = g_scriptCommands.GetByName(cmd.shortName);
        if (!alias || alias == existing) continue;
        if (!(cmd.opcode == GetModC && alias->pExecuteFunction == kCommandInfo_GetAVModC.execute) &&
            !(cmd.opcode == ModC && alias->pExecuteFunction == kCommandInfo_ModAVModC.execute) &&
            !(cmd.opcode == SetC && alias->pExecuteFunction == kCommandInfo_SetAVModC.execute)) return false;
    }
    return true;
}

void Register(const OBSEInterface& api)
{
    UInt32 cursor = g_scriptCommands.GetCurID();
    api.SetOpcodeBase(opcodeBase);
    for (auto& command : commands) api.RegisterCommand(&command);
    g_scriptCommands.SetCurID((std::max)(cursor, g_scriptCommands.GetCurID()));
    RegisterLegacy(api.GetPluginHandle());
    registered = true;
}

void ClearTokenIndex() { staticTokens.clear(); indexed = false; }
void Reset() { registered = false; ClearTokenIndex(); UnregisterLegacy(); }

bool Execute(Actor* actor, UInt32 opcode, UInt32 code, const char* modifier, float value, double& result)
{
    return Invoke(actor, opcode, code, nullptr, modifier, value, result);
}
}

namespace OBSEHooks {
bool ReadCustomActorValue(Actor* actor, UInt32 code, bool calculatedBase, double& value)
{
    bool ok = LuauActorValues::Execute(actor, calculatedBase ? LuauActorValues::BaseCalcC : LuauActorValues::CurrentC,
                                       code, "", 0, value);
    if (calculatedBase && ok) value = std::floor(value); // the stock GetBaseAV API returns an integer
    return ok;
}
}
