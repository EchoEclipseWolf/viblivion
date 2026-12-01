// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/SpectatorPackage.cpp).
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSShared/BSFurnitureMarker.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include <intrin.h>
#include <malloc.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/AlarmPackage.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LipSyncBackgroundManager.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/SpectatorPackage.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicModelHitEffect.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/Animation.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffectDecal.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"
#include "TESShared/TES.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESTopic.h"
#include <time.h>
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <math.h>
#include <mbstring.h>
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/Interface/Tile.h"
#include <stdexcept>
#include <string>
#include "TESShared/BSSimpleList.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>

// True unless at least two actors take part.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool SpectatorEvent::IsActorListEmpty()
{
    return !pActorList || pActorList->ItemsInList() <= 1;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067B520 XB1.2.1 0x82431C38 PC1.2 0x0067AF00 PC1.1 0x00665580 PC1.0 0x00665690 XB1.0 ?.
void SpectatorPackage::Copy(TESForm* apCopy)
{
    TESPackage::Copy(apCopy);
    SpectatorPackage* pcopy = dynamic_cast<SpectatorPackage*>(apCopy);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067C830 XB1.2.1 0x82432170 PC1.2 0x0067C210 PC1.1 0x00666A10 PC1.0 0x00666B20 XB1.0 ?.
NiPoint3 SpectatorPackage::GetEventCenter()
{
    if (pSpecEvent)
    {
        ComputeCenterPoint();
        return pSpecEvent->EventCenter;
    }
    return NiPoint3::ZERO;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067B550 XB1.2.1 0x824321E8 PC1.2 0x0067AF30 PC1.1 0x00665900 PC1.0 0x00665A10 XB1.0 ?.
UInt16 SpectatorPackage::GetSaveSize()
{
    UInt16 result = TESPackage::GetSaveSize();
    result += 0x14;
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067B560 XB1.2.1 0x82432218 PC1.2 0x0067AF40 PC1.1 0x00665910 PC1.0 0x00665A20 XB1.0 ?.
void SpectatorPackage::SaveGame()
{
    TESPackage::SaveGame();
    SaveGameData(&fTimer, 4);
    SaveGameData(&DestLoc, 0xC);
    SaveGameData(&fConversationTimer, 4);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067B5A0 XB1.2.1 0x82432290 PC1.2 0x0067AF80 PC1.1 0x00665950 PC1.0 0x00665A60 XB1.0 ?.
void SpectatorPackage::LoadGame()
{
    TESPackage::LoadGame();
    LoadGameData(&fTimer, 4);
    LoadGameData(&DestLoc, 0xC);
    LoadGameData(&fConversationTimer, 4);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067B5E0 XB1.2.1 0x82432300 PC1.2 0x0067AFC0 PC1.1 0x00665990 PC1.0 0x00665AA0 XB1.0 ?.
void SpectatorPackage::InitLoadGame()
{
    TESPackage::InitLoadGame();
}

// GLOBAL PC1.2.1 0x00B37028 XB1.2.1 ? PC1.2 0x00B37028 PC1.1 0x00AF6008 PC1.0 0x00ADD190 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFleeDistanceExterior;

// FUNCTION PC1.2.1 0x0067CBC0 XB1.2.1 0x82430450 PC1.2 0x0067C5A0 PC1.1 0x006659A0 PC1.0 0x00665AB0 XB1.0 ?.
SpectatorEvent::SpectatorEvent()
{
    pActorList = new BSSimpleList<SpectatorEventActor*>;
    pLookatActor = 0;
    fCommentTimer = 0.0f;
    pSpecPackage = new SpectatorPackage(this);
    this->pSpecPackage->ePROCEDURE_TYPE = PACKAGE_PROCEDURE_OBSERVE_COMBAT;
}

// Whether the watched event is still running.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067CC60 XB1.2.1 0x82430638 PC1.2 0x0067C640 PC1.1 0x00666D90 PC1.0 0x00666EA0 XB1.0 ?.
bool SpectatorEvent::IsEventStillActive()
{
    bool bResult = true;
    if (pActorList)
    {
    bool ballactorsnotincombat = true;
    BSSimpleList<SpectatorEventActor*>* plist = this->pActorList;
    do
    {
        if (!plist->GetItem())
            break;
        SpectatorEventActor* pactor = plist->m_item;
        Actor* pact = (Actor*)pactor->pActor;
        if (ballactorsnotincombat)
            ballactorsnotincombat = !pact->IsInCombat(false);
        bool bTooFar = false;
        if (pact->IsFleeing(true))
        {
            FleePackage* pFleepack = (FleePackage*)pact->GetCurrentAIProcess()->GetPackageThatIsRunning();
            if (pFleepack->GetFleeSucceeded() != bTooFar
                && pact->GetDistanceFromReference(pFleepack->GetClosesActor(pact), false) > fFleeDistanceExterior.uValue.f)
                bTooFar = true;
        }
        if (pact != pPlayer
            && (pact->IsDead(false) || pact->GetDelete() || pact->TESForm::GetDisabled() || bTooFar))
        {
            plist->RemoveHead();
            delete pactor;
            plist = pActorList;
        }
        else
            plist = plist->m_pkNext;
    } while (plist);
    if (ballactorsnotincombat || IsActorListEmpty())
        bResult = false;
    }
    return bResult;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067B840 XB1.2.1 0x82430BF0 PC1.2 0x0067B220 PC1.1 0x00665C50 PC1.0 0x00665D60 XB1.0 ?.
void SpectatorEvent::SaveGame()
{
    SAVE_BLOCK_BEGIN_LOG();
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount, 2);
    for (BSSimpleList<SpectatorEventActor*>* plist = pActorList; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        SpectatorEventActor* peventActor = plist->m_item;
        UInt32 iactorID = peventActor->pActor->GetFormID();
        pSaveLoadGame->SaveNumericID(&iactorID, 4);
        pSaveLoadGame->SaveGameData(&peventActor->bBadGuy, 1);
        if (pSaveLoadGame->GetCurrentVersion() >= 0x39)
            pSaveLoadGame->SaveGameData(&peventActor->iTeam, 4);
        ++icount;
    }
    *pcount = (UInt16)icount;
    UInt32 iblockHeader = 0;
    if (pLookatActor)
        iblockHeader = this->pLookatActor->GetFormID();
    pSaveLoadGame->SaveNumericID(&iblockHeader, 4);
    UInt32 ipackageID = pSpecPackage->GetFormID();
    pSaveLoadGame->SaveNumericID(&ipackageID, 4);
    this->pSpecPackage->SaveGame();
    pSaveLoadGame->SaveGameData(&eEventType, 4);
    pSaveLoadGame->SaveGameData(&fEventRadius, 4);
    pSaveLoadGame->SaveGameData(&EventCenter, 0xC);
    pSaveLoadGame->SaveGameData(&fCommentTimer, 4);
    SAVE_BLOCK_END(0x147, ".\\AI\\SpectatorPackage.cpp");
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067BA90 XB1.2.1 0x82430E60 PC1.2 0x0067B470 PC1.1 0x00665EA0 PC1.0 0x00665FB0 XB1.0 ?.
void SpectatorEvent::LoadGame()
{
    LOAD_BLOCK_BEGIN_OUTER(0x14D, ".\\AI\\SpectatorPackage.cpp");
    UInt16 icount;
    pSaveLoadGame->LoadGameData(&icount, 2);
    for (SInt32 i = 0; i < icount; i++)
    {
        SpectatorEventActor* peventActor = new SpectatorEventActor;
        UInt32 iactorID;
        pSaveLoadGame->LoadNumericID(&iactorID, 4);
        peventActor->pActor = (Actor*)(TESObjectREFR*)(uintptr_t)iactorID;
        pSaveLoadGame->LoadGameData(&peventActor->bBadGuy, 1);
        if (pSaveLoadGame->GetCurrentVersion() >= 0x39)
            pSaveLoadGame->LoadGameData(&peventActor->iTeam, 4);
        pActorList->AddHead(peventActor);
    }
    UInt32 iactorID;
    pSaveLoadGame->LoadNumericID(&iactorID, 4);
    TESForm* pform = (TESForm*)(uintptr_t)iactorID;
    pLookatActor = (Actor*)pform;
    UInt32 ipackageID;
    pSaveLoadGame->LoadNumericID(&ipackageID, 4);
    pSaveLoadGame->ClearFormID(ipackageID);
    pSpecPackage->SetFormID(ipackageID, true);
    this->pSpecPackage->LoadGame();
    pSaveLoadGame->LoadGameData(&eEventType, 4);
    pSaveLoadGame->LoadGameData(&fEventRadius, 4);
    pSaveLoadGame->LoadGameData(&EventCenter, 0xC);
    pSaveLoadGame->LoadGameData(&fCommentTimer, 4);
    LOAD_BLOCK_END(0x176, ".\\AI\\SpectatorPackage.cpp");
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067BDD0 XB1.2.1 0x82431190 PC1.2 0x0067B7B0 PC1.1 0x006661A0 PC1.0 0x006662B0 XB1.0 ?.
void SpectatorEvent::InitLoadGame()
{
    BSSimpleList<SpectatorEventActor*>* plastList = 0;
    BSSimpleList<SpectatorEventActor*>* plist = pActorList;
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        SpectatorEventActor* peventActor = plist->m_item;
        TESObjectREFR* iactorID = peventActor->pActor;
        if (iactorID)
            peventActor->pActor = dynamic_cast<Actor*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)iactorID));
        if (!peventActor->pActor)
        {
            if (!plastList)
                plist->RemoveHead();
            else
            {
                plastList->Remove(peventActor);
                plist = plastList->m_pkNext;
            }
            delete peventActor;
        }
        else
        {
            plastList = plist;
            plist = plist->m_pkNext;
        }
    }
    if (pLookatActor)
        this->pLookatActor = dynamic_cast<Actor*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)this->pLookatActor));
    pSpecPackage->InitLoadGame();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067B730 XB1.2.1 0x82430A98 PC1.2 0x0067B110 PC1.1 0x00665B60 PC1.0 0x00665C70 XB1.0 ?.
UInt16 SpectatorEvent::GetSaveSize()
{
    UInt16 usSize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        usSize = 6;
    usSize += 2;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x39)
        usSize += pActorList->ItemsInList() * 9;
    if (pSaveLoadGame->GetCurrentVersion() < 0x39)
        usSize += this->pActorList->ItemsInList() * 5;
    usSize += 0x20;
    usSize += pSpecPackage->GetSaveSize();
    LOG_SAVE_SIZE(usSize, 0x117, ".\\AI\\SpectatorPackage.cpp");
    return usSize;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067CF00 XB1.2.1 0x82431320 PC1.2 0x0067C8E0 PC1.1 0x00667040 PC1.0 0x00667150 XB1.0 ?.
void AllSpectatorEvents::RemoveAllSpectatorEvents()
{
    BSSimpleList<SpectatorEvent*>* ptemp = pEvents;
    while (ptemp)
    {
        if (!ptemp->GetItem())
            break;
        SpectatorEvent* pEvent = ptemp->m_item;
        delete pEvent;
        ptemp->RemoveHead();
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067C000 XB1.2.1 0x82431610 PC1.2 0x0067B9E0 PC1.1 0x00666380 PC1.0 0x00666490 XB1.0 ?.
UInt16 AllSpectatorEvents::GetSaveSize()
{
    UInt16 isize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize = 6;
    isize += 2;
    for (BSSimpleList<SpectatorEvent*>* plist = pEvents; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        SpectatorEvent* pevent = plist->m_item;
        isize += pevent->GetSaveSize();
    }
    LOG_SAVE_SIZE(isize, 0x218, ".\\AI\\SpectatorPackage.cpp");
    return isize;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067C0D0 XB1.2.1 0x824316F8 PC1.2 0x0067BAB0 PC1.1 0x00666440 PC1.0 0x00666550 XB1.0 ?.
void AllSpectatorEvents::SaveGame()
{
    SAVE_BLOCK_BEGIN_LOG();
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount, 2);
    for (BSSimpleList<SpectatorEvent*>* plist = pEvents; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        plist->m_item->SaveGame();
        ++icount;
    }
    *pcount = icount;
    SAVE_BLOCK_END(0x233, ".\\AI\\SpectatorPackage.cpp");
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067D040 XB1.2.1 0x82431878 PC1.2 0x0067CA20 PC1.1 0x006665B0 PC1.0 0x006666C0 XB1.0 ?.
void AllSpectatorEvents::LoadGame()
{
    LOAD_BLOCK_BEGIN(0x239, ".\\AI\\SpectatorPackage.cpp");
    UInt16 icount;
    pSaveLoadGame->LoadGameData(&icount, 2);
    for (SInt32 i = 0; i < icount; i++)
    {
        SpectatorEvent* pevent = new SpectatorEvent;
        pevent->LoadGame();
        pEvents->AddHead(pevent);
    }
    LOAD_BLOCK_END(0x248, ".\\AI\\SpectatorPackage.cpp");
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067C230 XB1.2.1 ? PC1.2 0x0067BC10 PC1.1 0x00666860 PC1.0 0x00666970 XB1.0 ?.
void AllSpectatorEvents::InitLoadGame()
{
    for (BSSimpleList<SpectatorEvent*>* plist = pEvents; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        plist->m_item->InitLoadGame();
    }
}

// FUNCTION PC1.2.1 0x0067C260 XB1.2.1 ? PC1.2 0x0067BC40 PC1.1 0x006654F0 PC1.0 0x00665600 XB1.0 ?.
SpectatorPackage::SpectatorPackage(SpectatorEvent* apData)
{
    SetPackType(PTYPE_SPECTATOR);
    pSpecEvent = apData;
    DestLoc = NiPoint3::ZERO;
    fConversationTimer = 0.0f;
}

#include "TESShared/BSTimer.h"
#include "TESShared/GlobalFunc.h"
// GLOBAL PC1.2.1 0x00B36900 XB1.2.1 ? PC1.2 0x00B36900 PC1.1 0x00AF5B00 PC1.0 0x00ADCED8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAISocialchanceForConversation;
// GLOBAL PC1.2.1 0x00B36920 XB1.2.1 ? PC1.2 0x00B36920 PC1.1 0x00AF5EAC PC1.0 0x00ADCC20 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAISpectatorCommentTimer;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067C6E0 XB1.2.1 0x82431FA8 PC1.2 0x0067C0C0 PC1.1 0x006657D0 PC1.0 0x006658E0 XB1.0 ?.
void SpectatorPackage::MakeCombatComment(Actor* apActor, bool bflag)
{
    if (!bflag)
    {
        apActor->GetCurrentAIProcess()->SetGreetingFlag(0);
        apActor->ClearMoveMode(0x30);
        return;
    }
    SpectatorEvent* pData = pSpecEvent;
    if (pData->fCommentTimer > 0.0f)
    {
        pData->fCommentTimer = pData->fCommentTimer - appTimer.GetSeconds();
        return;
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: roll reduced up front
    SInt32 iRoll = Random() % 100;
    Actor* pTarget = (Actor*)pSpecEvent->GetLookAtActor();
    if (pTarget)
    {
        if (!apActor->GetCurrentAIProcess()->GetGreetingFlag())
        {
#else
    SInt32 iRoll = Random();
    Actor* pTarget = (Actor*)pSpecEvent->GetLookAtActor();
    if (pTarget)
    {
        if (!apActor->GetCurrentAIProcess()->GetGreetingFlag())
        {
            iRoll = iRoll % 100;
#endif
            if ((float)iRoll < fAISocialchanceForConversation.uValue.f && fConversationTimer <= 0.0f)
            {
                TESTopic* pTopic = TESTopic::GetTopic(DT_MISCELLANEOUS, 2);
                if (pTopic)
                {
                    apActor->SetDialogueItemTarget(pTarget);
                    apActor->GetCurrentAIProcess()->ProcessGreet(apActor, pTopic, 0, 0, 1);
                    fConversationTimer = *fAISpectatorCommentTimer.GetFloatPtr();
                    pSpecEvent->fCommentTimer = 10.0f;
                }
            }
        }
        fConversationTimer = fConversationTimer - appTimer.GetSeconds();
    }
}

// GLOBAL PC1.2.1 0x00B36B20 XB1.2.1 ? PC1.2 0x00B36B20 PC1.1 0x00AF5F5C PC1.0 0x00ADCDA8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIInteriorSpectatorDistance;
// GLOBAL PC1.2.1 0x00B36B10 XB1.2.1 ? PC1.2 0x00B36B10 PC1.1 0x00AF5DA0 PC1.0 0x00ADCF48 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIExteriorSpectatorDistance;
// GLOBAL PC1.2.1 0x00A2FC68 XB1.2.1 ? PC1.2 0x00A2FC68 PC1.1 0x009FC870 PC1.0 0x00A60F94 XB1.0 ?. Name src: inferred
extern double g_dBoltZero;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067B670 XB1.2.1 0x82430A10 PC1.2 0x0067B050 PC1.1 0x00665AA0 PC1.0 0x00665BB0 XB1.0 ?.
void SpectatorEvent::RemoveActorforEvent(Actor* apActor)
{
    for (BSSimpleList<SpectatorEventActor*>* plist = pActorList; plist; plist = plist->m_pkNext)
    {
        if (!plist->GetItem())
            return;
        SpectatorEventActor* peventactor = plist->m_item;
        if (peventactor->pActor == (TESObjectREFR*)apActor)
        {
            this->pActorList->Remove(peventactor);
            delete peventactor;
            return;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067BF80 XB1.2.1 ? PC1.2 0x0067B960 PC1.1 0x00666340 PC1.0 0x00666450 XB1.0 ?.
void AllSpectatorEvents::AddEvent(SpectatorEvent* apevent)
{
    pEvents->AddHead(apevent);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline SpectatorEventActor* FindEventMember(SpectatorEvent* apEvent, Actor* apActor)
{
    SpectatorEventActor* pResult = 0;
    for (BSSimpleList<SpectatorEventActor*>* pNode = apEvent->GetActorList(); pNode; pNode = pNode->m_pkNext)
    {
        if (!pNode->GetItem())
            break;
        SpectatorEventActor* pMember = pNode->GetItem();
        if (pMember->pActor == (TESObjectREFR*)apActor)
        {
            pResult = pMember;
            break;
        }
    }
    return pResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067BFD0 XB1.2.1 0x82431510 PC1.2 0x0067B9B0 PC1.1 0x00666350 PC1.0 0x00666460 XB1.0 ?.
void AllSpectatorEvents::RemoveEvent(SpectatorEvent* apevent)
{
    SpectatorEvent* pEvent = (SpectatorEvent*)apevent;
    pEvents->Remove(pEvent);
    if (pEvent)
    {
        delete pEvent;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067C310 XB1.2.1 0x82431A70 PC1.2 0x0067BCF0 PC1.1 0x006668B0 PC1.0 0x006669C0 XB1.0 ?.
void SpectatorPackage::ComputeCenterPoint()
{
    float fdistance = 0.0f;
    BSSimpleList<SpectatorEventActor*>* plist = pSpecEvent->GetActorList();
    SInt32 iCount = plist->ItemsInList();
    for (SInt32 i = 0; i < iCount; ++i)
    {
        Actor* pactor = (Actor*)plist->m_item->pActor;
        Actor* pFirst = pactor;
        for (BSSimpleList<SpectatorEventActor*>* ptemplist = pSpecEvent->GetActorList(); ptemplist; ptemplist = ptemplist->m_pkNext)
        {
            if (ptemplist->IsEmpty())
                break;
            SpectatorEventActor* pEntry = ptemplist->m_item;
            if (!pEntry->pActor)
                continue;
            NiPoint3 pointone;
            Actor* ptempactor = (Actor*)pEntry->pActor;
            NiPoint3 pointtwo = ptempactor->GetLocationOnReference();
            pointone = pFirst->GetLocationOnReference();
            NiPoint3 point = pointtwo - pointone;
            if (point.Length() > fdistance)
            {
                fdistance = point.Length();
                point.x = (pointtwo.x + pointone.x) * 0.5f;
                point.y = (pointtwo.y + pointone.y) * 0.5f;
                point.z = (pointtwo.z + pointone.z) * 0.5f;
                pSpecEvent->EventCenter = point;
            }
        }
        plist = plist->m_pkNext;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067C4A0 XB1.2.1 0x82431C88 PC1.2 0x0067BE80 PC1.1 0x006655B0 PC1.0 0x006656C0 XB1.0 ?.
NiPoint3 SpectatorPackage::GetMoveAwayPoint(Actor* apActor, bool abopposite)
{
    NiPoint3 direction;
    NiPoint3 loc = pSpecEvent->EventCenter;
    NiPoint3 actloc = apActor->GetLocationOnReference();
    double dBase;
    if (apActor->GetParentCell() && apActor->GetParentCell()->GetInterior())
        dBase = fAIInteriorSpectatorDistance.uValue.f;
    else
        dBase = fAIExteriorSpectatorDistance.uValue.f;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    float fDist = (float)(dBase * 2.0 + g_dBoltZero);
#else
    // 1.0/1.1 have no g_dBoltZero term here.
    float fDist = (float)(dBase * 2.0);
#endif
    if (abopposite)
        direction = loc - actloc;
    else
        direction = actloc - loc;
    direction.Unitize();
    direction = direction * fDist + actloc;
    if (apActor->GetParentCell() && apActor->GetParentCell()->GetInterior())
    {
        TESObjectCELL* pCell = apActor->GetParentCell();
        direction = apActor->GetaPointOnThePathGrid(direction, pCell, 0, 0, 0);
    }
    DestLoc = direction;
    return direction;
}

// FUNCTION PC1.2.1 0x0067B5F0 XB1.2.1 0x82430540 PC1.2 0x0067AFD0 PC1.1 0x00665A20 PC1.0 0x00665B30 XB1.0 ?.
SpectatorEvent::~SpectatorEvent()
{
    g_processManager.NullOutSpectatorPackage(this);
    SpectatorEventActor* item;
    while (pActorList && pActorList->GetItem() && (item = pActorList->m_item) != 0)
    {
        delete item;
        this->pActorList->RemoveHead();
    }
    delete pActorList;
    // The field holds the event's package.
    pSpecPackage->SetIsCreated(1);
    delete this->pSpecPackage;
}

// Starts or stops looking at the spectated actor.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067C7F0 XB1.2.1 ? PC1.2 0x0067C1D0 PC1.1 0x006658C0 PC1.0 0x006659D0 XB1.0 ?.
void SpectatorPackage::LookAtCombatant(Actor* apActor, bool bflag)
{
    if (!bflag)
    {
        apActor->GetCurrentAIProcess()->ClearActionHeadTrackTarget();
        return;
    }
    TESObjectREFR* pact = (TESObjectREFR*)pSpecEvent->GetLookAtActor();
    if (pact)
        apActor->GetCurrentAIProcess()->SetActionHeadTrackTarget(pact);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067CB50 XB1.2.1 0x824326E8 PC1.2 0x0067C530 PC1.1 0x00666D30 PC1.0 0x00666E40 XB1.0 ?.
bool AllSpectatorEvents::IsActorBadGuy(Actor* apActor)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    if (apActor->GetActorBase(false)->IsInEvilFactionsOnly())
        return true;
#endif
    for (BSSimpleList<SpectatorEvent*>* plist = pEvents; plist && plist->GetItem(); plist = plist->m_pkNext)
    {
        SpectatorEventActor* pevent = FindEventMember(plist->GetItem(), apActor);
        if (pevent && pevent->bBadGuy)
            return true;
    }
    return false;
}

void FormHeap_Free(void* apMemory);

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067CDB0 XB1.2.1 0x82430840 PC1.2 0x0067C790 PC1.1 0x00666EE0 PC1.0 0x00666FF0 XB1.0 ?.
void SpectatorEvent::AddActorToEvent(Actor* apActor, bool abBadGuy, char aiTeam)
{
    if (!apActor)
        return;
    SpectatorEventActor* peventactor = (SpectatorEventActor*)FormHeap_Allocate(sizeof(SpectatorEventActor));
    bool bflag;
    if (apActor->IsActoraGuard() && (pPlayer->bBeingChased || pPlayer->bEscapedfromJail))
    {
        apActor->GetCurrentAIProcess()->SetIsAggressor(0);
        bflag = false;
    }
    else if (apActor == pPlayer && (pPlayer->bBeingChased || pPlayer->bEscapedfromJail))
        bflag = true;
    else
        bflag = abBadGuy;
    peventactor->bBadGuy = bflag;
    peventactor->pActor = apActor;
    peventactor->iTeam = 0;
    if ((SInt8)aiTeam != -1)
        peventactor->iTeam = (SInt8)aiTeam;
    else
    {
        {
        abBadGuy = false;
        BSSimpleList<SpectatorEventActor*>* plist = pActorList;
        SInt32 icheck = 0;
        while (plist)
        {
            SpectatorEventActor* ptempeventactor = plist->m_item;
            if (!ptempeventactor)
                break;
            icheck = peventactor->iTeam;
            if (apActor->GetDisposition((Actor*)ptempeventactor->pActor) >= 0x50
                && (!((Actor*)ptempeventactor->pActor)->GetCombatController()
                    || !((Actor*)ptempeventactor->pActor)->GetCombatController()->IsActoraCombatTarget(apActor)))
            {
                peventactor->iTeam = ptempeventactor->iTeam;
                abBadGuy = true;
            }
            plist = plist->m_pkNext;
            icheck++;
        }
        if (!abBadGuy)
            peventactor->iTeam = icheck;
        }
    }
    if (this->pActorList && !IsActorInEvent(apActor, 0))
        pActorList->AddHead(peventactor);
    else
        FormHeap_Free(peventactor);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067B6B0 XB1.2.1 ? PC1.2 0x0067B090 PC1.1 0x00665AE0 PC1.0 0x00665BF0 XB1.0 ?.
SpectatorEventActor* SpectatorEvent::IsActorInEvent(Actor* apActor, SInt32* aiPos)
{
    SpectatorEventActor* pActorevent = 0;
    SInt32 igoodGuyCount = 0;
    SInt32 ibadGuyCount = 0;
    for (BSSimpleList<SpectatorEventActor*>* plist = pActorList; plist; plist = plist->m_pkNext)
    {
        if (!plist->GetItem())
            break;
        SpectatorEventActor* peventactor = plist->GetItem();
        if (peventactor->pActor == (TESObjectREFR*)apActor)
        {
            pActorevent = peventactor;
            break;
        }
        if (peventactor->bBadGuy)
            ibadGuyCount++;
        else
            igoodGuyCount++;
    }
    if (aiPos && pActorevent)
        *aiPos = pActorevent->bBadGuy ? ibadGuyCount : igoodGuyCount;
    return pActorevent;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067C660 XB1.2.1 0x82431EC8 PC1.2 0x0067C040 PC1.1 0x00665760 PC1.0 0x00665870 XB1.0 ?.
NiPoint3 SpectatorPackage::GetDestinationPoint(Actor* apActor)
{
    if (DestLoc.y == FLT_MAX || DestLoc.x == FLT_MAX || DestLoc.z == FLT_MAX || DestLoc == NiPoint3::ZERO)
    {
        GetMoveAwayPoint(apActor, false);
    }
    return DestLoc;
}

namespace AiFormulas { SInt32 WantsEngageCombat(SInt32 disposition, SInt32 aiDispTowardTargetCombatant, SInt32 value, float distance, bool abTargetInCombat, bool abCreature, bool abIsACrime, SInt32 aiResponsibility); }

// INIT PC1.2.1 0x009FE610 XB1.2.1 ? PC1.2 0x009FE330 PC1.1 0x009D1BF0 PC1.0 0x009C18C0 XB1.0 ?.
// DEST PC1.2.1 0x00A25DB0 XB1.2.1 ? PC1.2 0x00A25AD0 PC1.1 0x009FA050 PC1.0 0x009E89D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3BDB0 XB1.2.1 0x82AF35AC PC1.2 0x00B3BDB0 PC1.1 0x00AFE59C PC1.0 0x00AE4DC4 XB1.0 ?. Name src: OR PDB
AllSpectatorEvents SpectatorEventsRunning;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067B710 XB1.2.1 ? PC1.2 0x0067B0F0 PC1.1 0x00665B40 PC1.0 0x00665C50 XB1.0 ?.
SInt32 SpectatorEvent::GetActorCount()
{
    SInt32 icount = pActorList->ItemsInList();
    return icount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067CF50 XB1.2.1 0x824313A0 PC1.2 0x0067C930 PC1.1 0x00667090 PC1.0 0x006671A0 XB1.0 ?.
BSSimpleList<SpectatorEvent*>* AllSpectatorEvents::IsEventinSpectatorList(PTYPE aetype, Actor* apActor)
{
    if (Main::GetSceneIsComplex())
        return new BSSimpleList<SpectatorEvent*>;
    BSSimpleList<SpectatorEvent*>* pretList = new BSSimpleList<SpectatorEvent*>;
    BSSimpleList<SpectatorEvent*>* plist = pEvents;
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        SpectatorEvent* pevent = plist->m_item;
        bool bHead = plist == pEvents;
        plist = plist->m_pkNext;
        if (!pevent->IsEventStillActive())
        {
            RemoveEvent(pevent);
            if (bHead)
                plist = pEvents;
        }
        else if (aetype == pevent->eEventType)
        {
            for (BSSimpleList<SpectatorEventActor*>* pFind = pevent->GetActorList(); pFind && pFind->GetItem(); pFind = pFind->m_pkNext)
            {
                if (pFind->m_item->pActor == (TESObjectREFR*)apActor)
                {
                    pretList->AddHead(pevent);
                    break;
                }
            }
        }
    }
    return pretList;
}

// FUNCTION PC1.2.1 0x0067BEC0 XB1.2.1 0x82A21770 PC1.2 0x0067B8A0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
AllSpectatorEvents::~AllSpectatorEvents()
{
    pEvents->RemoveAll();
    delete pEvents;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067BF00 XB1.2.1 ? PC1.2 0x0067B8E0 PC1.1 0x006662C0 PC1.0 0x006663D0 XB1.0 ?.
void AllSpectatorEvents::RemoveActor(Actor* apActor)
{
    BSSimpleList<SpectatorEvent*>* plist = pEvents;
    while (plist)
    {
        SpectatorEvent* ptempevent = plist->m_item;
        if (!ptempevent)
            return;
        if (ptempevent->GetLookAtActor() == (TESForm*)apActor)
            ptempevent->SetLookAtActor(0);
        bool bFound = false;
        for (BSSimpleList<SpectatorEventActor*>* pFind = ptempevent->GetActorList(); pFind && pFind->m_item; pFind = pFind->m_pkNext)
        {
            if (pFind->m_item->pActor == (TESObjectREFR*)apActor)
            {
                bFound = true;
                break;
            }
        }
        if (bFound)
        {
            for (BSSimpleList<SpectatorEventActor*>* pFind = ptempevent->GetActorList(); pFind && pFind->m_item; pFind = pFind->m_pkNext)
            {
                SpectatorEventActor* pMember = pFind->m_item;
                if (pMember->pActor == (TESObjectREFR*)apActor)
                {
                    ((BSSimpleList<void*>*)ptempevent->GetActorList())->Remove(pMember);
                    delete pMember;
                    break;
                }
            }
            plist = pEvents;
        }
        else
            plist = plist->m_pkNext;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool FleePackage::GetFleeSucceeded()
{
    return bFleeSucceeded ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSSimpleList<SpectatorEventActor*>* SpectatorEvent::GetActorList()
{
    return pActorList;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067C880 XB1.2.1 0x82432308 PC1.2 0x0067C260 PC1.1 0x00666A70 PC1.0 0x00666B80 XB1.0 ?.
BSSimpleList<SpectatorEventActor*>* AllSpectatorEvents::GetActorsOnTeam(Actor* apActor, PROCESS_TYPE aeProcessType)
{
    BSSimpleList<SpectatorEvent*>* plist = pEvents;
    BSSimpleList<SpectatorEventActor*>* pTeamMates = 0;
    bool bmatchProcessType = false;
    if (aeProcessType != PROCESS_TYPE_COUNT && aeProcessType != PROCESS_TYPE_NONE)
        bmatchProcessType = true;
    for (;; plist = plist->m_pkNext)
    {
        if (!plist)
            break;
        SpectatorEvent* pevent = plist->m_item;
        if (!pevent)
            break;
        BSSimpleList<SpectatorEventActor*>* pactlist = pevent->GetActorList();
        SpectatorEventActor* pact = pevent->IsActorInEvent(apActor, 0);
        if (!pact)
        {
            BSSimpleList<SpectatorEventActor*>* pNode = pevent->GetActorList();
            while (pNode)
            {
                SpectatorEventActor* pMember = pNode->m_item;
                if (!pMember)
                    break;
                Actor* pOther = (Actor*)pMember->pActor;
                if (pOther && pOther->GetCurrentAIProcess()
                    && (pOther->GetCurrentAIProcess()->GetCommandingActor() == apActor
                        || (apActor->GetCurrentAIProcess() && apActor->GetCurrentAIProcess()->GetCommandingActor() == (Actor*)pMember->pActor)))
                {
                    if (!pTeamMates)
                        pTeamMates = new BSSimpleList<SpectatorEventActor*>;
                    pTeamMates->AddHead(pMember);
                }
                pNode = pNode->m_pkNext;
            }
            continue;
        }
        for (BSSimpleList<SpectatorEventActor*>* pNode = pactlist; pNode; pNode = pNode->m_pkNext)
        {
            SpectatorEventActor* pMember = pNode->m_item;
            if (!pMember)
                break;
            if ((Actor*)pMember->pActor == apActor || pMember->bBadGuy != pact->bBadGuy)
                continue;
            if (bmatchProcessType)
            {
                Actor* pRef = (Actor*)pMember->pActor;
                if (!pRef->GetCurrentAIProcess() || pRef->GetCurrentAIProcess()->GetProcessLevel() != (UInt32)aeProcessType)
                    continue;
            }
            Actor* ptmpTarget = (Actor*)pMember->pActor;
            Actor* ptmpActor = apActor;
            bool bTeam = true;
            if (!ptmpTarget || !ptmpTarget->GetCurrentAIProcess() || (ptmpTarget->GetCurrentAIProcess()->GetCommandingActor() != ptmpActor
                && (!ptmpActor->GetCurrentAIProcess() || ptmpActor->GetCurrentAIProcess()->GetCommandingActor() != ptmpTarget)))
            {
                if (ptmpTarget->GetCurrentAIProcess() && ptmpTarget->GetCurrentAIProcess()->GetCommandingActor())
                    ptmpTarget = ptmpTarget->GetCurrentAIProcess()->GetCommandingActor();
                if (ptmpActor->GetCurrentAIProcess() && ptmpActor->GetCurrentAIProcess()->GetCommandingActor())
                {
                    ptmpActor = ptmpActor->GetCurrentAIProcess()->GetCommandingActor();
                    if (ptmpActor == pPlayer)
                    {
                        ptmpActor = ptmpTarget;
                        ptmpTarget = pPlayer;
                    }
                }
                bTeam = AiFormulas::WantsEngageCombat(ptmpTarget->GetDisposition(ptmpActor), 0, ptmpTarget->GetActorValue(ActorValue::AGGRESSION),
                        ptmpTarget->GetDistanceFromReference(ptmpActor, false), ptmpTarget->IsInCombat(true), ptmpTarget->IsCreature(), false, 0x64) <= 0;
            }
            if (bTeam)
            {
                pMember->iTeam = pact->iTeam;
                if (!pTeamMates)
                    pTeamMates = new BSSimpleList<SpectatorEventActor*>;
                pTeamMates->AddHead(pMember);
            }
        }
    }
    return pTeamMates;
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00665570 PC1.0 0x00665680 XB1.0 ?.
