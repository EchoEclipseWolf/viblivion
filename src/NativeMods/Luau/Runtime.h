#pragma once
#include <cstddef>
#include <vector>
#include "../../../sdk/native/include/viblivion_runtime.h"

namespace NativeMods {
struct ScriptCommandField;
struct CommandReply;
struct EspRecord;
struct EspEdits;
void* CreateEspReader(const VibHost*, const char* resources, const char* module);
void DestroyEspReader(void*);
bool RunEspReader(void*, const EspRecord&, EspEdits&);
bool LuauHasScriptCommand(void* context);
bool LuauScriptCommand(void* context, uint32_t opcode, const ScriptCommandField* fields, size_t count, uint32_t saveGeneration, double& result, CommandReply* reply, const std::vector<ScriptCommandField>* record);
const VibRuntimeService* LuauRuntime();
bool LuauHandles(void* context, const VibEvent& event);
bool LuauHasFrame(void* context);
bool LuauFrame(void* context);
enum class CleanupResult { Done, Retry, Failed };
bool LuauHasDisable(void* context);
CleanupResult LuauDisable(void* context, bool worldChanged);
}
