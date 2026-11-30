// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiThread.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiThread.h"
#include <windows.h>

#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiThreadProcedure.h"

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiThread::NiThread(NiThreadProcedure* pkProcedure, unsigned int uiStackSize)
{
    m_kAffinity.m_eIdealProcessor = 0xFFFFFFFF;
    m_kAffinity.m_uiAffinityMask = 0xFFFFFFFF;
    m_eStatus = SUSPENDED;
    m_uiReturnValue = 0xFFFFFFFF;
    m_hThread = 0;
    m_pcName = 0;
    m_iThreadID = 0;
    SetStackSize(uiStackSize);
    m_pkProcedure = pkProcedure;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0070C420 PC1.0 0x0070C600 XB1.0 ?.
NiThread* NiThread::Create(NiThreadProcedure* pkProcedure, unsigned int uiStackSize)
{
    NiThread* pkThread = new NiThread(pkProcedure, uiStackSize);
    if (!pkThread)
        return 0;
    if (!pkThread->SystemCreateThread())
    {
        delete pkThread;
        return 0;
    }
    return pkThread;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0070C4D0 PC1.0 0x0070C6B0 XB1.0 ?.
unsigned long __stdcall NiThread::ThreadProc(void* pvArg)
{
    NiThread* pkThread = (NiThread*)pvArg;
    pkThread->m_uiReturnValue = pkThread->m_pkProcedure->ThreadProcedure(pkThread);
    pkThread->m_eStatus = COMPLETE;
    return pkThread->m_uiReturnValue;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0070C4F0 PC1.0 0x0070C6D0 XB1.0 ?.
NiThread::~NiThread()
{
    m_pkProcedure = 0;
    if (m_hThread)
        CloseHandle(m_hThread);
    m_hThread = 0;
    m_iThreadID = 0;
    NiFree(m_pcName);
}
#endif

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name & args src: Gamebryo 2.3.0.1. Body: 1.0/1.1 tail-jump to SystemSetPriority.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0070C4A0 PC1.0 0x0070C680 XB1.0 ?.
bool NiThread::SetPriority(Priority ePriority)
{
    return SystemSetPriority(ePriority);
}
#endif

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00748810 XB1.2.1 0x8263F658 PC1.2 0x008C5600 PC1.1 0x0070C4B0 PC1.0 0x0070C690 XB1.0 ?.
int NiThread::Suspend()
{
    return SystemSuspend();
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214 && !defined(XENON)
// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0070C4C0 PC1.0 0x0070C6A0 XB1.0 ?.
int NiThread::Resume()
{
    return SystemResume();
}
#endif
