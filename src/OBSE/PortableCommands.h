#pragma once

#include "OBSE/CommandTable.h"
#include <vector>
#include "NativeMods/ScriptCommands.h"

// An adapter declares the original opcode in info->opcode. A shared alias
// explicitly names the core command that also accepts that spelling.
struct PortableCommand
{
    CommandInfo* info;
    CommandReturnType returnType = kRetnType_Default;
    const SCRIPT_FUNCTION* sharedAlias = nullptr;
};

using PortableCommands = std::vector<PortableCommand>;

enum class OperationEvent { Frame, WorldReset, PreLoad, BeginLoad, LoadSucceeded, LoadFailed };
bool ProviderHookActive(const char* key, const char* owner);
namespace PortableSkills { void Invoke(NativeMods::GameCall&); }
namespace QuestOperations { void Invoke(NativeMods::GameCall&); }
using NativeProviderHook = bool (*)(std::initializer_list<NativeMods::ScriptCommandField>, double&);
bool RegisterProviderHook(const char* name, NativeProviderHook callback);
bool CallProviderHook(const char* hook, std::initializer_list<NativeMods::ScriptCommandField> fields, double& result);
namespace MenuOperations { void Invoke(NativeMods::GameCall&); void ResetWorld(); }
namespace MenuEventOperations { void Invoke(NativeMods::GameCall&); void Notify(OperationEvent); void Reset(); }
namespace ActorValueOperations { void Invoke(NativeMods::GameCall&); void ResetIndex(); }
