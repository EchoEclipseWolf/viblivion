// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/ThreadLock.cpp).
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "SDK/BSMemory/CriticalSection.h"
#include <stdio.h>
#include "TESShared/Package.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESWorldSpace.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x0049F450 XB1.2.1 ? PC1.2 0x0049F2D0 PC1.1 0x00497A00 PC1.0 0x00497B00 XB1.0 ?.
ThreadLock::ThreadLock()
{
}

// FUNCTION PC1.2.1 0x0049F460 XB1.2.1 ? PC1.2 0x0049F2E0 PC1.1 0x00497A10 PC1.0 0x00497B10 XB1.0 ?.
ThreadLock::~ThreadLock()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0049F470 XB1.2.1 ? PC1.2 0x0049F2F0 PC1.1 0x00497A20 PC1.0 0x00497B20 XB1.0 ?.
void ThreadLock::LockEnter()
{
    LockCritSection.Enter("na");
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0049F480 XB1.2.1 ? PC1.2 0x0049F300 PC1.1 0x00497A30 PC1.0 0x00497B30 XB1.0 ?.
void ThreadLock::LockLeave()
{
    LockCritSection.Leave();
}
