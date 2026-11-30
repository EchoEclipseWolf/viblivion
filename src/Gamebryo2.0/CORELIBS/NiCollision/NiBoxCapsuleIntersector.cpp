// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiBoxCapsuleIntersector.cpp).
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBox.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoxCapsuleIntersector.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSegment.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSqrDistance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"

// Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00974250 XB1.2.1 0x8289F780 PC1.2 0x006D56E0 PC1.1 0x006BA430 PC1.0 0x006BA2A0 XB1.0 ?.
NiBoxCapsuleIntersector::NiBoxCapsuleIntersector(const NiBoxBV& kBox, const NiCapsuleBV& kCapsule, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations) :
    NiIntersector(fMaxTime, fDerivativeTimeStep, fPseudodistanceThreshold,
        iMaxIterations),
    m_kBox(kBox),
    m_kCapsule(kCapsule)
{
    m_fInvRadiusSqr = 1.0f / (kCapsule.GetRadius() * kCapsule.GetRadius());

    for (int i = 0; i < 3; i++)
        m_afParameter[i] = NI_INFINITY;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x009742C0 XB1.2.1 0x8289F7F8 PC1.2 0x006D5750 PC1.1 0x006BA4A0 PC1.0 0x006BA310 XB1.0 ?.
float NiBoxCapsuleIntersector::Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const
{
    NiBox kMBox = m_kBox.GetBox();
    kMBox.m_kCenter += fTime * kV0;
    NiSegment kMSegment = m_kCapsule.GetSegment();
    kMSegment.m_kOrigin += fTime * kV1;

    float fS;
    float fPseudodistance = NiSqrDistance::Compute(kMSegment, kMBox, fS,
        m_afParameter[0], m_afParameter[1], m_afParameter[2]) *
        m_fInvRadiusSqr - 1.0f;

    return fPseudodistance;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x009743D0 XB1.2.1 0x8289F908 PC1.2 0x006D5860 PC1.1 0x006BA5A0 PC1.0 0x006BA410 XB1.0 ?.
void NiBoxCapsuleIntersector::ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1)
{
    m_kContactPoint = m_kBox.GetCenter() + m_fContactTime * kV0;
    int i, aiSign[3];
    for (i = 0; i < 3; i++)
    {
        m_kContactPoint += m_afParameter[i] * m_kBox.GetAxis(i);

        if (m_afParameter[i] == -m_kBox.GetExtent(i))
            aiSign[i] = -1;
        else if (m_afParameter[i] == m_kBox.GetExtent(i))
            aiSign[i] = 1;
        else
            aiSign[i] = 0;
    }

    NiPoint3 kRelVel = kV1 - kV0;
    m_kContactNormal = m_kBox.GetNormal(aiSign[0], aiSign[1], aiSign[2],
        kRelVel);
}
