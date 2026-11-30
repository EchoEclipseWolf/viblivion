// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/MiddleLowProcess.cpp).
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESObjectREFR.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629340 XB1.2.1 0x823E4B88 PC1.2 0x00629130 PC1.1 0x0061B9C0 PC1.0 0x0061BC40 XB1.0 ?.
SInt32 MiddleLowProcess::GetPackageEvaluateHour()
{
    return iHourPackageEvaluated;
}

// FUNCTION PC1.2.1 0x00658690 XB1.2.1 ? PC1.2 0x006581C0 PC1.1 0x00643F60 PC1.0 0x006441A0 XB1.0 ?.
MiddleLowProcess::MiddleLowProcess()
{
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00658920 XB1.2.1 0x824050F8 PC1.2 0x00658450 PC1.1 0x006443D0 PC1.0 0x00644610 XB1.0 ?.
void MiddleLowProcess::Update(MobileObject* apRef, float fTimeDelta)
{
    LowProcess::Update(apRef, fTimeDelta);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00658760 XB1.2.1 ? PC1.2 0x00658290 PC1.1 0x00644010 PC1.0 0x00644250 XB1.0 ?.
void MiddleLowProcess::MiddleLowCopy(MiddleLowProcess* apProcess)
{
    iHourPackageEvaluated = apProcess->iHourPackageEvaluated;
    pMagicModifiers.SetAllModifiers(&apProcess->pMagicModifiers);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00658790 XB1.2.1 0x82404158 PC1.2 0x006582C0 PC1.1 0x00644240 PC1.0 0x00644480 XB1.0 ?.
SInt32 MiddleLowProcess::GetActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, Actor* apActor)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON) // Xbox keeps the 1.0 float modifier
    double modifier = pMagicModifiers.GetModifier(aiWhich);
#else
    float modifier = pMagicModifiers.GetModifier(aiWhich);
#endif
    return (SInt32)(LowProcess::GetActorValue(apActorBase, aiWhich, apActor) + modifier);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006587E0 XB1.2.1 0x824041E8 PC1.2 0x00658310 PC1.1 0x00644290 PC1.0 0x006444D0 XB1.0 ?.
float MiddleLowProcess::GetActorFloatValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, Actor* apActor)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON) // Xbox keeps the 1.0 float modifier
    double modifier = pMagicModifiers.GetModifier(aiWhich);
#else
    float modifier = pMagicModifiers.GetModifier(aiWhich);
#endif
    return (float)(LowProcess::GetActorFloatValue(apActorBase, aiWhich, apActor) + modifier);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00658830 XB1.2.1 0x82404250 PC1.2 0x00658360 PC1.1 0x006442D0 PC1.0 0x00644510 XB1.0 ?.
