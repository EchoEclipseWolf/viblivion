// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCollisionUtils.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionData.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionUtils.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiTriIntersect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0096E4C0 XB1.2.1 ? PC1.2 0x006CF7A0 PC1.1 0x006B5130 PC1.0 0x006B4FA0 XB1.0 ?.
bool NiCollisionUtils::FindBoundIntersect(NiAVObject* pkObj,
    const NiPoint3& kOrigin, const NiPoint3& kDir)
{
    NiBound kWorld = pkObj->GetWorldBound();
    NiPoint3 diff = kOrigin - kWorld.GetCenter();
    float fRadius = kWorld.GetRadius();
    float c = diff * diff - fRadius * fRadius;
    if (c <= 0.0f)
        return true;

    float b = kDir * diff;
    if (b >= 0.0f)
        return false;

    float a = kDir * kDir;
    return (b * b >= a * c);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (+!bCull&&; -&&!bCull).
// FUNCTION PC1.2.1 0x0096E5E0 XB1.2.1 ? PC1.2 0x006CF8C0 PC1.1 0x006B5210 PC1.0 0x006B5080 XB1.0 ?.
bool NiCollisionUtils::IntersectTriangle(const NiPoint3& kOrigin, const NiPoint3& kDir, const NiPoint3& kV1, const NiPoint3& kV2, const NiPoint3& kV3, bool bCull, NiPoint3& kIntersect, float& r, float& s, float& t)
{
    // All input quantities are in model space of the NiTriBasedGeom object.
    // Input:
    //     ray (kOrigin+T*kDir), 
    //     triangle vertices (kV1, kV2, kV3)
    //     backface culling is performed when bCull=true
    // Return value:  true iff the ray intersects the triangle
    // Output (valid when return value is true):
    //     intersection of ray and triangle (kIntersect)
    //     kIntersect = kOrigin+r*kDir
    //     kIntersect = kV1+s*(kV2-kV1)+t*(kV3-kV1)

    // From "Real-Time Rendering" which references Moller, Tomas & Trumbore, 
    // "Fast, Minimum Storage Ray-Triangle Intersection", Journal of Graphics 
    // Tools, vol. 2, no. 1, pp 21-28, 1997. With some modifications to the 
    // non-culling case by Michael Mounier.

    const float fTolerance = 1e-05f;

    NiPoint3 kEdge1 = kV2 - kV1;
    NiPoint3 kEdge2 = kV3 - kV1;

    NiPoint3 kPt = kDir.Cross(kEdge2);

    float fDet = kEdge1 * kPt;
    if (fDet >= fTolerance) // Determinant is positive.
    {
        NiPoint3 kS = kOrigin - kV1;
        s = kS * kPt;

        if (s < 0.0f || s > fDet)
            return false;

        NiPoint3 q = kS.Cross(kEdge1);
        t = kDir * q;

        if (t < 0.0f || s + t > fDet)
            return false;

        r = kEdge2 * q;

        if (r < 0.0f)
            return false;
    }
    else if (!bCull && fDet <= -fTolerance) // Determinant is negative.
    {
        NiPoint3 kS = kOrigin - kV1;
        s = kS * kPt;

        if (s > 0.0f || s < fDet)
            return false;

        NiPoint3 q = kS.Cross(kEdge1);
        t = kDir * q;

        if (t > 0.0f || s + t < fDet)
            return false;

        r = kEdge2 * q;

        if (r > 0.0f)
            return false;
    }
    else    // Parallel ray or culled.
    {
        return false;
    }

    float inv_det = 1.0f / fDet;

    s *= inv_det;
    t *= inv_det;
    r *= inv_det;

    kIntersect = kOrigin + r * kDir;

    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiCollisionUtils::BoundingVolumeTestIntersect(float fTime, NiAVObject* pkObj1, 
    NiAVObject* pkObj2)
{
    // NOTE:  User responsible for UpdateWorldData on all ABVs prior to call,
    // most likely by calling NiCollisionGroup::UpdateWorldABVs().
    
    NiCollisionData* pkData1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkData2 = NiGetCollisionData(pkObj2);

    if (!pkData1 || !pkData2)
        return false;

    if (pkData1->GetModelSpaceABV())
    {
        if (pkData2->GetModelSpaceABV())
        {
            // Both objects are using alternate bounding volumes.
            return NiBoundingVolume::TestIntersect(fTime, 
                *(pkData1->GetWorldSpaceABV()), pkData1->GetWorldVelocity(), 
                *(pkData2->GetWorldSpaceABV()), pkData2->GetWorldVelocity());
        }
        else
        {
            // Only object 1 is using an alternate bounding volume.
            return NiBoundingVolume::TestIntersect(fTime, 
                *(pkData1->GetWorldSpaceABV()), pkData1->GetWorldVelocity(), 
                *NiBoundingVolume::ConvertToSphereBV_Fast(
                pkObj2->GetWorldBound()), pkData2->GetWorldVelocity());
        }
    }
    else
    {
        if (pkData2->GetModelSpaceABV())
        {
            // Only object 2 is using an alternate bounding volume.
            return NiBoundingVolume::TestIntersect(fTime, 
                *NiBoundingVolume::ConvertToSphereBV_Fast(
                pkObj1->GetWorldBound()), pkData1->GetWorldVelocity(), 
                *(pkData2->GetWorldSpaceABV()), pkData2->GetWorldVelocity());
        }
        else
        {
            // Neither object is using an alternate bounding volume, so rely
            // on NiBound::TestIntersect.
            return NiBound::TestIntersect(fTime, 
                pkObj1->GetWorldBound(), pkData1->GetWorldVelocity(), 
                pkObj2->GetWorldBound(), pkData2->GetWorldVelocity());
        }
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiCollisionUtils::BoundingVolumeFindIntersect(float fTime, NiAVObject* pkObj1,
    NiAVObject* pkObj2, float& fIntrTime, NiPoint3& kIntrPoint, 
    bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    // NOTE:  User responsible for UpdateWorldData on all ABVs prior to call,
    // most likely by calling NiCollisionGroup::UpdateWorldABVs().
    
    NiCollisionData* pkData1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkData2 = NiGetCollisionData(pkObj2);

    if (!pkData1 || !pkData2)
        return false;

    if (pkData1->GetModelSpaceABV())
    {
        if (pkData2->GetModelSpaceABV())
        {
            // Both objects are using alternate bounding volumes.
            return NiBoundingVolume::FindIntersect(fTime, 
                *(pkData1->GetWorldSpaceABV()), pkData1->GetWorldVelocity(),
                *(pkData2->GetWorldSpaceABV()), pkData2->GetWorldVelocity(),
                fIntrTime, kIntrPoint, bCalcNormals, kNormal0, kNormal1);
        }
        else
        {
            // Only object 1 is using an alternate bounding volume.
            return NiBoundingVolume::FindIntersect(fTime, 
                *(pkData1->GetWorldSpaceABV()), pkData1->GetWorldVelocity(),
                *NiBoundingVolume::ConvertToSphereBV_Fast(
                pkObj2->GetWorldBound()), pkData2->GetWorldVelocity(),
                fIntrTime, kIntrPoint, bCalcNormals, kNormal0, kNormal1);
        }
    }
    else
    {
        if (pkData2->GetModelSpaceABV())
        {
            // Only object 2 is using an alternate bounding volume.
            return NiBoundingVolume::FindIntersect(fTime, 
                *NiBoundingVolume::ConvertToSphereBV_Fast(
                pkObj1->GetWorldBound()), pkData1->GetWorldVelocity(), 
                *(pkData2->GetWorldSpaceABV()), pkData2->GetWorldVelocity(),
                fIntrTime, kIntrPoint, bCalcNormals, kNormal0, kNormal1);
        }
        else
        {
            // Neither object is using an alternate bounding volume, so rely
            // on NiBound::FindIntersect.
            return NiBound::FindIntersect(fTime, 
                pkObj1->GetWorldBound(), pkData1->GetWorldVelocity(), 
                pkObj2->GetWorldBound(), pkData2->GetWorldVelocity(), 
                fIntrTime, kIntrPoint, bCalcNormals, kNormal0, kNormal1);
        }
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int NiCollisionUtils::TriTriTestIntersect(float fTime, NiAVObject* pkGeom1, 
    NiAVObject* pkGeom2, bool& bCollision)
{
    NiCollisionData* pkData1 = NiGetCollisionData(pkGeom1);
    NiCollisionData* pkData2 = NiGetCollisionData(pkGeom2);

    assert(pkData1 && pkData2);

    if (!pkData1 || !pkData2)
        return NiCollisionGroup::CONTINUE_COLLISIONS;

    unsigned short usTrianglesI = pkData1->GetTriangleCount();
    unsigned short usTrianglesJ = pkData2->GetTriangleCount();
    
    for (unsigned short i = 0; i < usTrianglesI; i++)
    {
        for (unsigned short j = 0; j < usTrianglesJ; j++)
        {
            NiPoint3* apkP[3];
            if (!pkData1->GetWorldTriangle(i, apkP[0], apkP[1], apkP[2]))
                continue;

            NiPoint3* apkQ[3];
            if (!pkData2->GetWorldTriangle(j, apkQ[0], apkQ[1], apkQ[2]))
                continue;

            NiTriIntersect kTI(apkP, pkData1->GetWorldVelocity(), apkQ, 
                pkData2->GetWorldVelocity());

            if (kTI.Test(fTime))
            {
                bCollision = true;
                return NiCollisionGroup::CONTINUE_COLLISIONS;
            }
        }
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int NiCollisionUtils::TriTriFindIntersect(float fTime, NiAVObject* pkGeom1, NiAVObject* pkGeom2,
	bool bCalcNormals, NiCollisionGroup::Intersect& kIntr, bool& bCollision)
{
    NiCollisionData* pkData1 = NiGetCollisionData(pkGeom1);
    NiCollisionData* pkData2 = NiGetCollisionData(pkGeom2);

    assert(pkData1 && pkData2);

    if (!pkData1 || !pkData2)
        return NiCollisionGroup::CONTINUE_COLLISIONS;

    unsigned short usTrianglesI = pkData1->GetTriangleCount();
    unsigned short usTrianglesJ = pkData2->GetTriangleCount();
 
    for (unsigned short i = 0; i < usTrianglesI; i++)
    {     
        for (unsigned short j = 0; j < usTrianglesJ; j++)
        {
            NiPoint3* apkP[3];
            if (!pkData1->GetWorldTriangle(i, apkP[0], apkP[1], apkP[2]))
                continue;
            
            NiPoint3* apkQ[3];
            if (!pkData2->GetWorldTriangle(j, apkQ[0], apkQ[1], apkQ[2]))
                continue;
            
            NiTriIntersect kTI(apkP, pkData1->GetWorldVelocity(), apkQ, 
                pkData2->GetWorldVelocity());

            if (kTI.Find(fTime, kIntr.fTime, kIntr.kPoint, bCalcNormals, 
                &kIntr.kNormal0, &kIntr.kNormal1))
            {
                kIntr.appkTri1 = (const NiPoint3**)&apkP[0];
                kIntr.appkTri2 = (const NiPoint3**)&apkQ[0];

                bCollision = true;

                int iRet = pkData1->FindCollisionProcessing(kIntr,
                    pkData1->GetPropagationMode(),
                    pkData2->GetPropagationMode());

                if (iRet == NiCollisionGroup::TERMINATE_COLLISIONS)
                    return NiCollisionGroup::TERMINATE_COLLISIONS;

                if (iRet == NiCollisionGroup::BREAKOUT_COLLISIONS)
                    return NiCollisionGroup::CONTINUE_COLLISIONS;
            }
        }
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiCollisionUtils::TriToBndVolTestIntersect(float fTime, NiAVObject* pkTBG,
    NiAVObject* pkOther, bool& bCollision)
{
    NiCollisionData* pkData1 = NiGetCollisionData(pkTBG);
    NiCollisionData* pkData2 = NiGetCollisionData(pkOther);

    assert(pkData1 && pkData2);

    NiCollisionData* pkTriData;
    NiCollisionData* pkABVData;

    NiTransform kTrans;

    NiCollisionData::CollisionMode eMode1 = pkData1->GetCollisionMode();

    if (eMode1 == NiCollisionData::USE_TRI ||
        eMode1 == NiCollisionData::USE_OBB)
    {
        pkTriData = pkData1;
        pkABVData = pkData2;
        kTrans = pkOther->GetWorldTransform();
    }
    else    // USE_ABV or USE_NIBOUND
    {
        pkTriData = pkData2;
        pkABVData = pkData1;
        kTrans = pkTBG->GetWorldTransform();
    }
  
    if (!pkABVData->GetModelSpaceABV())
        return NiCollisionGroup::CONTINUE_COLLISIONS;

    if (pkTriData->GetWorldVertices() == NULL)
    {
        pkTriData->CreateWorldVertices();
    }
    pkTriData->UpdateWorldVertices();

    // 'Other' is using an alternate bounding volume.
    NiBoundingVolume* pkB2 = pkABVData->GetWorldSpaceABV();
    assert(pkB2);
    pkB2->UpdateWorldData(*pkABVData->GetModelSpaceABV(), kTrans);
   
    unsigned short usTriangles = pkTriData->GetTriangleCount();

    for (unsigned short i = 0; i < usTriangles; i++)
    {
        NiPoint3* apkVerts[3];
        if (!pkTriData->GetWorldTriangle(i,
			apkVerts[0], apkVerts[1], apkVerts[2]))
		{
            continue;
		}
       
        if (NiBoundingVolume::TestTriIntersect(fTime, *pkB2, 
            pkABVData->GetWorldVelocity(), 
            *apkVerts[0], *apkVerts[1], *apkVerts[2], 
            pkTriData->GetWorldVelocity()))
        {
            bCollision = true;

            int iRet = pkTriData->TestCollisionProcessing(
                pkTriData->GetPropagationMode(),
                pkABVData->GetPropagationMode());

            if (iRet == NiCollisionGroup::TERMINATE_COLLISIONS)
                return NiCollisionGroup::TERMINATE_COLLISIONS;
        }
    }
    
    return NiCollisionGroup::CONTINUE_COLLISIONS;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int NiCollisionUtils::TriToBndVolFindIntersect(float fTime, NiAVObject* pkTBG,
	NiAVObject* pkOther, bool bCalcNormals,
	NiCollisionGroup::Intersect& kIntr, bool &bCollision)
{
    NiCollisionData* pkData1 = NiGetCollisionData(pkTBG);
    NiCollisionData* pkData2 = NiGetCollisionData(pkOther);

    assert(pkData1 && pkData2);

    NiCollisionData* pkTriData;
    NiCollisionData* pkABVData;

    NiTransform kTrans;

    NiCollisionData::CollisionMode eMode1 = pkData1->GetCollisionMode();

    if (eMode1 == NiCollisionData::USE_TRI ||
        eMode1 == NiCollisionData::USE_OBB)
    {
        pkTriData = pkData1;
        pkABVData = pkData2;
        kTrans = pkOther->GetWorldTransform();
    }
    else    // USE_ABV or USE_NIBOUND
    {
        pkTriData = pkData2;
        pkABVData = pkData1;
        kTrans = pkTBG->GetWorldTransform();
    }
  
    if (!pkABVData->GetModelSpaceABV())
        return NiCollisionGroup::CONTINUE_COLLISIONS;

    if (pkTriData->GetWorldVertices() == NULL)
    {
        pkTriData->CreateWorldVertices();
    }
    pkTriData->UpdateWorldVertices();

    // 'Other' is using an alternate bounding volume.
    NiBoundingVolume* pkB2 = pkABVData->GetWorldSpaceABV();
    assert(pkB2);
    pkB2->UpdateWorldData(*pkABVData->GetModelSpaceABV(), kTrans);

    unsigned short usTriangles = pkTriData->GetTriangleCount();

    for (unsigned short i = 0; i < usTriangles; i++)
    {
        NiPoint3* apkVerts[3];
        if (!pkTriData->GetWorldTriangle(i, 
            apkVerts[0], apkVerts[1], apkVerts[2]))
		{
            continue;
		}

        if (NiBoundingVolume::FindTriIntersect(fTime, *pkB2, 
             pkABVData->GetWorldVelocity(), 
             *apkVerts[0], *apkVerts[1], *apkVerts[2], 
             pkTriData->GetWorldVelocity(), kIntr.fTime, kIntr.kPoint, 
             bCalcNormals, kIntr.kNormal0, kIntr.kNormal1))
        {
            if (pkTriData == pkData1)
                kIntr.appkTri1 = (const NiPoint3**)&apkVerts[0];
            else
                kIntr.appkTri2 = (const NiPoint3**)&apkVerts[0];

            bCollision = true;

            int iRet = pkTriData->FindCollisionProcessing(kIntr,
                pkTriData->GetPropagationMode(),
                pkABVData->GetPropagationMode());

            if (iRet == NiCollisionGroup::TERMINATE_COLLISIONS)
                return NiCollisionGroup::TERMINATE_COLLISIONS;

            if (iRet == NiCollisionGroup::BREAKOUT_COLLISIONS)
                return NiCollisionGroup::CONTINUE_COLLISIONS;
        }
    }
    return NiCollisionGroup::CONTINUE_COLLISIONS;
}
