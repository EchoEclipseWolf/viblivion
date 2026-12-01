#include "OBSE/obse_prefix.h"
#pragma once
#include "OBSE/Serialization.h"
#include "OBSE/GameForms.h"
#include "OBSE/GameObjects.h"

void Core_PostLoadCallback(bool bLoadSucceeded);
UInt8 ResolveModIndexForPreload(UInt8 modIndexIn);
void Init_CoreSerialization_Callbacks();