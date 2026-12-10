#pragma once
#include "OBSE/PluginAPI.h"
#include "OBSE/PortableCommands.h"

class Actor;
namespace ActorValueOperations {
bool Execute(Actor* actor, const char* action, UInt32 code, const char* modifier, float value, double& result);
}
