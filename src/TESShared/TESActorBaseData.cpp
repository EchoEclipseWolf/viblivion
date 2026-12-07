// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESActorBaseData.cpp).
#include "BSShared/BSAssert.h"
#include <float.h>
#include <intrin.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESSaveLoadGame.h"
#include <time.h>

// FUNCTION PC1.2.1 0x00467320 XB1.2.1 ? PC1.2 0x004671C0 PC1.1 0x00461120 PC1.0 0x004610B0 XB1.0 ?.
TESActorBaseData::TESActorBaseData()
{
    actorData.iActorBaseFlags = 0;
    actorData.usSpellPoints = 50;
    actorData.usFatigue = 50;
    actorData.usBartergold = 0;
    actorData.sLevel = 1;
    actorData.sCalcLevelMin = 0;
    actorData.sCalcLevelMax = 0;
    pDeathItem = 0;
}

// FUNCTION PC1.2.1 0x00468140 XB1.2.1 ? PC1.2 0x00467FE0 PC1.1 0x00461D60 PC1.0 0x00461D00 XB1.0 ?.
TESActorBaseData::~TESActorBaseData()
{
    ClearFactionList();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00467240 XB1.2.1 0x8218DB28 PC1.2 0x004670E0 PC1.1 0x00460F40 PC1.0 0x00460EE0 XB1.0 ?.
void TESActorBaseData::InitializeDataComponent()
{
    actorData.iActorBaseFlags = 0;
    actorData.usSpellPoints = 50;
    actorData.usFatigue = 50;
    actorData.usBartergold = 0;
    actorData.sLevel = 1;
    actorData.sCalcLevelMin = 0;
    actorData.sCalcLevelMax = 0;
    pDeathItem = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00468020 XB1.2.1 0x8218DB58 PC1.2 0x00467EC0 PC1.1 0x00461C50 PC1.0 0x00461BF0 XB1.0 ?.
void TESActorBaseData::ClearDataComponent()
{
    ClearFactionList();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00467370 XB1.2.1 0x8218DB60 PC1.2 0x00467210 PC1.1 0x00461170 PC1.0 0x00461110 XB1.0 ?.
void TESActorBaseData::ClearFactionList()
{
    for (BSSimpleList<FACTION_RANK*>* pList = &listFactions; pList && !pList->IsEmpty(); )
    {
        delete pList->m_item;
        pList->RemoveHead();
    }
}

// Rank of an actor base in a faction, -1 when not a member.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline SInt32 GetFactionRankInList(TESActorBaseData* actorData, TESFaction* faction)
{
    for (BSSimpleList<FACTION_RANK*>* node = actorData->GetFactionList(); node; node = node->m_pkNext)
    {
        FACTION_RANK* data = node->m_item;
        if (data && data->pFaction == faction)
            return data->cRank;
    }
    return -1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004673C0 XB1.2.1 0x8218DBE8 PC1.2 0x00467260 PC1.1 0x00460F70 PC1.0 0x00460F10 XB1.0 ?.
void TESActorBaseData::Save()
{
    TESForm::AddChunk(ACBS_ID, &actorData.iActorBaseFlags, 0x10);
    TESForm* form = (TESForm*)pDeathItem;
    if (form)
        TESForm::AddChunk(INAM_ID, form->GetFormIDForSave());
}

// Strongest faction reaction towards another NPC, with the rank it comes from.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00467920 XB1.2.1 0x8218E648 PC1.2 0x004677C0 PC1.1 0x00461590 PC1.0 0x00461530 XB1.0 ?.
SInt32 TESActorBaseData::GetFactionReaction(TESActorBase* apActorBase, SInt32& airank)
{
    SInt32 ireac = 0;
    SInt32 ihighestsame = 0;
    SInt32 ilowestdifferent = 10000;
    SInt32 ihighrank = ihighestsame;
    SInt32 ilowrank = ihighestsame;
    for (BSSimpleList<FACTION_RANK*>* pFacList = &listFactions; pFacList; pFacList = pFacList->m_pkNext)
    {
        if (!pFacList->GetItem())
            break;
        FACTION_RANK* data = pFacList->m_item;
        TESFaction* pfac = data->pFaction;
        for (BSSimpleList<FACTION_RANK*>* ptemplist = &apActorBase->listFactions; ptemplist; ptemplist = ptemplist->m_pkNext)
        {
            if (!ptemplist->GetItem())
                break;
            FACTION_RANK* otherData = ptemplist->m_item;
            TESFaction* tempfac = otherData->pFaction;
            if (otherData->cRank <= -1)
                continue;
            if (tempfac->GetPCExpelled() && apActorBase == pPlayer->GetActorBase(false))
                continue;
            SInt32 ireaction = pfac->GetReaction(tempfac);
            if (tempfac == pfac && ihighestsame < ireaction)
            {
                ihighestsame = ireaction;
                ihighrank = ptemplist->m_item->cRank;
            }
            else if (ireaction && ilowestdifferent > ireaction)
            {
                ilowestdifferent = ireaction;
                ilowrank = ptemplist->m_item->cRank;
            }
        }
    }
    if (ihighestsame)
    {
        airank = ihighrank;
        ireac = ihighestsame;
    }
    else if (ilowestdifferent != 10000)
    {
        airank = ilowrank;
        ireac = ilowestdifferent;
    }
    return ireac;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004673F0 XB1.2.1 0x8218DCF0 PC1.2 0x00467290 PC1.1 0x004611C0 PC1.0 0x00461160 XB1.0 ?.
void TESActorBaseData::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESActorBaseData* pCopy = dynamic_cast<TESActorBaseData*>(apCopyFC);
    if (!pCopy)
        return;
    SetFlags(pCopy->actorData.iActorBaseFlags);
    SetSpellPoints(pCopy->GetSpellPoints());
    SetFatigue(pCopy->GetFatigue());
    SetBarterGold(pCopy->actorData.usBartergold);
    SetLevel(pCopy->actorData.sLevel);
    SetCalcLevelMin(pCopy->actorData.sCalcLevelMin);
    SetCalcLevelMax(pCopy->actorData.sCalcLevelMax);
    ClearFactionList();
    BSSimpleList<FACTION_RANK*>* pList = &listFactions;
    for (BSSimpleList<FACTION_RANK*>* pCopyList = &pCopy->listFactions; pCopyList; pCopyList = pCopyList->m_pkNext)
    {
        FACTION_RANK* pFacRank = pCopyList->m_item;
        if (pFacRank)
        {
            FACTION_RANK* prank = new FACTION_RANK;
            *prank = *pFacRank;
            pList->Append(prank);
        }
        if (pList->m_pkNext)
            pList = pList->m_pkNext;
    }
    this->pDeathItem = pCopy->pDeathItem;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468030 XB1.2.1 0x8218DF28 PC1.2 0x00467ED0 PC1.1 0x00461C60 PC1.0 0x00461C00 XB1.0 ?.
bool TESActorBaseData::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESActorBaseData* pCompare = dynamic_cast<TESActorBaseData*>(apCompareFC);
    if (!pCompare)
        return true;
    if (actorData.iActorBaseFlags != pCompare->actorData.iActorBaseFlags)
        return true;
    if (GetSpellPoints() != pCompare->GetSpellPoints())
        return true;
    if (GetFatigue() != pCompare->GetFatigue())
        return true;
    if (actorData.usBartergold != pCompare->actorData.usBartergold || actorData.sLevel != pCompare->actorData.sLevel || actorData.sCalcLevelMin != pCompare->actorData.sCalcLevelMin
        || actorData.sCalcLevelMax != pCompare->actorData.sCalcLevelMax || this->pDeathItem != pCompare->pDeathItem)
        return true;
    if (listFactions.CountItems() != pCompare->listFactions.CountItems())
        return true;
    for (BSSimpleList<FACTION_RANK*>* pList = &this->listFactions; pList; pList = pList->m_pkNext)
    {
        FACTION_RANK* pFacRank = pList->m_item;
        if (pFacRank)
        {
            TESFaction* faction = pFacRank->pFaction;
            if (GetFactionRankInList(pCompare, faction) != pFacRank->cRank)
                return true;
        }
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00467510 XB1.2.1 0x8218E0F8 PC1.2 0x004673B0 PC1.1 0x004612D0 PC1.0 0x00461270 XB1.0 ?.
SInt32 TESActorBaseData::GetFactionRank(TESFaction* apFaction, bool abPC)
{
    for (BSSimpleList<FACTION_RANK*>* pList = &listFactions; pList; pList = pList->m_pkNext)
    {
        FACTION_RANK* prank = pList->m_item;
        if (abPC)
        {
            if (prank)
            {
                TESFaction* dataFaction = prank->pFaction;
                if (!dataFaction->GetPCExpelled() && dataFaction == apFaction)
                    return prank->cRank;
            }
        }
        else if (prank && prank->pFaction == apFaction)
            return prank->cRank;
    }
    return -1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00467560 XB1.2.1 0x8218E168 PC1.2 0x00467400 PC1.1 0x00461330 PC1.0 0x004612D0 XB1.0 ?.
bool TESActorBaseData::IsInEvilFactionsOnly()
{
    BSSimpleList<FACTION_RANK*>* pList = &listFactions;
    bool result = true;
    if (pList->IsEmpty())
        result = false;
    while (pList)
    {
        if (!result)
            break;
        FACTION_RANK* prank = pList->m_item;
        if (prank)
        {
            if (!prank->pFaction->GetEvil())
                result = false;
        }
        pList = pList->m_pkNext;
    }
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004675A0 XB1.2.1 ? PC1.2 0x00467440 PC1.1 0x00461370 PC1.0 0x00461310 XB1.0 ?.
bool TESActorBaseData::IsInCombatantFaction()
{
    BSSimpleList<FACTION_RANK*>* pList = &listFactions;
    bool bResult = false;
    if (pList->IsEmpty())
        bResult = false;
    for (; pList && !bResult; pList = pList->m_pkNext)
    {
        FACTION_RANK* prank = pList->m_item;
        if (prank)
        {
            if (prank->pFaction->GetSpecialCombat())
                bResult = true;
        }
    }
    return bResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool TESActorBaseData::GetNoBloodSpray(void)
{
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void TESActorBaseData::SetNoBloodSpray(bool abVal)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool TESActorBaseData::GetNoBloodDecal(void)
{
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void TESActorBaseData::SetNoBloodDecal(bool abVal)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void TESActorBaseData::SetBloodSprayModel(char const * apFile)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void TESActorBaseData::SetBloodDecalTexture(const char* apFile)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESFaction::GetSpecialCombat()
{
    return (data.cFlags & 0x4) ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004675E0 XB1.2.1 0x8218E1E0 PC1.2 0x00467480 PC1.1 0x004613B0 PC1.0 0x00461350 XB1.0 ?.
void TESActorBaseData::SetFactionRank(TESFaction* apFaction, char acRank)
{
    if (!apFaction)
        return;
    AddChange(CHANGE_ACTOR_BASE_FACTIONS);
    BSSimpleList<FACTION_RANK*>* pList = &listFactions;
    while (pList)
    {
        FACTION_RANK* pFacRank = pList->m_item;
        if (pFacRank && pFacRank->pFaction == apFaction)
        {
            if (acRank == -1)
                pList->RemoveHead();
            else
                pFacRank->cRank = acRank;
            return;
        }
        pList = pList->m_pkNext;
    }
    FACTION_RANK* pFacRank = (FACTION_RANK*)FormHeap_Allocate(sizeof(FACTION_RANK));
    pFacRank->pFaction = apFaction;
    pFacRank->cRank = acRank;
    this->listFactions.AddHead(pFacRank);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00467670 XB1.2.1 ? PC1.2 0x00467510 PC1.1 0x00461440 PC1.0 0x004613E0 XB1.0 ?.
void TESActorBaseData::ModFactionRank(TESFaction* apFaction, char acModify, bool abPC)
{
    if (apFaction)
    {
        SInt32 iCurrRank = GetFactionRank(apFaction, abPC);
        if (iCurrRank > -1)
        {
            iCurrRank += acModify;
            if (iCurrRank < 0)
                iCurrRank = 0;
            SetFactionRank(apFaction, iCurrRank);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004676B0 XB1.2.1 0x8218E2D0 PC1.2 0x00467550 PC1.1 0x00461480 PC1.0 0x00461420 XB1.0 ?.
void TESActorBaseData::InitItem(TESForm* apOwner)
{
    UInt32 tempID;
    UInt32 deathItemID;
    BSSimpleList<FACTION_RANK*>* pList = &listFactions;
    TESFile* pownerFile = apOwner ? apOwner->GetFile(-1) : 0;
    for (; pList; )
    {
        FACTION_RANK* pFacRank = pList->m_item;
        if (pFacRank)
        {
            if (pFacRank->pFaction)
            {
                tempID = (UInt32)(uintptr_t)pFacRank->pFaction;
                TESForm::AddCompileIndex(tempID, pownerFile);
                pFacRank->pFaction = dynamic_cast<TESFaction*>(TESForm::GetFormByNumericID(tempID));
                if (pFacRank->pFaction)
                {
                    pList = pList->m_pkNext;
                    continue;
                }
            }
            pList->RemoveHead();
            continue;
        }
        pList = pList->m_pkNext;
    }
    deathItemID = (UInt32)(uintptr_t)pDeathItem;
    if (deathItemID)
    {
        TESForm::AddCompileIndex(deathItemID, pownerFile);
        this->pDeathItem = (TESLevItem*)dynamic_cast<TESLevItem*>(TESForm::GetFormByNumericID(deathItemID));
        if (!this->pDeathItem)
        {
            Warning("Unable to find death item (%08X) on ActorBase (%08X) '%s'.",
                deathItemID, (apOwner->GetFormID()), (apOwner->GetFormEditorID()));
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004677D0 XB1.2.1 0x8218E448 PC1.2 0x00467670 PC1.1 0x00460FA0 PC1.0 0x00460F40 XB1.0 ?.
const char* TESActorBaseData::GetBloodDecalTexture()
{
    return sBloodTextureDefault.uValue.str;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004677E0 XB1.2.1 0x8218E458 PC1.2 0x00467680 PC1.1 0x00460FB0 PC1.0 0x00460F50 XB1.0 ?.
const char* TESActorBaseData::GetBloodSprayModel()
{
    return sBloodParticleDefault.uValue.str;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004677F0 XB1.2.1 0x8218E468 PC1.2 0x00467690 PC1.1 0x00460FC0 PC1.0 0x00460F60 XB1.0 ?.
SInt16 TESActorBaseData::GetLevel()
{
    SInt16 slevel = actorData.sLevel;
    if (GetMatchesPCLevel())
    {
        TESActorBase* pbase = (TESActorBase*)pPlayer->GetObjectReference();
        TESActorBaseData* pPlayerNPC = pbase;
        if (pPlayerNPC)
            slevel = slevel + pPlayerNPC->actorData.sLevel;
        if (actorData.sCalcLevelMin > 0 && slevel < actorData.sCalcLevelMin)
            slevel = actorData.sCalcLevelMin;
        else if (actorData.sCalcLevelMax > 0 && slevel > actorData.sCalcLevelMax)
            slevel = actorData.sCalcLevelMax;
        else if (slevel < 1)
            slevel = 1;
    }
    return slevel;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00467880 XB1.2.1 0x8218E530 PC1.2 0x00467720 PC1.1 - PC1.0 - XB1.0 ?.
SInt32 TESActorBaseData::GetFactionReaction(TESFaction* apFaction, TESActorBase* apActorBase)
{
    SInt32 ireac = 0;
    SInt32 ihighestsame = 0;
    SInt32 ilowestdifferent = 10000;
    for (BSSimpleList<FACTION_RANK*>* pFacList = &apActorBase->listFactions; pFacList; pFacList = pFacList->m_pkNext)
    {
        if (!pFacList->GetItem())
            break;
        FACTION_RANK* entry = pFacList->m_item;
        TESFaction* pfac = entry->pFaction;
        if (entry->cRank > -1)
        {
            bool hidden = pfac->GetPCExpelled();
            if (!hidden || apActorBase != pPlayer->GetActorBase(false))
            {
                SInt32 ireaction = apFaction->GetReaction(pfac);
                if (pfac == apFaction && ihighestsame < ireaction)
                    ihighestsame = ireaction;
                else if (ireaction && ilowestdifferent > ireaction)
                    ilowestdifferent = ireaction;
            }
        }
    }
    if (ihighestsame) ireac = ihighestsame;
    else if (ilowestdifferent != 10000) ireac = ilowestdifferent;
    return ireac;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00467270 XB1.2.1 ? PC1.2 0x00467110 PC1.1 0x00461050 PC1.0 0x00460FF0 XB1.0 ?.
void TESActorBaseData::SetLevel(SInt16 asValue)
{
    actorData.sLevel = asValue;
    AddChange(CHANGE_ACTOR_BASE_DATA);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00467290 XB1.2.1 ? PC1.2 0x00467130 PC1.1 0x00461070 PC1.0 0x00461010 XB1.0 ?.
void TESActorBaseData::SetSpellPoints(UInt16 ausPoints)
{
    actorData.usSpellPoints = ausPoints;
    AddChange(CHANGE_ACTOR_BASE_DATA);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004672B0 XB1.2.1 ? PC1.2 0x00467150 PC1.1 0x00461090 PC1.0 0x00461030 XB1.0 ?.
void TESActorBaseData::SetFatigue(UInt16 ausFatigue)
{
    actorData.usFatigue = ausFatigue;
    AddChange(CHANGE_ACTOR_BASE_DATA);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004672D0 XB1.2.1 ? PC1.2 0x00467170 PC1.1 0x004610B0 PC1.0 0x00461050 XB1.0 ?.
void TESActorBaseData::SetBarterGold(UInt16 ausNewgold)
{
    actorData.usBartergold = ausNewgold;
    AddChange(CHANGE_ACTOR_BASE_DATA);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004672F0 XB1.2.1 0x8218E7B8 PC1.2 0x00467190 PC1.1 0x004610D0 PC1.0 0x00461070 XB1.0 ?.
void TESActorBaseData::AddChange(UInt32 aiChange)
{
    TESForm* pform = dynamic_cast<TESForm*>(this);
    if (!pform)
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESActorBaseData.cpp", 1526);
    else
        pform->AddChange(aiChange);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00467A20 XB1.2.1 0x8218E818 PC1.2 0x004678C0 PC1.1 0x00461690 PC1.0 0x00461630 XB1.0 ?.
UInt16 TESActorBaseData::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize = 6;
    if (aiFlags & CHANGE_ACTOR_BASE_DATA)
        isize += 0x10;
    if (aiFlags & CHANGE_ACTOR_BASE_FACTIONS)
    {
        isize += 2;
        isize += listFactions.ItemsInList() * 5;
    }
    LOG_SAVE_SIZE(isize, OBLIVION_SRC_LINE(0x646, 0x611, 0x611), "..\\TES Shared\\TESActorBaseData.cpp");
    return isize;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00467AF0 XB1.2.1 0x8218E910 PC1.2 0x00467990 PC1.1 0x00461760 PC1.0 0x00461700 XB1.0 ?.
void TESActorBaseData::SaveGame(UInt32 aiFlags)
{
    SAVE_BLOCK_BEGIN_LOG();
    if (aiFlags & CHANGE_ACTOR_BASE_DATA)
    {
#ifdef XENON  // saves are little-endian
        actorData.Endian();
        pSaveLoadGame->SaveGameData((void*)&actorData, 0x10);
        actorData.Endian();
#else
        pSaveLoadGame->SaveGameData(&actorData.iActorBaseFlags, 0x10);
#endif
    }
    if (aiFlags & CHANGE_ACTOR_BASE_FACTIONS)
    {
        UInt16 icount = 0;
        UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
        pSaveLoadGame->SaveGameData(&icount, 2);
        for (BSSimpleList<FACTION_RANK*>* pranks = &listFactions; pranks; pranks = pranks->m_pkNext)
        {
            FACTION_RANK* prank = pranks->m_item;
            if (prank)
            {
                UInt32 ifactionID = prank->pFaction->GetFormID();
                char crank = prank->cRank;
                pSaveLoadGame->SaveNumericID(&ifactionID, 4);
                pSaveLoadGame->SaveGameData(&crank, 1);
                icount++;
            }
        }
        *pcount = icount;
#ifdef XENON  // saves are little-endian
        NiEndian::Swap16((char*)pcount, 1);
#endif
    }
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0x66F, 0x63A, 0x63A), "..\\TES Shared\\TESActorBaseData.cpp");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00467CA0 XB1.2.1 0x8218EB68 PC1.2 0x00467B40 PC1.1 0x00461910 PC1.0 0x004618B0 XB1.0 ?.
void TESActorBaseData::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    LOAD_BLOCK_BEGIN_OUTER(OBLIVION_SRC_LINE(0x678, 0x643, 0x643), "..\\TES Shared\\TESActorBaseData.cpp");
    UInt8 changed = aiFlags;
    if (changed & 0x10)
        pSaveLoadGame->LoadGameData(&actorData.iActorBaseFlags, 0x10);
    if (changed & 0x40)
    {
        ClearFactionList();
        UInt16 icount;
        pSaveLoadGame->LoadGameData(&icount, 2);
        for (SInt32 i = 0; i < icount; i++)
        {
            UInt32 ifactionID;
            pSaveLoadGame->LoadNumericID(&ifactionID, 4);
            char crank;
            pSaveLoadGame->LoadGameData(&crank, 1);
            TESFaction* pfaction = (TESFaction*)TESForm::GetFormByNumericID(ifactionID);
            if (pfaction)
            {
                FACTION_RANK* prank = new FACTION_RANK;
                prank->pFaction = pfaction;
                prank->cRank = crank;
                listFactions.AddHead(prank);
            }
        }
    }
    LOAD_BLOCK_END(OBLIVION_SRC_LINE(0x69A, 0x665, 0x665), "..\\TES Shared\\TESActorBaseData.cpp");
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00467F80 XB1.2.1 ? PC1.2 0x00467E20 PC1.1 0x00461BA0 PC1.0 0x00461B40 XB1.0 ?.
void TESActorBaseData::SetPCFactionFlags(PC_FACTION_FLAG aeflag)
{
    for (BSSimpleList<FACTION_RANK*>* pFacList = &listFactions; pFacList; pFacList = pFacList->m_pkNext)
    {
        FACTION_RANK* pfac = pFacList->GetItem();
        if (!pfac)
            return;
        TESFaction* pfaction = pfac->pFaction;
        if (pPlayer->GetActorBase(false)->GetFactionRank(pfaction, true) == -1)
            continue;
        switch (aeflag)
        {
        case PC_FACTIONFLAG_MURDER:
            pfaction->SetPCMurderChanged(true);
            break;
        case PC_FACTIONFLAG_ATTACK:
            pfaction->SetPCAttackChanged(true);
            break;
        case PC_FACTIONFLAG_STEAL:
            pfaction->SetPCStealChanged(true);
            break;
        }
    }
}

// Shared with other getters of a UInt16 at 0x08.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0051A9F0 XB1.2.1 0x8227ACC8 PC1.2 F0x0051AC50 PC1.1 0x00517470 PC1.0 0x004610F0 XB1.0 ?.
UInt16 TESActorBaseData::GetSpellPoints()
{
    return actorData.usSpellPoints;
}

