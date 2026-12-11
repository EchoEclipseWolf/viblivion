// The bytecode runner passes the registered parameter table to execute().
// Its address identifies the command, including commands with zero parameters.
struct CommandBinding {
    const std::string* package;
    const NativeMods::CommandPlugin* provider;
    NativeMods::DeclaredCommand* command;
    ParamInfo parameters[28]{};
    CommandInfo info{};
};
struct DeclaredProvider {
    NativeMods::CommandPlugin declaration;
    std::deque<CommandBinding> bindings;
};
std::list<DeclaredProvider> declaredProviders;
std::map<const ParamInfo*, const CommandBinding*> commandBindings;

std::map<std::string, const CommandBinding*> providerHooks;

void GameCommand(NativeMods::GameCall& call)
{
    if (call.name.compare(0, 8, "ui.event") == 0) MenuEventOperations::Invoke(call);
    else if (call.name.compare(0, 3, "ui.") == 0) MenuOperations::Invoke(call);
    else if (call.name.compare(0, 6, "quest.") == 0) QuestOperations::Invoke(call);
    else if (call.name.compare(0, 6, "skill.") == 0) PortableSkills::Invoke(call);
    else ActorValueOperations::Invoke(call);
}

bool ExecuteDeclaredCommand(COMMAND_ARGS)
{
    using NativeMods::CommandArg;
    result = 0;
    const auto found = commandBindings.find(paramInfo);
    if (found == commandBindings.end()) return true;
    const auto& binding = *found->second;
    const auto& cmd = *binding.command;
    struct Argument {
        UInt32 integer{};
        float decimal{};
        TESForm* form{};
        std::vector<char> text;
    } values[8];
    constexpr size_t textCapacity = kMaxMessageLength + 1;
    void* outputs[8]{};
    for (size_t i = 0; i < cmd.args.size(); ++i) {
        auto& v = values[i];
        v.integer = cmd.defaults[i];
        v.decimal = float(cmd.defaults[i]);
        switch (cmd.args[i].second) {
        case CommandArg::Format: case CommandArg::Text: v.text.resize(textCapacity); outputs[i] = v.text.data(); break;
        case CommandArg::NPC: case CommandArg::InventoryObject: case CommandArg::MagicItem: outputs[i] = &v.form; break;
        case CommandArg::Float: outputs[i] = &v.decimal; break;
        default: outputs[i] = &v.integer;
        }
    }
    if (cmd.reference && !thisObj) return true;
    if (!cmd.args.empty() && cmd.args.front().second == CommandArg::Format) {
        if (!ExtractFormatStringArgs(0, values[0].text.data(), paramInfo, arg1, opcodeOffset, scriptObj, eventList,
            binding.info.numParams - cmd.ignored, outputs[1], outputs[2], outputs[3], outputs[4], outputs[5], outputs[6], outputs[7])) return true;
    } else if (!cmd.args.empty() && cmd.args.front().second == CommandArg::Axis) {
        if (!ExtractArgs(PASS_EXTRACT_ARGS, outputs[0], outputs[1], outputs[2], outputs[3], outputs[4], outputs[5], outputs[6], outputs[7])) return true;
    } else if (!cmd.args.empty() && !ExtractDeclaredArgs(paramInfo, arg1, opcodeOffset, scriptObj, eventList, int(cmd.args.size()), textCapacity,
        outputs[0], outputs[1], outputs[2], outputs[3], outputs[4], outputs[5], outputs[6], outputs[7])) return true;

    std::vector<NativeMods::ScriptCommandField> fields;
    if (thisObj) fields.emplace_back("refId", double(thisObj->GetFormID()));
    fields.emplace_back("console", double(IsConsoleMode()));
    ScriptMagicRecord record;
    TESForm* item = nullptr;
    const UInt32* index = nullptr;
    for (size_t i = 0; i < cmd.args.size(); ++i) {
        const auto& v = values[i];
        const auto& [name, type] = cmd.args[i];
        if (type == CommandArg::EffectCode && !record.ReadSetting(v.integer)) return true;
        if (type == CommandArg::EffectIndex) index = &v.integer;
        if (type == CommandArg::MagicItem) item = v.form;
        if (type == CommandArg::Text || type == CommandArg::Format) fields.emplace_back(name.c_str(), v.text.data());
        else if (type == CommandArg::NPC || type == CommandArg::InventoryObject || type == CommandArg::MagicItem) {
            if (!v.form) {
                if (i < cmd.args.size() - cmd.optional) return true;
                continue;
            }
            fields.emplace_back(name.c_str(), double(v.form->GetFormID()));
        } else fields.emplace_back(name.c_str(), type == CommandArg::Float ? double(v.decimal) : double(v.integer));
    }
    if (index && !record.ReadItem(item, *index)) return true;
    NativeMods::CommandReply reply;
    reply.stringResult = cmd.stringResult;
    reply.formArray = cmd.formArray;
    reply.owner = binding.package->c_str();
    reply.invoke = GameCommand;
    double number = 0;
    if (!NativeMods::InvokeScriptCommand(binding.package->c_str(), cmd.opcode, fields.data(), fields.size(),
        number, &reply, record.fields.empty() ? nullptr : &record.fields)) return true;
    if (!record.Apply(reply.edit)) return true;
    if (reply.formArray) {
        const auto mod = scriptObj->GetModIndex();
        const ArrayID array = g_ArrayMap.CreateArray(mod);
        double index = 0;
        for (const auto& entry : reply.forms) {
            if (auto* id = std::get_if<uint32_t>(&entry)) g_ArrayMap.SetElementFormID(array, index++, *id);
            else {
                const ArrayID row = g_ArrayMap.CreateStringMap(mod);
                for (const auto& [key, value] : std::get<NativeMods::GameCall::Row>(entry))
                    g_ArrayMap.SetElementFormID(row, key.c_str(), value);
                g_ArrayMap.SetElementArray(array, index++, row);
            }
        }
        result = array;
    } else if (reply.stringResult) AssignToStringVar(PASS_COMMAND_ARGS, reply.text.c_str());
    else if (cmd.formResult) {
        // OBSE stores a form ID in the low bytes of the result, not as a numeric double.
        if (number >= 0 && number <= UINT32_MAX && UInt32(number) == number) {
            const UInt32 id = UInt32(number);
            memcpy(&result, &id, sizeof(id));
        }
    } else result = number;
    return true;
}

