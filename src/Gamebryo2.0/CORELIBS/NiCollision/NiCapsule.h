// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCapsule.h).
#ifndef GAMEBRYO_NICAPSULE_H
#define GAMEBRYO_NICAPSULE_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiSegment.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

// Type location src: OR PDB.
// CLASS NiCapsule. Name src: Gamebryo 1.2.2.6
class NiCapsule
{
public:
    bool operator==(const NiCapsule& kCapsule) const;
    NiSegment m_kSegment;  // Name src: Gamebryo 1.2.2.6
    float m_fRadius;  // Name src: Gamebryo 1.2.2.6
};

#endif
