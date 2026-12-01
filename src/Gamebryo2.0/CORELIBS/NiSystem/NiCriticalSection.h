// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h).
#ifndef GAMEBRYO_NICRITICALSECTION_H
#define GAMEBRYO_NICRITICALSECTION_H

#include <stddef.h>
#include "Types.h"
#include "Port/Win32.h"

// CLASS NiCriticalSection. Name src: Gamebryo 1.2.2.6
// 128-byte aligned in the target: the static locks sit on 0x80 boundaries, the renderer
// (a member-holder) is allocated as 0xB00 bytes, and NiBMPReader as 0x180.
class __declspec(align(128)) NiCriticalSection
{
public:
    // For a static lock the compiler drops the two stores into the zero-filled storage, so its
    // dynamic initializer is only the InitializeCriticalSection call.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiCriticalSection()
    {
        m_ulThreadOwner = 0;
        m_uiLockCount = 0;
        InitializeCriticalSection(&m_kCriticalSection);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~NiCriticalSection()
    {
        DeleteCriticalSection(&m_kCriticalSection);
    }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Lock()
    {
        EnterCriticalSection(&m_kCriticalSection);
        m_ulThreadOwner = GetCurrentThreadId();
        ++m_uiLockCount;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Unlock()
    {
        if (--m_uiLockCount == 0)
            m_ulThreadOwner = 0;
        LeaveCriticalSection(&m_kCriticalSection);
    }

    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetCurrentLockCount() const { return m_uiLockCount; }

protected:
    CRITICAL_SECTION m_kCriticalSection; // 00
    UInt8 m_aucCacheLinePad[0x78 - sizeof(CRITICAL_SECTION)]; // pads the lock to a 0x80 cache-line block
                                // (CRITICAL_SECTION is 0x18 bytes on Win32, 0x1C on Xenon)
    UInt32 m_ulThreadOwner;           // 78
    UInt32 m_uiLockCount;       // 7C
};

// A plain lock with no owner tracking (Win32/NiCriticalSection.inl).
// Type location src: FNV PDB.
// CLASS NiFastCriticalSection. Name src: OR PDB
class NiFastCriticalSection
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFastCriticalSection()
    {
        InitializeCriticalSection(&m_kCriticalSection);
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~NiFastCriticalSection()
    {
        DeleteCriticalSection(&m_kCriticalSection);
    }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Lock()
    {
        EnterCriticalSection(&m_kCriticalSection);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Unlock()
    {
        LeaveCriticalSection(&m_kCriticalSection);
    }

protected:
    CRITICAL_SECTION m_kCriticalSection; // 00. Name src: Gamebryo 1.2.2.6
};

#endif
