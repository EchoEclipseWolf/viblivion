// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiThread.h).
#ifndef GAMEBRYO_NITHREAD_H
#define GAMEBRYO_NITHREAD_H

#include "Types.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"

class NiThreadProcedure;

// Ideal processor and affinity mask of a thread. Name src: FNV PDB
// Type location src: inferred.
class NiProcessorAffinity
{
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetIdealProcessor() const { return m_eIdealProcessor; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIdealProcessor(UInt32 eIdealProcessor) { m_eIdealProcessor = eIdealProcessor; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetAffinityMask() const { return m_uiAffinityMask; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAffinityMask(UInt32 uiAffinityMask) { m_uiAffinityMask = uiAffinityMask; }

    UInt32 m_eIdealProcessor;  // 00. Name src: inferred
    UInt32 m_uiAffinityMask;   // 04. Name src: inferred
};

// Type location src: OR PDB.
// CLASS NiThread. Name src: Gamebryo 2.3.0.1
class NiThread
{
public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0070C4F0 PC1.0 0x0070C6D0 XB1.0 ?.
    virtual ~NiThread();
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00748810 XB1.2.1 0x8263F658 PC1.2 0x008C5600 PC1.1 0x0070C4B0 PC1.0 0x0070C690 XB1.0 ?.
    int Suspend();
    // Name src: Gamebryo 1.2.2.6
    int Resume();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0070C420 PC1.0 0x0070C600 XB1.0 ?.
    static NiThread* Create(NiThreadProcedure* pkProcedure, unsigned int uiStackSize);
protected:
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiThread(NiThreadProcedure* pkProcedure, unsigned int uiStackSize);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x006F8400 PC1.0 0x006F85B0 XB1.0 ?.
    bool SystemCreateThread();
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0070C4D0 PC1.0 0x0070C6B0 XB1.0 ?.
    static unsigned long __stdcall ThreadProc(void* pvArg);
#endif
protected:
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00747800 XB1.2.1 ? PC1.2 0x008C45F0 PC1.1 0x006F84F0 PC1.0 0x006F86A0 XB1.0 ?.
    int SystemSuspend();

public:
    // Type location src: OR PDB.
    enum Status { RUNNING = 0, SUSPENDED = 1, COMPLETE = 2, NOTSTARTED = -1 };

    // Type location src: OR PDB.
    enum Priority
        {
            IDLE = 0,               // Base priority level
            LOWEST,                 // 2 points below normal
            BELOW_NORMAL,           // 1 point below normal
            NORMAL,
            ABOVE_NORMAL,           // 1 point above normal
            HIGHEST,                // 2 points above normal
            TIME_CRITICAL,          // Absolute highest OS priority available
            NUM_PRIORITIES
        };

protected:
    // SuspendThread (0x747800) confirms status at 1C and handle at 24.
    UInt32 m_iThreadID;               // 04. Name src: OR PDB
public:
    NiProcessorAffinity m_kAffinity;  // 08. Name src: OR PDB
protected:
    UInt32 m_uiStackSize;             // 10. Name src: Gamebryo 2.3.0.1
    NiThreadProcedure* m_pkProcedure; // 14. Name src: Gamebryo 2.3.0.1
    Priority m_ePriority;             // 18. Name src: Gamebryo 2.3.0.1
    volatile Status m_eStatus;        // 1C. Name src: Gamebryo 2.3.0.1
    volatile UInt32 m_uiReturnValue;  // 20. Name src: Gamebryo 2.3.0.1
    void* m_hThread;                  // 24. Name src: Gamebryo 2.3.0.1
    char* m_pcName;                   // 28. Name src: Gamebryo 2.3.0.1

public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const unsigned int GetReturnValue() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetName() const;
public:
    enum
    {
        USEDEF_STACK_SIZE = -1,
        DEFAULT_STACK_SIZE = 0,
    };

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const Priority GetPriority() const;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiThreadProcedure* GetProcedure() const;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const Status GetStatus() const;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetProcedure(NiThreadProcedure* pkProcedure);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStackSize(unsigned int uiStackSize);
#if OBLIVION_VERSION < OBLIVION_1_2_0214 && !defined(XENON)
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x006F8440 PC1.0 0x006F85F0 XB1.0 ?.
    bool SystemSetPriority(Priority ePriority);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x006F84D0 PC1.0 0x006F8680 XB1.0 ?.
    bool SystemSetAffinity(const NiProcessorAffinity& kAffinity);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x006F8520 PC1.0 0x006F86D0 XB1.0 ?.
    int SystemResume();
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F6A0 PC1.0 0x0042F790 XB1.0 ? NiThread::SetName.
    void SetName(const char* pcName);
    // Name & args src: Gamebryo 2.3.0.1.
    bool SetPriority(Priority ePriority);
#endif
#ifdef XENON
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x006F84D0 PC1.0 0x006F8680 XB1.0 ?.
    bool SystemSetAffinity(const NiProcessorAffinity& kAffinity);
#endif
#if defined(XENON) || OBLIVION_VERSION < OBLIVION_1_2_0214
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool SetThreadAffinity(const NiProcessorAffinity& kAffinity)
    {
        if (SystemSetAffinity(kAffinity))
        {
            m_kAffinity.SetAffinityMask(kAffinity.GetAffinityMask());
            m_kAffinity.SetIdealProcessor(kAffinity.GetIdealProcessor());
            return true;
        }
        return false;
    }
#endif
};

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const unsigned int NiThread::GetReturnValue() const
{
    return m_uiReturnValue;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214 && !defined(XENON)
void SetThreadName(unsigned long dwThreadID, const char* szThreadName);

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
inline void NiThread::SetName(const char* pcName)
{
    NiFree(m_pcName);
    if (pcName && pcName[0] != 0)
    {
        size_t stLen = strlen(pcName);
        m_pcName = NiAlloc(char, stLen + 1);
        strncpy(m_pcName, pcName, stLen);
        m_pcName[stLen] = 0;
        if (stLen > 4)
            SetThreadName(m_iThreadID, m_pcName);
        else
            SetThreadName(m_iThreadID, "NiThread");
    }
}
#endif

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiThread::GetName() const
{
    return m_pcName;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiThread::Priority NiThread::GetPriority() const
{
    return m_ePriority;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiThreadProcedure* NiThread::GetProcedure() const
{
    return m_pkProcedure;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiThread::Status NiThread::GetStatus() const
{
    return m_eStatus;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiThread::SetProcedure(NiThreadProcedure* pkProcedure)
{
    m_pkProcedure = pkProcedure;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiThread::SetStackSize(unsigned int uiStackSize)
{
    if (uiStackSize == USEDEF_STACK_SIZE)
        m_uiStackSize = DEFAULT_STACK_SIZE;
    else
        m_uiStackSize = uiStackSize;
}

#endif
