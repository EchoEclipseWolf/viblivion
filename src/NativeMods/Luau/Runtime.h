#pragma once
#include <cstddef>
#include "../../../sdk/native/include/viblivion_runtime.h"

namespace NativeMods {
struct ScriptCommandField;
bool LuauHasScriptCommand(void* context);
bool LuauScriptCommand(void* context, uint32_t opcode, const ScriptCommandField* fields, size_t count, uint32_t saveGeneration, double& result);
const VibRuntimeService* LuauRuntime();
bool LuauHandles(void* context, const VibEvent& event);
bool LuauHasFrame(void* context);
bool LuauFrame(void* context);
enum class CleanupResult { Done, Retry, Failed };
bool LuauHasDisable(void* context);
CleanupResult LuauDisable(void* context, bool worldChanged);
}
