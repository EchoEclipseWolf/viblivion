// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiBoxSphereIntersector.cpp).
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBox.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoxSphereIntersector.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSqrDistance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"

// Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00974600 XB1.2.1 0x8289FAA0 PC1.2 0x006D5A90 PC1.1 0x006BA7A0 PC1.0 0x006BA610 XB1.0 ?.
NiBoxSphereIntersector::NiBoxSphereIntersector(const NiBoxBV& kBox, const NiSphereBV& kSphere, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations) :
    NiIntersector(fMaxTime, fDerivativeTimeStep, fPseudodistanceThreshold,
        iMaxIterations),
    m_kBox(kBox),
    m_kSphere(kSphere)
{
    m_fInvRadiusSqr = 1.0f / (kSphere.GetRadius() * kSphere.GetRadius());

    for (int i = 0; i < 3; i++)
        m_afParameter[i] = NI_INFINITY;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00974670 XB1.2.1 0x8289FB18 PC1.2 0x006D5B00 PC1.1 0x006BA810 PC1.0 0x006BA680 XB1.0 ?.
float NiBoxSphereIntersector::Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const
{
    NiBox kMBox = m_kBox.GetBox();
    kMBox.m_kCenter += fTime * kV0;
    NiPoint3 kMCenter = m_kSphere.GetCenter() + fTime * kV1;

    float fPseudodistance = NiSqrDistance::Compute(kMCenter, kMBox,
        m_afParameter[0], m_afParameter[1], m_afParameter[2]) *
        m_fInvRadiusSqr - 1.0f;

    return fPseudodistance;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00974760 XB1.2.1 0x8289FC00 PC1.2 0x006D5BF0 PC1.1 0x006BA8E0 PC1.0 0x006BA750 XB1.0 ?.
void NiBoxSphereIntersector::ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1)
{
    if (m_eIntersectionType == IT_CONTACT)
    {
        m_kContactPoint = m_kBox.GetCenter() + m_fContactTime * kV0;
        for (int i = 0; i < 3; i++)
            m_kContactPoint += m_afParameter[i] * m_kBox.GetAxis(i);

        // Use the direction vector from the sphere center to the closest
        // point for the normal vector.
        NiPoint3 kMCenter = m_kSphere.GetCenter() + m_fContactTime * kV1;
        m_kContactNormal = kMCenter - m_kContactPoint;
        m_kContactNormal.Unitize();
    }
    else  // m_eIntersectionType == IT_OVERLAP
    {
        float fEpsilon = 1e-05f;
        float fDeltaVSqr = kV1.SqrLength() - kV0.SqrLength();

        if (fDeltaVSqr < -fEpsilon)
        {
            // The box is moving faster than the sphere.  Choose the
            // contact point on the sphere.
            NiPoint3 kV0Unit = kV0;
            kV0Unit.Unitize();
            NiPoint3 kNormal1 = (m_kBox.GetCenter() -
                (2.0f * m_kSphere.GetRadius()) * kV0Unit) -
                m_kSphere.GetCenter();
            kNormal1.Unitize();
            m_kContactPoint = m_kSphere.GetCenter() +
                kNormal1 * m_kSphere.GetRadius();
            m_kContactNormal = -kNormal1;
            return;
        }

        if (fDeltaVSqr > fEpsilon) 
        {
            // The sphere is moving faster than the box.  Choose the
            // contact point on the box.
            m_kContactPoint = m_kBox.GetCenter();
            for (int i = 0; i < 3; i++)
                m_kContactPoint += m_afParameter[i] * m_kBox.GetAxis(i);
        }
        else
        {
            // The box and sphere are moving with the same velocity.  Choose
            // the contact point to be the average of the centers.
            m_kContactPoint = (m_kSphere.GetCenter() + m_kBox.GetCenter())
                * 0.5f;
        }

        // Use the direction vector from the sphere center to the closest
        // point for the normal vector.
        m_kContactNormal =  m_kSphere.GetCenter() - m_kContactPoint;
        m_kContactNormal.Unitize();
    }
}
