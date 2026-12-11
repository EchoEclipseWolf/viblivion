#pragma once
#include "NativeMods.h"
#include <map>
#include <string>
#include <variant>

namespace NativeMods {
// Package-owned OBSE command declarations. A record annotation projects a live
// effect setting or indexed effect item into the callback's third argument.
enum class CommandArg { Integer, Float, Text, Format, Axis, NPC, InventoryObject, MagicItem, EffectCode, EffectIndex };
struct DeclaredCommand {
    uint32_t opcode{};
    std::string name, forward, alias;
    bool stringResult{}, formResult{}, formArray{}, reference{}, sharedAlias{};
    unsigned optional = 0, ignored = 0;
    uint32_t defaults[8]{};
    std::vector<std::pair<std::string, CommandArg>> args;
};
struct CommandPlugin {
    std::string package, name;
    uint32_t version{};
    struct Range {
        uint32_t first, last;
        bool Contains(uint32_t op) const { return first <= op && op <= last; }
    };
    std::vector<Range> ranges;
    std::vector<DeclaredCommand> commands;
    std::map<std::string, uint32_t> hooks;
    std::map<std::string, std::string> hookRequirements;
    bool preserve = false;
};
using CommandEdit = std::map<std::string, std::variant<uint32_t, std::string>>;
// A synchronous, value-only interface. Native object pointers never cross the VM boundary.
struct GameCall {
    using Value = std::variant<double, std::string>;
    std::string name, owner;
    std::vector<Value> input, output;
    using Row = std::map<std::string, uint32_t>;
    std::vector<Row> rows;
    bool table = false;
    double number(size_t i, double fallback = 0) const {
        return i < input.size() && std::holds_alternative<double>(input[i]) ? std::get<double>(input[i]) : fallback;
    }
    uint32_t id(size_t i) const {
        double n = number(i);
        return n >= 0 && n <= UINT32_MAX && double(uint32_t(n)) == n ? uint32_t(n) : 0;
    }
    const char* text(size_t i) const {
        return i < input.size() && std::holds_alternative<std::string>(input[i]) ? std::get<std::string>(input[i]).c_str() : "";
    }
    void add(double value) { output.emplace_back(value); }
    void string(const char* value) { output.emplace_back(std::string(value ? value : "")); }
};
struct CommandReply {
    const char* owner = nullptr;
    void (*invoke)(GameCall&) = nullptr;
    bool stringResult{}, formArray{};
    std::vector<std::variant<uint32_t, GameCall::Row>> forms;
    std::string text;
    CommandEdit edit;
};
#if defined(TES4_PTR64)
std::vector<CommandPlugin> DeclaredCommandPlugins();
bool InvokeScriptCommand(const char* packageId, uint32_t opcode, const ScriptCommandField* fields, size_t count,
                         double& result, CommandReply* reply, const std::vector<ScriptCommandField>* record);
#else
inline std::vector<CommandPlugin> DeclaredCommandPlugins() { return {}; }
inline bool InvokeScriptCommand(const char*, uint32_t, const ScriptCommandField*, size_t, double&,
                                CommandReply*, const std::vector<ScriptCommandField>*) { return false; }
#endif
}
