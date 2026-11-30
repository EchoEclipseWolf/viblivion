// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleCapsuleIntersector.h).
#ifndef GAMEBRYO_NICAPSULECAPSULEINTERSECTOR_H
#define GAMEBRYO_NICAPSULECAPSULEINTERSECTOR_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiIntersector.h"

// Type location src: OR PDB.
// CLASS NiCapsuleCapsuleIntersector. Name src: EXE
class NiCapsuleCapsuleIntersector : public NiIntersector
{
public:
    // Args src: Gamebryo 2.3.0.1. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0096F7A0 XB1.2.1 0x8289BE60 PC1.2 0x006D0AE0 PC1.1 0x006B62A0 PC1.0 0x006B6110 XB1.0 ?.
    NiCapsuleCapsuleIntersector(const NiCapsuleBV& kCapsule0,
        const NiCapsuleBV& kCapsule1, float fMaxTime,
        float fDerivativeTimeStep = 0.001f,
        float fPseudodistanceThreshold = 0.0001f, int iMaxIterations = 32);
private:
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0096F810 XB1.2.1 0x8289BED8 PC1.2 0x006D0B50 PC1.1 0x006B6300 PC1.0 0x006B6170 XB1.0 ?.
    virtual float Pseudodistance(const NiPoint3& kV0,
        const NiPoint3& kV1, float fTime) const;
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0096F940 XB1.2.1 0x8289BFF0 PC1.2 0x006D0C80 PC1.1 0x006B6410 PC1.0 0x006B6280 XB1.0 ?.
    virtual void ComputeContactInformation(const NiPoint3& kV0,
        const NiPoint3& kV1);
    const NiCapsuleBV& m_kCapsule0;  // Name src: Gamebryo 2.3.0.1
    const NiCapsuleBV& m_kCapsule1;  // Name src: Gamebryo 2.3.0.1
    float m_fInvRadiusSumSqr;  // Name src: Gamebryo 2.3.0.1
    mutable float m_fParameter0;  // Name src: Gamebryo 2.3.0.1
    mutable float m_fParameter1;  // Name src: Gamebryo 2.3.0.1
};

#endif
