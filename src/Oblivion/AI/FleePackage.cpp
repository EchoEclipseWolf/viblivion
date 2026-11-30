// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/FleePackage.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include <malloc.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include "TESShared/Animation.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESKey.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESTopic.h"
#include "Oblivion/Pathfinding/PathAvoider.h"
#include <time.h>

// Picks the nearest attacker to flee from.
// Result of FleePackage::EvaluateReferenceforGuardorFriend.
// GLOBAL PC1.2.1 0x00B3B920 XB1.2.1 ? PC1.2 0x00B3B920 PC1.1 0x00AFD9D4 PC1.0 0x00AE42A8 XB1.0 ?. Name src: OR PDB
static TESForm* pstaticActor;

// GLOBAL PC1.2.1 0x00B36C30 XB1.2.1 0x82A71BFC PC1.2 0x00B36C30 PC1.1 0x00AF5FC4 PC1.0 0x00ADD150 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iLowResponsibility;

// Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00627490 XB1.2.1 0x823BE838 PC1.2 0x00627220 PC1.1 0x00616980 PC1.0 0x00616B20 XB1.0 ?.
FleePackage::FleePackage(Actor* apActor, TESObjectCELL* pcell, TESObjectREFR* apRef)
{
    SetPackType(PTYPE_FLEE);
    SetMustReachLocation(true);
    SetMustComplete(true);
    if (apActor)
    {
        PackageLocation* ploc = new PackageLocation;
        if (!pcell && !apRef)
        {
            ploc->SetLocType(PLT_REFERENCE);
            ploc->SetLocReference(apActor);
            bevaluatepoint = 1;
        }
        else
        {
            if (apRef)
            {
                ploc->SetLocType(PLT_REFERENCE);
                ploc->SetLocReference(apRef);
            }
            else
            {
                ploc->SetLocType(PLT_CELL);
                ploc->SetLocCell(pcell);
            }
            this->bevaluatepoint = 0;
        }
        SetPackageLocation(ploc);
        delete ploc;
        PackageTarget* pnew = new PackageTarget;
        SetPackageTarget(pnew);
        delete pnew;
        ePROCEDURE_TYPE = PACKAGE_PROCEDURE_FLEE;
        pPackTarg->SetTargType(PTT_REFERENCE);
        this->pPackTarg->SetTargReference(apActor);
        AddPursuingActor(apActor);
    }
    SetIsCreated(true);
    pFleePoint = NiPoint3::ZERO;
    fFleeTimer = -1.0f;
    bFleeSucceeded = 0;
    pTeleportDoor = 0;
    pActorRunTo = 0;
    bknowstarget = 0;
    busehorse = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00628140 XB1.2.1 0x823BF490 PC1.2 0x00627ED0 PC1.1 0x00616B70 PC1.0 0x00616D10 XB1.0 ?.
Actor* FleePackage::GetClosesActor(Actor* apActor)
{
    if (!bevaluatepoint || !apActor->GetRefPersists())
        return 0;
    float fcurrent = FLT_MAX;
    Actor* apReturn = 0;
    BSSimpleList<Actor*>* plist = &pActorList;
    while (plist && plist->GetItem())
    {
        Actor* pactor = (Actor*)plist->GetItem();
        plist = plist->m_pkNext;
        float fdist = pactor->GetDistanceFromReference(apActor);
        if (pactor->GetDisabled() || pactor->IsDead(false))
        {
            RemovePursingActor(pactor);
            plist = &this->pActorList;
        }
        else if (fcurrent > fdist)
        {
            fcurrent = fdist;
            apReturn = pactor;
        }
    }
    return apReturn;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00626C90 XB1.2.1 ? PC1.2 0x00626A20 PC1.1 0x00615F20 PC1.0 0x006160C0 XB1.0 ?.
void FleePackage::AddPursuingActor(Actor* apActor)
{
    if (!pActorList.IsInList(apActor))
        pActorList.AddHead(apActor);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00627DD0 XB1.2.1 0x823BF680 PC1.2 0x00627B60 PC1.1 0x00615FC0 PC1.0 0x00616160 XB1.0 ?.
bool FleePackage::EvaluateReferenceforGuardorFriend(TESObjectREFR* apRef, intptr_t aiFilterData)
{
    if (!apRef || apRef->IsDead(false) || apRef->GetDelete() || apRef->GetTemporary() || apRef->GetDisabled())
        return false;
    Actor* ptarget = (Actor*)aiFilterData;
    Actor* actor = ptarget;
    if (!actor)
        return false;
    Actor* other = dynamic_cast<Actor*>(apRef);
    bool bfighting = false;
    if (!other)
        return false;
    if (other->IsInCombat(true) || (actor->GetCombatController() && actor->GetCombatController()->IsActoraCombatTarget(other)))
        bfighting = true;
    if (other == actor || actor == pPlayer || bfighting || other->GetDisabled() || other->IsDead(false) || other->GetDelete())
        return false;
    TESActorBase* ptestactorbase = actor->GetActorBase(true);
    if (ptestactorbase->GetFactionList()->IsEmpty())
        ptestactorbase = actor->GetActorBase(false);
    if (ptestactorbase->IsInEvilFactionsOnly() || actor->GetActorValue(ActorValue::RESPONSIBILITY) < iLowResponsibility.uValue.i)
    {
        if (other->GetDisposition(actor) < 0x46 || other->GetActorValue(ActorValue::AGGRESSION) < 0x32)
            return false;
    }
    else if (!other->IsActoraGuard() || actor->IsCreature())
    {
        return false;
    }
    float ftargetheight = other->GetData()->Location.z;
    if (actor->DoesSwim() && actor->IsAllowedToSwim())
    {
        if (actor->SwimsOnly() && other->GetParentCell() && other->GetParentCell()->GetWaterHeight() < ftargetheight)
            return false;
    }
    else if (other->GetParentCell() && other->GetParentCell()->GetWaterHeight() > ftargetheight)
    {
        return false;
    }
    pstaticActor = other;
    return true;
}

// FUNCTION PC1.2.1 0x00626C50 XB1.2.1 ? PC1.2 0x006269E0 PC1.1 0x00615810 PC1.0 0x006159B0 XB1.0 ?.
FleePackage::~FleePackage()
{
    pActorList.RemoveAll();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00627FF0 XB1.2.1 0x823BFB10 PC1.2 0x00627D80 PC1.1 0x006161C0 PC1.0 0x00616360 XB1.0 ?.
void FleePackage::FindGuardFriend(Actor* apActor)
{
    if (PathAvoider::GetActorUsesSmartAvoidance(apActor))
    {
        pDataHandler->EnumReferencesCloseToRef(apActor, 8000.0f, apActor->GetLocationOnReference(), 8000.0f, FleePackage::EvaluateReferenceforGuardorFriend, (intptr_t)apActor);
        pActorRunTo = (Actor*)pstaticActor;
        pstaticActor = 0;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00626DE0 XB1.2.1 0x823BFBA8 PC1.2 0x00626B70 PC1.1 0x00616220 PC1.0 0x006163C0 XB1.0 ?.
void FleePackage::CheckForCombatStatusofList()
{
    BSSimpleList<Actor*>* plist = &pActorList;
    while (plist && plist->GetItem())
    {
        Actor* pact = (Actor*)plist->GetItem();
        if (!pact->IsDead(false) && (pact->IsInCombat(true) || pact == pPlayer) && !pact->GetDelete())
        {
            plist = plist->m_pkNext;
        }
        else
        {
            plist->RemoveHead();
            plist = &this->pActorList;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00626E60 XB1.2.1 ? PC1.2 0x00626BF0 PC1.1 0x006162A0 PC1.0 0x00616440 XB1.0 ?.
bool FleePackage::ShouldShutDown()
{
    if (pActorList.ItemsInList() == 1 && pActorList.m_item == pPlayer && !pPlayer->IsPlayerCharacterInCombat(false))
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00626EA0 XB1.2.1 0x823BFC90 PC1.2 0x00626C30 PC1.1 0x006162E0 PC1.0 0x00616480 XB1.0 ?.
UInt16 FleePackage::GetSaveSize()
{
    UInt16 isize = TESPackage::GetSaveSize();
    UInt16 base = isize;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize += 6;
    isize += pActorList.ItemsInList() * 4 + 0x1F;
    LOG_SAVE_SIZE((UInt16)isize - base, 0x1D6, ".\\AI\\FleePackage.cpp");
    return isize;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00626F70 XB1.2.1 0x823BFD60 PC1.2 0x00626D00 PC1.1 0x006163B0 PC1.0 0x00616550 XB1.0 ?.
void FleePackage::SaveGame()
{
    TESPackage::SaveGame();
    SAVE_BLOCK_BEGIN_LOG();
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount, 2);
    for (BSSimpleList<Actor*>* plist = &pActorList; plist && (!plist->IsEmpty()); plist = plist->m_pkNext)
    {
        TESForm* pform = (TESForm*)plist->m_item;
        UInt32 iactorID = pform->GetFormID();
        SaveNumericID(&iactorID, 4);
        icount++;
    }
#ifdef XENON  // saves are little-endian
    *pcount = SwapSaveUInt16(icount);
#else
    *pcount = icount;
#endif
    UInt32 iactorRunToID = 0;
    if (pActorRunTo)
        iactorRunToID = this->pActorRunTo->GetFormID();
    SaveNumericID(&iactorRunToID, 4);
    UInt32 iteleportDoorID = 0;
    if (pTeleportDoor)
        iteleportDoorID = this->pTeleportDoor->GetFormID();
    SaveNumericID(&iteleportDoorID, 4);
    SaveGameData(&bcombat, 1);
    SaveGameData(&bknowstarget, 1);
    SaveGameData(&bFleeSucceeded, 1);
    SaveGameData(&fFleeTimer, 4);
    SaveGameData(&pFleePoint, 0xC);
    SaveGameData(&bevaluatepoint, 1);
    SaveGameData(&busehorse, 1);
    SAVE_BLOCK_END(0x209, ".\\AI\\FleePackage.cpp");
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00627190 XB1.2.1 0x823BFFC0 PC1.2 0x00626F20 PC1.1 0x006165D0 PC1.0 0x00616770 XB1.0 ?.
void FleePackage::LoadGame()
{
    TESPackage::LoadGame();
    LOAD_BLOCK_BEGIN(0x211, ".\\AI\\FleePackage.cpp");
    UInt16 icount;
    LoadGameData(&icount, 2);
    for (SInt32 i = 0; i < icount; i++)
    {
        UInt32 iactorRunToID;
        LoadNumericID(&iactorRunToID, 4);
        Actor* pactor = (Actor*)(uintptr_t)iactorRunToID;
        pActorList.AddHead(pactor);
    }
    UInt32 iactorID;
    LoadNumericID(&iactorID, 4);
    TESForm* pform = (TESForm*)(uintptr_t)iactorID;
    pActorRunTo = (Actor*)pform;
    UInt32 iteleportDoorID;
    LoadNumericID(&iteleportDoorID, 4);
    pTeleportDoor = (TESObjectREFR*)(TESForm*)(uintptr_t)iteleportDoorID;
    LoadGameData(&bcombat, 1);
    LoadGameData(&bknowstarget, 1);
    LoadGameData(&bFleeSucceeded, 1);
    LoadGameData(&fFleeTimer, 4);
    LoadGameData(&pFleePoint, 0xC);
    LoadGameData(&bevaluatepoint, 1);
    UInt8 version = pSaveLoadGame->GetCurrentVersion();
    if (version >= 0x71)
        LoadGameData(&busehorse, 1);
    LOAD_BLOCK_END(0x239, ".\\AI\\FleePackage.cpp");
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00628050 XB1.2.1 0x823C0200 PC1.2 0x00627DE0 PC1.1 0x00616890 PC1.0 0x00616A30 XB1.0 ?.
void FleePackage::InitLoadGame()
{
    TESPackage::InitLoadGame();
    BSSimpleList<Actor*>* plist = &pActorList;
    BSSimpleList<Actor*>* plastList = 0;
    if (plist)
    {
        do
        {
            if (plist->IsEmpty())
                break;
            Actor* pactor = plist->m_item;
            Actor* iactorID = pactor;
            pactor = pactor ? dynamic_cast<Actor*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)pactor)) : 0;
            if (!pactor)
            {
                if (!plastList)
                    plist->RemoveHead();
                else
                {
                    plastList->Remove(iactorID);
                    plist = plastList->m_pkNext;
                }
            }
            else
            {
                plist->m_item = pactor;
                plastList = plist;
                plist = plist->m_pkNext;
            }
        } while (plist);
    }
    UInt32 iactorRunToID = (UInt32)(uintptr_t)pActorRunTo;
    if (iactorRunToID)
        this->pActorRunTo = dynamic_cast<Actor*>(TESForm::GetFormByNumericID(iactorRunToID));
    UInt32 iteleportDoorID = (UInt32)(uintptr_t)pTeleportDoor;
    if (iteleportDoorID)
        this->pTeleportDoor = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(iteleportDoorID));
}

// Door found by EvaluateReferenceforTeleportDoor.
// GLOBAL PC1.2.1 0x00B3B91C XB1.2.1 ? PC1.2 0x00B3B91C PC1.1 0x00AFD9D0 PC1.0 0x00AE42A4 XB1.0 ?. Name src: OR PDB
static TESObjectREFR* pstaticTeleportDoor;
// Reference fled from while searching for a door.
// GLOBAL PC1.2.1 0x00B3B924 XB1.2.1 ? PC1.2 0x00B3B924 PC1.1 0x00AFD9D8 PC1.0 0x00AE42AC XB1.0 ?. Name src: OR PDB
static TESObjectREFR* pcombatActor;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00626CC0 XB1.2.1 0x823BF998 PC1.2 0x00626A50 PC1.1 0x00615700 PC1.0 0x006158A0 XB1.0 ?.
bool FleePackage::EvaluateReferenceforTeleportDoor(TESObjectREFR* apRef, intptr_t aiFilterData)
{
    if (!apRef || apRef->GetDelete() || apRef->GetTemporary() || apRef->GetDisabled())
        return false;
    PACKAGE_OBJECT_TYPE eUseItem = POTYPE_NONE;
    if (aiFilterData && apRef->GetObjectReference() != pJailMarker)
    {
        SInt32 fdistance;
        if (pcombatActor && pcombatActor->GetInterior())
            fdistance = 128;
        else
            fdistance = 800;
        if (apRef->GetTeleport() && apRef->GetDistanceFromReference(pcombatActor) > (float)fdistance)
        {
            REFR_LOCK* pLock = apRef->GetLock();
            if (pLock && pLock->IsLocked() && !apRef->IsAnOwner((Actor*)aiFilterData, true))
            {
                if (!pLock->pKey || !((Actor*)aiFilterData)->HasObjects(pLock->pKey, POTYPE_NONE, 1, 0, eUseItem))
                    return false;
            }
            pstaticTeleportDoor = apRef;
            return true;
        }
    }
    return false;
}

extern SettingT<GameSettingCollection> fFleeDistanceInterior;

// NiPoint3 with Gamebryo's component constructor, so a point built from components lands in a temporary.
// Type location src: inferred.
struct FleePoint3 : NiPoint3
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FleePoint3(float afX, float afY, float afZ)
    {
        x = afX;
        y = afY;
        z = afZ;
    }
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00627680 XB1.2.1 0x823BEAC8 PC1.2 0x00627410 PC1.1 0x00615830 PC1.0 0x006159D0 XB1.0 ?.
NiPoint3 FleePackage::CalculateFleePointInterior(Actor* apActor, Actor* aptarget, bool abusedoor)
{
    if (apActor->GetTravelHorse() && !apActor->GetHorse())
    {
        TESObjectREFR* ptravelhorse = apActor->GetTravelHorse();
        Actor* phorse = dynamic_cast<Actor*>(ptravelhorse);
        if (ptravelhorse && phorse && phorse->GetCurrentAIProcess())
        {
            ptravelhorse->GetExtra()->SetOwnership(apActor->GetObjectReference());
            if (ptravelhorse->GetWorldSpace() == apActor->GetWorldSpace() && !ptravelhorse->IsDead(false)
                && !ptravelhorse->GetDisabled() && ptravelhorse->GetDistanceFromReference(apActor, false) <= 500.0f)
            {
                busehorse = 1;
                abusedoor = false;
            }
        }
    }
    else if (apActor->GetHorse())
        abusedoor = false;
    NiPoint3 fleepoint;
    if (bevaluatepoint)
    {
        if (aptarget)
        {
            pcombatActor = aptarget;
            pTeleportDoor = 0;
            if (abusedoor && apActor->GetRefPersists() && PathAvoider::GetActorUsesSmartAvoidance(apActor))
                pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 4000.0f, apActor->GetLocationOnReference(), 4000.0f,
                    EvaluateReferenceforTeleportDoor, (intptr_t)apActor);
            pcombatActor = 0;
            if (pstaticTeleportDoor)
            {
                this->pTeleportDoor = pstaticTeleportDoor;
                pstaticTeleportDoor = 0;
            }
            if (!this->pTeleportDoor)
            {
                NiPoint3 loc = aptarget->GetLocationOnReference();
                NiPoint3 actloc = apActor->GetLocationOnReference();
                float fDistance = fFleeDistanceInterior.uValue.f;
                NiPoint3 direction = actloc - loc;
                direction.Unitize();
                // The destination reuses the unit direction.
                direction = direction * fDistance + actloc;
                TESObjectCELL* pCell = apActor->GetParentCell();
                fleepoint = apActor->GetaPointOnThePathGrid(direction, pCell, 0, 0, 0);
                if (fleepoint == direction)
                    fleepoint = apActor->GetRandomPointOnThePathGrid(direction);
            }
            else
                fleepoint = ((TESObjectREFR*)this->pTeleportDoor)->GetLinkedDoorTeleportPosition();
        }
    }
    else
        fleepoint = TESPackage::GetLocationCoord(apActor);
    pFleePoint = fleepoint;
    return fleepoint;
}

extern SettingT<GameSettingCollection> fFleeDistanceExterior;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006279A0 XB1.2.1 0x823BEF58 PC1.2 0x00627730 PC1.1 0x00615B40 PC1.0 0x00615CE0 XB1.0 ?.
NiPoint3 FleePackage::CalculateFleePointExterior(Actor* apActor, Actor* aptarget, bool abusedoor)
{
    NiPoint3 fleepoint;
    if (bevaluatepoint == 1)
    {
        pcombatActor = aptarget;
        if (abusedoor && apActor->GetRefPersists() && !apActor->GetHorse() && PathAvoider::GetActorUsesSmartAvoidance(apActor))
            pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 4000.0f, apActor->GetLocationOnReference(), 4000.0f,
                EvaluateReferenceforTeleportDoor, (intptr_t)apActor);
        pcombatActor = 0;
        if (pstaticTeleportDoor)
        {
            pTeleportDoor = pstaticTeleportDoor;
            pstaticTeleportDoor = 0;
            fleepoint = pTeleportDoor->GetLinkedDoorTeleportPosition();
        }
        else if (aptarget)
        {
            NiPoint3 loc = aptarget->GetLocationOnReference();
            NiPoint3 actloc = apActor->GetLocationOnReference();
            float fDistance = fFleeDistanceExterior.uValue.f;
            NiPoint3 direction = actloc - loc;
            direction.Unitize();
            // The scaled direction reuses loc and the destination reuses direction.
            loc = direction * fDistance;
            direction = FleePoint3(loc.x + actloc.x, loc.y + actloc.y, loc.z + actloc.z);
            TESObjectCELL* pCell = apActor->GetParentCell();
            fleepoint = apActor->GetaPointOnThePathGrid(direction, pCell, 0, 0, 0);
            if (fleepoint == direction || apActor->GetDistanceFromPoint(fleepoint) < 200.0f)
                fleepoint = apActor->GetRandomPointOnThePathGrid(direction);
            if (fleepoint == direction)
            {
                NiPoint3 localLoc = aptarget->GetLocationOnReference();
                NiPoint3 localactloc = apActor->GetLocationOnReference();
                fDistance = fFleeDistanceExterior.uValue.f;
                NiPoint3 localfleepoint = localLoc - localactloc;
                localfleepoint.Unitize();
                localLoc = localfleepoint * fDistance;
                localfleepoint = FleePoint3(localLoc.x + localactloc.x, localLoc.y + localactloc.y, localLoc.z + localactloc.z);
                TESObjectCELL* plocalCell = apActor->GetParentCell();
                fleepoint = apActor->GetaPointOnThePathGrid(localfleepoint, plocalCell, 0, 0, 0);
                if (fleepoint == localfleepoint)
                    fleepoint = apActor->GetRandomPointOnThePathGrid(localfleepoint);
            }
        }
    }
    else
        fleepoint = TESPackage::GetLocationCoord(apActor);
    pFleePoint = fleepoint;
    return fleepoint;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00626C10 XB1.2.1 ? PC1.2 0x006269A0 PC1.1 0x006156C0 PC1.0 0x00615860 XB1.0 ?.
void FleePackage::PickRandomFleePoint(Actor* apActor)
{
    pFleePoint = apActor->GetRandomPointOnThePathGrid(*((NiPoint3*)&apActor->GetLocationOnReference()));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00627D60 XB1.2.1 0x823BF598 PC1.2 0x00627AF0 PC1.1 0x00615F50 PC1.0 0x006160F0 XB1.0 ?.
void FleePackage::RemovePursingActor(Actor* apActor)
{
    pActorList.Remove(apActor);
    TESObjectREFR* pref;
    if (GetPackageTarget() && (pref = GetPackageTarget()->GetTargReference()) != 0 && pref == (TESObjectREFR*)apActor)
    {
        if (!this->pActorList.IsEmpty())
        {
            this->pPackTarg->SetTargReference((TESObjectREFR*)pActorList.m_item);
            pPackLoc->SetLocReference((TESObjectREFR*)pActorList.m_item);
        }
        else
        {
            pPackTarg->SetTargReference(0);
            this->pPackLoc->SetLocReference(0);
        }
    }
    if ((TESForm*)apActor == pActorRunTo)
        this->pActorRunTo = 0;
}

// Used only to emit the vtable.
