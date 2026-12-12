// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESAIForm.cpp).
#ifdef VIBLIVION_OBSE
#include "OBSE/PortableSkills.h"
#endif
#include "BSShared/BSAssert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include <malloc.h>
#include <math.h>
#include "Oblivion/AI/Actor.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/BSString.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/Package.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataGrass.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionDataWeather.h"
#include "TESShared/RegionSystem/TESRegionGrassObject.h"
#include "TESShared/RegionSystem/TESRegionGrassObjectList.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESGrass.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESSaveLoadGame.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009DBE90 XB1.2.1 ? PC1.2 0x009DBBB0 PC1.1 0x0099EF70 PC1.0 0x0099BC70 XB1.0 ?.
// DEST PC1.2.1 0x00A184A0 XB1.2.1 ? PC1.2 0x00A181C0 PC1.1 0x009F00A0 PC1.0 0x009DEA50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05DC0 XB1.2.1 ? PC1.2 0x00B05DC0 PC1.1 0x00AEDB64 PC1.0 0x00AD79B4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bFixAIPackagesOnLoad("bFixAIPackagesOnLoad:General", false);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00468160 XB1.2.1 0x8218EDE0 PC1.2 0x00468000 PC1.1 0x00461D80 PC1.0 0x00461D20 XB1.0 ?.
void TESAIForm::InitializeDataComponent()
{
    memset(&AIData, 0, sizeof(AIData));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00468170 XB1.2.1 0x8218EDF8 PC1.2 0x00468010 PC1.1 0x00461D90 PC1.0 0x00461D30 XB1.0 ?.
void TESAIForm::ClearDataComponent()
{
    AIPackList.FreePackageList();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004684E0 XB1.2.1 0x8218EED0 PC1.2 0x00468390 PC1.1 0x00461F30 PC1.0 0x00461F00 XB1.0 ?.
void TESAIForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESAIForm* pCopy = dynamic_cast<TESAIForm*>(apCopyFC);
    if (!pCopy)
        return;
    SetAggression(pCopy->AIData.cAggression);
    SetConfidence(pCopy->AIData.cConfidence);
    SetEnergy(pCopy->AIData.cEnergy);
    SetResponsibility(pCopy->AIData.cResponsibility);
    AIData.iServiceFlags = pCopy->AIData.iServiceFlags;
    SetTrainingSkill(pCopy->GetTrainingSkill());
    AIData.cTrainingLevel = pCopy->AIData.cTrainingLevel;
    AIPackList.Copy(&pCopy->AIPackList);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00468300 XB1.2.1 0x8218F028 PC1.2 0x004681B0 PC1.1 0x00461FD0 PC1.0 0x00461FF0 XB1.0 ?.
bool TESAIForm::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESAIForm* pCompare = dynamic_cast<TESAIForm*>(apCompareFC);
    if (!pCompare)
        return true;
    else if (AIData.cAggression != pCompare->AIData.cAggression)
        return true;
    else if (AIData.cConfidence != pCompare->AIData.cConfidence)
        return true;
    else if (AIData.cEnergy != pCompare->AIData.cEnergy)
        return true;
    else if (AIData.cResponsibility != pCompare->AIData.cResponsibility)
        return true;
    else if (AIData.iServiceFlags != pCompare->AIData.iServiceFlags)
        return true;
    else if (GetTrainingSkill() != pCompare->GetTrainingSkill())
        return true;
    else if (AIData.cTrainingLevel != pCompare->AIData.cTrainingLevel)
        return true;
    else
        return AIPackList.Compare(&pCompare->AIPackList) ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00468390 XB1.2.1 0x8218F3D8 PC1.2 0x00468240 PC1.1 0x00462140 PC1.0 0x00462170 XB1.0 ?.
void TESAIForm::AddChange(UInt32 aiChange)
{
    TESForm* pform = dynamic_cast<TESForm*>(this);
    if (!pform)
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESAIForm.cpp", 1177);
    else
        pform->AddChange(aiChange);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004683C0 XB1.2.1 0x8218F438 PC1.2 0x00468270 PC1.1 0x00462170 PC1.0 0x004621B0 XB1.0 ?.
UInt16 TESAIForm::GetSaveSize(UInt32 aiFlags)
{
    UInt16 size = 0;
    if (aiFlags & kModified_AIData)
        size += 4;
    return size;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004683E0 XB1.2.1 0x8218F450 PC1.2 0x00468290 PC1.1 0x00462190 PC1.0 0x004621D0 XB1.0 ?.
void TESAIForm::SaveGame(UInt32 aiFlags)
{
    if (aiFlags & kModified_AIData)
    {
        pSaveLoadGame->SaveGameData(&AIData.cAggression, 1);
        pSaveLoadGame->SaveGameData(&AIData.cConfidence, 1);
        pSaveLoadGame->SaveGameData(&AIData.cEnergy, 1);
        pSaveLoadGame->SaveGameData(&AIData.cResponsibility, 1);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468440 XB1.2.1 0x8218F4D0 PC1.2 0x004682F0 PC1.1 0x004621F0 PC1.0 0x00462230 XB1.0 ?.
void TESAIForm::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    if (aiFlags & kModified_AIData)
    {
        pSaveLoadGame->LoadGameData(&AIData.cAggression, 1);
        pSaveLoadGame->LoadGameData(&AIData.cConfidence, 1);
        pSaveLoadGame->LoadGameData(&AIData.cEnergy, 1);
        pSaveLoadGame->LoadGameData(&AIData.cResponsibility, 1);
    }
}

// GLOBAL PC1.2.1 0x00B05DC0 XB1.2.1 ? PC1.2 0x00B05DC0 PC1.1 0x00AEDB64 PC1.0 0x00AD79B4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bFixAIPackagesOnLoad;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00538910 XB1.2.1 ? PC1.2 0x00468020 PC1.1 0x0052D270 PC1.0 0x0052D7E0 XB1.0 ?.
UInt8 TESAIForm::GetAggression()
{
    return AIData.cAggression;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004681A0 XB1.2.1 ? PC1.2 0x00468050 PC1.1 0x00461DC0 PC1.0 0x00461D60 XB1.0 ?.
UInt8 TESAIForm::GetConfidence()
{
    return AIData.cConfidence;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004681D0 XB1.2.1 ? PC1.2 0x00468080 PC1.1 0x00461DF0 PC1.0 0x00461D90 XB1.0 ?.
UInt8 TESAIForm::GetEnergy()
{
    return AIData.cEnergy;
}

// FUNCTION PC1.2.1 0x004684A0 XB1.2.1 ? PC1.2 0x00468350 PC1.1 0x00462250 PC1.0 0x00462290 XB1.0 ?.
TESAIForm::TESAIForm()
{
    memset(&AIData, 0, sizeof(AIData));
}

// FUNCTION PC1.2.1 0x00468150 XB1.2.1 ? PC1.2 0x00467FF0 PC1.1 0x00461D70 PC1.0 0x00461D10 XB1.0 ?.
TESAIForm::~TESAIForm()
{
    AIPackList.FreePackageList();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468180 XB1.2.1 ? PC1.2 0x00468030 PC1.1 0x00461DA0 PC1.0 0x00461D40 XB1.0 ?.
void TESAIForm::SetAggression(UInt8 acAggression)
{
    AIData.cAggression = acAggression;
    AddChange(kModified_AIData);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004681B0 XB1.2.1 ? PC1.2 0x00468060 PC1.1 0x00461DD0 PC1.0 0x00461D70 XB1.0 ?.
void TESAIForm::SetConfidence(UInt8 acConfidence)
{
    AIData.cConfidence = acConfidence;
    AddChange(kModified_AIData);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004681E0 XB1.2.1 ? PC1.2 0x00468090 PC1.1 0x00461E00 PC1.0 0x00461DA0 XB1.0 ?.
void TESAIForm::SetEnergy(UInt8 acEnergy)
{
    AIData.cEnergy = acEnergy;
    AddChange(kModified_AIData);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00468200 XB1.2.1 ? PC1.2 0x004680B0 PC1.1 0x00461E20 PC1.0 0x00461DC0 XB1.0 ?.
UInt8 TESAIForm::GetResponsibility()
{
    return AIData.cResponsibility;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468210 XB1.2.1 ? PC1.2 0x004680C0 PC1.1 0x00461E30 PC1.0 0x00461DD0 XB1.0 ?.
void TESAIForm::SetResponsibility(UInt8 acResponsibility)
{
    AIData.cResponsibility = acResponsibility;
    AddChange(kModified_AIData);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468240 XB1.2.1 ? PC1.2 0x004680F0 PC1.1 0x00461E60 PC1.0 0x00461DF0 XB1.0 ?.
bool TESAIForm::GetOffersService(UInt32 aiServeFlag)
{
    return (AIData.iServiceFlags & aiServeFlag) ? true : false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00468250 XB1.2.1 ? PC1.2 0x00468100 PC1.1 0x00461E70 PC1.0 0x00461E00 XB1.0 ?.
ActorValue::Index TESAIForm::GetTrainingSkill()
{
    ActorValue::Index eskill = (ActorValue::Index)(AIData.cTrainingSkill + 0xC);
#ifdef VIBLIVION_OBSE
    if (PortableSkills::Find(eskill)) return eskill;
#endif
    BS_ASSERT_LINE(ActorValue::IsSkill(eskill), "C:\\Projects\\tes4\\TES Shared\\TESAIForm.cpp", 218);
    return eskill;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004684C0 XB1.2.1 ? PC1.2 0x00468370 PC1.1 0x00461E80 PC1.0 0x00461E30 XB1.0 ?.
void TESAIForm::SetTrainingSkill(ActorValue::Index aeSkill)
{
#ifdef VIBLIVION_OBSE
    if (PortableSkills::Find(aeSkill)) {
        AIData.cTrainingSkill = static_cast<UInt8>(aeSkill - ActorValue::SKILL_START);
        return;
    }
#endif
    BS_ASSERT_LINE(ActorValue::IsSkill(aeSkill), "C:\\Projects\\tes4\\TES Shared\\TESAIForm.cpp", 227);
    if (ActorValue::IsSkill(aeSkill))
        AIData.cTrainingSkill = aeSkill - 0xC;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468280 XB1.2.1 0x8218EE00 PC1.2 0x00468130 PC1.1 0x00461EC0 PC1.0 0x00461E90 XB1.0 ?.
void TESAIForm::SetAIData(AIDATA* pAIData)
{
    if (pAIData)
    {
        AIData.cAggression = pAIData->cAggression;
        AddChange(CHANGE_ACTOR_BASE_AIDATA);
        AIData.cConfidence = pAIData->cConfidence;
        AddChange(CHANGE_ACTOR_BASE_AIDATA);
        AIData.cEnergy = pAIData->cEnergy;
        AddChange(CHANGE_ACTOR_BASE_AIDATA);
        AIData.cResponsibility = pAIData->cResponsibility;
        AddChange(CHANGE_ACTOR_BASE_AIDATA);
        AIData.iServiceFlags = pAIData->iServiceFlags;
        AIData.cTrainingSkill = pAIData->cTrainingSkill;
        AIData.cTrainingLevel = pAIData->cTrainingLevel;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468590 XB1.2.1 ? PC1.2 0x00468440 PC1.1 0x00462050 PC1.0 0x00462080 XB1.0 ?.
void TESAIForm::InitItem(TESForm* apOwner)
{
    if (!bFixAIPackagesOnLoad.uValue.b)
        AIPackList.InitItem(apOwner);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468380 XB1.2.1 ? PC1.2 0x00468230 PC1.1 0x00462070 PC1.0 0x004620A0 XB1.0 ?.
void TESAIForm::AddPackage(TESPackage* apPack)
{
    AIPackList.AddPackage(apPack);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468670 XB1.2.1 ? PC1.2 0x00468520 PC1.1 0x00462280 PC1.0 0x004622C0 XB1.0 ?.
TESPackage* TESAIForm::GetCurrentPackage(Actor* apActor)
{
    TESPackage* pPackage = 0;
    if (apActor)
    {
        TESActorBase* pactorbase = apActor->GetActorBase(true);
        if (pactorbase)
        {
            TESAIForm* paiform = pactorbase;
            if (paiform)
            {
                if (paiform->AIPackList.IsEmpty())
                {
                    paiform = apActor->GetActorBase(false);
                }
                if (paiform)
                    pPackage = paiform->AIPackList.FindCurrentPackage(apActor);
            }
        }
    }
    return pPackage;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004686C0 XB1.2.1 0x8218F1C8 PC1.2 0x00468570 PC1.1 0x004622D0 PC1.0 0x00462310 XB1.0 ?.
void TESAIForm::GetMissedPackages(Actor* apActor, BSSimpleList<TESPackage*>* apPacks, float afStartdate, float afhour)
{
    if (apActor)
    {
        TESActorBase* pactorbase = apActor->GetActorBase(true);
        if (pactorbase)
        {
            TESAIForm* paiform = pactorbase;
            if (paiform)
            {
                if (paiform->AIPackList.IsEmpty())
                {
                    pactorbase = apActor->GetActorBase(false);
                    if (!pactorbase)
                        return;
                    paiform = pactorbase;
                }
                if (paiform)
                    paiform->AIPackList.FindMissedPackages(apActor, apPacks, afStartdate, afhour);
            }
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004685B0 XB1.2.1 0x8218F2A0 PC1.2 0x00468460 PC1.1 0x00462080 PC1.0 0x004620B0 XB1.0 ?.
bool TESAIForm::SellBuysItem(TESObject* apObject)
{
    bool abflag = false;
    switch (apObject->GetFormType())
    {
    case WEAP_ID:
    case AMMO_ID:
        abflag = AIData.iServiceFlags & 1;
        break;
    case ARMO_ID:
        abflag = ((UInt8)AIData.iServiceFlags >> 1) & 1;
        break;
    case CLOT_ID:
        abflag = ((UInt8)AIData.iServiceFlags >> 2) & 1;
        break;
    case BOOK_ID:
        abflag = ((UInt8)AIData.iServiceFlags >> 3) & 1;
        break;
    case INGR_ID:
        abflag = ((UInt8)AIData.iServiceFlags >> 4) & 1;
        break;
    case LIGH_ID:
        abflag = ((UInt8)AIData.iServiceFlags >> 7) & 1;
        break;
    case APPA_ID:
        abflag = (AIData.iServiceFlags >> 8) & 1;
        break;
    case MISC_ID:
    case SLGM_ID:
        abflag = (AIData.iServiceFlags >> 10) & 1;
        break;
    case ALCH_ID:
        abflag = (AIData.iServiceFlags >> 13) & 1;
        break;
    }
    return abflag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00468260 XB1.2.1 ? PC1.2 0x00468110 PC1.1 0x00461EA0 PC1.0 0x00461E70 XB1.0 ?.
UInt8 TESAIForm::GetTrainingSkillLevel()
{
    return AIData.cTrainingLevel;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00468230 XB1.2.1 ? PC1.2 F0x004680E0 PC1.1 F0x00461E50 PC1.0 F0x00668B30 XB1.0 ?.
void TESAIForm::SetServiceFlags(UInt32 aiServeFlags)
{
    AIData.iServiceFlags = aiServeFlags;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468270 XB1.2.1 ? PC1.2 0x00468120 PC1.1 0x00461EB0 PC1.0 0x00461E80 XB1.0 ?.
void TESAIForm::SetTrainingSkillLevel(UInt8 aiVal)
{
    AIData.cTrainingLevel = aiVal;
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468230 XB1.2.1 0x8262CF58 PC1.2 0x004680E0 PC1.1 0x00461E50 PC1.0 0x00668B30 XB1.0 ?.
void TESRegionGrassObject::SetParentTexture(TESLandTexture* apLandTexture)
{
    pParent = (TESLandTexture*)apLandTexture;
}
