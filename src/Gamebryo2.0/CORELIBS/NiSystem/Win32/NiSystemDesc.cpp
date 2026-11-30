// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/Win32/NiSystemDesc.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiSystem/NiLog.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystemSDM.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystemDesc.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"
#include <windows.h>

// GLOBAL PC1.2.1 0x00B407B8 XB1.2.1 0x82A85C70 PC1.2 0x00BA4470 PC1.1 0x00B63B08 PC1.0 0x00B49E90 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiSystemDesc* NiSystemDesc::ms_pkSystemDesc;

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007487D0 XB1.2.1 0x8263F600 PC1.2 0x008C55C0 PC1.1 0x007725B0 PC1.0 0x00772830 XB1.0 ?.
void NiSystemDesc::InitSystemDesc()
{
    assert(ms_pkSystemDesc == NULL);
    NiSystemDesc* pkDesc = new NiSystemDesc();
    if (pkDesc)
        ms_pkSystemDesc = pkDesc;
    else
        ms_pkSystemDesc = NULL;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007487C0 XB1.2.1 0x8263F5F0 PC1.2 0x008C55B0 PC1.1 0x007725A0 PC1.0 0x00772820 XB1.0 ?.
void NiSystemDesc::ShutdownSystemDesc()
{
    delete ms_pkSystemDesc;
}
