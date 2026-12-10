// Optional Windows developer extension. This file is linked only on request.
#include "OBSE/obse_prefix.h"
#include "OBSE/PluginManager.h"
#include "OBSE/GameAPI.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Serialization.h"
#include "OBSE/PortableCommands.h"
#include "OBSE/Commands_ActorValue.h"
#include "OBSE/GameObjects.h"
#include "OBSE/Utilities.h"
#include <algorithm>
#include <cmath>
#include <format>
#include <set>
#include "LegacyGuest.inl"

namespace LegacyGuest {
static void Unload()
{
    UnregisterCallbacks();
    StopWorker();
}

// Construct after the worker state in this translation unit. The destructor
// does not access the serialization registry during process teardown.
static struct Registration {
    Registration() { RegisterIfConfigured(); }
    ~Registration() { StopWorker(); }
} registration;
}
