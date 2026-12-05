#pragma once
#include "../../../sdk/native/include/viblivion_runtime.h"

namespace NativeMods {
const VibRuntimeService* LuauRuntime();
bool LuauHasFrame(void* context);
bool LuauFrame(void* context);
}
