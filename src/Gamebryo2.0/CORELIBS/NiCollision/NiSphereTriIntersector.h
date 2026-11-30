// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiSphereTriIntersector.h).
#ifndef GAMEBRYO_NISPHERETRIINTERSECTOR_H
#define GAMEBRYO_NISPHERETRIINTERSECTOR_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiIntersector.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSphereBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiTrigon.h"

// Type location src: OR PDB.
// CLASS NiSphereTriIntersector. Name src: EXE
class NiSphereTriIntersector : public NiIntersector
{
public:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x009767D0 XB1.2.1 0x828A1658 PC1.2 0x006D7B10 PC1.1 0x006BC310 PC1.0 0x006BC190 XB1.0 ?.
    NiSphereTriIntersector(const NiSphereBV& kSphere, const NiPoint3& kP0,
        const NiPoint3& kP1, const NiPoint3& kP2, float fMaxTime,
        float fDerivativeTimeStep = 0.001f,
        float fPseudodistanceThreshold = 0.0001f, int iMaxIterations = 32);
private:
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00976590 XB1.2.1 0x828A1568 PC1.2 0x006D7A20 PC1.1 0x006BC130 PC1.0 0x006BBFB0 XB1.0 ?.
    virtual float Pseudodistance(const NiPoint3& kV0,
        const NiPoint3& kV1, float fTime) const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00976680 XB1.2.1 ? PC1.2 F0x006D5450 PC1.1 0x006BC200 PC1.0 0x006BC080 XB1.0 ?.
    virtual void ComputeContactInformation(const NiPoint3& kV0,
        const NiPoint3& kV1);
    const NiSphereBV& m_kSphere;  // Name src: Gamebryo 2.3.0.1
    NiTrigon m_kTri;  // Name src: Gamebryo 2.3.0.1
    float m_fInvRadiusSqr;  // Name src: Gamebryo 2.3.0.1
    mutable float m_fParameter0;  // Name src: Gamebryo 2.3.0.1
    mutable float m_fParameter1;  // Name src: Gamebryo 2.3.0.1
};

#endif
