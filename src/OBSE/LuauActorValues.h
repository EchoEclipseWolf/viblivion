#pragma once
#include "OBSE/PluginAPI.h"
#include "OBSE/PortableCommands.h"

class Actor;
namespace LuauActorValues {
constexpr UInt32 opcodeBase = 0x4000;
constexpr UInt32 version = 0x0100ff00;
enum Opcode : UInt32 {
    DumpC = opcodeBase, DumpF, GetModC, ModC, SetC, GetModF, ModF, SetF,
    BaseCalcC, BaseCalcF, MaxC, MaxF, CurrentC, CurrentF
};
void Describe(PortableCommands& out);
void OnRegister(const OBSEInterface& api);
void Reset();
void ClearTokenIndex();
void BeginLoad();
void FinishLoad(bool success);
bool Execute(Actor* actor, UInt32 opcode, UInt32 code, const char* modifier, float value, double& result);
}
