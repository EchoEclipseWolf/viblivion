// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/bhkCharacterListenerArrow.cpp).
#include "BSHavok/bhkUtilFunctions.h"
#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkWorld.h"
#include <hkcollide/collector/pointcollector/hkRootCdPoint.h>
#include <hkconstraintsolver/simplex/hkSimplexSolver.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <intrin.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/bhkCharacterListenerArrow.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/MemoryHeap.h"

class NiAVObject;
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x822197B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
TESObjectREFR* bhkCharacterListenerArrow::GetObjectREFR(const hkCollidable* apCollidable)
{
    TESObjectREFR* pRef = 0;
    NiAVObject* pav = bhkUtilFunctions::GetNiAVObject(apCollidable);
    if (pav)
        pRef = TESObjectREFR::FindReferenceFor3D(pav);
    return pRef;
}

// Arrow and spell listener constraint pass: keeps the proxy velocity on every contact that is not layer 0x14 or a rigid body,
// and stops at the body the player has grabbed.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060DBF0 XB1.2.1 0x82447940 PC1.2 0x0068EE90 PC1.1 0x006788F0 PC1.0 0x00678B30 XB1.0 ?.
void bhkCharacterListenerArrow::processConstraintsCallback(const hkArray<hkRootCdPoint>& arManifold, hkSimplexSolverInput& arInput)
{
    int iCount = arInput.m_numConstraints;
    for (int i = 0; i < iCount; i++)
    {
        hkSurfaceConstraintInfo& rConstraint = arInput.m_constraints[i];
        const hkRootCdPoint& rPoint = arManifold[i];
        hkRigidBody* pbody = hkGetRigidBody(rPoint.m_rootCollidableB);
        if (!pbody)
        {
            COL_LAYER elayer = CFilter(rPoint.m_rootCollidableB->getCollisionFilterInfo()).GetLayer();
            if (elayer != L_CHARCONTROLLER)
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
void bhkCharacterListenerArrow::contactPointRemovedCallback(const hkRootCdPoint& point)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void bhkCharacterListenerArrow::characterInteractionCallback(hkCharacterProxy* apProxy, hkCharacterProxy* apOtherProxy, const hkContactPoint& arContact)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void bhkCharacterListenerArrow::objectInteractionCallback(hkCharacterProxy* apProxy, const hkCharacterObjectInteractionEvent& arInput, hkCharacterObjectInteractionResult& arOutput)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060D950 XB1.2.1 0x8239E820 PC1.2 0x0060D760 PC1.1 0x005FD4E0 PC1.0 0x005FD5F0 XB1.0 ?.
void bhkCharacterListenerArrow::ProcessCollision(ArrowProjectile* apProjectile, const hkCollidable* apCollidee, const hkVector4& aContactPoint, const hkVector4& aContactNormal)
{
    ArrowProjectile* pArrow = apProjectile;
    TESObjectREFR* ptarget = GetObjectREFR(apCollidee);
    Actor* pactor = dynamic_cast<Actor*>(ptarget);
    if (hkGetPhantom(apCollidee))
    {
        if (!pactor || pactor->IsDead(false))
            return;
        BaseProcess* pProcess = pactor->GetCurrentAIProcess();
        if (pProcess && pProcess->GetKnockState() && pactor->GetCurrentAIProcess()->GetKnockState() != KNOCK_STATE_GET_UP)
            return;
        if (pactor->GetSitSleepState() == SIT_SLEEP_IS_SITTING || pactor->GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
        {
            Actor* pShooter = pArrow->GetShooter();
            if (pShooter)
                g_processManager.GiveDetectionBoostFromMagicArrowHit(pShooter, pactor->GetLocationOnReference(), true, pactor);
            return;
        }
    }
    CFilter colfilter(apCollidee->getCollisionFilterInfo());
    if (colfilter.GetGroup() == ArrowProjectile::GetArrowGroup())
        return;
    if (ptarget && ptarget == pPlayer->GetGrabObject())
        return;
    NiPoint3 contact;
    HK2NI(&contact, &aContactPoint);
    NiPoint3 normal;
    HK2NINS(&normal, &aContactNormal);
    if (colfilter.GetGroup() == 1)
    {
        pArrow->CollideTerrain(contact, normal);
        if (pArrow->GetShooter())
            g_processManager.GiveDetectionBoostFromMagicArrowHit(pArrow->GetShooter(), contact, false, 0);
        return;
    }
    if (!ptarget)
        return;
    if (pactor)
    {
        if (pactor->GetGhost())
            return;
        Actor* pShooter = pArrow->GetShooter();
        if (pShooter)
            g_processManager.GiveDetectionBoostFromMagicArrowHit(pShooter, pactor->GetLocationOnReference(), true, pactor);
        pArrow->CollideActor(contact, normal, pactor);
        return;
    }
    hkRigidBody* pHeader = hkGetRigidBody(apCollidee);
    bhkRigidBody* pbody = pHeader ? (bhkRigidBody*)pHeader->getUserData() : 0;
    pArrow->CollideReference(contact, normal, ptarget, pbody);
    Actor* pShooter = pArrow->GetShooter();
    if (pShooter)
        g_processManager.GiveDetectionBoostFromMagicArrowHit(pShooter, ptarget->GetLocationOnReference(), false, 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060DBB0 XB1.2.1 0x8239EBF8 PC1.2 0x0060D9C0 PC1.1 0x005FD730 PC1.0 0x005FD840 XB1.0 ?.
void bhkCharacterListenerArrow::contactPointAddedCallback(const hkRootCdPoint& point)
{
    ArrowProjectile* pprojectile = pProj;
    if (pprojectile && pprojectile->GetState() == ArrowProjectile::STATE_FLYING)
    {
        if (!pprojectile->GetDelete())
            ProcessCollision(pprojectile, point.m_rootCollidableB, point.m_contact.getPosition(), point.m_contact.getNormal());
    }
}

// FUNCTION PC1.2.1 0x0060D920 XB1.2.1 0x824478D0 PC1.2 0x006ECD60 PC1.1 0x006788B0 PC1.0 0x005FD5B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0060D8F0 XB1.2.1 0x82448198 PC1.2 0x0068EE80 PC1.1 0x006788A0 PC1.0 0x00678B20 XB1.0 ?.

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0060D8B0 XB1.2.1 ? PC1.2 0x0060D6F0 PC1.1 0x005FD480 PC1.0 0x005FD550 XB1.0 ?.
bhkCharacterListenerArrow::bhkCharacterListenerArrow(bhkCharacterControllerCinfo* apInfo, ArrowProjectile* apProjectile) : bhkCharacterController(apInfo)
{
    pProj = apProjectile;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
Actor* ArrowProjectile::GetShooter()
{
    return pShooter;
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x006788E0 PC1.0 0x005FD5E0 XB1.0 ?.
