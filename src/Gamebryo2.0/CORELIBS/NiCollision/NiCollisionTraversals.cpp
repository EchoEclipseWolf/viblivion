// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCollisionTraversals.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionData.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionGroup.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionTraversals.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionUtils.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSphereBV.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticles.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSwitchNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"

// Gamebryo 1.2 helper macros the tree does not define.

// GLOBAL PC1.2.1 0x00BA9A6C XB1.2.1 0x82AEDF21 PC1.2 0x00B3C228 PC1.1 0x00B00608 PC1.0 0x00AE6950 XB1.0 ?. Name src: OR PDB
bool NiCollisionTraversals::sbPickParticles;

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0095D540 XB1.2.1 0x8288BBD8 PC1.2 0x006BE680 PC1.1 0x006A5380 PC1.0 0x006A51F0 XB1.0 ?.
bool NiCollisionTraversals::FindIntersections(const NiPoint3& kOrigin,
    const NiPoint3& kDir, NiPick& kPick, NiAVObject* pkRoot)
{
    if (!pkRoot)
        return false;

    if (kPick.GetObserveAppCullFlag() && pkRoot->GetAppCulled())
        return false;

    NiNode* pnode = pkRoot->IsNode();
    if (pnode && pnode->QPickOff())
        return false;

    if (!NiCollisionUtils::FindBoundIntersect(pkRoot, kOrigin, kDir))
        return false;

    if (pnode)
    {
        return FindIntersectionsNode(kOrigin, kDir, kPick, static_cast<NiNode*>(pkRoot));
    }
    else if (pkRoot->IsTriBasedGeom())
    {
        return FindIntersectionsTriBasedGeom(kOrigin, kDir, kPick,
            static_cast<NiTriBasedGeom*>(pkRoot));
    }
    else if (sbPickParticles && NiRTTI::IsObjectOfRTTIType(&NiParticles::ms_RTTI, pkRoot))
    {
        NiPoint3 kDiff = (pkRoot->GetWorldTransform().m_Translate - kOrigin);
        if (!(kDir.Dot(kDiff) < 0.0f))
        {
            NiPick::Record* pkRecord = new NiPick::Record(pkRoot);
            kPick.Add(pkRecord);
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
            pkRecord->SetDistance(kDiff.Length());
            if (kPick.GetIntersectType() == NiPick::TRIANGLE_INTERSECT)
            {
                pkRecord->SetIntersection((kOrigin + (kDir * kDiff.Length())));
            }
#else
            float fDistance = kDiff.Length();
            pkRecord->SetDistance(fDistance);
            if (kPick.GetIntersectType() == NiPick::TRIANGLE_INTERSECT)
            {
                pkRecord->SetIntersection((kOrigin + (kDir * fDistance)));
            }
#endif
        }
    }

    return false;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0095D6C0 XB1.2.1 0x8288BE30 PC1.2 0x006BE800 PC1.1 0x006A5500 PC1.0 0x006A5370 XB1.0 ?.
bool NiCollisionTraversals::FindIntersectionsSwitchNode(const NiPoint3& kOrigin,
    const NiPoint3& kDir, NiPick& kPick, NiSwitchNode* pkSwitch)
{
    bool bFound = false;

    if (pkSwitch->GetIndex() >= 0)
    {
        if (kPick.GetPickType() == NiPick::FIND_FIRST &&
            kPick.GetSortType() == NiPick::NO_SORT &&
            kPick.GetResults().GetEffectiveSize())
        {
            return true;
        }

        NiAVObject* pkChild = pkSwitch->GetActiveChild();

        if (pkChild)
        {
            if (FindIntersections(kOrigin, kDir, kPick, pkChild))
                bFound = true;
        }
    }

    return bFound;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0095D730 XB1.2.1 0x8288BEE0 PC1.2 0x006BE870 PC1.1 0x006A5570 PC1.0 0x006A53E0 XB1.0 ?.
bool NiCollisionTraversals::FindIntersectionsNode(const NiPoint3& kOrigin,
    const NiPoint3& kDir, NiPick& kPick, NiNode* pkNode)
{
    if (kPick.GetIntersectType() == NiPick::BOUND_INTERSECT &&
        kPick.GetPickType() == NiPick::FIND_FIRST)
    {
        NiPick::Record* pkNewRecord = new NiPick::Record(pkNode);
        kPick.m_pLastAddedRecord = pkNewRecord;
        kPick.GetResults().AddFirstEmpty(pkNewRecord);

        return true;
    }

    if (NiIsKindOf(NiSwitchNode, pkNode))
    {
        return FindIntersectionsSwitchNode(kOrigin, kDir, kPick,
            static_cast<NiSwitchNode*>(pkNode));
    }

    bool bFound = false;
    for (UInt32 i = 0; i < pkNode->GetArrayCount(); i++)
    {
        if (kPick.GetPickType() == NiPick::FIND_FIRST &&
            kPick.GetSortType() == NiPick::NO_SORT &&
            kPick.GetResults().GetEffectiveSize())
        {
            return true;
        }

        NiAVObject* pkChild = pkNode->GetAt(i);

        if (!pkChild)
            continue;

        if (FindIntersections(kOrigin, kDir, kPick, pkChild))
            bFound = true;
    }

    return bFound;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0095B240 XB1.2.1 0x82889878 PC1.2 0x006BC380 PC1.1 0x006A3630 PC1.0 0x006A34A0 XB1.0 ?.
bool NiCollisionTraversals::FindIntersectionsTriShapeFastPath(const NiPoint3& kOrigin, const NiPoint3& kDir, NiPick& kPick,
    NiTriShape* pkTBG)
{
    const NiTransform& kWorld = pkTBG->GetWorldTransform();
    NiPoint3 kDiff = kOrigin - kWorld.m_Translate;
    float fInvWorldScale = 1.0f / kWorld.m_fScale;
    NiPoint3 kModelOrigin = (kDiff * kWorld.m_Rotate) * fInvWorldScale;
    NiPoint3 kModelDir = (kDir * kWorld.m_Rotate) * fInvWorldScale;

    bool bFound = false;
    UInt16 usTris = pkTBG->GetActiveTriangleCount();
    NiTriShapeData* pkModelData = (NiTriShapeData*)pkTBG->GetModelData();
    NiGeometryDataIteratorNiPoint3 VertexIterator(0, 0, 0, false);
    NiPoint3* pkVertex = pkModelData->GetVertices();
    bool bLocked = false;
    if (!pkVertex && pkModelData->GetAdditionalGeometryData() && pkModelData->GetAdditionalGeometryData()->GetVBReady())
    {
        bLocked = pkModelData->LockPackedVertexData(true);
        pkModelData->GetVerticesIterator(VertexIterator);
    }
    const UInt16* pusTriIndices = pkModelData->GetTriList();

    for (UInt16 i = 0; i < usTris; i++)
    {
        UInt16 i0 = pusTriIndices[i * 3];
        UInt16 i1 = pusTriIndices[i * 3 + 1];
        UInt16 i2 = pusTriIndices[i * 3 + 2];
        NiPoint3 kVert0, kVert1, kVert2;
        if (bLocked)
        {
            VertexIterator.Get(i0, kVert0);
            VertexIterator.Get(i1, kVert1);
            VertexIterator.Get(i2, kVert2);
        }
        else
        {
            kVert0 = pkVertex[i0];
            kVert1 = pkVertex[i1];
            kVert2 = pkVertex[i2];
        }

        NiPoint3 kIntersect;
        float fLineParam, fTriParam1, fTriParam2;
        if (!NiCollisionUtils::IntersectTriangle(kModelOrigin, kModelDir, kVert0, kVert1, kVert2, kPick.GetFrontOnly(), kIntersect, fLineParam,
            fTriParam1, fTriParam2))
        {
            continue;
        }
        bFound = true;

        NiPick::Record* pkRecord = new NiPick::Record(pkTBG);
        if (kPick.GetCoordinateType() == NiPick::WORLD_COORDINATES)
        {
            kIntersect = kWorld.m_fScale * (kWorld.m_Rotate * kIntersect) + kWorld.m_Translate;
        }
        pkRecord->SetIntersection(kIntersect);
        pkRecord->SetDistance(fLineParam * kWorld.m_fScale);
        pkRecord->SetTriangleIndex(i);
        pkRecord->SetVertexIndices(i0, i1, i2);
        float fTriParam0 = 1.0f - (fTriParam1 + fTriParam2);

        if (kPick.GetReturnTexture())
        {
            NiGeometryDataIteratorNiPoint2 TextureIterator(0, 0, 0, false);
            pkModelData->GetTextureSetIterator(0, TextureIterator);
            if (TextureIterator.m_pvCurrentPosition)
            {
                NiPoint2 kT0;
                TextureIterator.Get(i0, kT0);
                NiPoint2 kT1;
                TextureIterator.Get(i1, kT1);
                NiPoint2 kT2;
                TextureIterator.Get(i2, kT2);
                pkRecord->SetTexture(fTriParam0 * kT0 + fTriParam1 * kT1 + fTriParam2 * kT2);
            }
            else if (pkTBG->GetModelData()->GetTextures())
            {
                NiPoint2* pkTexture = pkTBG->GetModelData()->GetTextures();
                pkRecord->SetTexture(fTriParam0 * pkTexture[i0] + fTriParam1 * pkTexture[i1] + fTriParam2 * pkTexture[i2]);
            }
            else
            {
                pkRecord->SetTexture(NiPoint2::ZERO);
            }
        }
        else
        {
            pkRecord->SetTexture(NiPoint2::ZERO);
        }

        if (kPick.GetReturnNormal())
        {
            NiPoint3 kNormal;
            NiGeometryDataIteratorNiPoint3 NormalIterator(0, 0, 0, false);
            pkModelData->GetNormalsIterator(NormalIterator);
            if (NormalIterator.m_pvCurrentPosition)
            {
                NiPoint3 n0;
                NormalIterator.Get(i0, n0);
                NiPoint3 n1;
                NormalIterator.Get(i1, n1);
                NiPoint3 n2;
                NormalIterator.Get(i2, n2);
                kNormal = fTriParam0 * n0 + fTriParam1 * n1 + fTriParam2 * n2;
            }
            else if (kPick.GetReturnSmoothNormal() && pkTBG->GetModelData()->GetNormals())
            {
                const NiPoint3* pkNormal = pkTBG->GetModelData()->GetNormals();
                kNormal = fTriParam0 * pkNormal[i0] + fTriParam1 * pkNormal[i1] + fTriParam2 * pkNormal[i2];
            }
            else
            {
                NiPoint3 kE0 = kVert1 - kVert0;
                NiPoint3 kE1 = kVert2 - kVert0;
                kNormal = kE0.Cross(kE1);
            }
            kNormal.Unitize();
            if (kPick.GetCoordinateType() == NiPick::WORLD_COORDINATES)
            {
                kNormal = kWorld.m_Rotate * kNormal;
            }
            pkRecord->SetNormal(kNormal);
        }
        else
        {
            pkRecord->SetNormal(NiPoint3::ZERO);
        }

        if (kPick.GetReturnColor())
        {
            NiGeometryDataIteratorNiColorA ColorIterator(0, 0, 0, false);
            pkModelData->GetColorsIterator(ColorIterator);
            if (ColorIterator.m_pvCurrentPosition)
            {
                NiColorA c0, c1, c2;
                ColorIterator.Get(i0, c0);
                ColorIterator.Get(i1, c1);
                ColorIterator.Get(i2, c2);
                pkRecord->SetColor(fTriParam0 * c0 + fTriParam1 * c1 + fTriParam2 * c2);
            }
            else if (pkModelData->GetColors())
            {
                const NiColorA* pkColor = pkModelData->GetColors();
                pkRecord->SetColor(fTriParam0 * pkColor[i0] + fTriParam1 * pkColor[i1] + fTriParam2 * pkColor[i2]);
            }
            else
            {
                pkRecord->SetColor(NiColorA::WHITE);
            }
        }
        else
        {
            pkRecord->SetColor(NiColorA::WHITE);
        }

        kPick.m_pLastAddedRecord = pkRecord;
        kPick.GetResults().AddFirstEmpty(pkRecord);

        if (kPick.GetPickType() == NiPick::FIND_FIRST && kPick.GetSortType() == NiPick::NO_SORT)
        {
            if (bLocked)
            {
                pkModelData->UnlockPackedVertexData();
            }
            return true;
        }
    }
    if (bLocked)
    {
        pkModelData->UnlockPackedVertexData();
    }
    return bFound;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPick::Record::~Record() throw()
{
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0095A280 XB1.2.1 ? PC1.2 0x006BB390 PC1.1 0x006A26C0 PC1.0 0x006A2530 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0095C530 XB1.2.1 0x8288A980 PC1.2 0x006BD670 PC1.1 0x006A4560 PC1.0 0x006A43D0 XB1.0 ?.
bool NiCollisionTraversals::FindIntersectionsTriBasedGeom(const NiPoint3& kOrigin, const NiPoint3& kDir, NiPick& kPick,
    NiTriBasedGeom* pkTBG)
{
    if (kPick.GetIntersectType() == NiPick::BOUND_INTERSECT || pkTBG->GetSkinInstance())
    {
        // Bound test only: the pick ray against the world bound sphere center.
        NiBound kBound = pkTBG->GetWorldBound();
        NiPoint3 kDiff = kBound.GetCenter() - kOrigin;
        float fDot = kDiff * kDir;
        if (fDot < 0.0f)
            return false;
        NiPick::Record* pkBoundRecord = new NiPick::Record(pkTBG);
        kPick.m_pLastAddedRecord = pkBoundRecord;
        kPick.GetResults().AddFirstEmpty(pkBoundRecord);
        float fDistance = kDiff.Length();
        pkBoundRecord->SetDistance(fDistance);
        if (kPick.GetIntersectType() == NiPick::TRIANGLE_INTERSECT)
            pkBoundRecord->SetIntersection(kOrigin + kDir * fDistance);
        return true;
    }
    if (pkTBG->IsKindOf(&NiTriStrips::ms_RTTI))
    {
        if (((NiTriStripsData*)pkTBG->GetModelData())->GetStripCount() == 1)
            return NiCollisionTraversals::FindIntersectionsOneStripFastPath(kOrigin, kDir, kPick, (NiTriStrips*)pkTBG);
    }
    else if (NiRTTI::IsObjectOfRTTIType(&NiTriShape::ms_RTTI, pkTBG))
    {
        return FindIntersectionsTriShapeFastPath(kOrigin, kDir, kPick, (NiTriShape*)pkTBG);
    }
    const NiTransform& kWorld = pkTBG->GetWorldTransform();
    NiPoint3 kDiff = kOrigin - kWorld.m_Translate;
    float fInvWorldScale = 1.0f / kWorld.m_fScale;
    NiPoint3 kModelOrigin = (kDiff * kWorld.m_Rotate) * fInvWorldScale;
    NiPoint3 kModelDir = (kDir * kWorld.m_Rotate) * fInvWorldScale;

    NiTriBasedGeomData* pkData = (NiTriBasedGeomData*)pkTBG->GetModelData();
    UInt16 usTris = pkTBG->GetActiveTriangleCount();
    bool bFound = false;
    NiGeometryDataIteratorNiPoint3 VertexIterator(0, 0, 0, false);
    NiPoint3* pkVertex = pkData->GetVertices();
    bool bLocked = false;
    if (!pkVertex && pkData->GetAdditionalGeometryData() && pkData->GetAdditionalGeometryData()->GetVBReady())
    {
        bLocked = pkData->LockPackedVertexData(true);
        pkData->GetVerticesIterator(VertexIterator);
    }
    for (UInt16 i = 0; i < usTris; i++)
    {
        UInt16 i0, i1, i2;
        pkTBG->GetTriangleIndices(i, i0, i1, i2);
        NiPoint3 kVert0, kVert1, kVert2;
        if (!pkVertex)
        {
            VertexIterator.Get(i0, kVert0);
            VertexIterator.Get(i1, kVert1);
            VertexIterator.Get(i2, kVert2);
        }
        else
        {
            kVert0 = pkVertex[i0];
            kVert1 = pkVertex[i1];
            kVert2 = pkVertex[i2];
        }

        NiPoint3 kIntersect;
        float fLineParam, fTriParam1, fTriParam2;
        if (!NiCollisionUtils::IntersectTriangle(kModelOrigin, kModelDir, kVert0, kVert1, kVert2, kPick.GetFrontOnly(), kIntersect, fLineParam,
            fTriParam1, fTriParam2))
        {
            continue;
        }
        bFound = true;

        NiPick::Record* pkRecord = new NiPick::Record(pkTBG);
        if (kPick.GetCoordinateType() == NiPick::WORLD_COORDINATES)
        {
            kIntersect = kWorld.m_fScale * (kWorld.m_Rotate * kIntersect) + kWorld.m_Translate;
        }
        pkRecord->SetIntersection(kIntersect);
        pkRecord->SetDistance(fLineParam * kWorld.m_fScale);
        pkRecord->SetTriangleIndex(i);
        pkRecord->SetVertexIndices(i0, i1, i2);
        float fTriParam0 = 1.0f - (fTriParam1 + fTriParam2);

        if (kPick.GetReturnTexture())
        {
            NiGeometryDataIteratorNiPoint2 TextureIterator(0, 0, 0, false);
            pkData->GetTextureSetIterator(0, TextureIterator);
            if (TextureIterator.m_pvCurrentPosition)
            {
                NiPoint2 kT0;
                TextureIterator.Get(i0, kT0);
                NiPoint2 kT1;
                TextureIterator.Get(i1, kT1);
                NiPoint2 kT2;
                TextureIterator.Get(i2, kT2);
                pkRecord->SetTexture(fTriParam0 * kT0 + fTriParam1 * kT1 + fTriParam2 * kT2);
            }
            else if (pkTBG->GetModelData()->GetTextures())
            {
                NiPoint2* pkTexture = pkTBG->GetModelData()->GetTextures();
                pkRecord->SetTexture(fTriParam0 * pkTexture[i0] + fTriParam1 * pkTexture[i1] + fTriParam2 * pkTexture[i2]);
            }
            else
            {
                pkRecord->SetTexture(NiPoint2::ZERO);
            }
        }
        else
        {
            pkRecord->SetTexture(NiPoint2::ZERO);
        }

        if (kPick.GetReturnNormal())
        {
            NiPoint3 kNormal;
            NiGeometryDataIteratorNiPoint3 NormalIterator(0, 0, 0, false);
            pkData->GetNormalsIterator(NormalIterator);
            if (NormalIterator.m_pvCurrentPosition)
            {
                NiPoint3 n0;
                NormalIterator.Get(i0, n0);
                NiPoint3 n1;
                NormalIterator.Get(i1, n1);
                NiPoint3 n2;
                NormalIterator.Get(i2, n2);
                kNormal = fTriParam0 * n0 + fTriParam1 * n1 + fTriParam2 * n2;
            }
            else if (kPick.GetReturnSmoothNormal() && pkTBG->GetModelData()->GetNormals())
            {
                const NiPoint3* pkNormal = pkTBG->GetModelData()->GetNormals();
                kNormal = (((fTriParam0 * pkNormal[i0]) + (fTriParam1 * pkNormal[i1])) + (fTriParam2 * pkNormal[i2]));
            }
            else
            {
                NiPoint3 kE0;
                kE0 = kVert1 - kVert0;
                NiPoint3 kE1;
                kE1 = kVert2 - kVert0;
                kNormal = kE0.Cross(kE1);
            }
            kNormal.Unitize();
            if (kPick.GetCoordinateType() == NiPick::WORLD_COORDINATES)
            {
                kNormal = kWorld.m_Rotate * kNormal;
            }
            pkRecord->SetNormal(kNormal);
        }
        else
        {
            pkRecord->SetNormal(NiPoint3::ZERO);
        }

        if (kPick.GetReturnColor())
        {
            NiGeometryDataIteratorNiColorA ColorIterator(0, 0, 0, false);
            pkData->GetColorsIterator(ColorIterator);
            if (ColorIterator.m_pvCurrentPosition)
            {
                NiColorA c0, c1, c2;
                ColorIterator.Get(i0, c0);
                ColorIterator.Get(i1, c1);
                ColorIterator.Get(i2, c2);
                pkRecord->SetColor(fTriParam0 * c0 + fTriParam1 * c1 + fTriParam2 * c2);
            }
            else if (pkData->GetColors())
            {
                const NiColorA* pkColor = pkData->GetColors();
                NiColorA kColor = fTriParam0 * pkColor[i0] + fTriParam1 * pkColor[i1] + fTriParam2 * pkColor[i2];
                pkRecord->SetColor(kColor);
            }
            else
            {
                pkRecord->SetColor(NiColorA::WHITE);
            }
        }
        else
        {
            pkRecord->SetColor(NiColorA::WHITE);
        }

        kPick.m_pLastAddedRecord = pkRecord;
        kPick.GetResults().AddFirstEmpty(pkRecord);

        if (kPick.GetPickType() == NiPick::FIND_FIRST && kPick.GetSortType() == NiPick::NO_SORT)
        {
            if (bLocked)
            {
                pkData->UnlockPackedVertexData();
            }
            return true;
        }
    }
    if (bLocked)
    {
        pkData->UnlockPackedVertexData();
    }
    return bFound;
}

// Collision-group traversal.
namespace NiCollisionTraversals
{
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CreateWorldVertices(NiAVObject* pkObj)
{
    if (pkObj == NULL)
        return; 

    NiCollisionData* pkColData = NiGetCollisionData(pkObj);

    if (pkColData)
    {
        pkColData->CreateWorldVertices();
    }
    else
    {
        // If this object is geometry, assign collision data so that the
        // vertices may be created.
        if (NiIsKindOf(NiGeometry, pkObj))
        {
            pkColData = new NiCollisionData(pkObj);
            pkColData->CreateWorldVertices();
        }
    }

    if (NiIsKindOf(NiNode,pkObj))
    {
        NiNode* pkNode = (NiNode*)pkObj;
        for (unsigned int uiI = 0; uiI < pkNode->GetArrayCount(); uiI++)
        {
            NiAVObject* pkChild = pkNode->GetAt(uiI);
            if (pkChild)
                CreateWorldVertices(pkChild);
        }
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void UpdateWorldVertices(NiAVObject* pkObj)
{
    if (pkObj == NULL)
        return;

    NiCollisionData* pkColData = NiGetCollisionData(pkObj);

    if (pkColData)
        pkColData->UpdateWorldVertices();

    if (NiIsKindOf(NiNode,pkObj))
    {
        NiNode* pkNode = (NiNode*)pkObj;
        for (unsigned int uiI = 0; uiI < pkNode->GetArrayCount(); uiI++)
        {
            NiAVObject* pkChild = pkNode->GetAt(uiI);
            if (pkChild)
                UpdateWorldVertices(pkChild);
        }
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TestCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
    NiCollisionGroup::Record& kRecord1)
{
    bool bCollision = false;
    TestCollisions(fDeltaTime, kRecord0, kRecord1, bCollision);

    return bCollision;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int TestCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
    NiCollisionGroup::Record& kRecord1, bool& bCollision)
{
    NiAVObject* pkObj1 = kRecord0.GetAVObject();
    NiAVObject* pkObj2 = kRecord1.GetAVObject();

    // Look for collision data.
    NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

    // In cases were we don't have collision data, we attempt to
    // go deeper into the scene graph to find it. This is to support
    // not having to have collision data at every node.
    if (pkCD1 == NULL || pkCD2 == NULL)
    {
        return TestCollisionDataAndCollisions(fDeltaTime, kRecord0, kRecord1,
            bCollision);
    }

    NiCollisionData::CollisionMode eCollisionMode1
        = pkCD1->GetCollisionMode();
    NiCollisionData::CollisionMode eCollisionMode2
        = pkCD2->GetCollisionMode();

    bCollision = false;

    // NOTEST cases go directly to propagation handling.
    // And only NOTEST with PROPAGATE_ALWAYS will result
    // in possible collisions.

    if (eCollisionMode1 != NiCollisionData::NOTEST &&
        eCollisionMode2 != NiCollisionData::NOTEST)
    {
        if (TestHandleCollisions(fDeltaTime, kRecord0, kRecord1,
            bCollision) == NiCollisionGroup::TERMINATE_COLLISIONS)
        {
            return NiCollisionGroup::TERMINATE_COLLISIONS;
        }
    }
    else
    {
        if (eCollisionMode1 == NiCollisionData::NOTEST ||
            eCollisionMode2 == NiCollisionData::NOTEST)
            bCollision = true;
    }

    return TestPropagateCollisions(fDeltaTime, kRecord0, kRecord1,
        bCollision);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int BoundsTestCheck(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, 
    NiCollisionData::CollisionTest eCollisionTest)    
{
    NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);
    NiCollisionData::CollisionMode CollisionMode1 = pkCD1->GetCollisionMode();
    NiCollisionData::CollisionMode CollisionMode2 = pkCD2->GetCollisionMode();
    int iNumOfABVs = 0;

    // Create or update ABV Sphere for TRI_NIBOUND case only.
    if (eCollisionTest == NiCollisionData::TRI_NIBOUND)
    {
        NiTransform kWorldInverse;
        if (CollisionMode1 == NiCollisionData::USE_NIBOUND)
        {
            NiBound kBound = pkObj1->GetWorldBound();
            NiTransform kWorldTrans = pkObj1->GetWorldTransform();
            kWorldTrans.Invert(kWorldInverse);

            kBound.SetCenter(kWorldInverse.m_fScale * (kWorldInverse.m_Rotate
                * kBound.GetCenter()) + kWorldInverse.m_Translate);
            kBound.SetRadius(kWorldInverse.m_fScale * kBound.GetRadius());

            NiBoundingVolume* pkSphABV = pkCD1->GetModelSpaceABV();
            if (pkSphABV)   // Update pre-existing ABV Sphere.
            {
                NiSphereBV& kSphABV = (NiSphereBV&)(*pkSphABV);
                kSphABV.SetCenter(kBound.GetCenter());
                kSphABV.SetRadius(kBound.GetRadius());
                iNumOfABVs++;
            }
            else    // Create new ABV Sphere.
            {
                pkSphABV = NiBoundingVolume::ConvertToSphereBV_Safe(kBound);
                if (pkSphABV)
                {
                    pkCD1->SetModelSpaceABV(pkSphABV);
                    iNumOfABVs++;
                }
            }
        }
        else if (CollisionMode2 == NiCollisionData::USE_NIBOUND)
        {
            NiBound kBound = pkObj2->GetWorldBound();
            NiTransform kWorldTrans = pkObj2->GetWorldTransform();
            kWorldTrans.Invert(kWorldInverse);

            kBound.SetCenter(kWorldInverse.m_fScale * (kWorldInverse.m_Rotate
                * kBound.GetCenter()) + kWorldInverse.m_Translate);
            kBound.SetRadius(kWorldInverse.m_fScale * kBound.GetRadius());

            NiBoundingVolume* pkSphABV = pkCD2->GetModelSpaceABV();
            if (pkSphABV)   // Update pre-existing ABV Sphere.
            {
                NiSphereBV& kSphABV = (NiSphereBV&)(*pkSphABV);
                kSphABV.SetCenter(kBound.GetCenter());
                kSphABV.SetRadius(kBound.GetRadius());
                iNumOfABVs++;
            }
            else    // Create new ABV Sphere.
            {
                pkSphABV = NiBoundingVolume::ConvertToSphereBV_Safe(kBound);
                if (pkSphABV)
                {
                    pkCD2->SetModelSpaceABV(pkSphABV);
                    iNumOfABVs++;
                }
            }
        }
    }

    // Create an ABV Box for selected cases, and perform a quick out test if
    // appropriate.
    switch(eCollisionTest)
    {
        case NiCollisionData::ABV_ABV:
            return true;    // Simply let collision testing of ABVs handle it.
            break;
        case NiCollisionData::NOTEST_NOTEST:
            return false;
            break;
        case NiCollisionData::TRI_NIBOUND:
        case NiCollisionData::ABV_NIBOUND:
        case NiCollisionData::OBB_NIBOUND:
        case NiCollisionData::NIBOUND_NIBOUND:
        // Still a chance that we may benefit by creating an ABV for
        // collisions with TRIs or OBBs.
        case NiCollisionData::OBB_ABV:       
        case NiCollisionData::TRI_ABV:      
        case NiCollisionData::TRI_TRI:
        case NiCollisionData::OBB_OBB:
        case NiCollisionData::OBB_TRI:
        {
            // Geometry can have lots of triangles and each would be tested
            // against the ABV.  Instead of testing against the world bounds
            // first, create a BoxABV for "quick out" tests, since it is a
            // better fit and enables more efficient culling.
            if (CollisionMode1 == NiCollisionData::USE_TRI ||
                CollisionMode1 == NiCollisionData::USE_OBB)
            {
                if (!pkCD1->GetModelSpaceABV())
                {
                    assert(NiIsKindOf(NiTriBasedGeom, pkObj1));
                    NiTriBasedGeom* pkTri = (NiTriBasedGeom*)pkObj1;

                    // Skip creating ABV Box for low vertex counts.
                    if (pkTri->GetVertexCount() > 25)
                    {
                        NiBoundingVolume* pkBoxBV = 
                            NiBoundingVolume::ConvertToBoxBV( 
                            pkTri->GetVertexCount(), pkTri->GetVertices());

                        if (pkBoxBV)
                        {
                            pkCD1->SetModelSpaceABV(pkBoxBV);
                            iNumOfABVs++;
                        }
                    }
                }
                else
                {
                    iNumOfABVs++;
                }
            }
            else if (CollisionMode1 == NiCollisionData::USE_ABV)
            {
                assert(pkCD1->GetModelSpaceABV()); // Should have an ABV then.
                if (pkCD1->GetModelSpaceABV())
                    iNumOfABVs++;               
            }

            if (CollisionMode2 == NiCollisionData::USE_TRI ||
                CollisionMode2 == NiCollisionData::USE_OBB)
            {
                if (!pkCD2->GetModelSpaceABV())
                {
                    assert(NiIsKindOf(NiTriBasedGeom, pkObj2));
                    NiTriBasedGeom* pkTri = (NiTriBasedGeom*)pkObj2;

                    // Skip creating ABV Box for low vertex counts.
                    if (pkTri->GetVertexCount() > 25)
                    {
                        NiBoundingVolume* pkBoxBV =
                            NiBoundingVolume::ConvertToBoxBV(
                            pkTri->GetVertexCount(), pkTri->GetVertices());

                        if (pkBoxBV)
                        {
                            pkCD2->SetModelSpaceABV(pkBoxBV);
                            iNumOfABVs++;
                        }
                    }
                }
                else
                {
                    iNumOfABVs++;
                }
            }
            else if (CollisionMode2 == NiCollisionData::USE_ABV)
            {
                assert(pkCD2->GetModelSpaceABV()); // Should have an ABV then.
                if (pkCD2->GetModelSpaceABV())
                    iNumOfABVs++;
            }

            // If tighter fitting ABVs exist, they're used in a 1st pass
            // "quick out" test.
            if (iNumOfABVs == 2)
            {
                return NiCollisionUtils::BoundingVolumeTestIntersect(
                    fDeltaTime, pkObj1, pkObj2);
            }

            break;
        }
    }

    return true;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int TestCollisionDataAndCollisions(float fDeltaTime,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
    bool& bCollision)
{
    // If pkObj1 is a node, traverse the tree and call FindCollision on
    // everything in the scene graph that has non-NULL collision data,
    // depending on propagation flags.
    NiAVObject* pkObj1 = kRecord0.GetAVObject();
    NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);

    if ((pkCD1 == NULL) && NiIsKindOf(NiNode, pkObj1))
    {
        NiNode* pkNode1 = (NiNode*)pkObj1;

        unsigned int uiStart = 0;
        unsigned int uiTotalCnt = pkNode1->GetArrayCount();

        if (NiIsKindOf(NiSwitchNode, pkObj1))   // Special case switch nodes.   
        {
            uiStart = ((NiSwitchNode*)pkObj1)->GetIndex();
            uiTotalCnt = uiStart + 1;
        }

        for (unsigned int uiCnt = 0; uiCnt < uiTotalCnt; uiCnt++)
        {
            NiAVObject* pkChild = pkNode1->GetAt(uiCnt);

            if (pkChild == NULL)
                continue;

            NiCollisionGroup::Record kNewRecord0(kRecord0.GetRoot(),
                pkChild, kRecord0.GetMaxDepth(), kRecord0.GetBinSize());

            if (TestCollisions(fDeltaTime, kNewRecord0, kRecord1,bCollision) 
                == NiCollisionGroup::TERMINATE_COLLISIONS)
            {
                return NiCollisionGroup::TERMINATE_COLLISIONS;
            }
        }
        return NiCollisionGroup::CONTINUE_COLLISIONS;
    }

    // If pkObj2 is a node, traverse the tree and call FindCollision on
    // everything in the scene graph that has non-NULL collision data,
    // depending on propagation flags.
    NiAVObject* pkObj2 = kRecord1.GetAVObject();
    NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

    if ((pkCD2 == NULL) && NiIsKindOf(NiNode, pkObj2))
    {
        NiNode* pkNode2 = (NiNode*)pkObj2;

        unsigned int uiStart = 0;
        unsigned int uiTotalCnt = pkNode2->GetArrayCount();

        if (NiIsKindOf(NiSwitchNode, pkObj2))   // Special case switch nodes.  
        {
            uiStart = ((NiSwitchNode*)pkObj2)->GetIndex();
            uiTotalCnt = uiStart + 1;
        }

        for (unsigned int uiCnt = 0; uiCnt < uiTotalCnt; uiCnt++)
        {
            NiAVObject* pkChild = pkNode2->GetAt(uiCnt);

            if (pkChild == NULL)
                continue;

            NiCollisionGroup::Record kNewRecord1(kRecord1.GetRoot(),
                pkChild, kRecord1.GetMaxDepth(), kRecord1.GetBinSize());

            if (TestCollisions(fDeltaTime, kRecord0, kNewRecord1,bCollision)
                == NiCollisionGroup::TERMINATE_COLLISIONS)
            {
                return NiCollisionGroup::TERMINATE_COLLISIONS;
            }
        }
        return NiCollisionGroup::CONTINUE_COLLISIONS;
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int FindCollisionDataAndCollisions(float fDeltaTime,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1)
{
    // If pkObj1 is a node, traverse the tree and call FindCollision on
    // everything in the scene graph that has non-NULL collision data,
    // depending on propagation flags.
    NiAVObject* pkObj1 = kRecord0.GetAVObject();
    NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);

    if ((pkCD1 == NULL) && NiIsKindOf(NiNode, pkObj1))
    {
        NiNode* pkNode1 = (NiNode*)pkObj1;

        unsigned int uiStart = 0;
        unsigned int uiTotalCnt = pkNode1->GetArrayCount();

        if (NiIsKindOf(NiSwitchNode, pkObj1))   // Special case switch nodes.
        {
            uiStart = ((NiSwitchNode*)pkObj1)->GetIndex();
            uiTotalCnt = uiStart + 1;
        }

        for (unsigned int uiCnt = uiStart; uiCnt < uiTotalCnt; uiCnt++)
        {
            NiAVObject* pkChild = pkNode1->GetAt(uiCnt);

            if (pkChild == NULL)
                continue;

            NiCollisionGroup::Record kNewRecord0(kRecord0.GetRoot(),
                pkChild, kRecord0.GetMaxDepth(), kRecord0.GetBinSize());

            if (FindCollisions(fDeltaTime, kNewRecord0, kRecord1) ==
                NiCollisionGroup::TERMINATE_COLLISIONS)
            {
                return NiCollisionGroup::TERMINATE_COLLISIONS;
            }
        }
        
        return NiCollisionGroup::CONTINUE_COLLISIONS;
    }

    // If pkObj2 is a node, traverse the tree and call FindCollision on
    // everything in the scene graph that has non-NULL collision data,
    // depending on propagation flags.
    NiAVObject* pkObj2 = kRecord1.GetAVObject();
    NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

    if ((pkCD2 == NULL) && NiIsKindOf(NiNode, pkObj2))
    {
        NiNode* pkNode2 = (NiNode*)pkObj2;

        unsigned int uiStart = 0;
        unsigned int uiTotalCnt = pkNode2->GetArrayCount();

        if (NiIsKindOf(NiSwitchNode, pkObj2))   // Special case switch nodes.
        {
            uiStart = ((NiSwitchNode*)pkObj2)->GetIndex();
            uiTotalCnt = uiStart + 1;
        }

        for (unsigned int uiCnt = uiStart; uiCnt < uiTotalCnt; uiCnt++)
        {
            NiAVObject* pkChild = pkNode2->GetAt(uiCnt);

            if (pkChild == NULL)
                continue;

            NiCollisionGroup::Record kNewRecord1(kRecord1.GetRoot(),
                pkChild, kRecord1.GetMaxDepth(), kRecord1.GetBinSize());

            if (FindCollisions(fDeltaTime, kRecord0, kNewRecord1) ==
                NiCollisionGroup::TERMINATE_COLLISIONS)
            {
                return NiCollisionGroup::TERMINATE_COLLISIONS;
            }
        }
        return NiCollisionGroup::CONTINUE_COLLISIONS;
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int TestCollisionsForRecord0(NiNode* pkNode, float fDeltaTime,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
    bool& bCollisionSuccess)
{
    unsigned int uiTotalCnt = pkNode->GetArrayCount();

    // Propagate to children.
    for (unsigned int uiCnt = 0; uiCnt < uiTotalCnt; uiCnt++)
    {
        NiAVObject* pkChild = pkNode->GetAt(uiCnt);

        if (pkChild == NULL)
            continue;

        NiCollisionGroup::Record kNewRecord0(kRecord0.GetRoot(),
            pkChild, kRecord0.GetMaxDepth(), kRecord0.GetBinSize());

        if (TestCollisions(fDeltaTime, kNewRecord0, kRecord1,
            bCollisionSuccess) == NiCollisionGroup::TERMINATE_COLLISIONS)
        {
            return NiCollisionGroup::TERMINATE_COLLISIONS;
        }
    }
    return NiCollisionGroup::CONTINUE_COLLISIONS;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int TestCollisionsForRecord1(NiNode* pkNode, float fDeltaTime,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
    bool& bCollisionSuccess)
{
    unsigned int uiTotalCnt = pkNode->GetArrayCount();

    // Propagate to children.
    for (unsigned int uiCnt = 0; uiCnt < uiTotalCnt; uiCnt++)
    {
        NiAVObject* pkChild = pkNode->GetAt(uiCnt);

        if (pkChild == NULL)
            continue;

        NiCollisionGroup::Record kNewRecord1(kRecord1.GetRoot(),
            pkChild, kRecord1.GetMaxDepth(), kRecord1.GetBinSize());

        if (TestCollisions(fDeltaTime, kRecord0, kNewRecord1,
            bCollisionSuccess) == NiCollisionGroup::TERMINATE_COLLISIONS)
        {
            return NiCollisionGroup::TERMINATE_COLLISIONS;
        }
    }
    return NiCollisionGroup::CONTINUE_COLLISIONS;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int TestPropagateCollisions(float fDeltaTime, 
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
    bool& bCollisionSuccess)
{
    if (!kRecord0.m_bLocked)
    {
        NiAVObject* pkObj1 = kRecord0.GetAVObject();
        NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);

        if (pkCD1)
        {
            // Essentially we never lock down conditionals, but instead pass
            // along to their immediate children.
             if ((pkCD1->GetPropagationMode() == NiCollisionData::
                 PROPAGATE_ON_SUCCESS && bCollisionSuccess) ||
                 (pkCD1->GetPropagationMode() == NiCollisionData::
                 PROPAGATE_ON_FAILURE && !bCollisionSuccess))
             {
                assert(NiIsKindOf(NiNode,pkObj1));

                NiNode* pkNode = (NiNode*)pkObj1;
                unsigned int uiTotalCnt = pkNode->GetArrayCount();

                // Propagate to children.
                for (unsigned int uiCnt = 0; uiCnt < uiTotalCnt; uiCnt++)
                {
                    NiAVObject* pkChild = pkNode->GetAt(uiCnt);

                    if (pkChild == NULL)
                        continue;

                    NiCollisionGroup::Record kNewRecord0(kRecord0.GetRoot(),
                        pkChild, kRecord0.GetMaxDepth(),
                        kRecord0.GetBinSize());

                    if (TestCollisions(fDeltaTime, kNewRecord0, kRecord1,
                        bCollisionSuccess)
                        == NiCollisionGroup::TERMINATE_COLLISIONS)
                    {
                        return NiCollisionGroup::TERMINATE_COLLISIONS;
                    }
                }
                return NiCollisionGroup::CONTINUE_COLLISIONS;
             }
        }

        // Begin the lock down.
        kRecord0.m_bLocked = true;
        if (TestPropagateCollisions(fDeltaTime, kRecord0, kRecord1,
            bCollisionSuccess) == NiCollisionGroup::TERMINATE_COLLISIONS)
        {
            kRecord0.m_bLocked = false;
            return NiCollisionGroup::TERMINATE_COLLISIONS;
        }
        kRecord0.m_bLocked = false;
    }

    if (!kRecord0.m_bLocked)
    {
        NiAVObject* pkObj1 = kRecord0.GetAVObject();
        if (!NiIsKindOf(NiNode,pkObj1))
                return NiCollisionGroup::CONTINUE_COLLISIONS;

        bool bPropagate;

        NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);

        if (pkCD1)
        {
            NiCollisionData::PropagationMode ePropagation1 =
                pkCD1->GetPropagationMode();

            if (pkCD1->GetCollisionMode() == NiCollisionData::NOTEST)
            {
                if (ePropagation1 != NiCollisionData::PROPAGATE_ALWAYS)
                {
                    // Short circuit this case because NOTEST without
                    // propagation will not do anything.
                    return NiCollisionGroup::CONTINUE_COLLISIONS;
                }
                else
                {
                    bPropagate = true;
                }
            }
            else
            {
                bPropagate = ShouldPropagationOccur(ePropagation1, 
                   bCollisionSuccess);
            }
        }
        else
        {
            bPropagate = true;
        }

        if (bPropagate)
        {
            return TestCollisionsForRecord0((NiNode*)pkObj1, fDeltaTime,
                kRecord0, kRecord1, bCollisionSuccess);
        }
    }
    else 
    {
        bool bPropagate;

        NiAVObject* pkObj2 = kRecord1.GetAVObject();
        NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

        if (pkCD2)
        {
            NiCollisionData::PropagationMode ePropagation2 =
                pkCD2->GetPropagationMode();
        
            if (pkCD2->GetCollisionMode() == NiCollisionData::NOTEST)
            {
                if (ePropagation2 != NiCollisionData::PROPAGATE_ALWAYS)
                {
                    // Short circuit this case because NOTEST without
                    // propagation will not do anything.
                    return NiCollisionGroup::CONTINUE_COLLISIONS;
                }
                else
                {
                    bPropagate = true;
                }
            }
            else
            {
                bPropagate = ShouldPropagationOccur(ePropagation2, 
                    bCollisionSuccess);
            }
        }
        else
        {
            bPropagate = true;
        }

        if (bPropagate)
        {
            return TestCollisionsForRecord1((NiNode*)pkObj2, fDeltaTime,
                kRecord0, kRecord1, bCollisionSuccess);
        }
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;  // Didn't need propagation.
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool ShouldPropagationOccur(NiCollisionData::PropagationMode ePropagation,
    bool bCollisionSuccess)
{
    switch(ePropagation)
    {
        case NiCollisionData::PROPAGATE_ALWAYS:
            return true;
        case NiCollisionData::PROPAGATE_ON_SUCCESS:
            if ( bCollisionSuccess )
                return true;
            break;
        case NiCollisionData::PROPAGATE_ON_FAILURE:
            if ( !bCollisionSuccess )
                return true;
            break;
    }

    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int FindCollisionsForRecord0(NiNode* pkNode, float fDeltaTime,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1)
{
    unsigned int uiTotalCnt = pkNode->GetArrayCount();

    // Propagate to children.
    for (unsigned int uiCnt = 0; uiCnt < uiTotalCnt; uiCnt++)
    {
        NiAVObject* pkChild = pkNode->GetAt(uiCnt);

        if (pkChild == NULL)
            continue;

        NiCollisionGroup::Record kNewRecord0(kRecord0.GetRoot(),
            pkChild, kRecord0.GetMaxDepth(), kRecord0.GetBinSize());

        if (FindCollisions(fDeltaTime, kNewRecord0, kRecord1) ==
            NiCollisionGroup::TERMINATE_COLLISIONS)
        {
            return NiCollisionGroup::TERMINATE_COLLISIONS;
        }
    }
    return NiCollisionGroup::CONTINUE_COLLISIONS;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int FindCollisionsForRecord1(NiNode* pkNode, float fDeltaTime,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1)
{
    unsigned int uiTotalCnt = pkNode->GetArrayCount();

    // Propagate to children.
    for (unsigned int uiCnt = 0; uiCnt < uiTotalCnt; uiCnt++)
    {
        NiAVObject* pkChild = pkNode->GetAt(uiCnt);

        if (pkChild == NULL)
            continue;

        NiCollisionGroup::Record kNewRecord1(kRecord1.GetRoot(),
            pkChild, kRecord1.GetMaxDepth(), kRecord1.GetBinSize());

        if (FindCollisions(fDeltaTime, kRecord0, kNewRecord1) ==
            NiCollisionGroup::TERMINATE_COLLISIONS)
        {
            return NiCollisionGroup::TERMINATE_COLLISIONS;
        }
    }
    return NiCollisionGroup::CONTINUE_COLLISIONS;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int PropagateCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
    NiCollisionGroup::Record& kRecord1, bool bCollisionSuccess)
{
    if (!kRecord0.m_bLocked)
    {
        NiAVObject* pkObj1 = kRecord0.GetAVObject();
        NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);

        if (pkCD1)
        {
            // Essentially we never lock down conditionals, but instead pass
            // along to their immediate children.
             if ((pkCD1->GetPropagationMode() == NiCollisionData::
                 PROPAGATE_ON_SUCCESS && bCollisionSuccess) ||
                 (pkCD1->GetPropagationMode() == NiCollisionData::
                 PROPAGATE_ON_FAILURE && !bCollisionSuccess))
             {
                assert(NiIsKindOf(NiNode,pkObj1));

                NiNode* pkNode = (NiNode*)pkObj1;

                unsigned int uiTotalCnt = pkNode->GetArrayCount();

                // Propagate to children.
                for (unsigned int uiCnt = 0; uiCnt < uiTotalCnt; uiCnt++)
                {
                    NiAVObject* pkChild = pkNode->GetAt(uiCnt);

                    if (pkChild == NULL)
                        continue;

                    NiCollisionGroup::Record kNewRecord0(kRecord0.GetRoot(),
                        pkChild, kRecord0.GetMaxDepth(), kRecord0.GetBinSize());

                    if (FindCollisions(fDeltaTime, kNewRecord0, kRecord1) ==
                        NiCollisionGroup::TERMINATE_COLLISIONS)
                    {
                        return NiCollisionGroup::TERMINATE_COLLISIONS;
                    }
                }
                return NiCollisionGroup::CONTINUE_COLLISIONS;
             }
        }

        // Begin the lock down.
        kRecord0.m_bLocked = true;
        if (PropagateCollisions(fDeltaTime, kRecord0, kRecord1,
            bCollisionSuccess) == NiCollisionGroup::TERMINATE_COLLISIONS)
        {
            kRecord0.m_bLocked = false;
            return NiCollisionGroup::TERMINATE_COLLISIONS;
        }
        kRecord0.m_bLocked = false;
    }

    if (!kRecord0.m_bLocked)
    {
        NiAVObject* pkObj1 = kRecord0.GetAVObject();
        if (!NiIsKindOf(NiNode,pkObj1))
            return NiCollisionGroup::CONTINUE_COLLISIONS;
        
        bool bPropagate;

        NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);
 
        if (pkCD1)
        {
            NiCollisionData::PropagationMode ePropagation1 =
                pkCD1->GetPropagationMode();

            if (pkCD1->GetCollisionMode() == NiCollisionData::NOTEST)
            {
                if (ePropagation1 != NiCollisionData::PROPAGATE_ALWAYS)
                {
                    // Short circuit this case because NOTEST without
                    // propagation will not do anything.
                    return NiCollisionGroup::CONTINUE_COLLISIONS;
                }
                else bPropagate = true;
            }
            else
            {
                bPropagate = ShouldPropagationOccur(ePropagation1, 
                   bCollisionSuccess);
            }
        }
        else bPropagate = true;

        if (bPropagate)
            return FindCollisionsForRecord0((NiNode*)pkObj1, fDeltaTime,
                kRecord0, kRecord1);
    }
    else 
    {
        NiAVObject* pkObj2 = kRecord1.GetAVObject();

        bool bPropagate;
 
        NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

        if (pkCD2)
        {
            NiCollisionData::PropagationMode ePropagation2 =
                pkCD2->GetPropagationMode();

            if (!NiIsKindOf(NiNode,pkObj2))
                bPropagate = false;
            else if (pkCD2->GetCollisionMode() == NiCollisionData::NOTEST)
            {
                if (ePropagation2 != NiCollisionData::PROPAGATE_ALWAYS)
                {
                    // Short circuit this case because NOTEST without
                    // propagation will not do anything.
                    return NiCollisionGroup::CONTINUE_COLLISIONS;
                }
                else bPropagate = true;
            }
            else
            {
                bPropagate = ShouldPropagationOccur(ePropagation2, 
                    bCollisionSuccess);
            }
        }
        else bPropagate = true;

        if (bPropagate)
            return FindCollisionsForRecord1((NiNode*)pkObj2, fDeltaTime,
                kRecord0, kRecord1);
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;  // Didn't need propagation.
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int TestHandleCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
    NiCollisionGroup::Record& kRecord1, bool& bCollision)
{
    NiAVObject* pkObj1 = kRecord0.GetAVObject();
    NiAVObject* pkObj2 = kRecord1.GetAVObject();

    NiCollisionData::CollisionTest eCollisionTest
        = NiCollisionData::GetCollisionTestType(pkObj1, pkObj2);

    if (BoundsTestCheck(fDeltaTime, pkObj1, pkObj2, eCollisionTest) == false)
        return NiCollisionGroup::CONTINUE_COLLISIONS;

    switch(eCollisionTest)
    {
        case NiCollisionData::OBB_NIBOUND:
        case NiCollisionData::ABV_NIBOUND:
        case NiCollisionData::NIBOUND_NIBOUND:
            return Test_NIBOUNDvsNIBOUND(
                fDeltaTime, pkObj1, pkObj2, bCollision);

        case NiCollisionData::OBB_OBB:
        {
            bool bResult = Test_OBBvsOBB(fDeltaTime, pkObj1, pkObj2, kRecord0, 
                kRecord1);

            if (bResult)
                bCollision = true;

            return NiCollisionGroup::TERMINATE_COLLISIONS;
        }

        case NiCollisionData::OBB_TRI: 
        {
            bool bResult = Test_OBBvsTRI(fDeltaTime, pkObj1, pkObj2, kRecord0,
                kRecord1);
            
            if (bResult)
                bCollision = true;

            return NiCollisionGroup::TERMINATE_COLLISIONS;
        }

        case NiCollisionData::OBB_ABV:
            return Test_OBBvsABV(fDeltaTime, pkObj1, pkObj2, kRecord0,
                kRecord1, bCollision);

        case NiCollisionData::TRI_TRI:
            return Test_TRIvsTRI(fDeltaTime, pkObj1, pkObj2,bCollision);
        
        case NiCollisionData::TRI_ABV:      
        case NiCollisionData::TRI_NIBOUND:
            return Test_TRIvsABV(fDeltaTime, pkObj1, pkObj2, bCollision);
        
        case NiCollisionData::ABV_ABV:
            return Test_ABVvsABV(fDeltaTime, pkObj1, pkObj2, bCollision);
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int HandleCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
    NiCollisionGroup::Record& kRecord1, NiCollisionGroup::Intersect& kIntr,
    bool& bCollision)
{
    bCollision = false;

    NiAVObject* pkObj1 = kRecord0.GetAVObject();
    NiAVObject* pkObj2 = kRecord1.GetAVObject();

    kIntr.pkRoot0 = kRecord0.GetRoot();
    kIntr.pkObj0 = kRecord0.GetAVObject();
    kIntr.pkRoot1 = kRecord1.GetRoot();
    kIntr.pkObj1 = kRecord1.GetAVObject();

    NiCollisionData::CollisionTest eCollisionTest =
        NiCollisionData::GetCollisionTestType(pkObj1, pkObj2);

    if (BoundsTestCheck(fDeltaTime, pkObj1, pkObj2, eCollisionTest) == false)
        return NiCollisionGroup::CONTINUE_COLLISIONS;

    switch(eCollisionTest)
    {
        case NiCollisionData::OBB_NIBOUND:
        case NiCollisionData::ABV_NIBOUND:
        case NiCollisionData::NIBOUND_NIBOUND:
            return Find_NIBOUNDvsNIBOUND(fDeltaTime, pkObj1, pkObj2, 
                true, kIntr, bCollision);

        case NiCollisionData::OBB_OBB:
            return Find_OBBvsOBB(fDeltaTime, pkObj1, pkObj2, kRecord0, 
                kRecord1, bCollision);

        case NiCollisionData::OBB_TRI: 
            return Find_OBBvsTRI(fDeltaTime, pkObj1, pkObj2, kRecord0, 
                kRecord1, bCollision);

        case NiCollisionData::OBB_ABV:
            return Find_OBBvsABV(fDeltaTime, pkObj1, pkObj2, kRecord0,
                kRecord1, true, kIntr, bCollision);

        case NiCollisionData::TRI_TRI:
            return Find_TRIvsTRI(fDeltaTime, pkObj1, pkObj2, true, kIntr, 
                bCollision);
        
        case NiCollisionData::TRI_ABV:      
        case NiCollisionData::TRI_NIBOUND:
            return Find_TRIvsABV(fDeltaTime, pkObj1, pkObj2, true, kIntr,
                bCollision);
        
        case NiCollisionData::ABV_ABV:
            return Find_ABVvsABV(fDeltaTime, pkObj1, pkObj2, true,
                kIntr, bCollision);
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int FindCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
    NiCollisionGroup::Record& kRecord1)
{
    NiAVObject* pkObj1 = kRecord0.GetAVObject();
    NiAVObject* pkObj2 = kRecord1.GetAVObject();

    // Look for collision data.
    NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

    // In cases were there is no collision data, attempt to go deeper into the
    // scene graph to find it.  This approach is to support not requiring
    // collision data at every node.
    if (pkCD1 == NULL || pkCD2 == NULL)
        return FindCollisionDataAndCollisions(fDeltaTime, kRecord0, kRecord1);

    NiCollisionData::CollisionMode eCollisionMode1 = 
        pkCD1->GetCollisionMode();
    NiCollisionData::CollisionMode eCollisionMode2 = 
        pkCD2->GetCollisionMode();

    bool bCollision = false;

    // NOTEST cases go directly to propagation handling, and only NOTEST with
    // PROPAGATE_ALWAYS will result in possible collisions.
    if (eCollisionMode1 != NiCollisionData::NOTEST &&
        eCollisionMode2 != NiCollisionData::NOTEST)
    {
        NiCollisionGroup::Intersect kIntr;

        kIntr.fTime = 0.0f;    // Initialize.

        if (HandleCollisions(fDeltaTime, kRecord0, kRecord1, kIntr,
            bCollision) == NiCollisionGroup::TERMINATE_COLLISIONS)
        {
            return NiCollisionGroup::TERMINATE_COLLISIONS;
        }    
    }
    else
    {
        if (eCollisionMode1 == NiCollisionData::NOTEST ||
            eCollisionMode2 == NiCollisionData::NOTEST)
            bCollision = true;
    }

    return PropagateCollisions(fDeltaTime, kRecord0, kRecord1, bCollision);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CreateOBB(NiAVObject* pkRoot, int iBinSize)
{
    if (!pkRoot)
        return;

    if (NiIsKindOf(NiNode, pkRoot))
    {
        NiNode* pkNode = (NiNode*)pkRoot;
        const unsigned int uiSize = pkNode->GetArrayCount();

        for (unsigned int i = 0; i < uiSize; i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);

            if (pkChild)
                CreateOBB(pkChild, iBinSize);
        }
    }
    else if (NiIsKindOf(NiTriBasedGeom, pkRoot))
    {
        NiCollisionData* pkData = NiGetCollisionData(pkRoot);

        if (!pkData)
        {
            pkData = new NiCollisionData(pkRoot);
            assert(pkData);
        }

        pkData->CreateOBB(iBinSize);
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int Find_NIBOUNDvsNIBOUND(float fDeltaTime, NiAVObject* pkObj1,
    NiAVObject* pkObj2, bool bCalcNormals, NiCollisionGroup::Intersect& kIntr,
    bool& bCollision)
{
    NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

   // Bounding volume will be converted to a sphereABV if possible.
    bool bResult = NiCollisionUtils::BoundingVolumeFindIntersect(fDeltaTime, 
        pkObj1, pkObj2, kIntr.fTime, kIntr.kPoint, bCalcNormals,
        kIntr.kNormal0, kIntr.kNormal1);

    if (bResult)
    {
        bCollision = true;

        // The rule of callbacks:  Since each object has its own callback, the
        // rule is that an object's callback is called only if the other
        // object's propagation flag is NEVER are ALWAYS.  I.e., it is not
        // conditional.
        return pkCD1->FindCollisionProcessing(kIntr,
            pkCD1->GetPropagationMode(), pkCD2->GetPropagationMode()); 
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int Find_OBBvsOBB(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
    bool& bCollision)
{
    NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

    if (pkCD1->GetWorldVertices() == NULL)
        pkCD1->CreateWorldVertices();

    if (pkCD2->GetWorldVertices() == NULL)
        pkCD2->CreateWorldVertices();

    pkCD1->UpdateWorldVertices();
    pkCD2->UpdateWorldVertices();

    // Create OBB trees just in time.
    pkCD1->CreateOBB(kRecord0.GetBinSize());
    pkCD2->CreateOBB(kRecord1.GetBinSize());         

    return (pkCD1->FindOBBCollisions(fDeltaTime, pkCD2, kRecord0.GetRoot(),
        kRecord1.GetRoot(), kRecord0.GetAVObject(), kRecord1.GetAVObject(), 
        kRecord0.GetMaxDepth(), kRecord1.GetMaxDepth(), bCollision));
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int Find_OBBvsTRI(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
    bool& bCollision)
{
    NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

    if (pkCD1->GetWorldVertices() == NULL)
        pkCD1->CreateWorldVertices();

    if (pkCD2->GetWorldVertices() == NULL)
        pkCD2->CreateWorldVertices();

    pkCD1->UpdateWorldVertices();
    pkCD2->UpdateWorldVertices();

    // Create OBB trees just in time.
    pkCD1->CreateOBB(kRecord0.GetBinSize());
    pkCD2->CreateOBB(kRecord1.GetBinSize());         

    return (pkCD1->FindOBBCollisions(fDeltaTime, pkCD2, kRecord0.GetRoot(),
        kRecord1.GetRoot(), kRecord0.GetAVObject(), kRecord1.GetAVObject(), 
        kRecord0.GetMaxDepth(), kRecord1.GetMaxDepth(), bCollision));
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int Find_OBBvsABV(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
    bool bNormals, NiCollisionGroup::Intersect& kIntr, bool &bCollision)
{
    NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

    if (pkCD1->GetWorldVertices() && pkCD2->GetWorldVertices())
    {
        pkCD1->UpdateWorldVertices();
        pkCD2->UpdateWorldVertices();

        // Create OBB trees just in time.
        pkCD1->CreateOBB(kRecord0.GetBinSize());
        pkCD2->CreateOBB(kRecord1.GetBinSize());         

        return (pkCD1->FindOBBCollisions(fDeltaTime, pkCD2,
            kRecord0.GetRoot(), kRecord1.GetRoot(), kRecord0.GetAVObject(),
            kRecord1.GetAVObject(), kRecord0.GetMaxDepth(),
            kRecord1.GetMaxDepth(), bCollision));
    }

    return NiCollisionUtils::TriToBndVolFindIntersect(fDeltaTime, pkObj1,
        pkObj2, true, kIntr, bCollision);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int Find_TRIvsTRI(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    bool bNormals, NiCollisionGroup::Intersect& kIntr, bool& bCollision)
{
    NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

    if (pkCD1->GetWorldVertices() == NULL)
    {
        pkCD1->CreateWorldVertices();
    }

    if (pkCD2->GetWorldVertices() == NULL)
    {
        pkCD2->CreateWorldVertices();
    }

    pkCD1->UpdateWorldVertices();
    pkCD2->UpdateWorldVertices();

    return NiCollisionUtils::TriTriFindIntersect(fDeltaTime, pkObj1, pkObj2,
        true, kIntr, bCollision);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int Find_ABVvsABV(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    bool bCalcNormals, NiCollisionGroup::Intersect& kIntr, bool& bCollision)
{
    NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

    bool bResult = NiCollisionUtils::BoundingVolumeFindIntersect(fDeltaTime, 
        pkObj1, pkObj2, kIntr.fTime, kIntr.kPoint, bCalcNormals,
        kIntr.kNormal0, kIntr.kNormal1);

    if (bResult)
    {
        bCollision = true;

        // The rule of callbacks:  Since each object has its own callback, the
        // rule is that an object's callback is called only if the other
        // object's propagation flag is NEVER are ALWAYS.  I.e., it is not
        // conditional.
        return pkCD1->FindCollisionProcessing(kIntr,
            pkCD1->GetPropagationMode(), pkCD2->GetPropagationMode()); 
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int Find_TRIvsABV(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    bool bCalcNormals, NiCollisionGroup::Intersect& kIntr, bool &bCollision)
{
    // Because we may want to exit on the first triangle collision detected, 
    // we enable this function to do callbacks
    return NiCollisionUtils::TriToBndVolFindIntersect(fDeltaTime, pkObj1,
        pkObj2, true, kIntr, bCollision);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int Test_NIBOUNDvsNIBOUND(float fDeltaTime, NiAVObject* pkObj1,
    NiAVObject* pkObj2, bool& bCollision)
{
   // Bounding volume will be converted to a SphereABV if possible.
   bool bResult = NiCollisionUtils::BoundingVolumeTestIntersect(fDeltaTime,
       pkObj1, pkObj2); 

    if (bResult)
    {
        bCollision = true;

        NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);
        NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

        assert(pkCD1);
        assert(pkCD2);

        NiCollisionData::PropagationMode ePropagationMode1
            = pkCD1->GetPropagationMode();
        NiCollisionData::PropagationMode ePropagationMode2
            = pkCD2->GetPropagationMode();

        if (pkCD1->TestCollisionProcessing(ePropagationMode1,
            ePropagationMode2) == NiCollisionGroup::TERMINATE_COLLISIONS)
        {
            return NiCollisionGroup::TERMINATE_COLLISIONS;
        }
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool Test_OBBvsOBB(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, 
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1)
{
    NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

    if (pkCD1->GetWorldVertices() == NULL)
        pkCD1->CreateWorldVertices();

    if (pkCD2->GetWorldVertices() == NULL)
        pkCD2->CreateWorldVertices();

    pkCD1->UpdateWorldVertices();
    pkCD2->UpdateWorldVertices();

    // Create OBB trees just in time.
    pkCD1->CreateOBB(kRecord0.GetBinSize());
    pkCD2->CreateOBB(kRecord1.GetBinSize());         

    return (pkCD1->TestOBBCollisions(fDeltaTime, pkCD2,
        kRecord0.GetAVObject(), kRecord1.GetAVObject(),
        kRecord0.GetMaxDepth(), kRecord1.GetMaxDepth()));
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool Test_OBBvsTRI(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, 
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1)
{
    NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

    if (pkCD1->GetWorldVertices() == NULL)
        pkCD1->CreateWorldVertices();

    if (pkCD2->GetWorldVertices() == NULL)
        pkCD2->CreateWorldVertices();

    pkCD1->UpdateWorldVertices();
    pkCD2->UpdateWorldVertices();

    pkCD1->CreateOBB(kRecord0.GetBinSize()); // Create OBB trees just in time.
    pkCD2->CreateOBB(kRecord1.GetBinSize());         

    return (pkCD1->TestOBBCollisions(fDeltaTime, pkCD2, 
        kRecord0.GetAVObject(), kRecord1.GetAVObject(), 
        kRecord0.GetMaxDepth(), kRecord1.GetMaxDepth()));
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int Test_OBBvsABV(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
    bool& bCollision)
{
    NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

    if (pkCD1->GetWorldVertices() && pkCD2->GetWorldVertices())
    {
        pkCD1->UpdateWorldVertices();
        pkCD2->UpdateWorldVertices();

        // Create OBB trees just in time.
        pkCD1->CreateOBB(kRecord0.GetBinSize());
        pkCD2->CreateOBB(kRecord1.GetBinSize());         

        return (pkCD1->TestOBBCollisions(fDeltaTime, pkCD2, 
            kRecord0.GetAVObject(), kRecord1.GetAVObject(), 
            kRecord0.GetMaxDepth(), kRecord1.GetMaxDepth()));
    }

    return NiCollisionUtils::TriToBndVolTestIntersect(fDeltaTime, pkObj1,
        pkObj2, bCollision); 
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int Test_TRIvsTRI(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    bool& bCollision)
{
    NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

    if (pkCD1->GetWorldVertices() == NULL)
    {
        pkCD1->CreateWorldVertices();
    }

    if (pkCD2->GetWorldVertices() == NULL)
    {
        pkCD2->CreateWorldVertices();
    }

    pkCD1->UpdateWorldVertices();
    pkCD2->UpdateWorldVertices();

    return NiCollisionUtils::TriTriTestIntersect(fDeltaTime, pkObj1, pkObj2,
        bCollision);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int Test_TRIvsABV(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    bool &bCollision)
{
    return NiCollisionUtils::TriToBndVolTestIntersect(fDeltaTime, pkObj1,
        pkObj2, bCollision);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int Test_ABVvsABV(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    bool& bCollision)                   
{
    bool bResult = NiCollisionUtils::BoundingVolumeTestIntersect(fDeltaTime,
        pkObj1, pkObj2);    

    if (bResult)
    {
        bCollision = true;

        NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);
        NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

        assert(pkCD1);
        assert(pkCD2);

        NiCollisionData::PropagationMode ePropagationMode1
            = pkCD1->GetPropagationMode();
        NiCollisionData::PropagationMode ePropagationMode2 
            = pkCD2->GetPropagationMode();

        if (pkCD1->TestCollisionProcessing(ePropagationMode1,
            ePropagationMode2) == NiCollisionGroup::TERMINATE_COLLISIONS)
        {
            return NiCollisionGroup::TERMINATE_COLLISIONS;
        }
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}
}

// Single strip pick: walks the strip's triangles in model space, skipping degenerates, and fills a pick record per hit. Without CPU-side vertices the geometry's vertex buffer
// is locked and read through its streams, also for the returned texture coordinate, normal and color.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0095A380 XB1.2.1 0x82888888 PC1.2 0x006BB4C0 PC1.1 0x006A27D0 PC1.0 0x006A2640 XB1.0 ?.
bool NiCollisionTraversals::FindIntersectionsOneStripFastPath(const NiPoint3& kOrigin, const NiPoint3& kDir, NiPick& kPick,
    NiTriStrips* pkTBG)
{
    const NiTransform& kWorld = pkTBG->GetWorldTransform();
    NiPoint3 kDiff = kOrigin - kWorld.m_Translate;
    float fInvWorldScale = 1.0f / kWorld.m_fScale;
    NiPoint3 kModelOrigin = (kDiff * kWorld.m_Rotate) * fInvWorldScale;
    NiPoint3 kModelDir = (kDir * kWorld.m_Rotate) * fInvWorldScale;

    bool bFound = false;
    UInt16 usTris = pkTBG->GetActiveTriangleCount();
    NiTriStripsData* pkModelData = (NiTriStripsData*)pkTBG->GetModelData();
    NiGeometryDataIteratorNiPoint3 VertexIterator(0, 0, 0, false);
    NiPoint3* pkVertex = pkModelData->GetVertices();
    bool bLocked = false;
    if (!pkVertex && pkModelData->GetAdditionalGeometryData() && pkModelData->GetAdditionalGeometryData()->GetVBReady())
    {
        bLocked = pkModelData->LockPackedVertexData(true);
        pkModelData->GetVerticesIterator(VertexIterator);
    }
    const UInt16* pusStripLists = pkModelData->GetStripLists();

    NiPoint3 kVert0, kVert1, kVert2;
    for (UInt16 i = 0; i < usTris; i++)
    {
        UInt16 i0, i1, i2;
        if (i & 1)
        {
            i0 = pusStripLists[i + 1];
            i1 = pusStripLists[i];
        }
        else
        {
            i0 = pusStripLists[i];
            i1 = pusStripLists[i + 1];
        }
        i2 = pusStripLists[i + 2];
        if (i0 == i1 || i1 == i2)
        {
            continue;
        }
        if (!pkVertex)
        {
            VertexIterator.Get(i0, kVert0);
            VertexIterator.Get(i1, kVert1);
            VertexIterator.Get(i2, kVert2);
        }
        else
        {
            kVert0 = pkVertex[i0];
            kVert1 = pkVertex[i1];
            kVert2 = pkVertex[i2];
        }

        NiPoint3 kIntersect;
        float fLineParam, fTriParam1, fTriParam2;
        if (!NiCollisionUtils::IntersectTriangle(kModelOrigin, kModelDir, kVert0, kVert1, kVert2, kPick.GetFrontOnly(), kIntersect, fLineParam,
            fTriParam1, fTriParam2))
        {
            continue;
        }
        bFound = true;

        NiPick::Record* pkRecord = new NiPick::Record(pkTBG);
        if (kPick.GetCoordinateType() == NiPick::WORLD_COORDINATES)
        {
            kIntersect = kWorld.m_fScale * (kWorld.m_Rotate * kIntersect) + kWorld.m_Translate;
        }
        pkRecord->SetIntersection(kIntersect);
        pkRecord->SetDistance(fLineParam * kWorld.m_fScale);
        pkRecord->SetTriangleIndex(i);
        pkRecord->SetVertexIndices(i0, i1, i2);
        float fTriParam0 = 1.0f - (fTriParam1 + fTriParam2);

        if (kPick.GetReturnTexture())
        {
            NiGeometryDataIteratorNiPoint2 TextureIterator(0, 0, 0, false);
            pkModelData->GetTextureSetIterator(0, TextureIterator);
            if (TextureIterator.m_pvCurrentPosition)
            {
                NiPoint2 kT0;
                TextureIterator.Get(i0, kT0);
                NiPoint2 kT1;
                TextureIterator.Get(i1, kT1);
                NiPoint2 kT2;
                TextureIterator.Get(i2, kT2);
                pkRecord->SetTexture(fTriParam0 * kT0 + fTriParam1 * kT1 + fTriParam2 * kT2);
            }
            else if (pkTBG->GetModelData()->GetTextures())
            {
                NiPoint2* pkTexture = pkTBG->GetModelData()->GetTextures();
                pkRecord->SetTexture(fTriParam0 * pkTexture[i0] + fTriParam1 * pkTexture[i1] + fTriParam2 * pkTexture[i2]);
            }
            else
            {
                pkRecord->SetTexture(NiPoint2::ZERO);
            }
        }
        else
        {
            pkRecord->SetTexture(NiPoint2::ZERO);
        }

        if (kPick.GetReturnNormal())
        {
            NiPoint3 kNormal;
            NiGeometryDataIteratorNiPoint3 NormalIterator(0, 0, 0, false);
            pkModelData->GetNormalsIterator(NormalIterator);
            if (NormalIterator.m_pvCurrentPosition)
            {
                NiPoint3 n0;
                NormalIterator.Get(i0, n0);
                NiPoint3 n1;
                NormalIterator.Get(i1, n1);
                NiPoint3 n2;
                NormalIterator.Get(i2, n2);
                kNormal = fTriParam0 * n0 + fTriParam1 * n1 + fTriParam2 * n2;
            }
            else if (kPick.GetReturnSmoothNormal() && pkTBG->GetModelData()->GetNormals())
            {
                const NiPoint3* pkNormal = pkTBG->GetModelData()->GetNormals();
                kNormal = (fTriParam0 * pkNormal[i0]) + (fTriParam1 * pkNormal[i1]) + (fTriParam2 * pkNormal[i2]);
            }
            else
            {
                NiPoint3 kE0;
                kE0 = kVert1 - kVert0;
                NiPoint3 kE1;
                kE1 = kVert2 - kVert0;
                kNormal = kE0.Cross(kE1);
            }
            kNormal.Unitize();
            if (kPick.GetCoordinateType() == NiPick::WORLD_COORDINATES)
            {
                kNormal = kWorld.m_Rotate * kNormal;
            }
            pkRecord->SetNormal(kNormal);
        }
        else
        {
            pkRecord->SetNormal(NiPoint3::ZERO);
        }

        if (kPick.GetReturnColor())
        {
            NiGeometryDataIteratorNiColorA ColorIterator(0, 0, 0, false);
            pkModelData->GetColorsIterator(ColorIterator);
            if (ColorIterator.m_pvCurrentPosition)
            {
                NiColorA c0, c1, c2;
                ColorIterator.Get(i0, c0);
                ColorIterator.Get(i1, c1);
                ColorIterator.Get(i2, c2);
                pkRecord->SetColor(fTriParam0 * c0 + fTriParam1 * c1 + fTriParam2 * c2);
            }
            else if (pkModelData->GetColors())
            {
                const NiColorA* pkColor = pkModelData->GetColors();
                NiColorA kColor = fTriParam0 * pkColor[i0] + fTriParam1 * pkColor[i1] + fTriParam2 * pkColor[i2];
                pkRecord->SetColor(kColor);
            }
            else
            {
                pkRecord->SetColor(NiColorA::WHITE);
            }
        }
        else
        {
            pkRecord->SetColor(NiColorA::WHITE);
        }

        kPick.m_pLastAddedRecord = pkRecord;
        kPick.GetResults().AddFirstEmpty(pkRecord);

        if (kPick.GetPickType() == NiPick::FIND_FIRST && kPick.GetSortType() == NiPick::NO_SORT)
        {
            if (bLocked)
            {
                pkModelData->UnlockPackedVertexData();
            }
            return true;
        }
    }
    if (bLocked)
    {
        pkModelData->UnlockPackedVertexData();
    }
    return bFound;
}
