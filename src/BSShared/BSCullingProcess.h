// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSCullingProcess.h).
#ifndef BSSHARED_BSCULLINGPROCESS_H
#define BSSHARED_BSCULLINGPROCESS_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustum.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPlane.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVisibleArray.h"

// Type location src: OR PDB.
// CLASS BSCullingProcess. Name src: EXE
class BSCullingProcess : public NiCullingProcess
{
public:
    // Culls an object, or visits it directly when the flag at +0x90 is clear.
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FBB80 XB1.2.1 0x825A8218 PC1.2 0x007B4800 PC1.1 0x0076C040 PC1.0 0x0076C320 XB1.0 ?.
    virtual void Process(NiAVObject* apObject);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSCullingProcess(NiVisibleArray* apVisibleSet) : NiCullingProcess(apVisibleSet) { bCull = 0; }

protected:
    bool bCull;                     // 90. Name src: OR PDB
};

#endif
