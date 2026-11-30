// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiParticleSDM.h).
#ifndef GAMEBRYO_NIPARTICLESDM_H
#define GAMEBRYO_NIPARTICLESDM_H

#include "Gamebryo2.0/CORELIBS/NiSystem/NiSDMMacros.h"

// Type location src: OR PDB.
// CLASS NiParticleSDM. Name src: Gamebryo 2.3.0.1
class NiParticleSDM
{
public:
    // Name src: Gamebryo 2.3.0.1. Locals src: OR PDB. GLOBAL PC1.2.1 0x00B40818 XB1.2.1 ? PC1.2 0x00BA519C PC1.1 0x00B62594 PC1.0 0x00B4892C XB1.0 ? `NiParticleSDM::NiParticleSDM'::`2'::siCounter
    // FUNCTION PC1.2.1 0x00749280 XB1.2.1 ? PC1.2 0x0090E920 PC1.1 0x00721A80 PC1.0 0x00721D00 XB1.0 ?.
    NiParticleSDM();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00748D20 XB1.2.1 0x82641508 PC1.2 0x0090E3C0 PC1.1 0x00721520 PC1.0 0x007217A0 XB1.0 ?.
    static void Init();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00749060 XB1.2.1 0x82641270 PC1.2 0x0090E700 PC1.1 0x00721860 PC1.0 0x00721AE0 XB1.0 ?.
    static void Shutdown();

protected:
    // GLOBAL PC1.2.1 0x00B407C0 XB1.2.1 ? PC1.2 0x00BA5144 PC1.1 0x00B62538 PC1.0 0x00B488D0 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static bool ms_bInitialized;
};

#endif
