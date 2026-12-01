// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/DecalCaster.cpp).
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkTriSampledHeightFieldBvTreeShape.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "BSHavok/hkBSHeightFieldShape.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkvisualize/type/hkColor.h>
#include <intrin.h>
#include "TESShared/Havok/DecalCaster.h"
#include "TESShared/Havok/CellMopp.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00533C40 XB1.2.1 ? PC1.2 0x00533B00 PC1.1 0x00528720 PC1.0 0x00528C50 XB1.0 ?.
DecalCaster::DecalCaster(float afRadius, UInt32 aiGroup)
{
    Init(afRadius, aiGroup);
}




// Builds a fixed rigid body with a 17 x 17 height field shape for each land quad geometry.

// FUNCTION PC1.2.1 0x00533980 XB1.2.1 ? PC1.2 0x00533840 PC1.1 0x00528450 PC1.0 0x00528980 XB1.0 ?.
DecalCaster::~DecalCaster()
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00533830 XB1.2.1 0x82287FF8 PC1.2 0x005336F0 PC1.1 0x00528350 PC1.0 0x00528880 XB1.0 ?.
UInt32 DecalCaster::Pick(NiPoint3& arFrom, NiPoint3& arTo, float afRadius)
{
    if (afRadius != 0.0f && spShapePhantom)
    {
        hkWorldObject* pHkObject = (hkWorldObject*)this->spShapePhantom->GethkObject();
        hkCollidable* pCollidable = pHkObject ? pHkObject->getCollidable() : 0;
        hkConvexShape* pShape = pCollidable ? (hkConvexShape*)pCollidable->getShape() : 0;
        if (pShape)
            pShape->setRadius(NI2HK(afRadius));
    }
    PointCollector.reset();
    bhkWorldObject* pBody = spShapePhantom;
    if (pBody)
    {
        float fScale = 1.1920929e-07f;
        hkVector4 hkFrom;
        hkLinearCastInput input;
        input.m_maxExtraPenetration = fScale;
        input.m_startPointTolerance = fScale;
        hkFrom(0) = NI2HK(arFrom.x);
        hkFrom(1) = NI2HK(arFrom.y);
        hkFrom(2) = NI2HK(arFrom.z);
        input.m_to(0) = NI2HK(arTo.x);
        input.m_to(1) = NI2HK(arTo.y);
        input.m_to(2) = NI2HK(arTo.z);
        hkShapePhantom* pShapePhantom = (hkShapePhantom*)spShapePhantom->GethkObject();
        if (pShapePhantom)
        {
            pBody->MarkWrite();
            pShapePhantom->setPositionAndLinearCast(hkFrom, input, this->PointCollector, 0);
            pBody->MarkWrite();
        }
    }
    return PointCollector.m_hits.getSize();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005337E0 XB1.2.1 0x82288108 PC1.2 0x005336A0 PC1.1 0x005282A0 PC1.0 0x005287D0 XB1.0 ?.
void DecalCaster::Add(bhkWorld* apWorld)
{
    if (spShapePhantom)
    {
        spShapePhantom->Add(apWorld);
        if (apWorld)
        {
            bhkWorldObject* pAdd = this->spShapePhantom;
            apWorld->SetDebugObjectColor(pAdd, hkColor::rgbFromChars(0xFF, 0x10, 0x10, 0x19));
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00533930 XB1.2.1 ? PC1.2 0x005337F0 PC1.1 0x005282F0 PC1.0 0x00528820 XB1.0 ?.
NiAVObject* DecalCaster::GetAVObject(UInt32 aiIndex)
{
    const hkRootCdPoint& rpoint = GetCollision(aiIndex);
    NiAVObject* pResult = 0;
    if (rpoint.m_rootCollidableB)
    {
        hkWorldObject* pwo = (hkWorldObject*)rpoint.m_rootCollidableB->getOwner();
        bhkNiCollisionObject* pcol = (bhkNiCollisionObject*)bhkNiCollisionObject::Getbhk(pwo);
        if (pcol)
            pResult = pcol->GetTargetObject();
    }
    return pResult;
}


// Creates the phantom of the decal volume and turns off its collision with the layers it ignores.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00533A00 XB1.2.1 0x82287DE8 PC1.2 0x005338C0 PC1.1 0x005284C0 PC1.0 0x005289F0 XB1.0 ?.
void DecalCaster::Init(float afRadius, UInt32 aiGroup)
{
    bhkSphereShape* pshape = new bhkSphereShape(afRadius, true);
    hkSimpleShapePhantomCinfo csi;
    csi.m_collisionFilterInfo = (aiGroup << 16) | 0x1C;
    csi.m_shape = pshape ? static_cast<hkShape*>(pshape->phkObject) : 0;
    bhkVector4* pRotation = &csi.m_transform.Rot.Col0;
    pRotation[0].fY = 0.0f; pRotation[0].fZ = 0.0f; pRotation[0].fW = 0.0f;
    pRotation[1].fX = 0.0f; pRotation[1].fZ = 0.0f; pRotation[1].fW = 0.0f;
    pRotation[2].fX = 0.0f; pRotation[2].fY = 0.0f; pRotation[2].fW = 0.0f;
    pRotation[0].fX = 1.0f;
    pRotation[1].fY = 1.0f;
    pRotation[2].fZ = 1.0f;
    csi.m_transform.Trans.set(0.0f, 0.0f, 0.0f, 0.0f);
    spShapePhantom = new bhkSimpleShapePhantom(&csi);
    SetCollision(L_TRANSPARENT, false);
    SetCollision(L_AVOIDBOX, false);
    SetCollision(L_PROJECTILE, false);
    SetCollision(L_SPELL, false);
    SetCollision(L_BIPED, false);
    SetCollision(L_WATER, false);
    SetCollision(L_PORTAL, false);
    SetCollision(L_CHARCONTROLLER, false);
    SetCollision(L_CAMERA, false);
    SetCollision(L_ITEMPICKER, false);
    SetCollision(L_LOS, false);
    SetCollision(L_CUSTOMPICK1, false);
    SetCollision(L_SPELLEXPLOSION, false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const hkRootCdPoint& DecalCaster::GetCollision(UInt32 auiIndex)
{
    return PointCollector.getHits()[auiIndex];
}
