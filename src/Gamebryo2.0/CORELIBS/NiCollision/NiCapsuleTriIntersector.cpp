// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleTriIntersector.cpp).
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleTriIntersector.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSegment.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSqrDistance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00974110 XB1.2.1 0x8289F5B8 PC1.2 0x006D55A0 PC1.1 0x006BA2D0 PC1.0 0x006BA140 XB1.0 ?.
NiCapsuleTriIntersector::NiCapsuleTriIntersector(const NiCapsuleBV& kCapsule, const NiPoint3& kP0, const NiPoint3& kP1, const NiPoint3& kP2, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations) :
    NiIntersector(fMaxTime, fDerivativeTimeStep, fPseudodistanceThreshold,
        iMaxIterations),
    m_kCapsule(kCapsule)
{
    m_kTri.m_kOrigin = kP0;
    m_kTri.m_kEdge0 = kP1 - kP0;
    m_kTri.m_kEdge1 = kP2 - kP0;
    m_fInvRadiusSqr = 1.0f / (kCapsule.GetRadius() * kCapsule.GetRadius());
    m_fParameter0 = NI_INFINITY;
    m_fParameter1 = NI_INFINITY;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00974000 XB1.2.1 0x8289F368 PC1.2 0x006D5340 PC1.1 0x006BA1D0 PC1.0 0x006BA040 XB1.0 ?.
float NiCapsuleTriIntersector::Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const
{
    NiSegment kMSegment = m_kCapsule.GetSegment();
    kMSegment.m_kOrigin += fTime * kV0;
    NiTrigon kMTri = m_kTri;
    kMTri.m_kOrigin += fTime * kV1;

    float fSegParameter;
    float fPseudodistance = NiSqrDistance::Compute(kMSegment, kMTri,
        fSegParameter, m_fParameter0, m_fParameter1) * m_fInvRadiusSqr - 1.0f;

    return fPseudodistance;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00976680 XB1.2.1 ? PC1.2 0x006D5450 PC1.1 F0x006BC200 PC1.0 F0x006BC080 XB1.0 ?.
void NiCapsuleTriIntersector::ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1)
{
    m_kContactPoint = m_kTri.m_kOrigin + m_fParameter0 * m_kTri.m_kEdge0 +
        m_fParameter1 * m_kTri.m_kEdge1;

    m_kContactNormal = -m_kTri.GetNormal();

    if (m_eIntersectionType == IT_CONTACT)
        m_kContactPoint += m_fContactTime * kV1;
}