PortableCommands BindCommands(DeclaredProvider& provider)
{
    using NativeMods::CommandArg;
    PortableCommands out;
    for (auto& cmd : provider.declaration.commands) {
        auto& binding = provider.bindings.emplace_back();
        binding.package = &provider.declaration.package;
        binding.provider = &provider.declaration;
        binding.command = &cmd;
        const char* alias = cmd.alias.c_str();
        if (!cmd.forward.empty()) {
            auto* core = g_scriptCommands.GetByName(cmd.forward.c_str());
            if (!core || UInt32(core->eOutput) >= 0x2000) return {};
            binding.info = {cmd.name.c_str(), alias, cmd.opcode, core->pHelpString, UInt16(core->bReferenceFunction),
                core->sParamCount, core->pParameters, core->pExecuteFunction, core->pCompileFunction, core->pConditionFunction};
            out.push_back({&binding.info, g_scriptCommands.GetReturnType(core)});
            continue;
        }
        UInt16 count = 0;
        for (size_t i = 0; i < cmd.args.size(); ++i) {
            auto& [name, type] = cmd.args[i];
            SCRIPT_PARAM_TYPE param = kParamType_Integer;
            switch (type) {
            case CommandArg::Format: {
                static ParamInfo format[] = {FORMAT_STRING_PARAMS};
                for (auto& f : format) binding.parameters[count++] = f;
                continue;
            }
            case CommandArg::Axis: param = kParamType_Axis; break;
            case CommandArg::Float: param = kParamType_Float; break;
            case CommandArg::Text: param = kParamType_String; break;
            case CommandArg::NPC: param = kParamType_NPC; break;
            case CommandArg::InventoryObject: param = kParamType_InventoryObject; break;
            case CommandArg::MagicItem: param = kParamType_MagicItem; break;
            default: break;
            }
            binding.parameters[count++] = {name.data(), param, i >= cmd.args.size() - cmd.optional};
        }
        binding.info = {cmd.name.c_str(), alias, cmd.opcode, "", UInt16(cmd.reference), count, binding.parameters, ExecuteDeclaredCommand};
        const auto* shared = cmd.sharedAlias ? g_scriptCommands.GetByName(alias) : nullptr;
        if (cmd.sharedAlias && (!shared || UInt32(shared->eOutput) >= 0x2000)) return {};
        out.push_back({&binding.info, cmd.stringResult ? kRetnType_String : cmd.formArray ? kRetnType_Array :
            cmd.formResult ? kRetnType_Form : kRetnType_Default, shared});
    }
    for (auto& [name, op] : provider.declaration.hooks)
        if (nativeHooks.count(name) || providerHooks.count(name) || std::none_of(provider.bindings.begin(), provider.bindings.end(),
            [op](auto& b) { return b.command->opcode == op && b.command->forward.empty() && !b.command->stringResult && !b.command->formArray && !b.command->formResult; })) return {};
    return out;
}
