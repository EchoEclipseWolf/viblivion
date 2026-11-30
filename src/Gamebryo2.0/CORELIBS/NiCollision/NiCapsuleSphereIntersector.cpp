// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleSphereIntersector.cpp).
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleSphereIntersector.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSegment.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSqrDistance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"

// Args src: Gamebryo 2.3.0.1. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0096F3C0 XB1.2.1 0x8289B9C8 PC1.2 0x006D0700 PC1.1 0x006B5F30 PC1.0 0x006B5DA0 XB1.0 ?.
NiCapsuleSphereIntersector::NiCapsuleSphereIntersector(const NiCapsuleBV& kCapsule, const NiSphereBV& kSphere, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations) :
    NiIntersector(fMaxTime, fDerivativeTimeStep, fPseudodistanceThreshold,
        iMaxIterations),
    m_kCapsule(kCapsule),
    m_kSphere(kSphere)
{
    float fRadiusSum = kCapsule.GetRadius() + kSphere.GetRadius();
    m_fInvRadiusSumSqr = 1.0f / (fRadiusSum * fRadiusSum);

    m_fParameter = NI_INFINITY;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0096F430 XB1.2.1 0x8289BA38 PC1.2 0x006D0770 PC1.1 0x006B5F90 PC1.0 0x006B5E00 XB1.0 ?.
float NiCapsuleSphereIntersector::Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const
{
    NiSegment kMSegment = m_kCapsule.GetSegment();
    kMSegment.m_kOrigin += fTime * kV0;
    NiPoint3 kMCenter = m_kSphere.GetCenter() + fTime * kV1;

    float fPseudodistance = NiSqrDistance::Compute(kMCenter, kMSegment,
        m_fParameter) * m_fInvRadiusSumSqr - 1.0f;

    return fPseudodistance;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0096F530 XB1.2.1 0x8289BB28 PC1.2 0x006D0870 PC1.1 0x006B6070 PC1.0 0x006B5EE0 XB1.0 ?.
void NiCapsuleSphereIntersector::ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1)
{
    NiPoint3 kSeg = m_kCapsule.GetSegment().GetPoint(m_fParameter);
    NiPoint3 kCen = m_kSphere.GetCenter();

    if (m_eIntersectionType == IT_CONTACT)
    {
        kSeg += m_fContactTime * kV0;
        kCen += m_fContactTime * kV1;
        m_kContactNormal = kCen - kSeg;
        m_kContactNormal.Unitize();
        m_kContactPoint = kSeg + m_kCapsule.GetRadius() * m_kContactNormal;
    }
    else // m_eIntersectionType == IT_OVERLAP
    {
        // Capsule and sphere are initially intersecting.  Approximate the
        // intersection by the midpoint of the line segment connecting the
        // closest point on the capsule axis to the sphere center.
        // points on the capsule axes.
        m_kContactPoint = 0.5f * (kSeg + kCen);

        if (kSeg != kCen)
        {
            m_kContactNormal = kCen - kSeg;
            m_kContactNormal.Unitize();
        }
        else
        {
            m_kContactNormal = NiPoint3::UNIT_Z;
        }
    }
}
