// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationSDM.h).
#ifndef GAMEBRYO_NIANIMATIONSDM_H
#define GAMEBRYO_NIANIMATIONSDM_H

#include "Gamebryo2.0/CORELIBS/NiSystem/NiSDMMacros.h"

// Type location src: OR PDB.
// CLASS NiAnimationSDM. Name src: Gamebryo 1.2.2.6
class NiAnimationSDM
{
public:
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB. GLOBAL PC1.2.1 0x00B3CA30 XB1.2.1 ? PC1.2 0x00BA7638 PC1.1 0x00B01798 PC1.0 0x00AE7B18 XB1.0 ? `NiAnimationSDM::NiAnimationSDM'::`2'::siCounter
    // FUNCTION PC1.2.1 0x006C34A0 XB1.2.1 ? PC1.2 0x0095E6F0 PC1.1 0x006F0AA0 PC1.0 0x006F0C20 XB1.0 ?.
    NiAnimationSDM();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C2DB0 XB1.2.1 0x8265C3C0 PC1.2 0x0095E000 PC1.1 0x006F03B0 PC1.0 0x006F0530 XB1.0 ?.
    static void Init();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C31F0 XB1.2.1 0x8265C958 PC1.2 0x0095E440 PC1.1 0x006F07F0 PC1.0 0x006F0970 XB1.0 ?.
    static void Shutdown();

protected:
    // GLOBAL PC1.2.1 0x00B3C9D8 XB1.2.1 ? PC1.2 0x00BA75E0 PC1.1 0x00B0173C PC1.0 0x00AE7ABC XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static bool ms_bInitialized;
};

#endif
