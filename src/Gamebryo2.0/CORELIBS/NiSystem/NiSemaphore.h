// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiSemaphore.h).
#ifndef GAMEBRYO_NISEMAPHORE_H
#define GAMEBRYO_NISEMAPHORE_H

#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include "Types.h"
#include "Port/Win32.h"

// Gamebryo's counted Win32 semaphore (NiSystem).
// Type location src: OR PDB.
// CLASS NiSemaphore. Name src: Gamebryo 1.2.2.6
class NiSemaphore
{
    friend class NiParallelUpdateTaskManager;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSemaphore();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSemaphore(LONG aiCount);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSemaphore(LONG aiCount, LONG aiMaxCount);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~NiSemaphore();

    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    LONG GetCount();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x8211B1F0 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    LONG Signal();
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Wait(DWORD auiTimeout = INFINITE);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 out-of-line wait used by the loader pause: 1 on timeout, else the decremented count.
    // Name src: inferred
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004043F0 PC1.0 0x00404350 XB1.0 ?.
    LONG WaitDecrement(DWORD auiTimeout);
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool Test();

protected:
    volatile LONG m_iCount;             // 00. Name src: Gamebryo 2.3.0.1
    LONG m_iMaxCount;                   // 04. Name src: Gamebryo 2.3.0.1
    HANDLE m_hSemaphore;                // 08. Name src: Gamebryo 2.3.0.1
};

#include "Gamebryo2.0/CORELIBS/NiSystem/Win32/NiSemaphore.inl"

#endif
