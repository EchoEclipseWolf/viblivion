// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/bhkCharacterListenerSpell.cpp).
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkWorld.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include <hkcollide/collector/pointcollector/hkRootCdPoint.h>
#include <hkcollide/shape/hkShape.h>
#include <hkconstraintsolver/simplex/hkSimplexSolver.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkmath/linear/hkTransform.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/bhkCharacterListenerSpell.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/GlobalFunc.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "TESShared/ThreadSafeStructures.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FEA50 XB1.2.1 0x82A0A578 PC1.2 0x009FE770 PC1.1 0x009D3540 PC1.0 0x009C2C90 XB1.0 ?.
// DEST PC1.2.1 0x00A25FA0 XB1.2.1 0x82A21858 PC1.2 0x00A25CC0 PC1.1 0x009FA150 PC1.0 0x009E8AD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B15A68 XB1.2.1 ? PC1.2 0x00B15A68 PC1.1 0x00AFEE50 PC1.0 0x00AE5520 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDrawSpellContact("bDrawSpellContact:General", false);

// Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x0060D920 XB1.2.1 ? PC1.2 F0x006ECD60 PC1.1 F0x006788B0 PC1.0 F0x005FD5B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0068F400 XB1.2.1 0x82447868 PC1.2 0x0068EE40 PC1.1 0x00678850 PC1.0 0x00678AD0 XB1.0 ?.
bhkCharacterListenerSpell::bhkCharacterListenerSpell(bhkCharacterControllerCinfo* apInfo, MagicProjectile* apProjectile) : bhkCharacterController(apInfo)
{
    pProj = apProjectile;
}

