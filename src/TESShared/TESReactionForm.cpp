// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESReactionForm.cpp).
#include <float.h>
#include "TESShared/MessageHandler.h"
#include <stdlib.h>
#include "TESShared/TESForm.h"
#include "TESShared/TESReactionForm.h"
#include "TESShared/TESSaveLoadGame.h"
#include <time.h>

// FUNCTION PC1.2.1 0x0046E5E0 XB1.2.1 ? PC1.2 0x0046E4E0 PC1.1 0x00467BD0 PC1.0 0x00467CB0 XB1.0 ?.
TESReactionForm::TESReactionForm()
{
    m_cGroupFormType = 6;
}

// FUNCTION PC1.2.1 0x0046E5C0 XB1.2.1 ? PC1.2 0x0046E4C0 PC1.1 0x00467BB0 PC1.0 0x00467C10 XB1.0 ?.
TESReactionForm::~TESReactionForm()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046E5D0 XB1.2.1 0x82197108 PC1.2 0x0046E4D0 PC1.1 0x00467BC0 PC1.0 0x00467C20 XB1.0 ?.
void TESReactionForm::InitializeDataComponent()
{
    m_cGroupFormType = 6;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046EF40 XB1.2.1 0x82197118 PC1.2 0x0046EE40 PC1.1 0x004684D0 PC1.0 0x004685B0 XB1.0 ?.
void TESReactionForm::ClearDataComponent()
{
    FreeReactionList();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046E600 XB1.2.1 0x82197120 PC1.2 0x0046E500 PC1.1 0x00467BF0 PC1.0 0x00467CD0 XB1.0 ?.
void TESReactionForm::FreeReactionList()
{
    while (m_reactionList.GetItem())
    {
        delete this->m_reactionList.m_item;
        m_reactionList.RemoveHead();
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046E650 XB1.2.1 0x82197198 PC1.2 0x0046E550 PC1.1 0x00467C40 PC1.0 0x00467D20 XB1.0 ?.
void TESReactionForm::Save()
{
    for (BSSimpleList<GROUP_REACTION*>* pList = &m_reactionList; pList; pList = pList->m_pkNext)
    {
        if (!pList->GetItem())
            break;
        GROUP_REACTION* fr = pList->m_item;
        if (!fr->pForm->GetDelete())
        {
            GROUP_REACTION::ReadWriteData fileReact;
            fileReact.pFormPtr = fr->pForm->GetFormIDForSave();
            fileReact.iReaction = fr->iReaction;
            TESForm::AddChunk(XNAM_ID, &fileReact, sizeof(GROUP_REACTION::ReadWriteData));
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046E6B0 XB1.2.1 0x82197218 PC1.2 0x0046E5B0 PC1.1 0x00467CA0 PC1.0 0x00467D80 XB1.0 ?.
void TESReactionForm::InitItem(TESForm* apOwner)
{
    BSSimpleList<GROUP_REACTION*>* pList = &m_reactionList;
    TESFile* pownerFile;
    if (apOwner)
        pownerFile = apOwner->GetFile(-1);
    else
        pownerFile = 0;
    while (pList && pList->GetItem())
    {
        GROUP_REACTION* reaction = pList->m_item;
        UInt32 tempID = (UInt32)(uintptr_t)reaction->pForm;
        TESForm::AddCompileIndex(tempID, pownerFile);
        reaction->pForm = TESForm::GetFormByNumericID(tempID);
        if (reaction->pForm)
            pList = pList->m_pkNext;
        else
        {
            UInt32 ownerID = apOwner->GetFormID();
            Warning("Form (%08X) not found for reaction of pForm (%08X) '%s'.\r\n",
                tempID, ownerID, apOwner->GetFormEditorID());
            pList->RemoveHead();
            delete reaction;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046E780 XB1.2.1 0x82197328 PC1.2 0x0046E680 PC1.1 0x00467D70 PC1.0 0x00467E50 XB1.0 ?.
void TESReactionForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESReactionForm* pCopy = dynamic_cast<TESReactionForm*>(apCopyFC);
    if (pCopy)
    {
        FreeReactionList();
        BSSimpleList<GROUP_REACTION*>* pReactionList = &m_reactionList;
        BSSimpleList<GROUP_REACTION*>* pCopyReactionList = &pCopy->m_reactionList;
        while (pCopyReactionList && pCopyReactionList->GetItem())
        {
            GROUP_REACTION* reaction = pCopyReactionList->GetItem();
            GROUP_REACTION* newreaction = (GROUP_REACTION*)FormHeap_Allocate(sizeof(GROUP_REACTION));
            *newreaction = *reaction;
            pReactionList->AddTail(newreaction);
            if (pReactionList->GetNext())
                pReactionList = pReactionList->GetNext();
            pCopyReactionList = pCopyReactionList->m_pkNext;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046E850 XB1.2.1 0x821973E0 PC1.2 0x0046E750 PC1.1 0x00467DE0 PC1.0 0x00467EC0 XB1.0 ?.
bool TESReactionForm::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESReactionForm* pCompare = dynamic_cast<TESReactionForm*>(apCompareFC);
    if (!pCompare)
        return true;
    BSSimpleList<GROUP_REACTION*>* pList = &m_reactionList;
    BSSimpleList<GROUP_REACTION*>* pCompList = &pCompare->m_reactionList;
    while (pList)
    {
        if (!pCompList)
            return true;
        GROUP_REACTION* reaction = pList->m_item;
        GROUP_REACTION* compReaction = pCompList->m_item;
        if (reaction)
        {
            if (!compReaction || reaction->pForm != compReaction->pForm || reaction->iReaction != compReaction->iReaction)
                return true;
        }
        else if (compReaction)
            return true;
        pList = pList->m_pkNext;
        pCompList = pCompList->m_pkNext;
    }
    if (pCompList && !pCompList->IsEmpty())
        return true;
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046E8D0 XB1.2.1 ? PC1.2 0x0046E7D0 PC1.1 0x00467E60 PC1.0 0x00467F40 XB1.0 ?.
SInt32 TESReactionForm::GetReaction(TESForm* apForm)
{
    if (apForm)
    {
        for (BSSimpleList<GROUP_REACTION*>* pList = &m_reactionList; pList; pList = pList->m_pkNext)
        {
            if (!pList->GetItem())
                break;
            GROUP_REACTION* fr = pList->m_item;
            if (fr->pForm == apForm)
                return fr->iReaction;
        }
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046E900 XB1.2.1 0x821974F0 PC1.2 0x0046E800 PC1.1 0x00467E90 PC1.0 0x00467F70 XB1.0 ?.
void TESReactionForm::SetReaction(TESForm* apForm, SInt32 aiReaction)
{
    if (!apForm)
        return;
    for (BSSimpleList<GROUP_REACTION*>* pList = &m_reactionList; pList && pList->GetItem(); pList = pList->m_pkNext)
    {
        GROUP_REACTION* fr = pList->m_item;
        if (fr->pForm == apForm)
        {
            if (!aiReaction)
            {
                this->m_reactionList.Remove(fr);
                delete fr;
            }
            else
                fr->iReaction = aiReaction;
            return;
        }
    }
    if (aiReaction)
    {
        GROUP_REACTION* fr = new GROUP_REACTION;
        fr->pForm = apForm;
        fr->iReaction = aiReaction;
        m_reactionList.Append(fr);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046E980 XB1.2.1 0x821975C0 PC1.2 0x0046E880 PC1.1 0x00467F10 PC1.0 0x00467FF0 XB1.0 ?.
void TESReactionForm::ModReaction(TESForm* apForm, SInt32 aiReaction)
{
    if (apForm && aiReaction) {
        GROUP_REACTION* fr = 0;
        for (BSSimpleList<GROUP_REACTION*>* pList = &m_reactionList; pList; pList = pList->m_pkNext) {
            fr = pList->m_item;
            if (!fr || fr->pForm == apForm) break;
            fr = 0;
        }
        if (!fr) {
            fr = new GROUP_REACTION;
            fr->pForm = apForm;
            fr->iReaction = aiReaction;
            this->m_reactionList.Append(fr);
            return;
        }
        fr->iReaction += aiReaction;
        if (!fr->iReaction) {
            m_reactionList.Remove(fr);
            delete fr;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046E9F0 XB1.2.1 0x821976A0 PC1.2 0x0046E8F0 PC1.1 0x00467F80 PC1.0 0x00468060 XB1.0 ?.
UInt16 TESReactionForm::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = 0;
    if (aiFlags & CHANGE_FACTION_REACTIONS)
    {
        if (pSaveLoadGame->UseSaveGameBlocks())
            isize = 6;
        isize += 2;
        isize += m_reactionList.ItemsInList() * 8;
        LOG_SAVE_SIZE(isize, 0x4E9, "..\\TES Shared\\TESReactionForm.cpp");
    }
    return isize;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046EAC0 XB1.2.1 0x82197770 PC1.2 0x0046E9C0 PC1.1 0x00468050 PC1.0 0x00468130 XB1.0 ?.
void TESReactionForm::SaveGame(UInt32 aiFlags)
{
    if (!(aiFlags & CHANGE_FACTION_REACTIONS))
        return;
    SAVE_BLOCK_BEGIN_LOG();
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount, 2);
    for (BSSimpleList<GROUP_REACTION*>* plist = &m_reactionList; plist; plist = plist->m_pkNext)
    {
        if (!plist->GetItem())
            continue;
        GROUP_REACTION* preaction = plist->m_item;
        UInt32 iformID = preaction->pForm->GetFormID();
        pSaveLoadGame->SaveNumericID(&iformID, 4);
        pSaveLoadGame->SaveGameData(&preaction->iReaction, 4);
        ++icount;
    }
#ifdef XENON
    *pcount = SwapSaveUInt16(icount);
#else
    *pcount = (UInt16)icount;
#endif
    SAVE_BLOCK_END(0x50D, "..\\TES Shared\\TESReactionForm.cpp");
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046EC70 XB1.2.1 0x821978F8 PC1.2 0x0046EB70 PC1.1 0x00468200 PC1.0 0x004682E0 XB1.0 ?.
void TESReactionForm::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    if (!(aiFlags & CHANGE_FACTION_REACTIONS))
        return;
    LOAD_BLOCK_BEGIN_OUTER(0x519, "..\\TES Shared\\TESReactionForm.cpp");
    FreeReactionList();
    UInt16 icount;
    pSaveLoadGame->LoadGameData(&icount, 2);
    for (UInt32 i = 0; i < icount; i++)
    {
        UInt32 iformID;
        pSaveLoadGame->LoadNumericID(&iformID, 4);
        SInt32 ireaction;
        pSaveLoadGame->LoadGameData(&ireaction, 4);
        TESForm* pform = (TESForm*)(uintptr_t)iformID;
        SetReaction(pform, ireaction);
    }
    LOAD_BLOCK_END(0x52B, "..\\TES Shared\\TESReactionForm.cpp");
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046EED0 XB1.2.1 ? PC1.2 0x0046EDD0 PC1.1 0x00468460 PC1.0 0x00468540 XB1.0 ?.
void TESReactionForm::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    if ((aiFlags & CHANGE_FACTION_REACTIONS) == 0)
        return;

    BSSimpleList<GROUP_REACTION*>* plist = &m_reactionList;
    while (plist)
    {
        GROUP_REACTION* preaction = plist->m_item;
        if (preaction && !(preaction->pForm = TESForm::GetFormByNumericID(reinterpret_cast<UInt32>(preaction->pForm))))
        {
            plist->RemoveHead();
            delete preaction;
        }
        else
            plist = plist->m_pkNext;
    }
}
