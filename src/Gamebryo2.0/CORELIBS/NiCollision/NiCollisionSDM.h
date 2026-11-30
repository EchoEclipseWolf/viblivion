// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCollisionSDM.h).
#ifndef GAMEBRYO_NICOLLISIONSDM_H
#define GAMEBRYO_NICOLLISIONSDM_H

#include "Gamebryo2.0/CORELIBS/NiSystem/NiSDMMacros.h"

// Type location src: OR PDB.
// CLASS NiCollisionSDM. Name src: Gamebryo 2.3.0.1
class NiCollisionSDM
{
public:
    // Name src: Gamebryo 2.3.0.1. Locals src: OR PDB. GLOBAL PC1.2.1 0x00BA9A68 XB1.2.1 ? PC1.2 0x00B3C224 PC1.1 0x00B00604 PC1.0 0x00AE694C XB1.0 ? `NiCollisionSDM::NiCollisionSDM'::`2'::siCounter
    // FUNCTION PC1.2.1 0x0095A250 XB1.2.1 ? PC1.2 0x006BB360 PC1.1 0x006A2650 PC1.0 0x006A24C0 XB1.0 ?.
    NiCollisionSDM();
    // Name & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00959F00 XB1.2.1 0x82888300 PC1.2 0x006BB010 PC1.1 0x006A2330 PC1.0 0x006A21A0 XB1.0 ?.
    static void Init();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0095A1B0 XB1.2.1 0x828886A8 PC1.2 0x006BB2C0 PC1.1 0x006A25A0 PC1.0 0x006A2410 XB1.0 ?.
    static void Shutdown();

protected:
    // GLOBAL PC1.2.1 0x00BA9A65 XB1.2.1 ? PC1.2 0x00B3C221 PC1.1 0x00B00601 PC1.0 0x00AE6949 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static bool ms_bInitialized;
};

#endif
