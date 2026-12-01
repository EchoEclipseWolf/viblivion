// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/HitCaster.cpp).
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkvisualize/type/hkColor.h>
#include "TESShared/Havok/HitCaster.h"


// Args src: OR PDB.
// FUNCTION PC1.2.1 0x005358F0 XB1.2.1 ? PC1.2 0x00535800 PC1.1 0x0052A2E0 PC1.0 0x0052A830 XB1.0 ?.
HitCaster::HitCaster(float afRadius, UInt32 aiGroup)
{
    Init(afRadius, aiGroup);
}

// FUNCTION PC1.2.1 0x00535680 XB1.2.1 ? PC1.2 0x00535590 PC1.1 0x0052A070 PC1.0 0x0052A5C0 XB1.0 ?.
HitCaster::~HitCaster()
{
    spShapePhantom = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00535730 XB1.2.1 0x82289888 PC1.2 0x00535640 PC1.1 0x0052A110 PC1.0 0x0052A660 XB1.0 ?.
void HitCaster::Init(float afRadius, UInt32 aiGroup)
{
    bhkSphereShape* pshape = new bhkSphereShape(afRadius, true);
    hkSimpleShapePhantomCinfo csi;
    UInt32 ifilter = (aiGroup << 16) | 0x1C;
    iGroup = aiGroup;
    csi.m_collisionFilterInfo = ifilter;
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
    bInit = true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00535540 XB1.2.1 0x822899D8 PC1.2 0x00535450 PC1.1 0x00529E80 PC1.0 0x0052A3D0 XB1.0 ?.
bool HitCaster::CastShape(const NiPoint3& aOrigin, const NiPoint3& aDirection, float afPickDistance)
{
    NiPoint3 kEnd = aOrigin + afPickDistance * aDirection;
    SetCustomPickCollisions();
    bhkWorldObject* pObject = spShapePhantom;
    if (pObject)
    {
        hkLinearCastInput input;
        input.m_startPointTolerance = 0.01f;
        input.m_maxExtraPenetration = 0.01f;
        hkVector4 hkFrom;
        hkFrom(0) = NI2HK(aOrigin.x);
        hkFrom(1) = NI2HK(aOrigin.y);
        hkFrom(2) = NI2HK(aOrigin.z);
        input.m_to(0) = NI2HK(kEnd.x);
        input.m_to(1) = NI2HK(kEnd.y);
        input.m_to(2) = NI2HK(kEnd.z);
        PointCollector.reset();
        ((bhkShapePhantom*)(bhkWorldObject*)this->spShapePhantom)->SetPositionAndLinearCast(hkFrom, input, this->PointCollector, 0);
        if (PointCollector.getHits().getSize() > 0)
        {
            PointCollector.sortHits();
            return true;
        }
    }
    else
        PointCollector.reset();
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00535460 XB1.2.1 ? PC1.2 0x00535370 PC1.1 0x00529FA0 PC1.0 0x0052A4F0 XB1.0 ?.
void HitCaster::SetShapeGroup(UInt32 aiGroup)
{
    bhkWorldObject* pObject = spShapePhantom;
    hkWorldObject* pHk = pObject ? (hkWorldObject*)pObject->phkObject : 0;
    hkCollidable* pCollidable = pHk ? pHk->getCollidable() : 0;
    UInt32 ifilter = pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
    iGroup = aiGroup;
    ifilter = (ifilter & 0xFFFF) | (aiGroup << 16);
    pHk = pObject ? (hkWorldObject*)pObject->phkObject : 0;
    pCollidable = pHk ? pHk->getCollidable() : 0;
    if (pCollidable)
        pCollidable->setCollisionFilterInfo(ifilter);
    pObject->UpdateCFilter();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005354C0 XB1.2.1 0x82289B30 PC1.2 0x005353D0 PC1.1 0x0052A000 PC1.0 0x0052A550 XB1.0 ?.
void HitCaster::Add(bhkWorld* apWorld)
{
    if (spShapePhantom)
    {
        spShapePhantom->Add(apWorld);
        if (apWorld)
        {
            bhkWorldObject* pAdd = this->spShapePhantom;
            apWorld->SetDebugObjectColor(pAdd, hkColor::rgbFromChars(0x58, 0xAD, 0x56, 0x0F));
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00535510 XB1.2.1 ? PC1.2 0x00535420 PC1.1 0x0052A050 PC1.0 0x0052A5A0 XB1.0 ?.
bhkWorld* HitCaster::GetWorld()
{
    bhkWorld* pResult = 0;
    bhkWorldObject* pObject = spShapePhantom;
    if (pObject)
    {
        pResult = bhkWorld::Getbhk(pObject->GethkWorld());
    }
    return pResult;
}

// Sets which layers the hit caster's layer (28) collides with.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00535310 XB1.2.1 0x82289BB0 PC1.2 0x00535220 PC1.1 0x00529D30 PC1.0 0x0052A280 XB1.0 ?.
void HitCaster::SetCustomPickCollisions()
{
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_STATIC, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_STAIRS, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_ANIMSTATIC, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_TRANSPARENT, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_CLUTTER, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_WEAPON, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_PROJECTILE, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_SPELL, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_BIPED, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_TREES, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_PROPS, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_WATER, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_TRIGGER, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_TERRAIN, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_TRAP, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_NONCOLLIDABLE, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_CLOUDTRAP, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_GROUND, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_PORTAL, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_CHARCONTROLLER, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_AVOIDBOX, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_CAMERA, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_LOS, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_PATHINGPICK, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_CUSTOMPICK1, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_CUSTOMPICK2, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_SPELLEXPLOSION, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_DROPPINGPICK, false);
}
