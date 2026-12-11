static bool commandNumber(const std::string& token, uint32_t& number)
{
    const bool hex = token.compare(0, 2, "0x") == 0;
    const char* end = token.data() + token.size();
    auto parsed = std::from_chars(token.data() + (hex ? 2 : 0), end, number, hex ? 16 : 10);
    return parsed.ec == std::errc{} && parsed.ptr == end;
}

static bool commandName(const std::string& name)
{
    const char* letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_";
    return !name.empty() && name.size() <= 63 && std::strchr(letters, name.front()) &&
        name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_0123456789") == std::string::npos;
}

static bool readCommandPlugin(CommandPlugin& plugin, const std::string& value)
{
    if (!plugin.name.empty()) return false;
    std::istringstream input(value);
    std::string name, version, range;
    if (!(input >> name >> version) || !commandName(name) || !commandNumber(version, plugin.version)) return false;
    while (input >> range) {
        auto dash = range.find('-');
        CommandPlugin::Range r{};
        if (!commandNumber(range.substr(0, dash), r.first)) return false;
        r.last = r.first;
        if (dash != std::string::npos && !commandNumber(range.substr(dash + 1), r.last)) return false;
        if (r.first < 0x2000 || r.first > r.last || r.last > 0xffff ||
            (!plugin.ranges.empty() && r.first <= plugin.ranges.back().last)) return false;
        plugin.ranges.push_back(r);
    }
    plugin.name = name;
    return !plugin.ranges.empty();
}

static bool readCommand(CommandPlugin& plugin, const std::string& value)
{
    static const std::map<std::string, CommandArg> types = {
        {"npc", CommandArg::NPC}, {"axis", CommandArg::Axis}, {"format", CommandArg::Format}, {"int", CommandArg::Integer}, {"float", CommandArg::Float}, {"string", CommandArg::Text},
        {"inventoryObject", CommandArg::InventoryObject}, {"magicItem", CommandArg::MagicItem},
        {"effectCode", CommandArg::EffectCode}, {"effectIndex", CommandArg::EffectIndex}
    };
    std::istringstream input(value);
    std::string opcode, result, param;
    DeclaredCommand cmd;
    if (!(input >> opcode >> cmd.name >> result) || !commandNumber(opcode, cmd.opcode) ||
        cmd.opcode < 0x2000 || cmd.opcode > 0xffff || !commandName(cmd.name) ||
        result.empty()) return false;
    auto readAlias = [&] {
        return param.compare(0, 6, "alias=") == 0 && commandName(cmd.alias = param.substr(6)) && !(input >> param);
    };
    if (result.compare(0, 8, "forward:") == 0) {
        cmd.forward = result.substr(8);
        if (!commandName(cmd.forward)) return false;
        if (input >> param && !readAlias()) return false;
        plugin.commands.push_back(std::move(cmd));
        return true;
    }
    if (result != "number" && result != "string" && result != "form" && result != "forms") return false;
    cmd.formResult = result == "form";
    cmd.formArray = result == "forms";
    cmd.stringResult = result == "string";
    std::set<std::string> names{"saveGeneration", "refId", "console", "call", "hook"};
    unsigned settings = 0, items = 0, indices = 0;
    while (input >> param) {
        if (param == "ref") { cmd.reference = true; continue; }
        if (param == "shared") { cmd.sharedAlias = true; continue; }
        if (param.compare(0, 7, "ignore=") == 0) {
            if (!commandNumber(param.substr(7), cmd.ignored)) return false;
            continue;
        }
        if (param.compare(0, 6, "alias=") == 0) {
            if (!readAlias()) return false;
            break;
        }
        const auto colon = param.find(':');
        if (colon == std::string::npos || cmd.args.size() == 8) return false;
        auto name = param.substr(0, colon);
        auto spec = param.substr(colon + 1);
        auto opt = spec.find('?');
        if (opt != std::string::npos) {
            if (spec.size() > opt + 1 && (spec[opt+1] != '=' || (spec.substr(0,opt) != "int" && spec.substr(0,opt) != "float") ||
                !commandNumber(spec.substr(opt+2), cmd.defaults[cmd.args.size()]))) return false;
            spec.resize(opt);
            ++cmd.optional;
        } else if (cmd.optional) return false;
        const auto found = types.find(spec);
        if (!commandName(name) || !names.insert(name).second || found == types.end()) return false;
        const auto type = found->second;
        if (cmd.optional && (type == CommandArg::EffectCode || type == CommandArg::EffectIndex)) return false;
        if ((type == CommandArg::Format || type == CommandArg::Axis) && (!cmd.args.empty() || cmd.optional)) return false;
        if (!cmd.args.empty() && (cmd.args.front().second == CommandArg::Format || cmd.args.front().second == CommandArg::Axis) &&
            type != CommandArg::Integer && type != CommandArg::Float) return false;
        settings += type == CommandArg::EffectCode;
        items += type == CommandArg::MagicItem;
        indices += type == CommandArg::EffectIndex;
        cmd.args.emplace_back(std::move(name), type);
    }
    if ((cmd.sharedAlias && cmd.alias.empty()) || cmd.ignored > cmd.optional ||
        (cmd.ignored && cmd.args.front().second != CommandArg::Format)) return false;
    if (settings + indices > 1 || (indices && items != 1)) return false;
    plugin.commands.push_back(std::move(cmd));
    return true;
}

static bool readCommandHook(CommandPlugin& plugin, const std::string& value)
{
    std::istringstream input(value);
    std::string key, op, extra;
    uint32_t opcode;
    if (!(input >> key >> op) || !validId(key) || !commandNumber(op, opcode) || !plugin.hooks.emplace(key, opcode).second)
        return false;
    if (!(input >> extra)) return true;
    if (extra.compare(0,9,"requires=") != 0 || !validId(extra.substr(9)) || key == extra.substr(9)) return false;
    plugin.hookRequirements[key] = extra.substr(9);
    return !(input >> extra);
}
