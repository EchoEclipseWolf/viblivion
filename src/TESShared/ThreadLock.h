// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/ThreadLock.h).
#ifndef TESSHARED_THREADLOCK_H
#define TESSHARED_THREADLOCK_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "TESShared/BackgroundLoader.h"
#include "Types.h"

// Lock guarding the background pathing.
// Type location src: OR PDB.
// CLASS ThreadLock. Name src: OR PDB
class ThreadLock
{
public:
    // FUNCTION PC1.2.1 0x0049F450 XB1.2.1 ? PC1.2 0x0049F2D0 PC1.1 0x00497A00 PC1.0 0x00497B00 XB1.0 ?.
    ThreadLock();
    // FUNCTION PC1.2.1 0x0049F460 XB1.2.1 ? PC1.2 0x0049F2E0 PC1.1 0x00497A10 PC1.0 0x00497B10 XB1.0 ?.
    ~ThreadLock();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0049F470 XB1.2.1 ? PC1.2 0x0049F2F0 PC1.1 0x00497A20 PC1.0 0x00497B20 XB1.0 ?.
    void LockEnter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0049F480 XB1.2.1 ? PC1.2 0x0049F300 PC1.1 0x00497A30 PC1.0 0x00497B30 XB1.0 ?.
    void LockLeave();

protected:
    BSCriticalSection LockCritSection;           // 00. Name src: OR PDB
};

#endif // TESSHARED_THREADLOCK_H