// FUNCTION PC1.2.1 0x0068F440 XB1.2.1 0x82448190 PC1.2 0x0060D730 PC1.1 0x00678890 PC1.0 0x00678B10 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0060DBF0 XB1.2.1 ? PC1.2 F0x0068EE90 PC1.1 F0x006788F0 PC1.0 F0x00678B30 XB1.0 ?.
void bhkCharacterListenerSpell::processConstraintsCallback(const hkArray<hkRootCdPoint>& arManifold, hkSimplexSolverInput& arInput)
{
    int iCount = arInput.m_numConstraints;
    for (int i = 0; i < iCount; i++)
    {
        hkSurfaceConstraintInfo& rConstraint = arInput.m_constraints[i];
        const hkRootCdPoint& rPoint = arManifold[i];
        if (!hkGetRigidBody(rPoint.m_rootCollidableB))
        {
            if ((rPoint.m_rootCollidableB->getCollisionFilterInfo() & 0x3F) != 0x14)
            {
                bhkCharacterController* pController = this;
                hkCharacterProxy* pProxy = pController ? static_cast<hkCharacterProxy*>(pController->phkObject) : 0;
                rConstraint.m_velocity = pProxy ? pProxy->getLinearVelocity() : hkVector4::getZero();
                hkVector4 kPlane;
                kPlane.set(0.0f, 0.0f, 0.0f, 1.0f);
                rConstraint.m_plane = kPlane;
            }
        }
        else
        {
            NiAVObject* pObject = bhkUtilFunctions::GetNiAVObject(rPoint.m_rootCollidableB);
            if (pObject)
            {
                TESObjectREFR* pRef = TESObjectREFR::FindReferenceFor3D(pObject);
                if (pRef && pRef == pPlayer->GetGrabObject())
                {
                    bhkCharacterController* pController = this;
                    hkCharacterProxy* pProxy = pController ? static_cast<hkCharacterProxy*>(pController->phkObject) : 0;
                    rConstraint.m_velocity = pProxy ? pProxy->getLinearVelocity() : hkVector4::getZero();
                    hkVector4 kPlane;
                    kPlane.set(0.0f, 0.0f, 0.0f, 1.0f);
                    rConstraint.m_plane = kPlane;
                    return;
                }
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void bhkCharacterListenerSpell::contactPointRemovedCallback(const hkRootCdPoint& point)
{
}

// Looks up the object behind a Havok body reference.
// Looks up the game reference of a Havok object.

// GLOBAL PC1.2.1 0x00B15A68 XB1.2.1 ? PC1.2 0x00B15A68 PC1.1 0x00AFEE50 PC1.0 0x00AE5520 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDrawSpellContact;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TESObjectREFR* bhkCharacterListenerSpell::GetObjectREFR(const hkCollidable* apCollidable)
{
    TESObjectREFR* pRef = 0;
    NiAVObject* pav = bhkUtilFunctions::GetNiAVObject(apCollidable);
    if (pav)
        pRef = TESObjectREFR::FindReferenceFor3D(pav);
    return pRef;
}

// Handles a spell projectile touching a character: ignores contacts the projectile cannot hit (inactive projectile,
// unconscious, sitting or knocked actors on phantoms, the player's horse, ghosts), optionally displays the contact and
// passes the hit to the caster's process and to the projectile.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068F450 XB1.2.1 0x82447AD0 PC1.2 0x0068F000 PC1.1 0x00678A40 PC1.0 0x00678C80 XB1.0 ?.
void bhkCharacterListenerSpell::contactPointAddedCallback(const hkRootCdPoint& point)
{
    MagicProjectile* pprojectile = dynamic_cast<MagicProjectile*>(GetObjectREFR(point.m_rootCollidableA));
    if (!pprojectile)
        pprojectile = (MagicProjectile*)pProj;
    if (!pprojectile->IsActive())
        return;
    TESObjectREFR* ptarget = GetObjectREFR(point.m_rootCollidableB);
    Actor* pactor = ptarget && ptarget->IsActor() ? (Actor*)ptarget : 0;
    const hkCollidable* pBodyB = point.m_rootCollidableB;
    if (pBodyB->getType() == 2 && pBodyB->getOwner())
    {
        // Phantoms only react to standing, conscious actors.
        if (!pactor || pactor->IsDead(false))
            return;
        if (pactor->GetCurrentAIProcess() && pactor->GetCurrentAIProcess()->GetKnockState() && pactor->GetCurrentAIProcess()->GetKnockState() != KNOCK_STATE_GET_UP)
            return;
        if (pactor->GetSitSleepState() == SIT_SLEEP_IS_SITTING || pactor->GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
            return;
    }
    if (ptarget && ptarget == (TESObjectREFR*)pPlayer->GetGrabObject())
        return;
    if (pactor && pactor->GetGhost())
        return;
    if (bDrawSpellContact.uValue.b)
    {
        hkRootCdPoint hkhitspot = point;
        {
            bhkShape* pshape1 = hkhitspot.m_rootCollidableA->getShape() ? (bhkShape*)(uintptr_t)hkhitspot.m_rootCollidableA->getShape()->getUserData() : 0;
            if (pshape1)
            {
                NiNode* pnode = new NiNode(0);
                pshape1->BuildDisplayGeometry(pnode);
                NiMatrix3 rot;
                HK2NI(&rot, &hkhitspot.m_rootCollidableA->getTransform());
                pnode->SetRotate(rot);
                NiPoint3 kTranslate;
                HK2NI(&kTranslate, &hkhitspot.m_rootCollidableA->getTransform().getTranslation());
                pnode->SetTranslate(kTranslate);
                pnode->AttachProperty(TESPathGrid::GetVertexColorProperty());
                NiWireframeProperty* pwire = new NiWireframeProperty;
                pwire->SetWireframe(true);
                pnode->AttachProperty(pwire);
                tes->AddTempDebugObject(pnode, 50.0f);
            }
        }
        {
            bhkShape* pshape2 = hkhitspot.m_rootCollidableB->getShape() ? (bhkShape*)(uintptr_t)hkhitspot.m_rootCollidableB->getShape()->getUserData() : 0;
            if (pshape2)
            {
                NiNode* pnode = new NiNode(0);
                pshape2->BuildDisplayGeometry(pnode);
                NiMatrix3 rot;
                HK2NI(&rot, &hkhitspot.m_rootCollidableB->getTransform());
                pnode->SetRotate(rot);
                NiPoint3 kTranslate;
                HK2NI(&kTranslate, &hkhitspot.m_rootCollidableB->getTransform().getTranslation());
                pnode->SetTranslate(kTranslate);
                pnode->AttachProperty(TESPathGrid::GetVertexColorProperty());
                NiWireframeProperty* pwire = new NiWireframeProperty;
                pwire->SetWireframe(true);
                pnode->AttachProperty(pwire);
                tes->AddTempDebugObject(pnode, 50.0f);
            }
        }
    }
    NiPoint3 contact;
    HK2NI(&contact, &point.m_contact.getPosition());
    if (bDrawSpellContact.uValue.b)
    {
        NiAVObject* ppt = MakeTriPoint(5.0f, NiColorA(1.0f, 0.0f, 0.0f, 1.0f));
        ppt->AttachProperty(TESPathGrid::GetVertexColorProperty());
        ppt->SetTranslate(contact);
        tes->AddTempDebugObject(ppt, 50.0f);
    }
    MagicCaster* pmagicCaster = pprojectile->GetCaster();
    bool bpersonal = false;
    Actor* pactortarg = 0;
    if (ptarget && ptarget->IsActor())
    {
        pactortarg = (Actor*)ptarget;
        bpersonal = true;
    }
    if (pmagicCaster)
    {
        Actor* pcaster = pmagicCaster->GetCasterAsActor();
        if (pcaster)
            g_processManager.GiveDetectionBoostFromMagicArrowHit(pcaster, contact, bpersonal, pactortarg);
    }
    hkRigidBody* phkbody = hkGetRigidBody(point.m_rootCollidableB);
    bhkRigidBody* pbody = (bhkRigidBody*)(phkbody ? phkbody->getUserData() : 0);
    pprojectile->Collide(contact, pbody, ptarget, 0);
}

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void NiTMapBase<NiTPointerAllocator<unsigned int>, const NiObject*, unsigned int>::ClearValue(NiTMapItem<const NiObject*, unsigned int>* item)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 0x822E32F0 PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void LockFreeMap<AnimIdle*,NiPointer<QueuedAnimIdle> >::DeleteKey(AnimIdle* aKey)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 0x822E32F0 PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void LockFreeMap<TESObjectREFR*,BSTreeNode*>::DeleteKey(TESObjectREFR* aKey)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 0x822E32F0 PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void LockFreeMap<TESObjectREFR*,NiPointer<QueuedHelmet> >::DeleteKey(TESObjectREFR* aKey)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 0x822E32F0 PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void LockFreeMap<TESObjectREFR*,NiPointer<QueuedReference> >::DeleteKey(TESObjectREFR* aKey)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 0x822E32F0 PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void LockFreeMap<const char*,KFModel*>::DeleteKey(const char* aKey)
{
}
