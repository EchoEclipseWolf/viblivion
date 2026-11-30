// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiSegment.cpp).
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSegment.h"

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00976A50 XB1.2.1 ? PC1.2 0x006D7D90 PC1.1 0x006BC580 PC1.0 0x006BC400 XB1.0 ?.
NiPoint3 NiSegment::GetPoint(float fS) const
{
    return m_kOrigin + (fS * m_kDirection);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00976AA0 XB1.2.1 ? PC1.2 0x006D7DE0 PC1.1 0x006BC5C0 PC1.0 0x006BC440 XB1.0 ?.
bool NiSegment::operator==(const NiSegment& segment) const
{
    return m_kOrigin.x == segment.m_kOrigin.x &&
        m_kOrigin.y == segment.m_kOrigin.y &&
        m_kOrigin.z == segment.m_kOrigin.z &&
        m_kDirection.x == segment.m_kDirection.x &&
        m_kDirection.y == segment.m_kDirection.y &&
        m_kDirection.z == segment.m_kDirection.z;
}
