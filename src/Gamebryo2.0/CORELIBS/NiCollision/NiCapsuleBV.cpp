// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleBV.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleCapsuleIntersector.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleSphereIntersector.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleTriIntersector.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiParallelogram.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSphereBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSqrDistance.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiTrigon.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00960180 XB1.2.1 0x8288D4F0 PC1.2 0x006C1410 PC1.1 0x006A7D80 PC1.0 0x006A7BF0 XB1.0 ?.
void NiCapsuleBV::Copy(const NiBoundingVolume& kABV)
{
    NiCapsuleBV& kCBV = (NiCapsuleBV&)kABV;

    m_kCenter = kCBV.GetCenter();
    m_kAxis = kCBV.GetAxis();
    m_fExtent = kCBV.GetExtent();
    m_kCapsule.m_fRadius = kCBV.GetRadius();

    CalculateCapsule();
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009604C0 XB1.2.1 0x8288D880 PC1.2 0x006C1750 PC1.1 0x006A80B0 PC1.0 0x006A7F40 XB1.0 ?.
NiCapsuleBV::NiCapsuleBV(float fRadius, float fExtent, NiPoint3 kCenter, NiPoint3 kAxis)
{
    m_kCenter = kCenter;
    m_kAxis = kAxis;
    m_fExtent = fExtent;
    m_kCapsule.m_fRadius = fRadius;

    CalculateCapsule();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00960200 XB1.2.1 0x8288D548 PC1.2 0x006C1490 PC1.1 0x006A7E10 PC1.0 0x006A7CA0 XB1.0 ?.
void NiCapsuleBV::UpdateWorldData(const NiBoundingVolume& kModelABV, const NiTransform& kWorld)
{
    const NiCapsuleBV& kModelCapABV = (const NiCapsuleBV&) kModelABV;

    // set the capsuleBV data
    m_kCenter = kWorld.m_fScale*(kWorld.m_Rotate*kModelCapABV.GetCenter()) 
        + kWorld.m_Translate;
    m_kAxis = kWorld.m_Rotate * kModelCapABV.GetAxis();
    m_fExtent = kWorld.m_fScale * kModelCapABV.GetExtent();
    m_kCapsule.m_fRadius = kWorld.m_fScale * kModelCapABV.GetRadius();

    // now set the capsule data
    CalculateCapsule();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (if -> bool bMoving=!; ! -> =; +);if(bMoving).
// FUNCTION PC1.2.1 0x00960510 XB1.2.1 0x8288D910 PC1.2 0x006C17A0 PC1.1 0x006A8130 PC1.0 0x006A7FC0 XB1.0 ?.
bool NiCapsuleBV::CapsuleSphereTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0, const NiBoundingVolume& kABV1, const NiPoint3& kV1)
{
    const NiCapsuleBV& kCapABV = (const NiCapsuleBV&) kABV0;
    const NiSphereBV& kSphABV = (const NiSphereBV&) kABV1;

    // Perform calculations in the frame of the capsule by subtracting its
    // velocity from the sphere.  Thus, the capsule is stationary and the
    // sphere is moving.  The problem reduces to measuring distance from line

    NiPoint3 kDeltaV = kV1 - kV0;
    float fSqrDist;
    float fS0;

    bool bMoving = !(kDeltaV == NiPoint3::ZERO);
    if (bMoving)
    {
        // Build line kSegment corresponding to region spanned through time
        // by the sphere.
        NiSegment kSegment;
        kSegment.m_kOrigin = kSphABV.GetCenter();
        kSegment.m_kDirection = fTime * kDeltaV;
        
        float fS1;
        fSqrDist = NiSqrDistance::Compute(kSegment, kCapABV.GetSegment(),
            fS0, fS1);
    }
    else
    {
        // compute squared distance from point to line kSegment
        fSqrDist = NiSqrDistance::Compute(kSphABV.GetCenter(),
            kCapABV.GetSegment(), fS0);
    }

    float fRadiusSum = kCapABV.GetRadius() + kSphABV.GetRadius();
    float fRadiusSumSqr = fRadiusSum * fRadiusSum;
    return fSqrDist <= fRadiusSumSqr;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (if -> bool bMoving=!; ! -> =; +);if(bMoving).
// FUNCTION PC1.2.1 0x00960650 XB1.2.1 0x8288DA40 PC1.2 0x006C18E0 PC1.1 0x006A8250 PC1.0 0x006A80E0 XB1.0 ?.
bool NiCapsuleBV::CapsuleCapsuleTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0, const NiBoundingVolume& kABV1, const NiPoint3& kV1)
{
    const NiCapsuleBV& CapABV0 = (const NiCapsuleBV&) kABV0;
    const NiCapsuleBV& CapABV1 = (const NiCapsuleBV&) kABV1;

    // Perform calculations in the frame of capsule0 by subtracting its
    // velocity from capsule1.  Thus, capsule0 is stationary and capsule1 is
    // moving.  The problem reduces to measuring distance from line kSegment

    NiPoint3 kDeltaV = kV1 - kV0;
    float fSqrDist;
    float fS0;

    bool bMoving = !(kDeltaV == NiPoint3::ZERO);
    if (bMoving)
    {
        // Build parallelogram corresponding to region spanned through time
        // by capsule1.
        NiParallelogram kPgm;
        kPgm.m_kOrigin = CapABV1.GetOrigin();
        kPgm.m_kEdge0 = CapABV1.GetDirection();
        kPgm.m_kEdge1 = fTime * kDeltaV;
        
        float fP0;
        float fP1;
        fSqrDist = NiSqrDistance::Compute(CapABV0.GetSegment(), kPgm, fS0,
            fP0, fP1);
    }
    else
    {
        // compute squared distance from line kSegment to line kSegment
        float fS1;
        fSqrDist = NiSqrDistance::Compute(CapABV0.GetSegment(),
            CapABV1.GetSegment(), fS0, fS1);
    }

    // compare distances
    float fRadiusSum = CapABV0.GetRadius() + CapABV1.GetRadius();
    float fRadiusSumSqr = fRadiusSum * fRadiusSum;
    return fSqrDist <= fRadiusSumSqr;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00961450 XB1.2.1 0x8288E780 PC1.2 0x006C26E0 PC1.1 0x006A8F80 PC1.0 0x006A8E10 XB1.0 ?.
NiBoundingVolume* NiCapsuleBV::Clone() const
{
    NiCapsuleBV* pClone = new NiCapsuleBV(*this);
    assert(pClone);
    return (NiBoundingVolume*) pClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009601C0 XB1.2.1 0x8288D3B8 PC1.2 0x006C1450 PC1.1 0x006A7DD0 PC1.0 0x006A7C40 XB1.0 ?.
bool NiCapsuleBV::operator==(const NiBoundingVolume& volume) const
{
    return volume.Type() == CAPSULE_BV &&
        static_cast<const NiCapsuleBV&>(volume).m_kCapsule == m_kCapsule;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00961660 XB1.2.1 ? PC1.2 F0x006C09C0 PC1.1 F0x006B3180 PC1.0 0x006A7C80 XB1.0 ?.
bool NiCapsuleBV::operator!=(const NiBoundingVolume& volume) const
{
    return !(*this == volume);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00961350 XB1.2.1 0x8288E4C0 PC1.2 0x006C25E0 PC1.1 0x006A8E30 PC1.0 0x006A8CC0 XB1.0 ?.
NiBoundingVolume* NiCapsuleBV::CreateFromStream(NiStream& stream)
{
    NiCapsuleBV* pBV = new NiCapsuleBV;
    assert(pBV);
    pBV->LoadBinary(stream);
    return pBV;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00961480 XB1.2.1 0x8288E560 PC1.2 0x006C2710 PC1.1 0x006A8FA0 PC1.0 0x006A8E30 XB1.0 ?.
void NiCapsuleBV::LoadBinary(NiStream& stream)
{
    NiBoundingVolume::LoadBinary(stream);
    m_kCenter.LoadBinary(stream);
    m_kAxis.LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fExtent);
    NiStreamLoadBinary(stream, m_kCapsule.m_fRadius);
    CalculateCapsule();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009614D0 XB1.2.1 0x8288E5F0 PC1.2 0x006C2760 PC1.1 0x006A9010 PC1.0 0x006A8EA0 XB1.0 ?.
void NiCapsuleBV::SaveBinary(NiStream& stream)
{
    NiBoundingVolume::SaveBinary(stream);
    m_kCenter.SaveBinary(stream);
    m_kAxis.SaveBinary(stream);
    NiStreamSaveBinary(stream, m_fExtent);
    NiStreamSaveBinary(stream, m_kCapsule.m_fRadius);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00961510 XB1.2.1 0x8288E7D8 PC1.2 0x006C27A0 PC1.1 0x006A9080 PC1.0 0x006A8F10 XB1.0 ?.
void NiCapsuleBV::AddViewerStrings(const char* pcPrefix, NiViewerStringsArray* pkStrings) const
{
    unsigned int uiLen = strlen(pcPrefix) + 14;
    char* pString = NiAlloc(char, uiLen);

    NiSprintf(pString, uiLen, "%s = CAPSULE_BV", pcPrefix);
    pkStrings->Add(pString);
}

// Support for intersection of capsule & triangle.
// Type location src: inferred.
class _CapsuleTriangleData  // Support for intersection of capsule & triangle.
{
public:
    NiSegment m_kSegment;  // Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kVelocity;  // Name src: Gamebryo 1.2.2.6
    NiTrigon m_kTri;  // Name src: Gamebryo 1.2.2.6
    float m_fRSqr;  // Name src: Gamebryo 1.2.2.6
    float m_fS0;  // Name src: Gamebryo 1.2.2.6
    float m_fT0;  // Name src: Gamebryo 1.2.2.6
    float m_fT1;  // Name src: Gamebryo 1.2.2.6
};

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009607B0 XB1.2.1 0x8288DB90 PC1.2 0x006C1A40 PC1.1 0x006A8390 PC1.0 0x006A8220 XB1.0 ?.
bool NiCapsuleBV::CapsuleTriTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0, const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kV1)
{
    const NiCapsuleBV& kCapABV = (const NiCapsuleBV&) kABV0;

    NiTrigon kTri;
    kTri.m_kOrigin = kVert0;
    kTri.m_kEdge0 = kVert1 - kVert0;
    kTri.m_kEdge1 = kVert2 - kVert0;

    // Perform calculations in the frame of the triangle by subtracting its
    // velocity from the capsule.  Thus, the triangle is stationary and the
    // capsule is moving.  The problem reduces to measuring distance from
    // parallelogram to triangle (if capsule moving relative to triangle) or
    // from line kSegment to triangle (if capsule stationary relative to
    // triangle).
    NiPoint3 kDeltaV = kV0 - kV1;

    // Quick out:  Test if capsule is moving away from plane of triangle.
    NiPoint3 kTriNormal = - kTri.m_kEdge0.Cross(kTri.m_kEdge1);

    // Project capsule center on triangle normal.
    float fNdotC = kCapABV.GetCenter().Dot(kTriNormal);

    // Project capsule "radius" in triangle normal direction.
    float PseudoRadius = ((kCapABV.GetExtent() > kCapABV.GetRadius()) ?
        (kCapABV.GetExtent()) : (kCapABV.GetRadius()));
    float fNormRadiusSqr = kTriNormal.SqrLength() * PseudoRadius
        * PseudoRadius;
    float fNdotT = kTriNormal.Dot(kVert0);

    // Calculate distance from capsule to triangle along the normal.
    float fDistCapTri = fNdotC - fNdotT;
    if (fDistCapTri * fDistCapTri > fNormRadiusSqr)
    {   // Capsule does not currently intersect the plane of the triangle.
        NiPoint3 kSurfacePt;
        kTriNormal.Unitize();
        if (fNdotC > fNdotT)    // Capsule on positive side of triangle.
        {
            if (kDeltaV.Dot(kTriNormal) >= 0.0f)
                return false;   // Quick out - moving away
            kSurfacePt = kCapABV.GetCenter() - PseudoRadius * kTriNormal;
        }
        else    // Capsule on negative side of triangle.
        {
            if (kDeltaV.Dot(kTriNormal) <= 0.0f)
                return false;   // Quick out - moving away
            kSurfacePt = kCapABV.GetCenter() + PseudoRadius * kTriNormal;
        }

        // Quick out - Beginning and ending "nearest point" are both "outside"
        // triangle plane.
        fNdotT = kTriNormal.Dot(kVert0); // Calculate with unitized tri normal.
        if (kTriNormal.Dot(kSurfacePt) > fNdotT + 1e-03f)
        {
            if (kTriNormal.Dot(fTime * kDeltaV + kSurfacePt)
                > fNdotT + 1e-03f)
            {
                return false;
            }
        }
    }

    float fSqrDist, fT0, fT1;

    bool bMoving = !(kDeltaV.x == NiPoint3::ZERO.x && kDeltaV.y == NiPoint3::ZERO.y && kDeltaV.z == NiPoint3::ZERO.z);
    if (bMoving)
    {
        NiParallelogram kPgm;
        kPgm.m_kOrigin = kCapABV.GetOrigin();
        kPgm.m_kEdge0 = kCapABV.GetDirection();
        kPgm.m_kEdge1 = fTime * kDeltaV;

        // Compute distance from parallelogram to triangle.
        float fP0, fP1;
        fSqrDist = NiSqrDistance::Compute(kTri, kPgm, fT0, fT1, fP0, fP1);
    }
    else
    {
        // Compute distance from line kSegment to triangle.
        float fS0;
        fSqrDist = NiSqrDistance::Compute(kCapABV.GetSegment(), kTri, fS0, 
            fT0, fT1);
    }

    return fSqrDist <= kCapABV.GetRadius() * kCapABV.GetRadius();
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x009602C0 XB1.2.1 0x8288D630 PC1.2 0x006C1550 PC1.1 0x006A7ED0 PC1.0 0x006A7D60 XB1.0 ?.
bool NiCapsuleBV::CapsuleSphereFindIntersect(float fTime, 
    const NiBoundingVolume& kABV0, const NiPoint3& kV0, 
    const NiBoundingVolume& kABV1, const NiPoint3& kV1, 
    float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals, 
    NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    NiCapsuleSphereIntersector kIntersector((const NiCapsuleBV&)kABV0,
        (const NiSphereBV&)kABV1, fTime);

    kIntersector.Find(kV0, kV1);

    fIntrTime = kIntersector.GetContactTime();

    if (kIntersector.GetIntersectionType() == NiIntersector::IT_OVERLAP ||
        kIntersector.GetIntersectionType() == NiIntersector::IT_CONTACT)
    {
        kIntrPt = kIntersector.GetContactPoint();
        if (bCalcNormals)
        {
            kNormal0 = kIntersector.GetContactNormal();
            kNormal1 = -kNormal0;
        }
        return true;
    }

    return false;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x009603C0 XB1.2.1 0x8288D758 PC1.2 0x006C1650 PC1.1 0x006A7FC0 PC1.0 0x006A7E50 XB1.0 ?.
bool NiCapsuleBV::CapsuleCapsuleFindIntersect(float fTime, 
    const NiBoundingVolume& kABV0, const NiPoint3& kV0, 
    const NiBoundingVolume& kABV1, const NiPoint3& kV1, 
    float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals, 
    NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    NiCapsuleCapsuleIntersector kIntersector((const NiCapsuleBV&)kABV0,
        (const NiCapsuleBV&)kABV1, fTime);

    kIntersector.Find(kV0, kV1);

    fIntrTime = kIntersector.GetContactTime();

    if (kIntersector.GetIntersectionType() == NiIntersector::IT_OVERLAP ||
        kIntersector.GetIntersectionType() == NiIntersector::IT_CONTACT)
    {
        kIntrPt = kIntersector.GetContactPoint();
        if (bCalcNormals)
        {
            kNormal0 = kIntersector.GetContactNormal();
            kNormal1 = -kNormal0;
        }
        return true;
    }

    return false;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x00960CB0 XB1.2.1 0x8288DF60 PC1.2 0x006C1F40 PC1.1 0x006A8810 PC1.0 0x006A86A0 XB1.0 ?.
bool NiCapsuleBV::CapsuleTriFindIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0, const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    // -----------------------------------------------------------------------
    // Use several plane-oriented "quick outs" to avoid the expensive
    // intersection calculations.  These quick outs are all the more important
    // since ABV-triangle intersections are really a part of ABV-TriangleMesh
    // calculations, and most triangles in the TriangleMesh will not intersect
    // the ABV (assuming no initial interpenetration).

    const NiCapsuleBV& kCapABV = (const NiCapsuleBV&) kABV0;

    _CapsuleTriangleData kData;
    kData.m_kSegment = kCapABV.GetSegment();
    kData.m_fRSqr = kCapABV.GetRadius() * kCapABV.GetRadius();
    kData.m_kTri.m_kOrigin = kVert0;
    kData.m_kTri.m_kEdge0 = kVert1 - kVert0;
    kData.m_kTri.m_kEdge1 = kVert2 - kVert0;

    float fF0 = NiSqrDistance::Compute(kData.m_kSegment, kData.m_kTri, 
        kData.m_fS0, kData.m_fT0, kData.m_fT1) - kData.m_fRSqr;
    if (fF0 <= 0.0f)
    {
        // Capsule is already intersecting triangle.  The closest point to
        // the capsule kSegment is used as the intersection point.
        fIntrTime = 0.0f;
        kIntrPt = kData.m_kTri.m_kOrigin + kData.m_fT0 
            * kData.m_kTri.m_kEdge0 + kData.m_fT1 * kData.m_kTri.m_kEdge1;

        if (bCalcNormals)
        {
            kNormal1 = kData.m_kTri.GetNormal();
            kNormal0 = -kNormal1;
        }

        return true;
    }

    // Perform calculations in the frame of the triangle by subtracting its
    // velocity from the capsule.  Thus, the triangle is stationary and the
    // capsule is moving.
    const float fEpsilon = 1e-05f;
    kData.m_kVelocity = kV0 - kV1;
 
    // Quick out:  If capsule is not initially intersecting triangle and is
    // not moving,  no intersection occurs.
    if ((kData.m_kVelocity.SqrLength() * fTime) <= fEpsilon)
        return false;

    // Quick out:  Test if capsule is moving away from plane of triangle.
    NiPoint3 kTriNormal
        = - kData.m_kTri.m_kEdge0.Cross(kData.m_kTri.m_kEdge1);

    // Project capsule center on triangle normal.
    float fNdotC = kCapABV.GetCenter().Dot(kTriNormal);

    // Project capsule "radius" in triangle normal direction.
    float PseudoRadius = ((kCapABV.GetExtent() > kCapABV.GetRadius()) ?
        (kCapABV.GetExtent()) : (kCapABV.GetRadius()));
    float fNormRadiusSqr = kTriNormal.SqrLength() * PseudoRadius
        * PseudoRadius;
    float fNdotT = kTriNormal.Dot(kVert0);

    // Calculate distance from capsule to triangle along the normal.
    float fDistCapTri = fNdotC - fNdotT;
    if (fDistCapTri * fDistCapTri > fNormRadiusSqr)
    {   // Capsule does not currently intersect the plane of the triangle.
        NiPoint3 kSurfacePt;
        kTriNormal.Unitize();
        if (fNdotC > fNdotT)    // Capsule on positive side of triangle.
        {
            if (kData.m_kVelocity.Dot(kTriNormal) >= 0.0f)
                return false;   // Quick out - moving away
            kSurfacePt = kCapABV.GetCenter() - PseudoRadius * kTriNormal;
        }
        else    // Capsule on negative side of triangle.
        {
            if (kData.m_kVelocity.Dot(kTriNormal) <= 0.0f)
                return false;   // Quick out - moving away
            kSurfacePt = kCapABV.GetCenter() + PseudoRadius * kTriNormal;
        }

        // Quick out - Beginning and ending "nearest point" are both "outside"
        // triangle plane.
        fNdotT = kTriNormal.Dot(kVert0); // Calculate with unitized tri normal.
        if (kTriNormal.Dot(kSurfacePt) > fNdotT + 1e-03f)
        {
            if (kTriNormal.Dot(fTime * kData.m_kVelocity + kSurfacePt)
                > fNdotT + 1e-03f)
            {
                return false;
            }
        }
    }

    // End of "quick outs".
    // -----------------------------------------------------------------------

    NiCapsuleTriIntersector kIntersector((const NiCapsuleBV&)kABV0,
        kVert0, kVert1, kVert2, fTime);

    kIntersector.Find(kV0, kV1);

    fIntrTime = kIntersector.GetContactTime();

    if (kIntersector.GetIntersectionType() == NiIntersector::IT_OVERLAP ||
        kIntersector.GetIntersectionType() == NiIntersector::IT_CONTACT)
    {
        kIntrPt = kIntersector.GetContactPoint();
        if (bCalcNormals)
        {
            kNormal0 = kIntersector.GetContactNormal();
            kNormal1 = -kNormal0;
        }
        return true;
    }

    return false;
}
