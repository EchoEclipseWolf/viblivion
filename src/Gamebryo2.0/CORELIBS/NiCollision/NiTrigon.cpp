// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiTrigon.cpp).
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiTrigon.h"

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPoint3 NiTrigon::GetPoint(float parameter0, float parameter1) const
{
    return m_kOrigin + parameter0 * m_kEdge0 + parameter1 * m_kEdge1;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009741F0 XB1.2.1 ? PC1.2 0x006D5680 PC1.1 0x006BA3C0 PC1.0 0x006BA230 XB1.0 ?.
NiPoint3 NiTrigon::GetNormal() const
{
    NiPoint3 kNormal = m_kEdge0.Cross(m_kEdge1);
    kNormal.Unitize();
    return kNormal;
}
