// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleSphereIntersector.h).
#ifndef GAMEBRYO_NICAPSULESPHEREINTERSECTOR_H
#define GAMEBRYO_NICAPSULESPHEREINTERSECTOR_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiIntersector.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSphereBV.h"

// Type location src: OR PDB.
// CLASS NiCapsuleSphereIntersector. Name src: EXE
class NiCapsuleSphereIntersector : public NiIntersector
{
public:
    // Args src: Gamebryo 2.3.0.1. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0096F3C0 XB1.2.1 0x8289B9C8 PC1.2 0x006D0700 PC1.1 0x006B5F30 PC1.0 0x006B5DA0 XB1.0 ?.
    NiCapsuleSphereIntersector(const NiCapsuleBV& kCapsule,
        const NiSphereBV& kSphere, float fMaxTime,
        float fDerivativeTimeStep = 0.001f,
        float fPseudodistanceThreshold = 0.0001f, int iMaxIterations = 32);
private:
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0096F430 XB1.2.1 0x8289BA38 PC1.2 0x006D0770 PC1.1 0x006B5F90 PC1.0 0x006B5E00 XB1.0 ?.
    virtual float Pseudodistance(const NiPoint3& kV0,
        const NiPoint3& kV1, float fTime) const;
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0096F530 XB1.2.1 0x8289BB28 PC1.2 0x006D0870 PC1.1 0x006B6070 PC1.0 0x006B5EE0 XB1.0 ?.
    virtual void ComputeContactInformation(const NiPoint3& kV0,
        const NiPoint3& kV1);

    const NiCapsuleBV& m_kCapsule;  // Name src: Gamebryo 2.3.0.1
    const NiSphereBV& m_kSphere;  // Name src: Gamebryo 2.3.0.1
    float m_fInvRadiusSumSqr;  // Name src: Gamebryo 2.3.0.1
    mutable float m_fParameter;  // Name src: Gamebryo 2.3.0.1
};

#endif
