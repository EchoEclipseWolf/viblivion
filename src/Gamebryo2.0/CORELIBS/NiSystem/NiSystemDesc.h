// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiSystemDesc.h).
#ifndef GAMEBRYO_NISYSTEMDESC_H
#define GAMEBRYO_NISYSTEMDESC_H

#include "Types.h"
#include "Port/Win32.h"

// Host system description; the 2.0 version only records the processor count.
// Type location src: OR PDB.
// CLASS NiSystemDesc. Name src: OR PDB
class NiSystemDesc
{
public:
    // Enum src: OR PDB.
    // Type location src: Gamebryo 2.3.0.1.
    enum PlatformID
    {
        NI_WIN32 = 0,
        NI_XENON = 1,
        NI_GDK = 2,
        NI_PS5 = 3,
        NI_NUM_PLATFORM_IDS = 4,
    };
protected:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSystemDesc()
    {
#ifdef XENON
        m_uiNumLogicalProcessors = 6;  // Xbox 360: three cores, two hardware threads each
#else
        SYSTEM_INFO kInfo;
        GetSystemInfo(&kInfo);
        m_uiNumLogicalProcessors = kInfo.dwNumberOfProcessors;
#endif
    }

public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007487D0 XB1.2.1 0x8263F600 PC1.2 0x008C55C0 PC1.1 0x007725B0 PC1.0 0x00772830 XB1.0 ?.
    static void InitSystemDesc();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007487C0 XB1.2.1 0x8263F5F0 PC1.2 0x008C55B0 PC1.1 0x007725A0 PC1.0 0x00772820 XB1.0 ?.
    static void ShutdownSystemDesc();

protected:
    UInt32 m_uiNumLogicalProcessors;    // 00. Name src: Gamebryo 2.3.0.1

    static NiSystemDesc* ms_pkSystemDesc;
};

#endif
