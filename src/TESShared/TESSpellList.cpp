// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESSpellList.cpp).
#include <float.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESSpellList.h"
#include <time.h>

// FUNCTION PC1.2.1 0x0046F2C0 XB1.2.1 ? PC1.2 0x0046F1C0 PC1.1 0x00468830 PC1.0 0x00468930 XB1.0 ?.
TESSpellList::TESSpellList()
{
}

// FUNCTION PC1.2.1 0x0046F2B0 XB1.2.1 ? PC1.2 0x0046F1B0 PC1.1 0x00468820 PC1.0 0x00468900 XB1.0 ?.
TESSpellList::~TESSpellList()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046FC00 XB1.2.1 0x82197F18 PC1.2 0x0046FB00 PC1.1 0x004690F0 PC1.0 0x004691F0 XB1.0 ?.
void TESSpellList::ClearDataComponent()
{
    FreeSpellList();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046F2E0 XB1.2.1 0x82197F20 PC1.2 0x0046F1E0 PC1.1 0x00468850 PC1.0 0x00468950 XB1.0 ?.
void TESSpellList::FreeSpellList()
{
    for (BSSimpleList<SpellItem*>* pList = &spellList; pList && pList->GetItem(); )
        pList->RemoveHead();
    for (BSSimpleList<TESLevSpell*>* levNode = &leveledSpellList; levNode && levNode->GetItem(); )
        levNode->RemoveHead();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046F4B0 XB1.2.1 0x82198210 PC1.2 0x0046F3B0 PC1.1 0x00468A10 PC1.0 0x00468B10 XB1.0 ?.
void TESSpellList::Save()
{
    for (BSSimpleList<SpellItem*>* pList = &spellList; pList && pList->m_item; pList = pList->m_pkNext)
    {
        SpellItem* pSpell = pList->m_item;
        if (!pSpell->GetDelete())
            TESForm::AddChunk(SPLO_ID, pSpell->GetFormIDForSave());
    }
    for (BSSimpleList<TESLevSpell*>* pList = &leveledSpellList; pList && pList->m_item; pList = pList->m_pkNext)
    {
        TESLevSpell* pSpell = pList->m_item;
        if (!pSpell->GetDelete())
            TESForm::AddChunk(SPLO_ID, pSpell->GetFormIDForSave());
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046FC10 XB1.2.1 0x821982E0 PC1.2 0x0046FB10 PC1.1 0x00469100 PC1.0 0x00469200 XB1.0 ?.
void TESSpellList::InitItem(TESForm* apOwner)
{
    BSSimpleList<SpellItem*>* pLastList = 0;
    BSSimpleList<SpellItem*>* pList = &spellList;
    TESFile* pownerFile = apOwner ? apOwner->GetFile(-1) : 0;
    while (pList && pList->GetItem())
    {
        UInt32 tempint = (UInt32)(uintptr_t)pList->m_item;
        TESForm::AddCompileIndex(tempint, pownerFile);
        TESForm* pform = TESForm::GetFormByNumericID(tempint);
        if (!pform)
        {
            if (!pList->GetNext() && pLastList)
            {
                pLastList->Remove((SpellItem*)(uintptr_t)tempint);
                pList = pLastList->m_pkNext;
            }
            else
                pList->RemoveHead();
            if (apOwner)
            {
                if (apOwner->GetFormEditorIDLength())
                    Warning("Unable to find spell (%08X) for owner object \"%s\".", tempint, apOwner->GetFormEditorID());
                else
                    Warning("Unable to find spell (%08X) for owner object (%08X).", tempint, apOwner->GetFormID());
            }
            else
                Warning("Unable to find spell (%08X) for unknown owner.", tempint);
        }
        else
        {
            SpellItem* pSpell = dynamic_cast<SpellItem*>(pform);
            TESLevSpell* pleveledSpell = dynamic_cast<TESLevSpell*>(pform);
            if (pSpell)
            {
                pList->m_item = pSpell;
                TESActorBase* pactorBase = dynamic_cast<TESActorBase*>(this);
                if (pactorBase && pactorBase == pPlayer->GetActorBase(false))
                    pPlayer->SpellLearned(pSpell);
                pLastList = pList;
                pList = pList->m_pkNext;
            }
            else
            {
                if (!pList->GetNext() && pLastList)
                {
                    pLastList->Remove((SpellItem*)(uintptr_t)tempint);
                    pList = pLastList->m_pkNext;
                }
                else
                    pList->RemoveHead();
                if (pleveledSpell)
                    AddSpell(pleveledSpell);
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void TESSpellList::InitializeDataComponent(void)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046F520 XB1.2.1 0x82198540 PC1.2 0x0046F420 PC1.1 0x00468A80 PC1.0 0x00468B80 XB1.0 ?.
void TESSpellList::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESSpellList* pCopy = dynamic_cast<TESSpellList*>(apCopyFC);
    if (!pCopy)
        return;
    FreeSpellList();
    {
        BSSimpleList<SpellItem*>* pCopyList = &spellList;
        for (BSSimpleList<SpellItem*>* node = &pCopy->spellList; node; node = node->m_pkNext)
        {
            SpellItem* pspell = node->m_item;
            if (pspell)
                pCopyList->AddHead(pspell);
        }
    }
    {
        BSSimpleList<TESLevSpell*>* pCopyList = &leveledSpellList;
        for (BSSimpleList<TESLevSpell*>* node = &pCopy->leveledSpellList; node; node = node->m_pkNext)
        {
            TESLevSpell* pspell = node->m_item;
            if (pspell)
                pCopyList->AddHead(pspell);
        }
    }
}

// Returns true when the lists differ.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESSpellList::HasLeveledSpell(TESLevSpell* apSpell)
{
    for (BSSimpleList<TESLevSpell*>* node = &leveledSpellList; node; node = node->m_pkNext)
    {
        if (node->m_item == apSpell)
            return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046FE30 XB1.2.1 0x821985F0 PC1.2 0x0046FD30 PC1.1 0x00469320 PC1.0 0x00469420 XB1.0 ?.
bool TESSpellList::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESSpellList* pCompare = dynamic_cast<TESSpellList*>(apCompareFC);
    if (!pCompare)
        return true;
    UInt32 iCount = 0;
    for (BSSimpleList<SpellItem*>* node = &spellList; node; node = node->m_pkNext)
    {
        if (!node->GetItem())
            continue;
        SpellItem* pspell = node->m_item;
        BSSimpleList<SpellItem*>* pList = &pCompare->spellList;
        while (pList && pList->m_item != pspell)
            pList = pList->m_pkNext;
        if (!pList)
            return true;
        iCount++;
    }
    if (pCompare->spellList.ItemsInList() != iCount)
        return true;
    iCount = 0;
    for (BSSimpleList<TESLevSpell*>* levNode = &leveledSpellList; levNode; levNode = levNode->m_pkNext)
    {
        if (!levNode->GetItem())
            continue;
        TESLevSpell* levSpell = levNode->m_item;
        if (!pCompare->HasLeveledSpell(levSpell))
            return true;
        iCount++;
    }
    return (pCompare->leveledSpellList.CountItems() != iCount) ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046F5F0 XB1.2.1 ? PC1.2 0x0046F4F0 PC1.1 0x00468B00 PC1.0 0x00468C00 XB1.0 ?.
bool TESSpellList::HasSpell(SpellItem* apSpell)
{
    for (BSSimpleList<SpellItem*>* pList = &spellList; pList; pList = pList->m_pkNext)
    {
        if (pList->m_item == apSpell)
            return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046FEF0 XB1.2.1 ? PC1.2 0x0046FDF0 PC1.1 0x004693E0 PC1.0 0x004694E0 XB1.0 ?.
void TESSpellList::RemoveSpell(SpellItem* apSpell)
{
    spellList.Remove(apSpell);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046F350 XB1.2.1 0x82197FD8 PC1.2 0x0046F250 PC1.1 0x004688C0 PC1.0 0x004689C0 XB1.0 ?.
bool TESSpellList::AddSpell(SpellItem* apSpellIn)
{
    if (!apSpellIn)
        return false;
    if (spellList.IsInList(apSpellIn))
        return false;
    spellList.AddHead(apSpellIn);
    if (this == (TESSpellList*)pPlayer->GetActorBase(false) && !pDataHandler->GetSaveLoad())
        pPlayer->SpellLearned(apSpellIn);
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046F3D0 XB1.2.1 0x82198098 PC1.2 0x0046F2D0 PC1.1 0x00468930 PC1.0 0x00468A30 XB1.0 ?.
bool TESSpellList::AddSpell(TESLevSpell* apSpellIn)
{
    if (!apSpellIn)
        return false;
    if (this == (TESSpellList*)pPlayer->GetActorBase(false))
        return false;
    if (leveledSpellList.IsInList(apSpellIn))
        return false;
    leveledSpellList.AddHead(apSpellIn);
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046F420 XB1.2.1 0x82198150 PC1.2 0x0046F320 PC1.1 0x00468980 PC1.0 0x00468A80 XB1.0 ?.
bool TESSpellList::AddSpell(TESForm* apSpellIn)
{
    if (pDataHandler->GetSaveLoad())
    {
        AddSpell((SpellItem*)apSpellIn);
        return true;
    }
    TESForm* form = apSpellIn;
    SpellItem* pspell = dynamic_cast<SpellItem*>(form);
    TESLevSpell* pleveledSpell = dynamic_cast<TESLevSpell*>(form);
    if (pspell)
        return AddSpell(pspell);
    if (pleveledSpell)
        return AddSpell(pleveledSpell);
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046F620 XB1.2.1 0x82198798 PC1.2 0x0046F520 PC1.1 0x00468B30 PC1.0 0x00468C30 XB1.0 ?.
UInt16 TESSpellList::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = 0;
    if (aiFlags & CHANGE_ACTOR_BASE_SPELLLIST)
    {
        if (pSaveLoadGame->UseSaveGameBlocks())
            isize = 6;
        isize += 2;
        isize += spellList.ItemsInList() * 4;
        isize += leveledSpellList.ItemsInList() * 4;
        LOG_SAVE_SIZE(isize, 0x4EF, "..\\TES Shared\\TESSpellList.cpp");
    }
    return isize;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046F710 XB1.2.1 0x821988C8 PC1.2 0x0046F610 PC1.1 0x00468C20 PC1.0 0x00468D20 XB1.0 ?.
void TESSpellList::SaveGame(UInt32 aiFlags)
{
    if (aiFlags & CHANGE_ACTOR_BASE_SPELLLIST)
    {
        SAVE_BLOCK_BEGIN_LOG();
        UInt16 icount = 0;
        UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
        pSaveLoadGame->SaveGameData(&icount, 2);
        for (BSSimpleList<SpellItem*>* plist = &spellList; plist; plist = plist->m_pkNext)
        {
            SpellItem* pspell = plist->m_item;
            if (pspell)
            {
                UInt32 ispellID = ((TESForm*)pspell)->GetFormID();
                pSaveLoadGame->SaveNumericID(&ispellID, 4);
                icount++;
            }
        }
        for (BSSimpleList<TESLevSpell*>* plist = &leveledSpellList; plist; plist = plist->m_pkNext)
        {
            if (plist->m_item)
            {
                UInt32 ispellID = ((TESForm*)plist->m_item)->GetFormID();
                pSaveLoadGame->SaveNumericID(&ispellID, 4);
                icount++;
            }
        }
#ifdef XENON  // saves are little-endian
        *pcount = SwapSaveUInt16(icount);
#else
        *pcount = icount;
#endif
        SAVE_BLOCK_END(0x523, "..\\TES Shared\\TESSpellList.cpp");
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046F8E0 XB1.2.1 0x82198A88 PC1.2 0x0046F7E0 PC1.1 0x00468DF0 PC1.0 0x00468EF0 XB1.0 ?.
void TESSpellList::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    if (aiFlags & CHANGE_ACTOR_BASE_SPELLLIST)
    {
        LOAD_BLOCK_BEGIN_OUTER(0x52F, "..\\TES Shared\\TESSpellList.cpp");
        spellList.RemoveAll();
        leveledSpellList.RemoveAll();
        UInt16 icount;
        pSaveLoadGame->LoadGameData(&icount, 2);
        for (SInt32 i = 0; i < icount; i++)
        {
            UInt32 ispellID;
            pSaveLoadGame->LoadNumericID(&ispellID, 4);
            SpellItem* pspell = dynamic_cast<SpellItem*>(TESForm::GetFormByNumericID(ispellID));
            TESLevSpell* pleveledSpell = dynamic_cast<TESLevSpell*>(TESForm::GetFormByNumericID(ispellID));
            if (pspell)
                spellList.AddHead(pspell);
            else if (pleveledSpell)
            {
                if (pSaveLoadGame->GetCurrentVersion() < 0x47)
                {
                    BSSimpleList<TESLevSpell*>* node;
                    node = &leveledSpellList;
                    while (node)
                    {
                        if (node->m_item == pleveledSpell)
                            break;
                        node = node->m_pkNext;
                    }
                    if (node)
                        continue;
                }
                leveledSpellList.AddHead(pleveledSpell);
            }
            else
                Warning("Could not find spell %08X", ispellID);
        }
        LOAD_BLOCK_END(0x553, "..\\TES Shared\\TESSpellList.cpp");
    }
}
