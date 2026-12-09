#pragma once

#include "OBSE/CommandTable.h"
#include <vector>

// An adapter declares the original opcode in info->opcode. A shared alias
// explicitly names the core command that also accepts that spelling.
struct PortableCommand
{
    CommandInfo* info;
    CommandReturnType returnType = kRetnType_Default;
    const CommandInfo* sharedAlias = nullptr;
};

using PortableCommands = std::vector<PortableCommand>;

// Some historical plugin commands forward directly to an existing OBSE command.
inline CommandInfo PortableAlias(UInt32 opcode, const char* name, const CommandInfo& target)
{
    CommandInfo command = target;
    command.opcode = opcode;
    command.longName = name;
    command.shortName = "";
    return command;
}
