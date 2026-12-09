#pragma once
#include "OBSE/PortableCommands.h"

namespace LuauMenuQue {
constexpr UInt32 opcodeBase = 0x25d0;
constexpr UInt32 version = 16;
void Describe(PortableCommands& commands);
void ResetWorld();
void Reset();
}
