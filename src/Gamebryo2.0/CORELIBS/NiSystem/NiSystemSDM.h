// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiSystemSDM.h).
#ifndef GAMEBRYO_NISYSTEMSDM_H
#define GAMEBRYO_NISYSTEMSDM_H

#include "Gamebryo2.0/CORELIBS/NiSystem/NiSDMMacros.h"

// Type location src: OR PDB.
// CLASS NiSystemSDM. Name src: Gamebryo 1.2.2.6
class NiSystemSDM
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007489F0 XB1.2.1 0x8263EE20 PC1.2 0x008C5610 PC1.1 0x0079F5E0 PC1.0 0x0079F830 XB1.0 ?.
    static void Init();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00748A10 XB1.2.1 0x8263EE60 PC1.2 0x008C5630 PC1.1 0x0079F600 PC1.0 0x0079F850 XB1.0 ?.
    static void Shutdown();

protected:
    // GLOBAL PC1.2.1 0x00B407BD XB1.2.1 0x82A85C48 PC1.2 0x00BA4475 PC1.1 0x00B65810 PC1.0 0x00B4BB98 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static bool ms_bInitialized;
};

#endif
