// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiParallelogram.h).
#ifndef GAMEBRYO_NIPARALLELOGRAM_H
#define GAMEBRYO_NIPARALLELOGRAM_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

// Type location src: Gamebryo 1.2.2.6.
// CLASS NiParallelogram. Name src: Gamebryo 1.2.2.6
class NiParallelogram
{
public:
    // parallelogram is P(t) = B + s0*E0 + s1*E1 for (s0,s1) in [0,1]^2
    NiPoint3 m_kOrigin;  // Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kEdge0;  // Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kEdge1;  // Name src: Gamebryo 1.2.2.6

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3 GetPoint(float fS0, float fS1) const;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void LoadBinary(NiStream& kStream);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SaveBinary(NiStream& kStream);
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint3 NiParallelogram::GetPoint(float fS0, float fS1) const
{
    return m_kOrigin + fS0 * m_kEdge0 + fS1 * m_kEdge1;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiParallelogram::LoadBinary(NiStream& kStream)
{
    m_kOrigin.LoadBinary(kStream);
    m_kEdge0.LoadBinary(kStream);
    m_kEdge1.LoadBinary(kStream);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiParallelogram::SaveBinary(NiStream& kStream)
{
    m_kOrigin.SaveBinary(kStream);
    m_kEdge0.SaveBinary(kStream);
    m_kEdge1.SaveBinary(kStream);
}

#endif
