// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/Win32/NiThread_Win32.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiThread.h"
#include <io.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include <windows.h>

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x006F8400 PC1.0 0x006F85B0 XB1.0 ?.
bool NiThread::SystemCreateThread()
{
    if (m_pkProcedure == 0)
        return false;

    m_hThread = CreateThread(0, m_uiStackSize, ThreadProc, this, CREATE_SUSPENDED, (LPDWORD)&m_iThreadID);
    if (m_hThread == 0)
        return false;

    m_ePriority = NORMAL;
    m_eStatus = SUSPENDED;
    return true;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x006F8440 PC1.0 0x006F85F0 XB1.0 ?.
bool NiThread::SystemSetPriority(Priority ePriority)
{
    if (m_ePriority != ePriority)
    {
        int iPriority;
        switch (ePriority)
        {
        case ABOVE_NORMAL:
            iPriority = THREAD_PRIORITY_ABOVE_NORMAL;
            break;
        case BELOW_NORMAL:
            iPriority = THREAD_PRIORITY_BELOW_NORMAL;
            break;
        case HIGHEST:
            iPriority = THREAD_PRIORITY_HIGHEST;
            break;
        case IDLE:
            iPriority = THREAD_PRIORITY_IDLE;
            break;
        case LOWEST:
            iPriority = THREAD_PRIORITY_LOWEST;
            break;
        case NORMAL:
            iPriority = THREAD_PRIORITY_NORMAL;
            break;
        case TIME_CRITICAL:
            iPriority = THREAD_PRIORITY_TIME_CRITICAL;
            break;
        default:
            return false;
        }

        if (!SetThreadPriority(m_hThread, iPriority))
            return false;
        m_ePriority = ePriority;
    }
    return true;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x006F84D0 PC1.0 0x006F8680 XB1.0 ?.
bool NiThread::SystemSetAffinity(const NiProcessorAffinity& kAffinity)
{
    // The exe passes the address of the mask, not the mask itself.
    DWORD_PTR dwMask = kAffinity.GetAffinityMask();
    SetThreadAffinityMask(m_hThread, (DWORD_PTR)&dwMask);
    return true;
}
#endif

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00747800 XB1.2.1 ? PC1.2 0x008C45F0 PC1.1 0x006F84F0 PC1.0 0x006F86A0 XB1.0 ?.
int NiThread::SystemSuspend()
{
    if (m_hThread == 0)
        return -1;

    int iRet = SuspendThread(m_hThread);
    if (iRet != -1)
        m_eStatus = SUSPENDED;
    return iRet;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x006F8520 PC1.0 0x006F86D0 XB1.0 ?.
int NiThread::SystemResume()
{
    if (m_hThread == 0)
        return -1;

    int iRet = ResumeThread(m_hThread);
    if (iRet != -1)
    {
        if (iRet >= 0 && iRet <= 1)
            m_eStatus = RUNNING;
        else
            m_eStatus = SUSPENDED;
    }
    return iRet;
}
#endif

// Debugger thread-name record (the MSDN SetThreadName idiom).
// Type location src: inferred.
struct THREADNAME_INFO
{
    DWORD dwType;  // Name src: OR PDB
    LPCSTR szName;  // Name src: OR PDB
    DWORD dwThreadID;  // Name src: OR PDB
    DWORD dwFlags;  // Name src: OR PDB
};

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00747830 XB1.2.1 ? PC1.2 0x008C4620 PC1.1 0x006F8560 PC1.0 0x006F8710 XB1.0 ?.
void SetThreadName(DWORD dwThreadID, const char* szThreadName)
{
    THREADNAME_INFO info;
    info.dwType = 0x1000;
    info.szName = szThreadName;
    info.dwThreadID = dwThreadID;
    info.dwFlags = 0;
#ifdef _WIN32   // the debugger naming exception; SEH only on Windows
    __try
    {
        RaiseException(0x406D1388, 0, sizeof(info) / sizeof(DWORD), (ULONG_PTR*)&info);
    }
    // Name src: EXE.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __except (EXCEPTION_CONTINUE_EXECUTION)
    {
    }
#endif
}
