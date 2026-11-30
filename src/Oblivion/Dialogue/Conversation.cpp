// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Dialogue/Conversation.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include <malloc.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/AlarmPackage.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/MobileObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/SpectatorPackage.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include "TESShared/Animation.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include <time.h>

// FUNCTION PC1.2.1 0x006B7B90 XB1.2.1 ? PC1.2 0x006B7580 PC1.1 0x0069E800 PC1.0 0x0069E840 XB1.0 ?.
Conversation::~Conversation()
{
    ClearList();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B74B0 XB1.2.1 ? PC1.2 0x006B6E90 PC1.1 0x0069E160 PC1.0 0x0069E160 XB1.0 ?.
bool Conversation::FirstItem()
{
    pCurrentItem = &lDialogueItems;
    return pCurrentItem && pCurrentItem->m_item;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B74C0 XB1.2.1 ? PC1.2 0x006B6EA0 PC1.1 0x0069E170 PC1.0 0x0069E170 XB1.0 ?.
bool Conversation::NextItem()
{
    BSSimpleList<DialogueItem*>* pCurrent = pCurrentItem;
    if (pCurrent)
        pCurrentItem = pCurrent->m_pkNext;
    BSSimpleList<DialogueItem*>* pNode = pCurrentItem;
    return pNode && pNode->m_item;
}

// FUNCTION PC1.2.1 0x006B7410 XB1.2.1 ? PC1.2 0x006B6DF0 PC1.1 0x0069E0C0 PC1.0 0x0069E0C0 XB1.0 ?.
Conversation::Conversation()
{
    iCreationTime = 0;
    pCurrentItem = 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B75B0 XB1.2.1 0x824734A0 PC1.2 0x006B6FA0 PC1.1 0x0069E240 PC1.0 0x0069E280 XB1.0 ?.
UInt16 Conversation::GetSaveSize()
{
    UInt16 isize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize = 6;
    isize += 2;
    for (BSSimpleList<DialogueItem*>* plist = &lDialogueItems; plist && (!plist->IsEmpty()); plist = plist->m_pkNext)
        isize += plist->m_item->GetSaveSize();
    isize += 2;
    LOG_SAVE_SIZE(isize, 0xBE, ".\\Dialogue\\Conversation.cpp");
    return isize;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B7690 XB1.2.1 0x82473638 PC1.2 0x006B7080 PC1.1 0x0069E300 PC1.0 0x0069E340 XB1.0 ?.
void Conversation::SaveGame()
{
    SAVE_BLOCK_BEGIN_LOG();
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount, 2);
    for (BSSimpleList<DialogueItem*>* plist = &lDialogueItems; plist && (plist->m_pkNext || plist->GetItem()); plist = plist->m_pkNext)
    {
        plist->GetItem()->SaveGame();
        ++icount;
    }
#ifdef XENON  // saves are little-endian
    *pcount = SwapSaveUInt16((UInt16)icount);
#else
    *pcount = (UInt16)icount;
#endif
    SInt16 icurrentItem = -1;
    if (pCurrentItem)
        icurrentItem = GetDialogueItemIndex(pCurrentItem->GetItem());
    pSaveLoadGame->SaveGameData(&icurrentItem, 2);
    SAVE_BLOCK_END(0xDF, ".\\Dialogue\\Conversation.cpp");
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006B7420 XB1.2.1 ? PC1.2 0x006B6E00 PC1.1 0x0069E0D0 PC1.0 0x0069E0D0 XB1.0 ?.
Conversation::Conversation(TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, TESTopic* apStartingTopic, UInt32 aiCreationTime)
{
    pCurrentItem = 0;
    TESTopic::CreateConversation(apSpeaker, apTarget, &lDialogueItems, apStartingTopic);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B7450 XB1.2.1 ? PC1.2 0x006B6E30 PC1.1 0x0069E100 PC1.0 0x0069E100 XB1.0 ?.
void Conversation::ClearList()
{
    BSSimpleList<DialogueItem*>* pList = &lDialogueItems;
    if (pList)
    {
        while (pList && !pList->IsEmpty())
        {
            DialogueItem* pItem = pList->m_item;
            if (pItem)
                delete pItem;
            pList->RemoveHead();
        }
    }
    pCurrentItem = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B7840 XB1.2.1 0x824737F0 PC1.2 0x006B7230 PC1.1 0x0069E4B0 PC1.0 0x0069E4F0 XB1.0 ?.
void Conversation::LoadGame()
{
    LOAD_BLOCK_BEGIN_OUTER(0xE5, ".\\Dialogue\\Conversation.cpp");
    UInt16 icount;
    pSaveLoadGame->LoadGameData(&icount, 2);
    UInt32 i = 0;
    while (i < icount)
    {
        DialogueItem* pdialogueItem = new DialogueItem;
        pdialogueItem->LoadGame();
        if (pdialogueItem)
            lDialogueItems.AddTail(pdialogueItem);
        i++;
    }
    UInt16 icurrentItem;
    pSaveLoadGame->LoadGameData(&icurrentItem, 2);
    if (icurrentItem != 0xFFFF)
    {
        DialogueItem* entry = GetDialogueItemByIndex(icurrentItem);
        for (BSSimpleList<DialogueItem*>* node = &lDialogueItems; node && (!node->IsEmpty()); node = node->m_pkNext)
        {
            if (entry == node->m_item)
            {
                pCurrentItem = node;
                break;
            }
        }
    }
    else
        pCurrentItem = 0;
    LOAD_BLOCK_END(0xFB, ".\\Dialogue\\Conversation.cpp");
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B7B60 XB1.2.1 ? PC1.2 0x006B7550 PC1.1 0x0069E7D0 PC1.0 0x0069E810 XB1.0 ?.
void Conversation::InitLoadGame()
{
    for (BSSimpleList<DialogueItem*>* plist = &lDialogueItems; plist && (plist->m_pkNext || plist->m_item); plist = plist->m_pkNext)
        plist->m_item->InitLoadGame();
}
