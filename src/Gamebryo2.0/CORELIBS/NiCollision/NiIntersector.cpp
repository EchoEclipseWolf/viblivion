// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiIntersector.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiIntersector.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"

namespace
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void SetContactPoint(NiPoint3& point, float x, float y, float z)
    {
        point.x = x;
        point.y = y;
        point.z = z;
    }
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0096F0E0 XB1.2.1 0x8289B700 PC1.2 0x006D0400 PC1.1 0x006B5CC0 PC1.0 0x006B5B30 XB1.0 ?.
NiIntersector::NiIntersector(float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations) :
    m_kContactPoint(NI_INFINITY, NI_INFINITY, NI_INFINITY),
    m_kContactNormal(NI_INFINITY, NI_INFINITY, NI_INFINITY)
{
    m_fMaxTime = (fMaxTime > 0.0f ? fMaxTime : FLT_EPSILON);

    m_fMaxTime = fMaxTime;
    m_fDerivativeTimeStep = fDerivativeTimeStep;
    m_fInvDerivativeTimeStep = 1.0f / fDerivativeTimeStep;
    m_fPseudodistanceThreshold = fPseudodistanceThreshold;
    m_iMaxIterations = iMaxIterations;
    m_eIntersectionType = IT_INVALID;
    m_fContactTime = NI_INFINITY;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0096F160 XB1.2.1 0x8289B6E8 PC1.2 0x006D0480 PC1.1 0x006B5D40 PC1.0 0x006B5BB0 XB1.0 ?.
void NiIntersector::Test(const NiPoint3& kV0, const NiPoint3& kV1)
{
    Find(kV0, kV1);
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0096F170 XB1.2.1 0x8289B768 PC1.2 0x006D0490 PC1.1 0x006B5D50 PC1.0 0x006B5BC0 XB1.0 ?.
void NiIntersector::Find(const NiPoint3& kV0, const NiPoint3& kV1)
{
    // Analyze the initial configuration of the objects.
    float fT0 = 0.0f;
    float fF0 = Pseudodistance(kV0, kV1, 0.0f);

    if (fF0 <= -m_fPseudodistanceThreshold)
    {
        // Objects are (significantly) overlapping.
        m_eIntersectionType = IT_OVERLAP;
        m_fContactTime = 0.0f;
        ComputeContactInformation(kV0, kV1);
        return;
    }

    if (fF0 <= FLT_EPSILON)
    {
        // Objects are (nearly) in tangential contact.
        m_eIntersectionType = IT_CONTACT;
        m_fContactTime = 0.0f;
        ComputeContactInformation(kV0, kV1);
        return;
    }

    // The objects are not currently in contact or overlapping.  If the
    // relative velocity between them is zero, they cannot intersect at a
    // later time.
    if (kV0 == kV1)
    {
        m_eIntersectionType = IT_EMPTY;
        m_fContactTime = NI_INFINITY;
        return;
    }

    // Estimate the derivative F'(t0).
    float fT1 = fT0 - m_fDerivativeTimeStep;
    float fF1 = Pseudodistance(kV0, kV1, fT1);
    float fFDer0 = (fF0 - fF1) * m_fInvDerivativeTimeStep;
    if (fFDer0 >= 0.0f)
    {
        // The objects are moving apart.
        m_eIntersectionType = IT_EMPTY;
        m_fContactTime = NI_INFINITY;
        return;
    }

    // Check if the objects are not intersecting, yet still moving
    // towards each other at maximum time.  If this is the case, the
    // objects do not intersect on the specified time interval.
    float fF2 = Pseudodistance(kV0, kV1, m_fMaxTime);
    if (fF2 > 0.0f)
    {
        // Estimate the derivative F'(tmax).
        fT1 = m_fMaxTime - m_fDerivativeTimeStep;
        fF1 = Pseudodistance(kV0, kV1, fT1);
        float fFDer1 = (fF2 - fF1) * m_fInvDerivativeTimeStep;
        if (fFDer1 < 0.0f)
        {
            // The objects are moving towards each other and do not
            // intersect during the specified time interval.
            m_eIntersectionType = IT_EMPTY;
            m_fContactTime = NI_INFINITY;
            return;
        }
    }

    // This looks like Newton's Method for root finding, but since the
    // derivative is estimated, this is really the Secant Method.
    for (int i = 1; i <= m_iMaxIterations; i++)
    {
        fT0 -= fF0 / fFDer0;
        if (fT0 > m_fMaxTime)
        {
            // The objects do not intersect during the specified time
            // interval.
            m_eIntersectionType = IT_EMPTY;
            m_fContactTime = NI_INFINITY;
            return;
        }

        fF0 = Pseudodistance(kV0, kV1, fT0);
        if (fF0 <= m_fPseudodistanceThreshold)
        {
            m_eIntersectionType = IT_CONTACT;
            m_fContactTime = fT0;
            ComputeContactInformation(kV0, kV1);
            return;
        }

        fT1 = fT0 - m_fDerivativeTimeStep;
        fF1 = Pseudodistance(kV0, kV1, fT1);
        fFDer0 = (fF0 - fF1) * m_fInvDerivativeTimeStep;
        if (fFDer0 >= 0.0f)
        {
            // The objects are moving apart.
            m_eIntersectionType = IT_EMPTY;
            m_fContactTime = NI_INFINITY;
            return;
        }
    }

    // Newton's method failed to converge, but we already tested earlier if
    // the objects were moving apart or not intersecting during the specified
    // time interval.  To reach here, the number of iterations was not
    // large enough for the desired pseudodistance threshold.  Most likely
    // this occurs when the relative speed is very large and the time step
    // for the derivative estimation needs to be smaller.
    m_eIntersectionType = IT_CONTACT;
    m_fContactTime = fT0;
    ComputeContactInformation(kV0, kV1);
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00438DB0 XB1.2.1 ? PC1.2 F0x004BCE80 PC1.1 F0x0061B8B0 PC1.0 F0x0061BB20 XB1.0 ?.
NiIntersector::IntersectionType NiIntersector::GetIntersectionType() const
{
    return m_eIntersectionType;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00680CC0 XB1.2.1 ? PC1.2 F0x00680650 PC1.1 F0x004A1F90 PC1.0 F0x004A20C0 XB1.0 ?.
float NiIntersector::GetContactTime() const
{
    return m_fContactTime;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x004E7DE0 XB1.2.1 ? PC1.2 F0x006D06E0 PC1.1 F0x004B5C20 PC1.0 F0x004DDE20 XB1.0 ?.
const NiPoint3& NiIntersector::GetContactPoint() const
{
    return m_kContactPoint;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x004C8D00 XB1.2.1 ? PC1.2 F0x006D06F0 PC1.1 F0x00405380 PC1.0 F0x004055E0 XB1.0 ?.
const NiPoint3& NiIntersector::GetContactNormal() const
{
    return m_kContactNormal;
}
