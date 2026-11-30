// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSCullingProcess.cpp).
#include "BSShared/BSCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"

// Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FBB80 XB1.2.1 0x825A8218 PC1.2 0x007B4800 PC1.1 0x0076C040 PC1.0 0x0076C320 XB1.0 ?.
void BSCullingProcess::Process(NiAVObject* apObject)
{
    if (bCull)
        NiCullingProcess::Process(apObject);
    else
        apObject->OnVisible(*this);
}

// Implicit destructor (jmp to base dtor); referenced from EH unwind funclets.
// FUNCTION PC1.2.1 0x0057CDD0 XB1.2.1 ? PC1.2 F0x008D96B0 PC1.1 0x00491840 PC1.0 0x00570450 XB1.0 ? BSCullingProcess::~BSCullingProcess.
