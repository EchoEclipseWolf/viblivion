// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiLogBehavior.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiLogBehavior.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiLog.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>




// GLOBAL PC1.2.1 0x00B27EF4 XB1.2.1 ? PC1.2 0x00B2C208 PC1.1 0x00AE6BB4 PC1.0 0x00AD15A4 XB1.0 ?. Name src: inferred
static NiLogBehavior kDefaultBehavior;
// GLOBAL PC1.2.1 0x00B27EEC XB1.2.1 ? PC1.2 0x00B2C200 PC1.1 0x00AE6BAC PC1.0 0x00AD159C XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiLogBehavior* NiLogBehavior::ms_pkSingleton = &kDefaultBehavior;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiLogBehavior::Initialize()
{
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00748A30 XB1.2.1 ? PC1.2 0x008C5650 PC1.1 0x007B4F90 PC1.0 0x007B4EC0 XB1.0 ?.
NiLogBehavior* NiLogBehavior::Get()
{
    return ms_pkSingleton;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00748A40 XB1.2.1 0x8263FF00 PC1.2 0x008C5660 PC1.1 0x007B4FA0 PC1.0 0x007B4ED0 XB1.0 ?.
void NiMemoryLogBehavior::Initialize()
{
    NiLogBehavior::Initialize();

#ifndef NGC
#if defined(_XBOX)
    int iMemoryLogID = NiLogger::OpenLog("D:\\NiMemory.log", 
#else   //#if defined(_XBOX)
    int iMemoryLogID = NiLogger::OpenLog("NiMemory.log", 
#endif  //#if defined(_XBOX)
        NiLogger::OPEN_OVERWRITE, true);

    if (iMemoryLogID >= 0)
    {
        NiLogger::SetOutputToLogFile(NIMESSAGE_MEMORY_0, iMemoryLogID);
        NiLogger::SetOutputToLogFile(NIMESSAGE_MEMORY_1, iMemoryLogID);
        NiLogger::SetOutputToLogFile(NIMESSAGE_MEMORY_2, iMemoryLogID);
        NiLogger::SetOutputToLogFile(NIMESSAGE_MEMORY_TIMESTAMP, iMemoryLogID);
        NiLogger::SetPrependTimestamp(NIMESSAGE_MEMORY_TIMESTAMP, true);
    }
#else
    NiLogger::SetOutputToDebugWindow(NIMESSAGE_MEMORY_0, true);
    NiLogger::SetOutputToDebugWindow(NIMESSAGE_MEMORY_1, true);
    NiLogger::SetOutputToDebugWindow(NIMESSAGE_MEMORY_2, true);
    NiLogger::SetOutputToDebugWindow(NIMESSAGE_MEMORY_TIMESTAMP, 
        true);
    NiLogger::SetPrependTimestamp(NIMESSAGE_MEMORY_TIMESTAMP, true);
#endif
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00748A80 XB1.2.1 0x8263FF60 PC1.2 0x008C56A0 PC1.1 0x007B4FE0 PC1.0 0x007B4F10 XB1.0 ?.
void NiProfileLogBehavior::Initialize()
{
    NiLogBehavior::Initialize();

#ifndef NGC
#if defined(_XBOX)
    int iMemoryLogID = NiLogger::OpenLog("D:\\NiProfile.log", 
#else   //#if defined(_XBOX)
    int iMemoryLogID = NiLogger::OpenLog("NiProfile.log", 
#endif  //#if defined(_XBOX)
        NiLogger::OPEN_OVERWRITE, true);

    if (iMemoryLogID >= 0)
    {
        NiLogger::SetOutputToLogFile(NIMESSAGE_PROFILE_0, iMemoryLogID);
        NiLogger::SetOutputToLogFile(NIMESSAGE_PROFILE_1, iMemoryLogID);
        NiLogger::SetOutputToLogFile(NIMESSAGE_PROFILE_2, iMemoryLogID);
    }
#else
    NiLogger::SetOutputToDebugWindow(NIMESSAGE_PROFILE_0, true);
    NiLogger::SetOutputToDebugWindow(NIMESSAGE_PROFILE_1, true);
    NiLogger::SetOutputToDebugWindow(NIMESSAGE_PROFILE_2, true);
#endif
}
