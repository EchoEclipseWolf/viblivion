// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiBoxSphereIntersector.h).
#ifndef GAMEBRYO_NIBOXSPHEREINTERSECTOR_H
#define GAMEBRYO_NIBOXSPHEREINTERSECTOR_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoxBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiIntersector.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSphereBV.h"

// Type location src: OR PDB.
// CLASS NiBoxSphereIntersector. Name src: EXE
class NiBoxSphereIntersector : public NiIntersector
{
public:
    // Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00974600 XB1.2.1 0x8289FAA0 PC1.2 0x006D5A90 PC1.1 0x006BA7A0 PC1.0 0x006BA610 XB1.0 ?.
    NiBoxSphereIntersector(const NiBoxBV& kBox, const NiSphereBV& kSphere,
        float fMaxTime, float fDerivativeTimeStep = 0.001f,
        float fPseudodistanceThreshold = 0.0001f, int iMaxIterations = 32);
private:
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00974670 XB1.2.1 0x8289FB18 PC1.2 0x006D5B00 PC1.1 0x006BA810 PC1.0 0x006BA680 XB1.0 ?.
    virtual float Pseudodistance(const NiPoint3& kV0,
        const NiPoint3& kV1, float fTime) const;
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00974760 XB1.2.1 0x8289FC00 PC1.2 0x006D5BF0 PC1.1 0x006BA8E0 PC1.0 0x006BA750 XB1.0 ?.
    virtual void ComputeContactInformation(const NiPoint3& kV0,
        const NiPoint3& kV1);
    const NiBoxBV& m_kBox;  // Name src: Gamebryo 2.3.0.1
    const NiSphereBV& m_kSphere;  // Name src: Gamebryo 2.3.0.1
    float m_fInvRadiusSqr;  // Name src: Gamebryo 2.3.0.1
    mutable float m_afParameter[3];  // Name src: Gamebryo 2.3.0.1
};

#endif
