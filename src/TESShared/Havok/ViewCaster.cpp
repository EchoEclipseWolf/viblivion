// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/ViewCaster.cpp).
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include <hkdynamics/phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkvisualize/type/hkColor.h>
#include "TESShared/Havok/ViewCaster.h"
#include "Types.h"
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include "TESShared/TESObjectREFR.h"
#include <hkcollide/castutil/hkLinearCastInput.h>
#include "BSHavok/bhkShapePhantom.h"
#include "TESShared/TESLight.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "TESShared/GlobalFunc.h"
#include "TESShared/Havok/TESWaterListener.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009E4300 XB1.2.1 0x829E5EC8 PC1.2 0x009E4020 PC1.1 0x009B2CE0 PC1.0 0x009A51C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C5E0 XB1.2.1 0x82A19AD0 PC1.2 0x00A1C300 PC1.1 0x009F24D0 PC1.0 0x009E0E50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11908 XB1.2.1 ? PC1.2 0x00B11908 PC1.1 0x00AF5124 PC1.0 0x00ADC40C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseFuzzyPicking("bUseFuzzyPicking:Interface", true);
// INIT PC1.2.1 0x009E4360 XB1.2.1 0x829E5F08 PC1.2 0x009E4080 PC1.1 0x009B2D00 PC1.0 0x009A51E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C610 XB1.2.1 0x82A19AE0 PC1.2 0x00A1C330 PC1.1 0x009F24E0 PC1.0 0x009E0E60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11910 XB1.2.1 ? PC1.2 0x00B11910 PC1.1 0x00AF512C PC1.0 0x00ADC414 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iMaxViewCasterPicksFuzzy("iMaxViewCasterPicksFuzzy:Interface", 5);
// INIT PC1.2.1 0x009E43C0 XB1.2.1 0x829E5F48 PC1.2 0x009E40E0 PC1.1 0x009B2D20 PC1.0 0x009A5200 XB1.0 ?.
// DEST PC1.2.1 0x00A1C640 XB1.2.1 0x82A19AF0 PC1.2 0x00A1C360 PC1.1 0x009F24F0 PC1.0 0x009E0E70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11918 XB1.2.1 ? PC1.2 0x00B11918 PC1.1 0x00AF5104 PC1.0 0x00ADC3EC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iMaxViewCasterPicksHavok("iMaxViewCasterPicksHavok:Interface", 10);
// INIT PC1.2.1 0x009E4420 XB1.2.1 0x829E5F88 PC1.2 0x009E4140 PC1.1 0x009B2D40 PC1.0 0x009A5220 XB1.0 ?.
// DEST PC1.2.1 0x00A1C670 XB1.2.1 0x82A19B00 PC1.2 0x00A1C390 PC1.1 0x009F2500 PC1.0 0x009E0E80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11920 XB1.2.1 ? PC1.2 0x00B11920 PC1.1 0x00AF510C PC1.0 0x00ADC3F4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iMaxViewCasterPicksGamebryo("iMaxViewCasterPicksGamebryo:Interface", 10);

// GLOBAL PC1.2.1 0x00B365A8 XB1.2.1 ? PC1.2 0x00B365A8 PC1.1 0x00AF50D8 PC1.0 0x00ADC3C0 XB1.0 ?. Name src: OR PDB
bhkRigidBody* ViewCaster::pFuzzyBody;

