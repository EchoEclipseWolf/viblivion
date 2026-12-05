#pragma once
#include "../../../sdk/native/include/viblivion_runtime.h"

namespace NativeMods {
const VibRuntimeService* LuauRuntime();
bool LuauHandles(void* context, const VibEvent& event);
bool LuauHasFrame(void* context);
bool LuauFrame(void* context);
enum class CleanupResult { Done, Retry, Failed };
bool LuauHasDisable(void* context);
CleanupResult LuauDisable(void* context, bool worldChanged);
}
