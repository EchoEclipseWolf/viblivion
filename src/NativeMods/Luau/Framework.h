#pragma once
#include "../../../sdk/native/include/viblivion_luau_bindings.h"
#include <map>
#include <string>

namespace NativeMods {
struct FrameworkMethod { VibLuauMethod call; void* user; };
using FrameworkMethods = std::map<std::string, FrameworkMethod>;
const FrameworkMethods* ImportedMethods(void* consumer, const char* service, uint32_t major);
}