// FUNCTION PC1.2.1 0x00538B20 XB1.2.1 ? PC1.2 0x00538B30 PC1.1 0x0052D3D0 PC1.0 0x0052D940 XB1.0 ?.
ViewCaster::ViewCaster()
{
    spShapePhantom = 0;
    bInit = false;
    iGroup = 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00538A90 XB1.2.1 ? PC1.2 0x00538A80 PC1.1 0x0052D4A0 PC1.0 0x0052DA10 XB1.0 ?.
void ViewCaster::SetShapeGroup(UInt32 aiGroup)
{
    bhkWorldObject* pObject = (bhkWorldObject*)(bhkSimpleShapePhantom*)spShapePhantom;
    hkWorldObject* pHk = pObject ? (hkWorldObject*)pObject->phkObject : 0;
    hkCollidable* pCollidable = pHk ? pHk->getCollidable() : 0;
    UInt32 uiFilter = pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
    iGroup = aiGroup;
    uiFilter = (uiFilter & 0xFFFF) | (aiGroup << 16);
    pHk = pObject ? (hkWorldObject*)pObject->phkObject : 0;
    pCollidable = pHk ? pHk->getCollidable() : 0;
    if (pCollidable)
        pCollidable->setCollisionFilterInfo(uiFilter);
    pObject->UpdateCFilter();
}

// Adds the phantom to a Havok world and gives it its debug display colour.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00538AE0 XB1.2.1 ? PC1.2 0x00538AD0 PC1.1 0x0052D4F0 PC1.0 0x0052DA60 XB1.0 ?.
void ViewCaster::Add(bhkWorld* apWorld)
{
    if (!spShapePhantom)
        return;
    ((bhkWorldObject*)(bhkSimpleShapePhantom*)spShapePhantom)->Add((bhkWorld*)apWorld);
    if (apWorld)
        ((bhkWorld*)apWorld)->SetDebugObjectColor((bhkWorldObject*)(bhkSimpleShapePhantom*)spShapePhantom, hkColor::rgbFromChars(0x58, 0xAD, 0x56, 0x19));
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00538D10 XB1.2.1 0x8228D658 PC1.2 0x00538D60 PC1.1 0x0052D650 PC1.0 0x0052DBE0 XB1.0 ?.
void ViewCaster::Init(float afRadius, UInt32 aiGroup)
{
    bhkSphereShape* pshape = new bhkSphereShape(afRadius, true);
    hkSimpleShapePhantomCinfo csi;
    UInt32 uiFilter = (aiGroup << 16) | 0x1D;
    iGroup = aiGroup;
    csi.m_collisionFilterInfo = uiFilter;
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

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00538910 XB1.2.1 ? PC1.2 F0x00468020 PC1.1 F0x0052D270 PC1.0 F0x0052D7E0 XB1.0 ?.
bool ViewCaster::IsInitialized()
{
    return bInit;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00531F10 XB1.2.1 ? PC1.2 0x00538B10 PC1.1 F0x00526B20 PC1.0 F0x0052DAA0 XB1.0 ?.
bhkWorld* ViewCaster::GetWorld()
{
    bhkWorld* pResult = 0;
    bhkWorldObject* pObject = (bhkWorldObject*)spShapePhantom.m_pObject;
    if (pObject)
    {
        ahkWorld* pWorld = (ahkWorld*)pObject->GethkWorld();
        pResult = pWorld ? (bhkWorld*)pWorld->getUserData() : 0;
    }
    return pResult;
}

// GLOBAL PC1.2.1 0x00B11908 XB1.2.1 ? PC1.2 0x00B11908 PC1.1 0x00AF5124 PC1.0 0x00ADC40C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bUseFuzzyPicking;
// GLOBAL PC1.2.1 0x00B11910 XB1.2.1 ? PC1.2 0x00B11910 PC1.1 0x00AF512C PC1.0 0x00ADC414 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iMaxViewCasterPicksFuzzy;
// GLOBAL PC1.2.1 0x00B11918 XB1.2.1 ? PC1.2 0x00B11918 PC1.1 0x00AF5104 PC1.0 0x00ADC3EC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iMaxViewCasterPicksHavok;
// GLOBAL PC1.2.1 0x00B11920 XB1.2.1 ? PC1.2 0x00B11920 PC1.1 0x00AF510C PC1.0 0x00ADC3F4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iMaxViewCasterPicksGamebryo;


// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00538EC0 XB1.2.1 0x8228D7B0 PC1.2 0x00538F10 PC1.1 0x0052D810 PC1.0 0x0052DDA0 XB1.0 ?.
TESObjectREFR* ViewCaster::FindActivateREFR(const NiPoint3& aOrigin, const NiPoint3& aDirection, float afPickDistance,
    float& afObjectDistance, bool& abIsFuzzy)
{
    TESObjectREFR* pResult = 0;
    pFuzzyBody = 0;
    if (!bInit)
        return 0;
    hkAllCdPointCollector kCollector;
    bhkWorldObject* pObject = (bhkWorldObject*)(bhkSimpleShapePhantom*)spShapePhantom;
    bhkWorld* pw = 0;
    if (pObject)
    {
        ahkWorld* pWorld = (ahkWorld*)pObject->GethkWorld();
        pw = pWorld ? (bhkWorld*)pWorld->getUserData() : 0;
    }
    NiPoint3 kEnd = aOrigin + aDirection * afPickDistance;
    abIsFuzzy = false;
    afObjectDistance = FLT_MAX;
    NiPick activatePick;
    iPickStage = 0xDAD;
    activatePick.SetFrontOnly(false);
    activatePick.SetObserveAppCullFlag(true);
    hkVector4 kFrom;
    kFrom(0) = NI2HK(aOrigin.x);
    kFrom(1) = NI2HK(aOrigin.y);
    kFrom(2) = NI2HK(aOrigin.z);
    hkVector4 kTo;
    kTo(0) = NI2HK(kEnd.x);
    kTo(1) = NI2HK(kEnd.y);
    kTo(2) = NI2HK(kEnd.z);
    bool bHits = false;
    float fBest = FLT_MAX;
    if (spShapePhantom)
    {
        hkLinearCastInput kInput;
        kInput.m_maxExtraPenetration = kInput.m_startPointTolerance = 0.01f;
        InitCustomPick2Collisions();
        kInput.m_to = kTo;
        if (spShapePhantom)
            spShapePhantom->SetPositionAndLinearCast(kFrom, kInput, kCollector, 0);
        if (kCollector.hasHit())
        {
            kCollector.sortHits();
            bHits = true;
        }
    }
    float fNearDist = FLT_MAX;
    float fNearRay = FLT_MAX;
    TESObjectREFR* pBest = 0;
    TESObjectREFR* pNear = 0;
    void* pNearEntity = 0;
    SInt32 iNear = 0;
    SInt32 iRay = 0;
    SInt32 iPick = 0;
    bool bAcceptNear = bUseFuzzyPicking.uValue.b;
    if (bHits)
    {
        TESObjectREFR* pLastPicked = 0;
        TESObjectREFR* pRef = 0;
        hkEntity* pLastEntity = 0;
        for (SInt32 i = 0; i < kCollector.getHits().getSize(); i++)
        {
            iPickStage = 0xDAF;
            hkRootCdPoint rHit = kCollector.getHits()[i];
            hkVector4 kPoint = rHit.m_contact.getPosition();
            hkCollidable* pCollidable = (hkCollidable*)rHit.m_rootCollidableB;
            if (!pCollidable)
                continue;
            iPickStage = 0xDB0;
            NiAVObject* pNode = GetAVObjectForCollidable(pCollidable);
            iPickStage = 0xDB1;
            if (pNode)
                pRef = TESObjectREFR::FindReferenceFor3D(pNode);
            if (!pRef || pRef == (TESObjectREFR*)pPlayer)
                continue;
            hkEntity* pEntity = pCollidable->getType() == hkWorldObject::BROAD_PHASE_ENTITY
                ? (hkEntity*)pCollidable->getOwner() : 0;
            CFilter kFilter(pCollidable->getCollisionFilterInfo());
            bool bCastable = false;
            switch (kFilter.GetLayer())
            {
            case L_STATIC:
                if (pCollidable->getShape() && pCollidable->getShape()->getType() == 0x18)
                    bCastable = true;
                break;
            case L_CLUTTER:
            case L_WEAPON:
            case L_PROJECTILE:
                bCastable = true;
                break;
            }
            if (pEntity && pEntity != pLastEntity && bCastable)
            {
                pLastEntity = pEntity;
                if (iRay < iMaxViewCasterPicksHavok.uValue.i)
                {
                    iRay++;
                    hkShapeRayCastInput kRay;
                    kRay.m_rayShapeCollectionFilter = 0;
                    kRay.m_filterInfo = 0;
                    kRay.m_filterInfo = ((bhkWorldObject*)(bhkSimpleShapePhantom*)spShapePhantom)->GetCollisionFilter().iFilter;
                    hkTransform hkt = ((hkRigidBody*)pEntity)->getTransform();
                    kRay.m_from.setTransformedInversePos(hkt, kFrom);
                    kRay.m_to.setTransformedInversePos(hkt, kTo);
                    hkShapeRayCastOutput kOut;
                    kOut.m_hitFraction = 1.0f;
                    pCollidable->getShape()->castRay(kRay, kOut);
                    if (kOut.hasHit() && kOut.m_hitFraction < fBest)
                    {
                        fBest = kOut.m_hitFraction;
                        pBest = pRef;
                    }
                }
            }
            else if (pLastPicked != pRef)
            {
                iPickStage = 0xDB2;
                if (pRef->Get3D() && iPick < iMaxViewCasterPicksGamebryo.uValue.i)
                {
                    iPick++;
                    PickDistance(&activatePick, const_cast<NiPoint3*>(&aOrigin), const_cast<NiPoint3*>(&aDirection), afPickDistance, pRef->Get3D(), false);
                }
            }
            pLastPicked = pRef;
            switch (kFilter.GetLayer())
            {
            case L_STATIC:
            case L_TERRAIN:
            case L_GROUND:
            case L_PORTAL:
                continue;
            case L_PROJECTILE:
                if (!pEntity)
                    continue;
                break;
            }
            if (!bAcceptNear || !pw)
                continue;
            hkVector4 kRayDir;
            kRayDir.setSub4(kTo, kFrom);
            hkVector4 kOffset;
            kOffset.setSub4(kPoint, kFrom);
            kRayDir.normalize3();
            hkVector4 kProj;
            kProj.setMul4(kRayDir.dot3(kOffset), kRayDir);
            hkVector4 kPerp;
            kPerp.setSub4(kOffset, kProj);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fRayDist = (float)(kPerp.length3() * 6.999040126800537f);
#else
            float fRayDist = (float)(kPerp.length3() * 6.999040126800537);
#endif
            if (!(fRayDist < fNearRay) || iNear >= iMaxViewCasterPicksFuzzy.uValue.i)
                continue;
            if (pNear && pNear == pRef)
            {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                fNearDist = (float)(kOffset.length3() * 6.999040126800537f);
#else
                fNearDist = (float)(kOffset.length3() * 6.999040126800537);
#endif
                fNearRay = fRayDist;
                continue;
            }
            iNear++;
            bhkPickData pd;
            pd.m_filterInfo = ((bhkWorldObject*)(bhkSimpleShapePhantom*)spShapePhantom)->GetCollisionFilter().iFilter;
            pd.m_from = kFrom;
            pd.m_to = kPoint;
            pd.SetLength(hkVector4::getZero());
            hkAllRayHitCollector kRayHits;
            pd.SetAllCollector(&kRayHits);
            pw->PickObject(pd);
            if (kRayHits.getHits().getSize() > 0)
            {
                NiAVObject* pFirst = GetAVObjectForCollidable((hkCollidable*)kRayHits.getHits()[0].m_rootCollidable);
                TESObjectREFR* pHit;
                if (pFirst && (pHit = TESObjectREFR::FindReferenceFor3D(pFirst)) != 0 && pHit == pRef)
                {
                    pNear = pRef;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    fNearDist = (float)(kOffset.length3() * 6.999040126800537f);
#else
                    fNearDist = (float)(kOffset.length3() * 6.999040126800537);
#endif
                    fNearRay = fRayDist;
                    pNearEntity = pEntity ? pEntity->getUserData() : 0;
                }
            }
            else
            {
                pNear = pRef;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                fNearDist = (float)(kOffset.length3() * 6.999040126800537f);
#else
                fNearDist = (float)(kOffset.length3() * 6.999040126800537);
#endif
                fNearRay = fRayDist;
                pNearEntity = pEntity ? pEntity->getUserData() : 0;
            }
        }
    }
    fBest *= afPickDistance;
    if (activatePick.GetResults().GetSize() > 0)
    {
        iPickStage = 0xDB6;
        NiAVObject* pPicked = activatePick.GetResults().GetAt(0)->GetAVObject();
        iPickStage = 0xDB7;
        pResult = TESObjectREFR::FindReferenceFor3D(pPicked);
        iPickStage = 0xDB8;
        afObjectDistance = activatePick.GetResults().GetAt(0)->GetDistance();
        iPickStage = 0xDB9;
        if (fBest < afObjectDistance)
        {
            afObjectDistance = fBest;
            pResult = pBest;
        }
    }
    else if (pBest)
    {
        afObjectDistance = fBest;
        pResult = pBest;
    }
    iPickStage = 0xDBA;
    if (bAcceptNear)
    {
        bool bKeep = false;
        if (pResult && pResult->GetObjectReference())
        {
            switch (pResult->GetObjectReference()->GetFormType())
            {
            case LIGH_ID:
                bKeep = ((TESObjectLIGH*)pResult->GetObjectReference())->GetCanCarry();
                break;
            case STAT_ID:
            case TREE_ID:
                break;
            default:
                bKeep = true;
                break;
            }
        }
        if (!bKeep && pNear && pResult != pNear)
        {
            afObjectDistance = fNearDist;
            abIsFuzzy = true;
            pResult = pNear;
            pFuzzyBody = (bhkRigidBody*)pNearEntity;
        }
    }
    return pResult;
}
