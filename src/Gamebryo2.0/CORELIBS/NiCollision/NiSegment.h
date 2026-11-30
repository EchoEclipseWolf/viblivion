// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiSegment.h).
#ifndef GAMEBRYO_NISEGMENT_H
#define GAMEBRYO_NISEGMENT_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

// Type location src: OR PDB.
// CLASS NiSegment. Name src: Gamebryo 1.2.2.6
class NiSegment
{
public:
    bool operator==(const NiSegment& kSegment) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00976A50 XB1.2.1 ? PC1.2 0x006D7D90 PC1.1 0x006BC580 PC1.0 0x006BC400 XB1.0 ?.
    NiPoint3 GetPoint(float fS) const;
    NiPoint3 m_kOrigin;  // Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kDirection;  // Name src: Gamebryo 1.2.2.6
};

#endif
