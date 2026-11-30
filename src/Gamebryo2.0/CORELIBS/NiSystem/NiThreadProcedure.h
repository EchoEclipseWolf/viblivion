// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiThreadProcedure.h).
// NiParallelUpdateTaskManager::ManagerProc from it.
#ifndef GAMEBRYO2_0_CORELIBS_NISYSTEM_NITHREADPROCEDURE_H
#define GAMEBRYO2_0_CORELIBS_NISYSTEM_NITHREADPROCEDURE_H

#include "Types.h"

// Type location src: FNV PDB.
// CLASS NiThreadProcedure. Name src: OR PDB
class NiThreadProcedure
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiThreadProcedure() {}
    virtual UInt32 ThreadProcedure(void* pvArg) = 0;
};
#endif
