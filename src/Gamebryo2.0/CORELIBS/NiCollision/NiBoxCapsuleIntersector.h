// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiBoxCapsuleIntersector.h).
#ifndef GAMEBRYO_NIBOXCAPSULEINTERSECTOR_H
#define GAMEBRYO_NIBOXCAPSULEINTERSECTOR_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoxBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiIntersector.h"

// Type location src: OR PDB.
// CLASS NiBoxCapsuleIntersector. Name src: EXE
class NiBoxCapsuleIntersector : public NiIntersector
{
public:
    // Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00974250 XB1.2.1 0x8289F780 PC1.2 0x006D56E0 PC1.1 0x006BA430 PC1.0 0x006BA2A0 XB1.0 ?.
    NiBoxCapsuleIntersector(const NiBoxBV& kBox, const NiCapsuleBV& kCapsule,
        float fMaxTime, float fDerivativeTimeStep = 0.001f,
        float fPseudodistanceThreshold = 0.0001f, int iMaxIterations = 32);
private:
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x009742C0 XB1.2.1 0x8289F7F8 PC1.2 0x006D5750 PC1.1 0x006BA4A0 PC1.0 0x006BA310 XB1.0 ?.
    virtual float Pseudodistance(const NiPoint3& kV0,
        const NiPoint3& kV1, float fTime) const;
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x009743D0 XB1.2.1 0x8289F908 PC1.2 0x006D5860 PC1.1 0x006BA5A0 PC1.0 0x006BA410 XB1.0 ?.
    virtual void ComputeContactInformation(const NiPoint3& kV0,
        const NiPoint3& kV1);
    const NiBoxBV& m_kBox;  // Name src: Gamebryo 2.3.0.1
    const NiCapsuleBV& m_kCapsule;  // Name src: Gamebryo 2.3.0.1
    float m_fInvRadiusSqr;  // Name src: Gamebryo 2.3.0.1
    mutable float m_afParameter[3];  // Name src: Gamebryo 2.3.0.1
};

#endif
