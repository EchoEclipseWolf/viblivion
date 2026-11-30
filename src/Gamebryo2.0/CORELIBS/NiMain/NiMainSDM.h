// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiMainSDM.h).
#ifndef GAMEBRYO_NIMAINSDM_H
#define GAMEBRYO_NIMAINSDM_H

#include "Gamebryo2.0/CORELIBS/NiSystem/NiSDMMacros.h"

// Type location src: OR PDB.
// CLASS NiMainSDM. Name src: Gamebryo 1.2.2.6
class NiMainSDM
{
public:
    // Args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007315F0 XB1.2.1 0x8262ABA8 PC1.2 0x00901A80 PC1.1 0x0078BE20 PC1.0 0x0078C080 XB1.0 ?.
    NiMainSDM();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00730D80 XB1.2.1 0x8262A128 PC1.2 0x00901210 PC1.1 0x0078B5B0 PC1.0 0x0078B810 XB1.0 ?.
    static void Init();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00731290 XB1.2.1 0x8262A7C0 PC1.2 0x00901720 PC1.1 0x0078BAC0 PC1.0 0x0078BD20 XB1.0 ?.
    static void Shutdown();

protected:
    // GLOBAL PC1.2.1 0x00B3FFB0 XB1.2.1 ? PC1.2 0x00BA4F34 PC1.1 0x00B6564C PC1.0 0x00B4B9D4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static bool ms_bInitialized;
};

#endif
