// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/TelekinesisEffect.cpp).
#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkWorldObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/bhkTelekinesisListener.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/TelekinesisEffect.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/GlobalFunc.h"

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A7A80 XB1.2.1 0x82465370 PC1.2 0x006A7630 PC1.1 0x0068F420 PC1.0 0x0068F680 XB1.0 ?.
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 0x0068F0D0 XB1.0 ?.
void TelekinesisEffect::Revert(Actor* apActor)
{
    ValueModifierEffect::Revert(apActor);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A7AA0 XB1.2.1 0x82465470 PC1.2 0x006A7650 PC1.1 0x0068F4B0 PC1.0 0x0068F710 XB1.0 ?.
void TelekinesisEffect::Start()
{
    ValueModifierEffect::Start();
    pRef = Interface::GetTelekinesisREFR();
    CreateSpring();
    bFirstUpdate = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A72B0 XB1.2.1 0x82465E20 PC1.2 0x006A6E60 PC1.1 0x0068ED80 PC1.0 0x0068EFD0 XB1.0 ?.
UInt16 TelekinesisEffect::GetSaveSize(Actor* apActor)
{
    UInt16 size = ActiveEffect::GetSaveSize(apActor);
    size += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x40)
        size += 8;
    return size;
}

// GLOBAL PC1.2.1 0x00B38048 XB1.2.1 ? PC1.2 0x00B38048 PC1.1 0x00AF7498 PC1.0 0x00ADE3D8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicTelekinesisThrow;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A74E0 XB1.2.1 0x824653E8 PC1.2 0x006A7090 PC1.1 0x0068EF20 PC1.0 0x0068F180 XB1.0 ?.
ActiveEffect* TelekinesisEffect::Copy()
{
    TelekinesisEffect* presult = new TelekinesisEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A7E70 XB1.2.1 0x82465BF0 PC1.2 0x006A7A20 PC1.1 0x0068F780 PC1.0 0x0068F9E0 XB1.0 ?.
void TelekinesisEffect::Finish()
{
    RemoveSpring();
    g_processManager.FinishMagicShaderHitEffect(pRef, GetEffectSetting()->GetEffectShader());
    ValueModifierEffect::Finish();
}

// Releases the held object; a throw pushes it along the player's facing.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A7830 XB1.2.1 0x82465C40 PC1.2 0x006A73E0 PC1.1 0x0068F230 PC1.0 0x0068F490 XB1.0 ?.
void TelekinesisEffect::RemoveSpring()
{
    bhkMouseSpringAction* pSpring = pPlayer->GetGrabSpring();
    if (!pSpring)
        return;
    hkRigidBody* prb = pSpring->GethkRigidBody();
    pPlayer->DestroyMouseSpring();
    if (!prb)
        return;
    bhkRigidBody* pbody = (bhkRigidBody*)prb->getUserData();
    if (bThrow)
    {
        NiMatrix3 rot;
        NiPoint3 angle = pPlayer->GetData()->Angle;
        rot.FromEulerAnglesZXY(angle.z, angle.x, angle.y);
        float fForce = fMoveVelocity + fMagicTelekinesisThrow.uValue.f;
        NiPoint3 impulseNI;
        impulseNI.x = rot.GetEntry(0, 1) * fForce;
        impulseNI.y = rot.GetEntry(1, 1) * fForce;
        impulseNI.z = rot.GetEntry(2, 1) * fForce;
        hkVector4 impulseHK;
        impulseHK(0) = NI2HK(impulseNI.x);
        impulseHK(1) = NI2HK(impulseNI.y);
        impulseHK(2) = NI2HK(impulseNI.z);
        impulseHK.mul4(pbody->GetMass());
        prb = pbody ? (hkRigidBody*)pbody->GethkObject() : 0;
        prb->activate();
        prb->getRigidMotion()->applyLinearImpulse(impulseHK);
    }
    else
    {
        pbody->SetLinearVelocity(NiPoint3::ZERO);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A79B0 XB1.2.1 0x82465DC8 PC1.2 0x006A7560 PC1.1 0x0068F360 PC1.0 0x0068F5C0 XB1.0 ?.
ActiveEffect* TelekinesisEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new TelekinesisEffect(apCaster, apSpell, apEffect);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A72E0 XB1.2.1 0x82465E70 PC1.2 0x006A6E90 PC1.1 0x0068EDB0 PC1.0 0x0068F000 XB1.0 ?.
void TelekinesisEffect::SaveGame(Actor* apActor)
{
    ActiveEffect::SaveGame(apActor);
    UInt32 irefID = 0;
    if (pRef)
        irefID = ((TESForm*)this->pRef)->GetFormID();
    pSaveLoadGame->SaveNumericID(&irefID, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x40)
    {
        pSaveLoadGame->SaveGameData(&fHoldDistance, 4);
        pSaveLoadGame->SaveGameData(&fMoveVelocity, 4);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A7350 XB1.2.1 0x82465F08 PC1.2 0x006A6F00 PC1.1 0x0068EE20 PC1.0 0x0068F070 XB1.0 ?.
void TelekinesisEffect::LoadGame(Actor* apActor)
{
    ActiveEffect::LoadGame(apActor);
    UInt32 irefID;
    pSaveLoadGame->LoadNumericID(&irefID, 4);
    pRef = (TESObjectREFR*)(uintptr_t)irefID;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x40)
    {
        pSaveLoadGame->LoadGameData(&fHoldDistance, 4);
        pSaveLoadGame->LoadGameData(&fMoveVelocity, 4);
    }
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x006A73B0 XB1.2.1 0x824652F0 PC1.2 0x006A6F60 PC1.1 0x0068EE80 PC1.0 0x0068F0E0 XB1.0 ?.
TelekinesisEffect::TelekinesisEffect(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
    : ValueModifierEffect(apCaster, apSpell, apEffect)
{
    spSpring = 0;
    fHoldDistance = 0.0f;
    fMoveVelocity = 0.0f;
    pRef = 0;
    bThrow = 0;
    bFirstUpdate = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A7A30 XB1.2.1 0x82465FE0 PC1.2 0x006A75E0 PC1.1 0x0068F3D0 PC1.0 0x0068F630 XB1.0 ?.
void TelekinesisEffect::FinishInitLoadGame(Actor* apActor)
{
    ValueModifierEffect::FinishInitLoadGame(apActor);
    UInt32 irefID = (UInt32)(uintptr_t)pRef;
    if (irefID)
        this->pRef = (TESObjectREFR*)dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(irefID));
    if (this->pRef)
        CreateSpring();
    bFirstUpdate = 1;
}

// GLOBAL PC1.2.1 0x00B37DB8 XB1.2.1 0x82A72D84 PC1.2 0x00B37DB8 PC1.1 0x00AF7400 PC1.0 0x00ADE338 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;
// GLOBAL PC1.2.1 0x00B38028 XB1.2.1 ? PC1.2 0x00B38028 PC1.1 0x00AF7648 PC1.0 0x00ADE720 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicTelekinesisMoveBase;
// GLOBAL PC1.2.1 0x00B38030 XB1.2.1 ? PC1.2 0x00B38030 PC1.1 0x00AF7488 PC1.0 0x00ADE578 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicTelekinesisMoveAccelerate;
// GLOBAL PC1.2.1 0x00B38038 XB1.2.1 ? PC1.2 0x00B38038 PC1.1 0x00AF7634 PC1.0 0x00ADE6F8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicTelekinesisMoveMax;
// GLOBAL PC1.2.1 0x00B38040 XB1.2.1 ? PC1.2 0x00B38040 PC1.1 0x00AF7264 PC1.0 0x00ADE360 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicTelekinesisDistanceMin;
// GLOBAL PC1.2.1 0x00B38098 XB1.2.1 ? PC1.2 0x00B38098 PC1.1 0x00AF7378 PC1.0 0x00ADE738 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicTelekinesiDistanceMult;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bhkWorld* TelekinesisEffect_GetWorld(TESObjectCELL* cell)
{
    if (cell->GetInterior())
        return (bhkWorld*)cell->GetExtraDataList()->GetBHKWorld();
    return TESObjectCELL::ExteriorWorld();
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006A7AC0 XB1.2.1 0x82465870 PC1.2 0x006A7670 PC1.1 0x0068F4D0 PC1.0 0x0068F730 XB1.0 ?.
void TelekinesisEffect::Update(float afSecondsElapsed)
{
    ValueModifierEffect::Update(afSecondsElapsed);
    bhkMouseSpringAction* grabSpring = pPlayer->GetGrabSpring();
    hkRigidBody* grabbed = grabSpring->GethkRigidBody();
    if (!grabbed || !grabbed->getUserData())
    {
        Dispel(false);
        return;
    }
    bhkWorld* casterWorld;
    casterWorld = pCaster && ((TESObjectREFR*)pPlayer->GetGrabObject())->GetParentCell() ? TelekinesisEffect_GetWorld(((TESObjectREFR*)pCaster->GetCasterStatsObject())->GetParentCell()) : 0;
    bhkWorld* targetWorld;
    TESObjectREFR* grabRef = (TESObjectREFR*)pPlayer->GetGrabObject();
    if (grabRef && grabRef->GetParentCell())
        targetWorld = TelekinesisEffect_GetWorld(((TESObjectREFR*)pPlayer->GetGrabObject())->GetParentCell());
    else
        targetWorld = 0;
    if (!grabSpring || (TESForm*)pRef != pPlayer->GetGrabObject() || pPlayer->GetGrabType() != PlayerCharacter::GRAB_TELEKINESIS || casterWorld != targetWorld)
    {
        Dispel(false);
        return;
    }
    if (appMain->GetControls()->GetUserAction((USERACTIONS)UACTN_BLOCK, (TOGGLE_FLAGS)TF_NORMAL) && appMain->GetControls()->GetUserAction(UACTN_USE, TF_NORMAL))
    {
        if (fMoveVelocity > *fMagicTelekinesisMoveBase.GetFloatPtr() + *fMagicTelekinesisMoveAccelerate.GetFloatPtr() * 0.1f)
            bThrow = 1;
        Dispel(false);
    }
    else if (appMain->GetControls()->GetUserAction(UACTN_USE, TF_NORMAL))
    {
        if (this->fMoveVelocity < *fMagicTelekinesisMoveBase.GetFloatPtr())
            this->fMoveVelocity = *fMagicTelekinesisMoveBase.GetFloatPtr();
        float speed = this->fMoveVelocity + *fMagicTelekinesisMoveAccelerate.GetFloatPtr() * afSecondsElapsed;
        this->fMoveVelocity = speed;
        if (speed > *fMagicTelekinesisMoveMax.GetFloatPtr())
            this->fMoveVelocity = *fMagicTelekinesisMoveMax.GetFloatPtr();
    }
    else if (appMain->GetControls()->GetUserAction(UACTN_BLOCK, TF_NORMAL))
    {
        if (this->fMoveVelocity > -*fMagicTelekinesisMoveBase.GetFloatPtr())
            this->fMoveVelocity = -*fMagicTelekinesisMoveBase.GetFloatPtr();
        float speed = this->fMoveVelocity - *fMagicTelekinesisMoveAccelerate.GetFloatPtr() * afSecondsElapsed;
        this->fMoveVelocity = speed;
        if (speed < -*fMagicTelekinesisMoveMax.GetFloatPtr())
            this->fMoveVelocity = -*fMagicTelekinesisMoveMax.GetFloatPtr();
    }
    else
        this->fMoveVelocity = 0.0f;
    float distance = this->fMoveVelocity * afSecondsElapsed + pPlayer->GetGrabDistance();
    fHoldDistance = distance;
    if (distance < *fMagicTelekinesisDistanceMin.GetFloatPtr())
        this->fHoldDistance = *fMagicTelekinesisDistanceMin.GetFloatPtr();
    float magnitude = this->GetMagnitude();
    if (this->fHoldDistance > *fMagicTelekinesiDistanceMult.GetFloatPtr() * (*fMagicUnitsPerFoot.GetFloatPtr() * magnitude))
    {
        magnitude = this->GetMagnitude();
        double fDistanceLimit = magnitude * *fMagicUnitsPerFoot.GetFloatPtr();
        this->fHoldDistance = fDistanceLimit * *fMagicTelekinesiDistanceMult.GetFloatPtr();
    }
    pPlayer->SetGrabDistance(this->fHoldDistance);
    if (!bFirstUpdate)
        pPlayer->UpdateMouseSpring(afSecondsElapsed);
    this->bFirstUpdate = 0;
}

// The game's destructor is the compiler-generated one (no vtable store before
// the member release); this helper only forces it to be emitted.
// FUNCTION PC1.2.1 0x006A7460 XB1.2.1 ? PC1.2 0x006A7010 PC1.1 0x0068F440 PC1.0 0x0068F6A0 XB1.0 ?.

class hkVector4;

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x006A7290 XB1.2.1 ? PC1.2 0x006A6E40 PC1.1 0x0068ED50 PC1.0 0x0068EFB0 XB1.0 ?.
void bhkMouseSpringAction::GetMousePositionInWorld(NiPoint3& arPos)
{
    if (this && phkObject)
        HK2NI(&arPos, &((hkMouseSpringAction*)phkObject)->m_mousePositionInWorld);
}

typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Static initializer registering the TelekinesisEffect factory.
// INIT PC1.2.1 0x009FEDA0 XB1.2.1 0x82A0ABC8 PC1.2 0x009FEAC0 PC1.1 0x009D70B0 PC1.0 0x009C63E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0E9 XB1.2.1 ? PC1.2 0x00B3C0E9 PC1.1 0x00AFFCEC PC1.0 0x00AE62B4 XB1.0 ?. Name src: inferred
bool g_bTelekinesisEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::TELEKINESIS, TelekinesisEffect::Instantiate);

class bhkCollisionObject;

// Grabs the target reference with the player's mouse spring: needs a havok body that is a clutter or weapon
// layer; fades the node at the actor LOD distance, keeps the held distance along the view direction and plays
// the effect shader on the reference. Dispels the effect when there is nothing to grab.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A7560 XB1.2.1 0x824654B8 PC1.2 0x006A7110 PC1.1 0x0068EF90 PC1.0 0x0068F1F0 XB1.0 ?.
void TelekinesisEffect::CreateSpring()
{
    if (!((TESObjectREFR*)pRef) || !pCaster || ((TESObjectREFR*)pRef)->GetObjectReference()->GetFormType() == CONT_ID)
    {
        Dispel(false);
        return;
    }
    NiNode* pNode = (NiNode*)((TESObjectREFR*)pRef)->Get3D();
    if (pNode)
    {
        bhkCollisionObject* pcol = FindFirstCollisionObject(pNode);
        if (pcol)
        {
            bhkWorldObject* pObject = ((bhkNiCollisionObject*)pcol)->spWorldObject;
            if (pObject)
            {
                bhkTelekinesisListener::RemoveTelekinesisListeners((bhkRigidBody*)pObject);
                if (pObject->GetCollisionFilter().GetLayer() == L_CLUTTER || pObject->GetCollisionFilter().GetLayer() == L_WEAPON)
                {
                    new bhkTelekinesisListener(((TESObjectREFR*)pRef), (bhkRigidBody*)pObject, pObject->GetCollisionFilter());
                    BSFadeNode* pFade = NiDynamicCast(BSFadeNode, pNode);
                    if (pFade)
                        pFade->SetLODMultType(NiBSLODNode::LOD_MULT_DISTANTLOD);
                    if (pPlayer->GetGrabSpring())
                        pPlayer->DestroyMouseSpring();
                    if (!pSaveLoadGame->GetLoading())
                        fHoldDistance = 10000.0f;
                    pPlayer->CreateMouseSpring(((TESObjectREFR*)pRef), PlayerCharacter::GRAB_TELEKINESIS, this->fHoldDistance);
                    NiPoint3 kEye;
                    NiPoint3 kDir;
                    pPlayer->GetEyeVector(kEye, kDir);
                    if (!pSaveLoadGame->GetLoading())
                    {
                        NiPoint3 kSpring;
                        pPlayer->GetGrabSpring()->GetMousePositionInWorld(kSpring);
                        this->fHoldDistance = kDir.Dot(kSpring - kEye);
                        pPlayer->SetGrabDistance(this->fHoldDistance);
                        kDir *= this->fHoldDistance;
                    }
                    TESEffectShader* pShader;
                    if (!(pShader = pEffect->GetEffectSetting()->GetEffectShader()))
                        return;
                    MagicShaderHitEffect* pEffect =
                        new MagicShaderHitEffect(((TESObjectREFR*)pRef), pShader = this->pEffect->GetEffectSetting()->GetEffectShader(), -1.0f);
                    if (pEffect->Init())
                        g_processManager.AddTempEffect((BSTempEffect*)pEffect);
                    else
                        delete pEffect;
                    return;
                }
            }
        }
    }
    Dispel(false);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x00691A50 XB1.2.1 ? PC1.2 F0x006929B0 PC1.1 F0x0068C050 PC1.0 F0x0067B230 XB1.0 ?.
bool TelekinesisEffect::CheckDeletedCaster(MagicCaster* apCaster)
{
    bool bresult = ActiveEffect::CheckDeletedCaster(apCaster);
    if (bresult)
        Dispel(true);
    return bresult;
}
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00693E60 XB1.2.1 ? PC1.2 F0x0068C630 PC1.1 0x0068ED70 PC1.0 F0x0067B340 XB1.0 ?.
void TelekinesisEffect::CopyData(ActiveEffect* apDestination)
{
    ValueModifierEffect::CopyData(apDestination);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float PlayerCharacter::GetGrabDistance()
{
    return fGrabDistance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bhkMouseSpringAction* PlayerCharacter::GetGrabSpring()
{
    return spGrabSpring;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
PlayerCharacter::GrabbingType PlayerCharacter::GetGrabType()
{
    return eGrabType;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void PlayerCharacter::SetGrabDistance(float a)
{
    fGrabDistance = a;
}
