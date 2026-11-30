// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSThread.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include <math.h>
#include <new>
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include "TESShared/BSThread.h"
#include <vector>

// FUNCTION PC1.2.1 0x0047CEA0 XB1.2.1 0x821A8A68 PC1.2 0x0047CCE0 PC1.1 0x00475C20 PC1.0 0x00475CB0 XB1.0 ?.
BSThread::BSThread()
    : pCriticalSection(0), m_ThreadHandle(0), m_ParentHandle(0),
      m_ThreadID(0), m_ParentID(0), bThreadIsActive(false)
{
    pCriticalSection = new BSCriticalSection;
}

// Thread start routine; runs the virtual entry point.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047CF30 XB1.2.1 0x821A8BC0 PC1.2 0x0047CD70 PC1.1 0x00475CA0 PC1.0 0x00475D30 XB1.0 ?.
static DWORD WINAPI cThreadProc(BSThread* apThis)
{
    return apThis->BSThreadProc(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047CFD0 XB1.2.1 0x821A8BD8 PC1.2 0x0047CE00 PC1.1 0x00475D20 PC1.0 0x00475DB0 XB1.0 ?.
void BSThread::BSInitializeThread()
{
    if (m_ThreadHandle)
        return;
    m_ParentHandle = GetCurrentThread();
    m_ParentID = GetCurrentThreadId();
    this->m_ThreadHandle = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)cThreadProc, this, 0,
        &m_ThreadID);
    if (!m_ThreadHandle)
        Warning("Could not create a thread for background loading.\r\n");
    BSResumeThread();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047CF50 XB1.2.1 0x821A8C50 PC1.2 0x0047CD90 PC1.1 0x00475CB0 PC1.0 0x00475D40 XB1.0 ?.
void BSThread::BSResumeThread()
{
    pCriticalSection->Enter("Resume_Thread");
    if (!bThreadIsActive)
    {
        ::SetThreadPriority(m_ThreadHandle, THREAD_PRIORITY_BELOW_NORMAL);
        this->bThreadIsActive = true;
        this->pCriticalSection->Leave();
        ResumeThread(this->m_ThreadHandle);
        return;
    }
    pCriticalSection->Leave();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void BSThread::SetThreadPriority(SInt32 aiPriority)
{
    ::SetThreadPriority(m_ThreadHandle, aiPriority);
}

// Raises the debugger thread-naming exception (0x406D1388).
void SetThreadName(DWORD dwThreadID, const char* szThreadName);

// FUNCTION PC1.2.1 0x0047D0B0 XB1.2.1 ? PC1.2 0x0047CEE0 PC1.1 0x00475DD0 PC1.0 0x00475E60 XB1.0 ?.
BSThread::~BSThread()
{
    BSExitThread();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047D060 XB1.2.1 0x821A8B38 PC1.2 0x0047CE90 PC1.1 0x00475D70 PC1.0 0x00475E00 XB1.0 ?.
void BSThread::BSExitThread()
{
    if (m_ThreadHandle)
    {
        bThreadIsActive = false;
        pCriticalSection->Enter("Exiting Thread");
        CloseHandle(this->m_ThreadHandle);
        m_ThreadHandle = 0;
        this->pCriticalSection->Leave();
    }

    delete pCriticalSection;
    pCriticalSection = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047CFA0 XB1.2.1 ? PC1.2 0x0047CDE0 PC1.1 0x00475D00 PC1.0 0x00475D90 XB1.0 ?.
void BSThread::SetName(const char* apName)
{
    SetThreadName(m_ThreadID, apName);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 __stdcall BSThread::BSThreadProc(void* lpParameter)
{
    return 0;
}

// FUNCTION PC1.2.1 0x0047D0C0 XB1.2.1 0x821A8AD8 PC1.2 0x0047CEF0 PC1.1 0x00475DE0 PC1.0 0x00475E70 XB1.0 ?.
