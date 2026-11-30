// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCapsule.cpp).
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0096F0A0 XB1.2.1 0x8289B688 PC1.2 0x006D03C0 PC1.1 0x006B5C80 PC1.0 0x006B5AF0 XB1.0 ?.
bool NiCapsule::operator==(const NiCapsule& capsule) const
{
    return m_kSegment == capsule.m_kSegment &&
        m_fRadius == capsule.m_fRadius;
}
