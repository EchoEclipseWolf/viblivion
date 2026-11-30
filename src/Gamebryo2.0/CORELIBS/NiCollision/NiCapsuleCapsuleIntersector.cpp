// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleCapsuleIntersector.cpp).
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleCapsuleIntersector.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSegment.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSqrDistance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"

// Args src: Gamebryo 2.3.0.1. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0096F7A0 XB1.2.1 0x8289BE60 PC1.2 0x006D0AE0 PC1.1 0x006B62A0 PC1.0 0x006B6110 XB1.0 ?.
NiCapsuleCapsuleIntersector::NiCapsuleCapsuleIntersector(const NiCapsuleBV& kCapsule0, const NiCapsuleBV& kCapsule1, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations) :
    NiIntersector(fMaxTime, fDerivativeTimeStep, fPseudodistanceThreshold,
        iMaxIterations),
    m_kCapsule0(kCapsule0),
    m_kCapsule1(kCapsule1)
{
    float fRadiusSum = kCapsule0.GetRadius() + kCapsule1.GetRadius();
    m_fInvRadiusSumSqr = 1.0f / (fRadiusSum * fRadiusSum);

    m_fParameter0 = NI_INFINITY;
    m_fParameter1 = NI_INFINITY;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0096F810 XB1.2.1 0x8289BED8 PC1.2 0x006D0B50 PC1.1 0x006B6300 PC1.0 0x006B6170 XB1.0 ?.
float NiCapsuleCapsuleIntersector::Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const
{
    NiSegment kSegment0 = m_kCapsule0.GetSegment();
    NiSegment kSegment1 = m_kCapsule1.GetSegment();
    kSegment0.m_kOrigin += fTime * kV0;
    kSegment1.m_kOrigin += fTime * kV1;

    float fPseudodistance = NiSqrDistance::Compute(kSegment0, kSegment1,
        m_fParameter0, m_fParameter1) * m_fInvRadiusSumSqr - 1.0f;

    return fPseudodistance;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0096F940 XB1.2.1 0x8289BFF0 PC1.2 0x006D0C80 PC1.1 0x006B6410 PC1.0 0x006B6280 XB1.0 ?.
void NiCapsuleCapsuleIntersector::ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1)
{
    NiPoint3 kSeg0 = m_kCapsule0.GetSegment().GetPoint(m_fParameter0);
    NiPoint3 kSeg1 = m_kCapsule1.GetSegment().GetPoint(m_fParameter1);

    if (m_eIntersectionType == IT_CONTACT)
    {
        kSeg0 += m_fContactTime * kV0;
        kSeg1 += m_fContactTime * kV1;
        m_kContactNormal = kSeg1 - kSeg0;
        m_kContactNormal.Unitize();
        m_kContactPoint = kSeg0 + m_kCapsule0.GetRadius() * m_kContactNormal;
    }
    else // m_eIntersectionType == IT_OVERLAP
    {
        // Capsules are initially intersecting.  Approximate the intersection
        // by the midpoint of the line segment connecting the two closest
        // points on the capsule axes.
        m_kContactPoint = 0.5f * (kSeg0 + kSeg1);

        if (kSeg1 != kSeg0)
        {
            m_kContactNormal = kSeg1 - kSeg0;
            m_kContactNormal.Unitize();
        }
        else
        {
            m_kContactNormal = NiPoint3::UNIT_Z;
        }
    }
}
