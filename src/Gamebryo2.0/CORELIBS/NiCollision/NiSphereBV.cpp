// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiSphereBV.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSegment.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSphereBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSphereTriIntersector.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSqrDistance.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiTrigon.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096C420 XB1.2.1 0x82896AF0 PC1.2 0x006CD690 PC1.1 0x006B30E0 PC1.0 0x006B2F70 XB1.0 ?.
NiSphereBV::NiSphereBV(float fRadius, const NiPoint3& kCenter)
{
    m_kSphere.m_kCenter = kCenter;
    m_kSphere.m_fRadius = fRadius;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiSphereBV::NiSphereBV(const NiSphereBV& volume)
{
    m_kSphere = volume.m_kSphere;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096C450 XB1.2.1 0x82896B20 PC1.2 0x006CD6C0 PC1.1 0x006B3110 PC1.0 0x006B2FA0 XB1.0 ?.
void NiSphereBV::Copy(const NiBoundingVolume& kABV)
{
    NiSphereBV& kSBV = (NiSphereBV&)kABV;

    SetSphere(kSBV.GetSphere());
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0096C480 XB1.2.1 0x828969E8 PC1.2 0x006CD6F0 PC1.1 0x006B3140 PC1.0 0x006B2FD0 XB1.0 ?.
bool NiSphereBV::operator==(const NiBoundingVolume& volume) const
{
    return volume.Type() == SPHERE_BV &&
        static_cast<const NiSphereBV&>(volume).m_kSphere == m_kSphere;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00961660 XB1.2.1 ? PC1.2 F0x006C09C0 PC1.1 0x006B3180 PC1.0 F0x006A7C80 XB1.0 ?.
bool NiSphereBV::operator!=(const NiBoundingVolume& volume) const
{
    return !(*this == volume);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096C4C0 XB1.2.1 0x82896B50 PC1.2 0x006CD730 PC1.1 0x006B31A0 PC1.0 0x006B3010 XB1.0 ?.
void NiSphereBV::UpdateWorldData(const NiBoundingVolume& kModelABV, const NiTransform& kWorld)
{
    const NiSphereBV& kModelSphABV = (const NiSphereBV&) kModelABV;

    SetCenter(kWorld.m_fScale*(kWorld.m_Rotate*kModelSphABV.GetCenter()) 
        + kWorld.m_Translate);
    SetRadius(kWorld.m_fScale*kModelSphABV.GetRadius());   
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096D600 XB1.2.1 0x82897A28 PC1.2 0x006CE870 PC1.1 0x006B4160 PC1.0 0x006B3FD0 XB1.0 ?.
NiBoundingVolume* NiSphereBV::Clone() const
{
    NiSphereBV* pkClone = new NiSphereBV(*this);
    assert(pkClone);
    return (NiBoundingVolume*) pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (, -> ;NiPoint3; , -> ;NiPoint3; , -> ;float; , -> ;float).
// FUNCTION PC1.2.1 0x0096D640 XB1.2.1 0x82897AB0 PC1.2 0x006CE8B0 PC1.1 0x006B41A0 PC1.0 0x006B4010 XB1.0 ?.
NiBoundingVolume* NiSphereBV::ConvertLozengeToSphereBoundingVolume(NiStream& kStream)
{
    NiPoint3 kCenter;
    NiPoint3 kAxis0;
    NiPoint3 kAxis1;
    float fExtent0;
    float fExtent1;
    float fRadius;

    kCenter.LoadBinary(kStream);
    kAxis0.LoadBinary(kStream);
    kAxis1.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, fExtent0);
    NiStreamLoadBinary(kStream, fExtent1);
    NiStreamLoadBinary(kStream, fRadius);

    return (NiBoundingVolume*) new NiSphereBV(fRadius, kCenter);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096CCF0 XB1.2.1 ? PC1.2 0x006CDF60 PC1.1 0x006B38F0 PC1.0 0x006B3760 XB1.0 ?.
NiBoundingVolume* NiSphereBV::CreateFromStream(NiStream& kStream)
{
    NiSphereBV* pkSphABV = new NiSphereBV;
    assert(pkSphABV);
    pkSphABV->LoadBinary(kStream);
    return pkSphABV;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096CD40 XB1.2.1 0x82896A60 PC1.2 0x006CDFB0 PC1.1 F0x006B3950 PC1.0 F0x006B37C0 XB1.0 ?.
void NiSphereBV::LoadBinary(NiStream& kStream)
{
    NiBoundingVolume::LoadBinary(kStream);
    m_kSphere.LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096CD60 XB1.2.1 0x82896AA8 PC1.2 0x006CDFD0 PC1.1 0x006B3950 PC1.0 0x006B37C0 XB1.0 ?.
void NiSphereBV::SaveBinary(NiStream& kStream)
{
    NiBoundingVolume::SaveBinary(kStream);
    m_kSphere.SaveBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0096D6C0 XB1.2.1 0x82897BC0 PC1.2 0x006CE930 PC1.1 0x006B4270 PC1.0 0x006B40E0 XB1.0 ?.
void NiSphereBV::AddViewerStrings(const char* pcPrefix, NiViewerStringsArray* pkStrings) const
{
    unsigned int uiLen = strlen(pcPrefix) + 13;
    char* pString = NiAlloc(char, uiLen);

    NiSprintf(pString, uiLen, "%s = SPHERE_BV", pcPrefix);
    pkStrings->Add(pString);

    pkStrings->Add(GetCenter().GetViewerString("     center"));

    uiLen = strlen(pcPrefix) + 30;
    pString = NiAlloc(char, uiLen);
    NiSprintf(pString, uiLen, "     radius = %g", 
        (int)(GetRadius()*100) / 100.0f);
    pkStrings->Add(pString);
}

// Support for intersection of sphere & triangle.
// Type location src: inferred.
class _SphereTriangleData   // Support for intersection of sphere & triangle.
{
public:
    NiPoint3 m_kCenter;  // Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kVelocity;  // Name src: Gamebryo 1.2.2.6
    NiTrigon m_kTri;  // Name src: Gamebryo 1.2.2.6
    float m_fRSqr;  // Name src: Gamebryo 1.2.2.6
    float m_fT0;  // Name src: Gamebryo 1.2.2.6
    float m_fT1;  // Name src: Gamebryo 1.2.2.6
};

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096C550 XB1.2.1 ? PC1.2 0x006CD7C0 PC1.1 0x006B3220 PC1.0 0x006B3090 XB1.0 ?.
bool NiSphereBV::SphereSphereTestIntersect(float fTime, 
    const NiBoundingVolume& kABV0, const NiPoint3& kV0, 
    const NiBoundingVolume& kABV1, const NiPoint3& kV1)
{
    const NiSphereBV& kSphABV0 = (const NiSphereBV&) kABV0;
    const NiSphereBV& kSphABV1 = (const NiSphereBV&) kABV1;

    NiPoint3 kDeltaV = kV1 - kV0;
    float fA = kDeltaV.SqrLength();
    NiPoint3 kDeltaC = kSphABV1.GetCenter() - kSphABV0.GetCenter();
    float fC = kDeltaC.SqrLength();
    float fRadiusSum = kSphABV0.GetRadius() + kSphABV1.GetRadius();
    float fRadiusSumSqr = fRadiusSum*fRadiusSum;

    if (fA > 0.0f)
    {
        float fB = kDeltaC.Dot(kDeltaV);
        if (fB <= 0.0f)
        {
            if (-fTime * fA <= fB)
                return fA * fC - fB * fB <= fA * fRadiusSumSqr;
            else
                return (fTime * (fTime * fA + 2.0f * fB) + fC 
                    <= fRadiusSumSqr);
        }
    }

    return fC <= fRadiusSumSqr;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x0096CDD0 XB1.2.1 0x82897330 PC1.2 0x006CE040 PC1.1 0x006B39D0 PC1.0 0x006B3840 XB1.0 ?.
bool NiSphereBV::SphereTriTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0, const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kV1)
{
    const NiSphereBV& kSphABV = (const NiSphereBV&) kABV0;

    float fT0, fT1, fSqrDist;
    NiTrigon kTri;
    kTri.m_kOrigin = kVert0;
    kTri.m_kEdge0 = kVert1 - kVert0;
    kTri.m_kEdge1 = kVert2 - kVert0;

    // Perform calculations in the frame of the triangle by subtracting its
    // velocity from the sphere.  Thus, the triangle is stationary and the
    // sphere is moving.  The problem reduces to measuring distance from line
    // segment to triangle (if sphere moving relative to triangle) or from
    // point to triangle (if sphere stationary relative to triangle).
    NiPoint3 kDeltaV = kV0 - kV1;

    bool bMoving = kDeltaV != NiPoint3::ZERO;
    if (bMoving)
    {
        float fS0;
        NiSegment kSeg;
        kSeg.m_kOrigin = kSphABV.GetCenter();
        kSeg.m_kDirection = fTime * kDeltaV;

        // Compute distance from line segment to triangle.
        fSqrDist = NiSqrDistance::Compute(kSeg, kTri, fS0, fT0, fT1);
    }
    else
    {
        // Compute distance from point to triangle.
        fSqrDist = NiSqrDistance::Compute(kSphABV.GetCenter(), 
            kTri, fT0, fT1);
    }

    return fSqrDist <= kSphABV.GetRadius() * kSphABV.GetRadius();
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0096C6A0 XB1.2.1 ? PC1.2 0x006CD910 PC1.1 0x006B3350 PC1.0 0x006B31C0 XB1.0 ?.
bool NiSphereBV::SphereSphereFindIntersect(float fTime, 
    const NiBoundingVolume& kABV0, const NiPoint3& kV0, 
    const NiBoundingVolume& kABV1, const NiPoint3& kV1, 
    float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals, 
    NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    const NiSphereBV& kSphABV0 = (const NiSphereBV&) kABV0;
    const NiSphereBV& kSphABV1 = (const NiSphereBV&) kABV1;

    // compute the theoretical first time and point of contact
    NiPoint3 kDeltaV = kV1 - kV0;
    float fA = kDeltaV.SqrLength();
    NiPoint3 kDeltaC = kSphABV1.GetCenter() - kSphABV0.GetCenter();
    float fC = kDeltaC.SqrLength();
    float fRadiusSum = kSphABV0.GetRadius() + kSphABV1.GetRadius();
    float fRadiusSumSqr = fRadiusSum * fRadiusSum;
    const float fEpsilon = 1e-05f;

    if (fA > 0.0f)
    {
        float fB = kDeltaC.Dot(kDeltaV);
        if (fB <= 0.0f)
        {
            if (-fTime * fA <= fB
                || fTime * (fTime * fA + 2.0f * fB) + fC <= 
                (fRadiusSumSqr + fEpsilon))
            {
                float fCDiff = fC - fRadiusSumSqr;
                float fDiscr = fB * fB - fA * fCDiff;
                if (fDiscr >= 0.0f)
                {
                    if (fCDiff <= 0.0f)
                    {
                        // Spheres are already intersecting.  Use midpoint of
                        // segment connecting centers of ABVs.
                        fIntrTime = 0.0f;
                        kIntrPt = 0.5f *
                            (kSphABV0.GetCenter() + kSphABV1.GetCenter());

                        if ( bCalcNormals )
                        {
                            if (fC > FLT_EPSILON)
                            {
                              kNormal0 = kDeltaC;
                              kNormal0.Unitize();
                            }
                            else
                            {
                              kNormal0 = NiPoint3::UNIT_X;
                            }

                            kNormal1 = -kNormal0;
                        }

                        return true;
                    }
                    else
                    {
                        // first time of contact is in [0, tmin]
                        fIntrTime = -(fB+NiSqrt(fDiscr))/fA;

                        // clamp to handle floating point round-off errors
                        if (fIntrTime < 0.0f)
                            fIntrTime = 0.0f;
                        else if (fIntrTime > fTime)
                            fIntrTime = fTime;

                        NiPoint3 kCenDiff = kDeltaC + fIntrTime * kDeltaV;

                        kIntrPt = kSphABV0.GetCenter() + fIntrTime * kV0 +
                            (kSphABV0.GetRadius() / fRadiusSum) * kCenDiff;

                        if (bCalcNormals)
                        {
                            kNormal0 = kCenDiff;
                            kNormal0.Unitize();
                            kNormal1 = -kNormal0;
                        }
                    }
                    return true;
                }
            }
            return false;
        }
    }

    if (fC <= fRadiusSumSqr)
    {
        // The spheres are initially intersecting.  Choose the contact point
        // to be a point on the line segment connecting the sphere centers.
        // The point is on the fastest moving sphere.
        fIntrTime = 0.0f;

        if (kV1.SqrLength() > kV0.SqrLength())
        {
            kNormal0 = kSphABV1.GetCenter() - kSphABV0.GetCenter();
            kNormal0.Unitize();
            kIntrPt = kSphABV0.GetCenter() + kNormal0 * kSphABV0.GetRadius();
            kNormal1 = -kNormal0;
        }
        else
        {
            kNormal1 = kSphABV0.GetCenter() - kSphABV1.GetCenter();
            kNormal1.Unitize();
            kIntrPt = kSphABV1.GetCenter() + kNormal1 * kSphABV1.GetRadius();
            kNormal0 = -kNormal1;
        }

        return true;
    }

    return false;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0096CF80 XB1.2.1 0x828974F8 PC1.2 0x006CE1F0 PC1.1 0x006B3B80 PC1.0 0x006B39F0 XB1.0 ?.
bool NiSphereBV::SphereTriFindIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0, const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    // -----------------------------------------------------------------------
    // Use several plane-oriented "quick outs" to avoid the expensive
    // intersection calculations.  These quick outs are all the more important
    // since ABV-triangle intersections are really a part of ABV-TriangleMesh
    // calculations, and most triangles in the TriangleMesh will not intersect
    // the ABV (assuming no initial interpenetration).

    const NiSphereBV& kSphABV = (const NiSphereBV&) kABV0;

    _SphereTriangleData kData;
    kData.m_kCenter = kSphABV.GetCenter();
    kData.m_fRSqr = kSphABV.GetRadius() * kSphABV.GetRadius();
    kData.m_kTri.m_kOrigin = kVert0;
    kData.m_kTri.m_kEdge0 = kVert1 - kVert0;
    kData.m_kTri.m_kEdge1 = kVert2 - kVert0;

    float fF0 = NiSqrDistance::Compute(kData.m_kCenter, kData.m_kTri, 
        kData.m_fT0, kData.m_fT1) - kData.m_fRSqr;
    if (fF0 <= 0.0f)
    {
        // Sphere is already intersecting triangle.  The closest point to
        // the sphere kCenter is used as the intersection point.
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
    // velocity from the sphere.  Thus, the triangle is stationary and the
    // sphere is moving.
    const float fEpsilon = 1e-05f;
    kData.m_kVelocity = kV0 - kV1;

    // If Sphere is not initially intersecting triangle and is not moving,
    // no intersection occurs.
    if ((kData.m_kVelocity.SqrLength() * fTime) <= fEpsilon)
        return false;

    // Test if sphere is moving away from plane of triangle.
    NiPoint3 kTriNormal
        = - kData.m_kTri.m_kEdge0.Cross(kData.m_kTri.m_kEdge1);

    // Project sphere center on triangle normal.
    float fNdotC = kTriNormal.Dot(kData.m_kCenter);

    // Project sphere radius in triangle normal direction.
    float fNormRadiusSqr = kTriNormal.SqrLength() * kData.m_fRSqr;
    float fNdotT = kTriNormal.Dot(kVert0);

    // Calculate distance from sphere to triangle along the normal.
    float fDistSphTri = fNdotC - fNdotT;
    if (fDistSphTri * fDistSphTri > fNormRadiusSqr)
    {   // Sphere currently does not intersect the plane of the triangle.
        NiPoint3 kSurfacePt;
        kTriNormal.Unitize();
        if (fNdotC > fNdotT)    // Sphere on positive side of triangle.
        {
            if (kData.m_kVelocity.Dot(kTriNormal) >= 0.0f)
                return false;   // Quick out - moving away
            kSurfacePt = kData.m_kCenter - kSphABV.GetRadius() * kTriNormal;
        }
        else    // Sphere on negative side of triangle.
        {
            if (kData.m_kVelocity.Dot(kTriNormal) <= 0.0f)
                return false;   // Quick out - moving away
            kSurfacePt = kData.m_kCenter + kSphABV.GetRadius() * kTriNormal;
        }

        // Quick out - Beginning and ending "nearest point" are both "outside"
        // triangle plane.
        fNdotT = kTriNormal.Dot(kVert0); // Calculate with unitized tri normal.
        if (kTriNormal.Dot(kSurfacePt) > fNdotT + 1e-03f)
        {
            if (kTriNormal.Dot(kSurfacePt + fTime * kData.m_kVelocity)
                > fNdotT + 1e-03f)
            {
                return false;
            }
        }
    }

    // End of "quick outs".
    // -----------------------------------------------------------------------

    NiSphereTriIntersector kIntersector((const NiSphereBV&)kABV0,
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
