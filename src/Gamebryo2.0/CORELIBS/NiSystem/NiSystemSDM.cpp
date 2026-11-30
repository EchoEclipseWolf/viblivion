// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiSystemSDM.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiLog.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystemSDM.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystemDesc.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <windows.h>

bool NiSystemSDM::ms_bInitialized = false;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007489F0 XB1.2.1 0x8263EE20 PC1.2 0x008C5610 PC1.1 0x0079F5E0 PC1.0 0x0079F830 XB1.0 ?.
void NiSystemSDM::Init()
{
    NiImplementSDMInitCheck();

    NiLogger::_SDMInit();
    NiSystemDesc::InitSystemDesc();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00748A10 XB1.2.1 0x8263EE60 PC1.2 0x008C5630 PC1.1 0x0079F600 PC1.0 0x0079F850 XB1.0 ?.
void NiSystemSDM::Shutdown()
{
    NiImplementSDMShutdownCheck();

    NiLogger::_SDMShutdown();
    NiSystemDesc::ShutdownSystemDesc();
}
