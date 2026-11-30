// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiSphereTriIntersector.cpp).
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSphereTriIntersector.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSqrDistance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x009767D0 XB1.2.1 0x828A1658 PC1.2 0x006D7B10 PC1.1 0x006BC310 PC1.0 0x006BC190 XB1.0 ?.
NiSphereTriIntersector::NiSphereTriIntersector(const NiSphereBV& kSphere, const NiPoint3& kP0, const NiPoint3& kP1, const NiPoint3& kP2, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations) :
    NiIntersector(fMaxTime, fDerivativeTimeStep, fPseudodistanceThreshold,
        iMaxIterations),
    m_kSphere(kSphere)
{
    m_kTri.m_kOrigin = kP0;
    m_kTri.m_kEdge0 = kP1 - kP0;
    m_kTri.m_kEdge1 = kP2 - kP0;
    m_fInvRadiusSqr = 1.0f / (kSphere.GetRadius() * kSphere.GetRadius());
    m_fParameter0 = NI_INFINITY;
    m_fParameter1 = NI_INFINITY;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00976590 XB1.2.1 0x828A1568 PC1.2 0x006D7A20 PC1.1 0x006BC130 PC1.0 0x006BBFB0 XB1.0 ?.
float NiSphereTriIntersector::Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const
{
    NiPoint3 kMCenter = m_kSphere.GetCenter() + fTime * kV0;
    NiTrigon kMTri = m_kTri;
    kMTri.m_kOrigin += fTime * kV1;

    float fPseudodistance = NiSqrDistance::Compute(kMCenter, kMTri,
        m_fParameter0, m_fParameter1) * m_fInvRadiusSqr - 1.0f;

    return fPseudodistance;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00976680 XB1.2.1 ? PC1.2 F0x006D5450 PC1.1 0x006BC200 PC1.0 0x006BC080 XB1.0 ?.
void NiSphereTriIntersector::ComputeContactInformation(
    const NiPoint3& kV0, const NiPoint3& kV1)
{
    m_kContactPoint = m_kTri.m_kOrigin + m_fParameter0 * m_kTri.m_kEdge0 +
        m_fParameter1 * m_kTri.m_kEdge1;
    m_kContactNormal = -m_kTri.GetNormal();
    if (m_eIntersectionType == IT_CONTACT)
        m_kContactPoint += m_fContactTime * kV1;
}
