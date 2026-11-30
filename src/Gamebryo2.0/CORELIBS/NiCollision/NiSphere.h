// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiSphere.h).
#ifndef GAMEBRYO_NISPHERE_H
#define GAMEBRYO_NISPHERE_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

// Type location src: FNV PDB.
// CLASS NiSphere. Name src: Gamebryo 1.2.2.6
class NiSphere
{
public:
    bool operator==(const NiSphere& kSphere) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool operator!=(const NiSphere& sphere) const
    {
        return !(*this == sphere);
    }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00975DB0 XB1.2.1 ? PC1.2 0x006D7240 PC1.1 0x006BBC60 PC1.0 F0x0072A490 XB1.0 ?.
    void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00975DD0 XB1.2.1 ? PC1.2 0x006D7260 PC1.1 F0x006BBC60 PC1.0 F0x0072A490 XB1.0 ?.
    void SaveBinary(NiStream& kStream);

    NiPoint3 m_kCenter;  // Name src: Gamebryo 1.2.2.6
    float m_fRadius;  // Name src: Gamebryo 1.2.2.6
};

#endif
