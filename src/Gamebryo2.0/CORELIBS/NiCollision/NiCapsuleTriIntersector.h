// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleTriIntersector.h).
#ifndef GAMEBRYO_NICAPSULETRIINTERSECTOR_H
#define GAMEBRYO_NICAPSULETRIINTERSECTOR_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiIntersector.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiTrigon.h"

// Type location src: OR PDB.
// CLASS NiCapsuleTriIntersector. Name src: EXE
class NiCapsuleTriIntersector : public NiIntersector
{
public:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00974110 XB1.2.1 0x8289F5B8 PC1.2 0x006D55A0 PC1.1 0x006BA2D0 PC1.0 0x006BA140 XB1.0 ?.
    NiCapsuleTriIntersector(const NiCapsuleBV& kCapsule, const NiPoint3& kP0,
        const NiPoint3& kP1, const NiPoint3& kP2, float fMaxTime,
        float fDerivativeTimeStep = 0.001f,
        float fPseudodistanceThreshold = 0.0001f, int iMaxIterations = 32);
private:
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00974000 XB1.2.1 0x8289F368 PC1.2 0x006D5340 PC1.1 0x006BA1D0 PC1.0 0x006BA040 XB1.0 ?.
    virtual float Pseudodistance(const NiPoint3& kV0,
        const NiPoint3& kV1, float fTime) const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x00976680 XB1.2.1 ? PC1.2 0x006D5450 PC1.1 F0x006BC200 PC1.0 F0x006BC080 XB1.0 ?.
    virtual void ComputeContactInformation(const NiPoint3& kV0,
        const NiPoint3& kV1);
    const NiCapsuleBV& m_kCapsule;  // Name src: Gamebryo 2.3.0.1
    NiTrigon m_kTri;  // Name src: Gamebryo 2.3.0.1
    float m_fInvRadiusSqr;  // Name src: Gamebryo 2.3.0.1
    mutable float m_fParameter0;  // Name src: Gamebryo 2.3.0.1
    mutable float m_fParameter1;  // Name src: Gamebryo 2.3.0.1
};

#endif