void MiddleLowProcess::MagicModActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, SInt32 aiValue)
{
    pMagicModifiers.AdjustModifier(aiWhich, (float)aiValue, ModifierList::NO_CLAMP);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00658850 XB1.2.1 0x82404290 PC1.2 0x00658380 PC1.1 0x006442F0 PC1.0 0x00644530 XB1.0 ?.
void MiddleLowProcess::MagicModActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, float afValue)
{
    pMagicModifiers.AdjustModifier(aiWhich, afValue, ModifierList::NO_CLAMP);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006588A0 XB1.2.1 0x82404330 PC1.2 0x006583D0 PC1.1 0x00644340 PC1.0 0x00644580 XB1.0 ?.
void MiddleLowProcess::GameModActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, float afValue)
{
    pGameModifiers.AdjustModifier(aiWhich, afValue, ModifierList::LE_ZERO);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00658880 XB1.2.1 0x824042F0 PC1.2 0x006583B0 PC1.1 0x00644320 PC1.0 0x00644560 XB1.0 ?.
void MiddleLowProcess::GameModActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, SInt32 aiValue)
{
    pGameModifiers.AdjustModifier(aiWhich, (float)aiValue, ModifierList::LE_ZERO);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00658870 XB1.2.1 0x824042A0 PC1.2 0x006583A0 PC1.1 0x00644310 PC1.0 0x00644550 XB1.0 ?.
float MiddleLowProcess::GetMagicModifier(ActorValue::Index aiWhich)
{
    return pMagicModifiers.GetModifier(aiWhich);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006588C0 XB1.2.1 0x82404340 PC1.2 0x006583F0 PC1.1 0x00644360 PC1.0 0x006445A0 XB1.0 ?.
bool MiddleLowProcess::CheckforNewPackage(Actor* apActor, bool abFlag)
{
    float fhour = appCalendar.GetHour();
    bool bnewPackage = false;
    if (abFlag || !pCurrentPackage || iHourPackageEvaluated != (SInt32)fhour)
    {
        bnewPackage = LowProcess::CheckforNewPackage(apActor, abFlag);
        iHourPackageEvaluated = (SInt32)fhour;
    }
    return bnewPackage;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00658940 XB1.2.1 0x82405460 PC1.2 0x00658470 PC1.1 0x00644810 PC1.0 0x00644A50 XB1.0 ?.
void MiddleLowProcess::Revert(UInt32 aiFlags, MobileObject* pmob)
{
    LowProcess::Revert(aiFlags, pmob);
    if (aiFlags & CHANGE_ACTOR_MAGIC_MODIFIERS)
        pMagicModifiers.Revert();
}

// GLOBAL PC1.2.1 0x00B36C68 XB1.2.1 ? PC1.2 0x00B36C68 PC1.1 0x00AF5A58 PC1.0 0x00ADCBD8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatRoundAmount;

// Runs a few rounds of combat between the actor and its target.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00658B00 XB1.2.1 0x82404018 PC1.2 0x00658630 PC1.1 0x006441A0 PC1.0 0x006443E0 XB1.0 ?.
bool MiddleLowProcess::ProcessCombatOneHour(Actor* apActor, float afTimeDelta)
{
    SInt32 inumber = (SInt32)(fCombatRoundAmount.uValue.f * 4.0f);
    Actor* ptarget = 0;
    if (inumber)
    {
        do
        {
            if (apActor->IsDead(0))
                break;
            apActor->PerformOneRoundofCombat();
            ptarget = dynamic_cast<Actor*>(pTarget);
            if (ptarget && !ptarget->IsDead(0))
                ptarget->PerformOneRoundofCombat();
        } while (--inumber);
        if (ptarget && !ptarget->IsDead(0))
            ptarget->GetCurrentAIProcess()->ComputeLastTimeProcessed();
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00658BC0 XB1.2.1 0x82405100 PC1.2 0x006586F0 PC1.1 0x006443E0 PC1.0 0x00644620 XB1.0 ?.
UInt16 MiddleLowProcess::GetSaveSize(UInt32 aiFlags, MobileObject* pmob)
{
    UInt16 isize = LowProcess::GetSaveSize(aiFlags, pmob);
    UInt16 base = isize;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize += 6;
    isize += 4;
    if (aiFlags & CHANGE_ACTOR_MAGIC_MODIFIERS)
        isize += pMagicModifiers.GetSaveSize();
    LOG_SAVE_SIZE(isize - base, 0x230, ".\\AI\\MiddleLowProcess.cpp");
    return isize;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00658CB0 XB1.2.1 0x824051D0 PC1.2 0x006587E0 PC1.1 0x006444B0 PC1.0 0x006446F0 XB1.0 ?.
void MiddleLowProcess::SaveGame(UInt32 aiFlags, MobileObject* pmob)
{
    LowProcess::SaveGame(aiFlags, pmob);
    SAVE_BLOCK_BEGIN_LOG();
    pSaveLoadGame->SaveGameData(&iHourPackageEvaluated, 4);
    if (aiFlags & CHANGE_ACTOR_MAGIC_MODIFIERS)
        pMagicModifiers.SaveGame();
    SAVE_BLOCK_END(0x247, ".\\AI\\MiddleLowProcess.cpp");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00658DF0 XB1.2.1 0x824052F8 PC1.2 0x00658920 PC1.1 0x006445F0 PC1.0 0x00644830 XB1.0 ?.
void MiddleLowProcess::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags, MobileObject* pmob)
{
    LowProcess::LoadGame(aiFlags, aiCurrentFlags, pmob);
    LOAD_BLOCK_BEGIN(0x254, ".\\AI\\MiddleLowProcess.cpp");
    pSaveLoadGame->LoadGameData(&iHourPackageEvaluated, 4);
    if (aiFlags & CHANGE_ACTOR_MAGIC_MODIFIERS)
        pMagicModifiers.LoadGame();
    LOAD_BLOCK_END(0x25D, ".\\AI\\MiddleLowProcess.cpp");
}

// GLOBAL PC1.2.1 0x00B36C68 XB1.2.1 ? PC1.2 0x00B36C68 PC1.1 0x00AF5A58 PC1.0 0x00ADCBD8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatRoundAmount;

// Fights the target in low process.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00658990 XB1.2.1 0x82403DF8 PC1.2 0x006584C0 PC1.1 0x00644040 PC1.0 0x00644280 XB1.0 ?.
void MiddleLowProcess::ProcessCombat(Actor* apActor)
{
    SInt32 inumber = (SInt32)(fCombatRoundAmount.uValue.f + fCombatRoundAmount.uValue.f);
    Actor* ptarget = dynamic_cast<Actor*>(pTarget);
    bool bflag = false;
    if (!pTarget || ptarget->GetDisabled() || ptarget->GetDelete() || ptarget->IsDead(false))
    {
        apActor->StopCombat(0);
        apActor->EndInterruptPackage();
        return;
    }
    if (ptarget->GetCurrentAIProcess() && ptarget->GetCurrentAIProcess()->GetProcessLevel() == PROCESS_TYPE_MIDDLE_LOW)
    {
        while (inumber)
        {
            if (apActor->IsDead(false))
                break;
            apActor->PerformOneRoundofCombat();
            ptarget = dynamic_cast<Actor*>(pTarget);
            if (ptarget && !ptarget->IsDead(false) && ptarget->GetCurrentAIProcess()->GetProcessLevel() == PROCESS_TYPE_MIDDLE_LOW)
            {
                ptarget->PerformOneRoundofCombat();
                bflag = true;
            }
            --inumber;
        }
        if (bflag && ptarget)
            ptarget->GetCurrentAIProcess()->ComputeLastTimeProcessed();
    }
    else
        ProcessFollow(apActor, 1, -1, 0);
}

// GLOBAL PC1.2.1 0x00B36AA0 XB1.2.1 ? PC1.2 0x00B36AA0 PC1.1 0x00AF5C98 PC1.0 0x00ADD098 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIEscortWaitDistanceInterior;
// GLOBAL PC1.2.1 0x00B36A98 XB1.2.1 ? PC1.2 0x00B36A98 PC1.1 0x00AF5BE8 PC1.0 0x00ADCDD0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIEscortWaitDistanceExterior;
// GLOBAL PC1.2.1 0x00B15800 XB1.2.1 0x82A75108 PC1.2 0x00B15800 PC1.1 0x00AFE9AC PC1.0 0x00AE512C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bUseBackgroundPathing;
// GLOBAL PC1.2.1 0x00B36A80 XB1.2.1 0x82A71A4C PC1.2 0x00B36A80 PC1.1 0x00AF5E68 PC1.0 0x00ADCCD8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iNumberActorsAllowedToFollowPlayer;

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00659010 XB1.2.1 0x824043E0 PC1.2 0x00658B40 PC1.1 0x00644860 PC1.0 0x00644AA0 XB1.0 ?.
void MiddleLowProcess::Update(MobileObject* apRef)
{
    char string[0x12C];
    Actor* object = (Actor*)apRef;
    if (!apRef)
        return;
    Actor* apActor = dynamic_cast<Actor*>((MobileObject*)apRef);
    float fHour = appCalendar.GetHour();
    if (apActor)
    {
        if (CheckforNewPackage(apActor, false))
        {
            ClearCurrentDataforProcess(apActor);
            apActor->AlertAccompanyToPackageChange();
            SetLocationForPackage(apActor);
        }
        TESPackage* ppack = pCurrentPackage;
        if (pCurrentPackage && pCurrentPackage->ePROCEDURE_TYPE != PACKAGE_PROCEDURE_NONE && !((pPlayer->GetisInJail() || pPlayer->bEscapedfromJail) && (ppack->GetWaiting())))
        {
            ResetTarget();
            PackageLocation* ploc = pCurrentPackage->GetPackageLocation();
            TESObjectREFR* pRef = 0;
            switch (Procedure_Action[pCurrentPackage->ePROCEDURE_TYPE][iCurrentProcedureIndex])
            {
            case 0:
            {
                if (ploc)
                    pRef = ploc->GetLocReference();
                if (!pCurrentPackage->IsActorAtLocation(apActor, false, -1.0f))
                {
                    TESGlobal* ptimescale = (TESGlobal*)TESForm::GetFormByNumericID(0x3A);
                    float fhour = appCalendar.GetHour();
                    if (fhour < apActor->GetLastTimeProcessed())
                        fhour += 24.0;
                    float ftimedelta = fhour - apActor->GetLastTimeProcessed();
                    ftimedelta = 3600.0 / ptimescale->GetValue() * ftimedelta;
                    float fradius = pCurrentPackage->GetRadiusofPackage(apActor, 1);
                    if (pCurrentPackage->GetPackType() == 5)
                        fradius = 0.0f;
                    MoveActorTowardsGoalTimeDelta(apActor, pCurrentPackage->GetLocationCoord(apActor), pCurrentPackage->GetLocationCell(apActor),
                            pCurrentPackage->GetLocationWorld(apActor), ftimedelta, fradius);
                }
                if (apActor->GetCurrentAIProcess()->GetProcessLevel() != PROCESS_TYPE_MIDDLE_LOW)
                    break;
                if (!pCurrentPackage->IsActorAtLocation(apActor, false, -1.0f))
                    break;
                if (!bLockedLocation)
                {
                    if (pCurrentPackage->GetLockDoorsAtLocation())
                        pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 5000.0f, apActor->GetLocationOnReference(), 5000.0f,
                                                   LowProcess::LockDoorsatLocation, (intptr_t)apActor);
                    bLockedLocation = 1;
                }
                if (pCurrentPackage->GetUnlockDoorsAtLocation())
                    pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 5000.0f, apActor->GetLocationOnReference(), 5000.0f,
                                               LowProcess::UnLockDoorsatLocation, (intptr_t)apActor);
                AddToProcedureIndexRunning(apActor, 1);
                if ((pRef && pRef->GetObjectReference() == pXMarkerHeading)
                    || (pCurrentPackage->GetPackageLocation() && pCurrentPackage->GetPackageLocation()->GetLocType() == PLT_EDITORLOC))
                {
                    float ftargetangle;
                    if (pRef)
                        ftargetangle = pRef->GetData()->Angle.z;
                    else
                        ftargetangle = apActor->GetStartingAngle().z;
                    apActor->SetHeading(ftargetangle);
                }
                break;
            }
            case 30:
                ProcessUseItemAt(apActor);
                break;
            case 35:
                ProcessChooseSpell(apActor);
                break;
            case 41:
                ProcessMovementBlockedWait(apActor);
                break;
            case 17:
                if (!pTarget)
                    SetTargetForPackage(apActor);
                if (pTarget && pTarget != pPlayer)
                    CreateFollowforEscort(apActor, ppack, 1);
                AddToProcedureIndexRunning(apActor, 1);
                break;
            case 27:
                ProcessAim(apActor);
                break;
            case 43:
                AddToProcedureIndexRunning(apActor, 2);
                break;
        
            case 28:
                ProcessNotify(apActor);
                break;
            case 26:
                ProcessCast(apActor);
                break;
            case 10:
                ProcessFlee(apActor);
                break;
            case 40:
                ProcessSummonCreatureDefend(apActor);
                break;
            case 36:
                ProcessFleeNonCombat(apActor);
                break;
            case 29:
                ProcessAccompany(apActor);
                break;
            case 32:
                ProcessAmbushWait(apActor);
                break;
            case 9:
                ProcessCombat(apActor);
                break;
            case 24:
                DismountTheHorse(apActor);
                break;
            case 23:
                MountTheHorse(apActor);
                break;
            case 14:
                ProcessActivate(apActor, false);
                break;
            case 3:
                ProcessAquire(apActor);
                break;
            case 8:
                ProcessAlarm(apActor);
                break;
            case 15:
                ProcessPursue(apActor, 0, 1, -1);
                break;
            case 2:
                ProcessActivate(apActor, true);
                break;
            case 1:
                if (pCurrentPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_AQUIRE_GENERIC)
                    AddToProcedureIndexRunning(apActor, -1);
                break;
            case 4:
                if (Interface::GetTargetREFR() == apActor)
                {
                    const char* packageName = PackageTypeNames[(SInt8)pCurrentPackage->GetPackType()];
                    sprintf(string, "%s is sleeping with %s", apActor->GetFullName(), packageName);
                    Interface::PrintLine(string);
                }
                break;
            case 5:
                if (Interface::GetTargetREFR() == apActor)
                {
                    const char* packageName = PackageTypeNames[(SInt8)pCurrentPackage->GetPackType()];
                    sprintf(string, "%s is eating with %s", apActor->GetFullName(), packageName);
                    Interface::PrintLine(string);
                }
                break;
            case 6:
                ProcessFollow(apActor, 1, -1, 0);
                break;
            case 13:
                if (!pTarget)
                    SetTargetForPackage(apActor);
                if (!pTarget || pTarget->GetDelete())
                {
                    AddToProcedureIndexRunning(apActor, 1);
                    break;
                }
                if (ppack->GetWaiting())
                {
                    if (!pPlayer->IsPlayerFollower(apActor) && pPlayer->GetNumberOfFollowers() < iNumberActorsAllowedToFollowPlayer.uValue.i)
                        ppack->SetWaiting(false);
                    break;
                }
                if (ppack->GetPackType() != 0x12)
                {
                    if (ppack->GetPackType() == 1)
                    {
                        float distance = (float)(SInt32)ppack->GetPackageTarget()->GetTargValue();
                        if (apActor->GetDistanceFromReference(pTarget, false) <= distance)
                            AddToProcedureIndexRunning(apActor, 1);
                        break;
                    }
                    pCurrentPackage->GetPackageTarget()->GetTargValue();
                    float fwaitdistance;
                    if (apActor->GetParentCell() && apActor->GetParentCell()->GetInterior())
                        fwaitdistance = *fAIEscortWaitDistanceInterior.GetFloatPtr();
                    else
                        fwaitdistance = *fAIEscortWaitDistanceExterior.GetFloatPtr();
                    if (!(apActor->GetDistanceFromReference(pTarget, false) <= fwaitdistance * 0.5f))
                        break;
                }
                AddToProcedureIndexRunning(apActor, 1);
                break;
            case 7:
                ProcessEscort(apActor);
                break;
            }
            if (apActor->GetCurrentProccesType() == PROCESS_TYPE_MIDDLE_LOW && pCurrentPackage
                && Procedure_Action[pCurrentPackage->ePROCEDURE_TYPE][this->iCurrentProcedureIndex] == 0x2C)
            {
                SetIsAggressor(0);
                if (pCurrentPackage && !pCurrentPackage->ePROCEDURE_TYPE && !pCurrentPackage->IsActorAtLocation(apActor, false, -1.0f))
                {
                    AddToProcedureIndexRunning(apActor, -1);
                    return;
                }
                Script::SetActionFlag(pCurrentPackage, apActor->GetExtra(), 0x400);
                if (pCurrentPackage && pCurrentPackage->GetOncePerDay())
                    apActor->GetExtra()->SetRunOnceExtraPackage(pCurrentPackage, appCalendar.GetDay());
                if (pCurrentPackage && pCurrentPackage->GetIsCreated())
                    apActor->EndInterruptPackage();
                if (Interface::GetTargetREFR() == apActor)
                {
                    const char* packageName = PackageTypeNames[(SInt8)pCurrentPackage->GetPackType()];
                    sprintf(string, "%s is done with %s", apActor->GetFullName(), packageName);
                    Interface::PrintLine(string);
                }
                if (pAquireObject)
                    operator delete((void*)pAquireObject);
                pAquireObject = 0;
                while (!ObjectList.IsEmpty())
                {
                    ObjectstoAquire* pobj = ObjectList.m_item;
                    if (pobj)
                        delete pobj;
                    ObjectList.Remove(pobj);
                }
                TESPackage* old = pCurrentPackage;
                if (old && !old->GetPackageSchedule()->GetDuration())
                {
                    SetCurrentPackage(apActor);
                    fPackageStartTime = fHour;
                    if (old != pCurrentPackage)
                        this->iCurrentProcedureIndex = 0;
                }
            }
        }
    }
    if (bUseBackgroundPathing.uValue.b && apActor && pPathBuilder)
    {
        if (pPathBuilder->ActorHasPathQueued(apActor))
            return;
        pPathBuilder->RemovePathForActor(apActor);
    }
    object->GetCurrentAIProcess()->ComputeLastTimeProcessed();
}

// FUNCTION PC1.2.1 0x006586F0 XB1.2.1 0x824085F8 PC1.2 0x00658220 PC1.1 0x00643FB0 PC1.0 0x006441F0 XB1.0 ?.
MiddleLowProcess::~MiddleLowProcess()
{
}

// FUNCTION PC1.2.1 0x00658970 XB1.2.1 0x82403D88 PC1.2 0x006584A0 PC1.1 0x00644840 PC1.0 0x00644A80 XB1.0 ?.
