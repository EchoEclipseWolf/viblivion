// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Dialogue/MenuTopic.cpp).
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Dialogue/MenuTopic.h"
#include "Oblivion/Interface/Menus/HUDSubtitleMenu.h"
#include "Oblivion/Interface/Menus/PersuasionMenu.h"
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/SpellPurchaseMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/Animation.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x006B8C80 XB1.2.1 ? PC1.2 0x006B8660 PC1.1 0x0069F9E0 PC1.0 0x0069F9C0 XB1.0 ?.
MenuTopic::MenuTopic()
{
    pCurrentResponse = 0;
    pQuest = 0;
    pTopic = 0;
    pInfo = 0;
    cTopicText.Set("", 0);
}

// FUNCTION PC1.2.1 0x006B8F50 XB1.2.1 0x82474518 PC1.2 0x006B8930 PC1.1 0x0069FB80 PC1.0 0x0069FB60 XB1.0 ?.
MenuTopic::~MenuTopic()
{
    if (!bGeneralTopic)
    {
        BSSimpleList<DialogueResponse*>* pList = (BSSimpleList<DialogueResponse*>*)&lResponses;
        while (pList && !pList->IsEmpty())
        {
            delete pList->m_item;
            pList->RemoveHead();
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B8CF0 XB1.2.1 0x824745E0 PC1.2 0x006B86D0 PC1.1 0x0069F5A0 PC1.0 0x0069F580 XB1.0 ?.
void MenuTopic::FillResponseList(TESQuest* apQuest, TESTopic* apTopic, TESTopicInfo* apInfo, TESObjectREFR* apSpeaker)
{
    ResponseListWrapper lResponseList;
    pInfo->CloneResponseList(lResponseList);
    BSSimpleList<TESResponse*>* pList = &lResponseList.m_listResponses;
    SInt32 i = 0;
    while (pList)
    {
        if (!pList->GetItem())
            break;
        TESResponse* pResponse = pList->m_item;
        pList = pList->m_pkNext;
        if (pResponse->GetResponseTextLength() != 0 && (!bGeneralTopic || i == 0))
        {
            DialogueResponse* pMenuResponse = new DialogueResponse(apQuest, apTopic, apInfo, apSpeaker, pResponse);
            lResponses.Append(pMenuResponse);
            ++i;
        }
    }
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006B8E00 XB1.2.1 0x82474358 PC1.2 0x006B87E0 PC1.1 0x0069FA40 PC1.0 0x0069FA20 XB1.0 ?.
MenuTopic::MenuTopic(TESQuest* apQuest, TESTopic* apTopic, TESTopicInfo* apInfo, TESObjectREFR* apSpeaker, bool abInfoRefusal)
{
    pCurrentResponse = 0;
    pQuest = 0;
    pTopic = 0;
    pInfo = 0;
    if (apTopic->GetFormID() == 0xD7)
    {
        bGeneralTopic = true;
        bTopicIsChoice = 0;
    }
    else
        bGeneralTopic = false;
    TESQuest* pResponseQuest = apQuest;
    TESTopic* pResponseTopic = apTopic;
    if (apInfo)
    {
        bTopicIsNew = apInfo->SaidOnce() == 0;
        pInfo = apInfo;
        bool bFlag = apInfo->IsInfoRefusal();
        if (abInfoRefusal && !bFlag)
        {
            TESTopic* pInfoRefusalTopic = TESTopic::GetTopic(DT_MISCELLANEOUS, 0);
            TESTopicInfo* pInfoRefusal = pInfoRefusalTopic->GetMatchingInfo(apSpeaker, pPlayer);
            if (pInfoRefusal)
            {
                pInfo = pInfoRefusal;
                pResponseTopic = pInfoRefusalTopic;
                pResponseQuest = pInfoRefusalTopic->GetOwnerQuest(pInfoRefusal);
            }
        }
        cTopicText.Set(apTopic->GetFullName(), 0);
        if (!bGeneralTopic)
        {
            TESConversationData* pChoices = pInfo->GetConversationData();
            bTopicIsChoice = (pChoices && !pChoices->GetLinkToList()->IsEmpty()) ? 1 : 0;
        }
        FillResponseList(pResponseQuest, pResponseTopic, pInfo, apSpeaker);
    }
    pQuest = pResponseQuest;
    pTopic = pResponseTopic;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B86A0 XB1.2.1 ? PC1.2 0x006B8080 PC1.1 0x0069F2F0 PC1.0 0x0069F2D0 XB1.0 ?.
UInt16 MenuTopic::GetSaveSize()
{
    UInt16 isize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize = 6;
    isize += strlen(cTopicText.m_data) + 0x10;
    LOG_SAVE_SIZE(isize, 0x209, ".\\Dialogue\\MenuTopic.cpp");
    return isize;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B8750 XB1.2.1 0x82474EF8 PC1.2 0x006B8130 PC1.1 0x0069F3A0 PC1.0 0x0069F380 XB1.0 ?.
void MenuTopic::SaveGame()
{
    SAVE_BLOCK_BEGIN_LOG();
    char* pString = cTopicText.m_data;
    UInt8 clength = strlen(pString);
    pSaveLoadGame->SaveGameData(&clength, 1);
    if (clength)
        pSaveLoadGame->SaveGameData(pString, clength);
    pSaveLoadGame->SaveGameData(&bTopicIsChoice, 1);
    pSaveLoadGame->SaveGameData(&bGeneralTopic, 1);
    pSaveLoadGame->SaveGameData(&bTopicIsNew, 1);
    UInt32 iquestID = 0;
    if (pQuest)
        iquestID = pQuest->GetFormID();
    pSaveLoadGame->SaveNumericID(&iquestID, 4);
    UInt32 itopicID = 0;
    if (pTopic)
        itopicID = pTopic->GetFormID();
    pSaveLoadGame->SaveNumericID(&itopicID, 4);
    UInt32 iinfoID = 0;
    if (pInfo)
        iinfoID = pInfo->GetFormID();
    pSaveLoadGame->SaveNumericID(&iinfoID, 4);
    SAVE_BLOCK_END(0x22F, ".\\Dialogue\\MenuTopic.cpp");
}

// FUNCTION PC1.2.1 0x006B8050 XB1.2.1 ? PC1.2 0x006B7A30 PC1.1 0x0069EE20 PC1.0 0x0069EE20 XB1.0 ?.
void EmitDialogueResponseDtor(DialogueResponse* apResponse) { apResponse->DialogueResponse::~DialogueResponse(); }

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B8950 XB1.2.1 0x824750E8 PC1.2 0x006B8330 PC1.1 0x0069F6A0 PC1.0 0x0069F680 XB1.0 ?.
void MenuTopic::LoadGame(TESObjectREFR* apSpeaker)
{
    LOAD_BLOCK_BEGIN_OUTER(0x235, ".\\Dialogue\\MenuTopic.cpp");
    char ptext[0x104];
    memset(ptext, 0, sizeof(ptext));
    UInt8 clength;
    pSaveLoadGame->LoadGameData(&clength, 1);
    if (clength)
    {
        pSaveLoadGame->LoadGameData(ptext, clength);
        cTopicText.Set(ptext, 0);
    }
    pSaveLoadGame->LoadGameData(&bTopicIsChoice, 1);
    pSaveLoadGame->LoadGameData(&bGeneralTopic, 1);
    pSaveLoadGame->LoadGameData(&bTopicIsNew, 1);
    UInt32 iquestID;
    pSaveLoadGame->LoadNumericID(&iquestID, 4);
    pQuest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(iquestID));
    UInt32 itopicID;
    pSaveLoadGame->LoadNumericID(&itopicID, 4);
    pTopic = dynamic_cast<TESTopic*>(TESForm::GetFormByNumericID(itopicID));
    UInt32 iinfoID;
    pSaveLoadGame->LoadNumericID(&iinfoID, 4);
    pInfo = dynamic_cast<TESTopicInfo*>(TESForm::GetFormByNumericID(iinfoID));
    LOAD_BLOCK_END(0x259, ".\\Dialogue\\MenuTopic.cpp");
}


// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline BSSimpleList<MenuTopic*>* GetTopicNode(BSSimpleList<MenuTopic*>* apNode, SInt32 aiIndex)
{
    SInt32 i = 0;
    if (apNode)
    {
        apNode = apNode->m_pkNext;
        while (apNode)
        {
            if (i >= aiIndex)
                return apNode;
            apNode = apNode->m_pkNext;
            i++;
        }
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B8560 XB1.2.1 ? PC1.2 0x006B7F40 PC1.1 0x0069F1B0 PC1.0 0x0069F190 XB1.0 ?.
bool MenuTopic::FirstResponse()
{
    pCurrentResponse = &lResponses;
    return pCurrentResponse && pCurrentResponse->m_item;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B8580 XB1.2.1 ? PC1.2 0x006B7F60 PC1.1 0x0069F1D0 PC1.0 0x0069F1B0 XB1.0 ?.
bool MenuTopic::NextResponse()
{
    if (pCurrentResponse)
        pCurrentResponse = pCurrentResponse->m_pkNext;
    return pCurrentResponse && pCurrentResponse->m_item;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B85B0 XB1.2.1 0x824746F8 PC1.2 0x006B7F90 PC1.1 0x0069F200 PC1.0 0x0069F1E0 XB1.0 ?.
DialogueResponse* MenuTopic::GetCurrentResponse()
{
    if (pCurrentResponse)
        return pCurrentResponse->m_item;
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B9250 XB1.2.1 0x82474718 PC1.2 0x006B8C30 PC1.1 0x0069FE80 PC1.0 0x0069FE60 XB1.0 ?.
void MenuTopicManager::ClearTopicList(bool abClearGreeting)
{
    pCurrentTopic = 0;
    BSSimpleList<MenuTopic*>* pList = &lTopics;
    if (!abClearGreeting)
    {
        if (!pList)
            return;
        pList = pList->m_pkNext;
    }
    while (pList && !pList->IsEmpty())
    {
        if (!((MenuTopic*)pList->m_item)->bGeneralTopic)
            delete (MenuTopic*)pList->m_item;
        pList->RemoveHead();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006B85C0 XB1.2.1 ? PC1.2 0x006B7FA0 PC1.1 0x0069F210 PC1.0 0x0069F1F0 XB1.0 ?.
UInt32 MenuTopicManager::FirstTopic(bool abSkipGreeting)
{
    pCurrentTopic = &lTopics;
    if (abSkipGreeting)
    {
        if (!this->pCurrentTopic)
            return false;
        pCurrentTopic = pCurrentTopic->m_pkNext;
    }
    if (pCurrentTopic && pCurrentTopic->m_item)
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B85F0 XB1.2.1 ? PC1.2 0x006B7FD0 PC1.1 0x0069F240 PC1.0 0x0069F220 XB1.0 ?.
UInt32 MenuTopicManager::NextTopic()
{
    bool bResult = false;
    if (pCurrentTopic)
    {
        this->pCurrentTopic = this->pCurrentTopic->m_pkNext;
        if (pCurrentTopic && pCurrentTopic->m_item)
            return true;
    }
    return bResult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B8610 XB1.2.1 ? PC1.2 0x006B7FF0 PC1.1 0x0069F260 PC1.0 0x0069F240 XB1.0 ?.
UInt32 MenuTopicManager::GoToTopic(SInt32 aiIndex)
{
    BSSimpleList<MenuTopic*>* ptopic = GetTopicNode(&lTopics, aiIndex);
    if (ptopic)
    {
        pCurrentTopic = ptopic;
        if (ptopic->m_item)
            return 1;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B8650 XB1.2.1 0x824747D0 PC1.2 0x006B8030 PC1.1 0x0069F2A0 PC1.0 0x0069F280 XB1.0 ?.
MenuTopic* MenuTopicManager::GetCurrentTopic()
{
    if (pCurrentTopic)
        return this->pCurrentTopic->m_item;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B8660 XB1.2.1 0x82474858 PC1.2 0x006B8040 PC1.1 0x0069F2B0 PC1.0 0x0069F290 XB1.0 ?.
MenuTopicManager* MenuTopicManager::Instance()
{
    if (!MenuTopicManager::pInstance)
        MenuTopicManager::pInstance = new MenuTopicManager;
    return MenuTopicManager::pInstance;
}

// Sets the speaker and fills the list for a topic, or for the player's topics.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B93B0 XB1.2.1 0x824748C8 PC1.2 0x006B8D90 PC1.1 0x0069FFF0 PC1.0 0x0069FFD0 XB1.0 ?.
bool MenuTopicManager::Initialize(TESObjectREFR* apSpeaker, TESTopic* apForceGreeting)
{
    ClearData();
    this->pSpeaker = apSpeaker;
    if (!apForceGreeting)
        apForceGreeting = TESTopic::GetTopic(DT_TOPIC, 0);
    BSSimpleList<TESTopic*>* pList;
    if (apForceGreeting)
    {
        bool bdummyBool;
        TESTopicInfo* pInfo = apForceGreeting->GetMatchingInfo(bdummyBool, (TESObjectREFR*)this->pSpeaker, pPlayer);
        if (pInfo)
        {
            TESQuest* pQuest = apForceGreeting->GetOwnerQuest(pInfo);
            MenuTopic* pGreeting = new MenuTopic(pQuest, apForceGreeting, pInfo, (TESObjectREFR*)this->pSpeaker, false);
            lTopics.Append(pGreeting);
            if (pGreeting)
            {
                TESTopicInfo* pGreetInfo = pGreeting->GetInfo();
                if (pGreetInfo && pGreetInfo->IsGoodbye())
                {
                    pGreetInfo->AddTopicList();
                    pGreetInfo->RunResult((TESObjectREFR*)this->pSpeaker);
                    return true;
                }
                if (pGreeting->GetInfo() && pGreeting->bTopicIsChoice)
                    pList = (BSSimpleList<TESTopic*>*)pGreetInfo->GetConversationData()->GetLinkToList();
                else
                    pList = pPlayer->GetTopicList();
            }
            else
                pList = pPlayer->GetTopicList();
        }
        else
            pList = pPlayer->GetTopicList();
    }
    else
        pList = pPlayer->GetTopicList();
    FillTopicList(pList);
    pCurrentTopic = &this->lTopics;
    return false;
}

// Applies the current topic choice: runs the info's result script (stopping when it ends the conversation) and
// rebuilds the topics from the choices of the info, or from the player's known topics.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B92C0 XB1.2.1 0x82474A38 PC1.2 0x006B8CA0 PC1.1 0x0069FF00 PC1.0 0x0069FEE0 XB1.0 ?.
bool MenuTopicManager::Update(bool abApplyCurrentTopic, bool abNoChoices)
{
    BSSimpleList<MenuTopic*>* pList = pCurrentTopic;
    TESTopicInfo* pLastTopicInfo = 0;
    bool bIsChoiceList = false;
    bool bNoresult = false;
    bool bNoChoices = false;
    if (pList && pList->m_item && pList->m_item->bGeneralTopic && !pList->m_item->GetInfo()->IsRunRumorResults())
        bNoChoices = true;
    if (abApplyCurrentTopic)
    {
        if (pList && pList->m_item)
        {
            pLastTopicInfo = pList->m_item->GetInfo();
            bIsChoiceList = pList->m_item->IsChoice();
        }
    }
    if (pList && pList->m_item && pList->m_item->bGeneralTopic)
        bNoresult = true;
    if (abNoChoices)
        ClearTopicList(true);
    else
        ClearTopicList(false);
    if (pLastTopicInfo)
    {
        pLastTopicInfo->AddTopicList();
        if (!bNoChoices)
        {
            if (pLastTopicInfo->IsGoodbye() || (pLastTopicInfo->RunResult((TESObjectREFR*)pSpeaker), pLastTopicInfo->IsGoodbye()))
                return true;
        }
    }
    FillTopicList(bIsChoiceList && !bNoresult ? (BSSimpleList<TESTopic*>*)&pLastTopicInfo->GetConversationData()->m_listLinkTo
        : pPlayer->GetTopicList());
    this->pCurrentTopic = &lTopics;
    if (pCurrentTopic)
        pCurrentTopic = pCurrentTopic->m_pkNext;
    return false;
}

// Adds a data entry for each topic of the list that has a matching info.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006B9010 XB1.2.1 0x82474B98 PC1.2 0x006B89F0 PC1.1 0x0069FC40 PC1.0 0x0069FC20 XB1.0 ?.
void MenuTopicManager::FillTopicList(BSSimpleList<TESTopic*>* apList)
{
    bool bGreeting = false;
    Actor* pactor = dynamic_cast<Actor*>((TESObjectREFR*)pSpeaker);
    if (lTopics.ItemsInList() < 1)
        return;
    while (apList)
    {
        TESTopic* pTopic = apList->m_item;
        if (!pTopic)
            return;
        apList = apList->m_pkNext;
        if (pTopic->GetFormID() == 0xD7 && !pactor->HasNoRumors())
        {
            MenuTopic* pGreeting = ((TESObjectREFR*)this->pSpeaker)->GetExtra()->GetInfoGeneralTopic((TESObjectREFR*)this->pSpeaker);
            if (pGreeting && !bGreeting)
            {
                if (pGreeting->FirstResponse() && !bGreeting && !this->lTopics.IsInList(pGreeting))
                    lTopics.Append(pGreeting);
                bGreeting = true;
            }
        }
        bool bDispositionFailure = false;
        TESTopicInfo* pInfo = pTopic->GetMatchingInfo(bDispositionFailure, (TESObjectREFR*)this->pSpeaker, pPlayer);
        if (!pInfo)
            continue;
        TESQuest* pQuest = pTopic->GetOwnerQuest(pInfo);
        bool bStore = false;
        bool bAdd = true;
        if (pTopic->GetFormID() == 0xD7)
        {
            if (!bGreeting && !pactor->HasNoRumors())
                bStore = true;
            else
                bAdd = false;
        }
        MenuTopic* pMenuTopic = 0;
        if (bAdd)
            pMenuTopic = new MenuTopic(pQuest, pTopic, pInfo, (TESObjectREFR*)this->pSpeaker, bDispositionFailure);
        if (bStore && !pMenuTopic->GetInfo()->IsSayOnce())
            ((TESObjectREFR*)this->pSpeaker)->GetExtra()->SetInfoGeneralTopic(pMenuTopic);
        if (bAdd && pMenuTopic->FirstResponse() && !lTopics.IsInList(pMenuTopic))
            lTopics.Append(pMenuTopic);
        else if (pMenuTopic)
            delete pMenuTopic;
    }
}

// GLOBAL PC1.2.1 0x00B3C218 XB1.2.1 0x82AF16C4 PC1.2 0x00B3C218 PC1.1 0x00B004E8 PC1.0 0x00AE6888 XB1.0 ?. Name src: OR PDB
MenuTopicManager* MenuTopicManager::pInstance;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B94E0 XB1.2.1 0x824747F0 PC1.2 0x006B8EC0 PC1.1 0x006A0130 PC1.0 0x006A0110 XB1.0 ?.
void MenuTopicManager::Destroy()
{
    MenuTopicManager* pList = MenuTopicManager::pInstance;
    if (pList)
    {
        delete pList;
        MenuTopicManager::pInstance = 0;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x004B2460 XB1.2.1 ? PC1.2 F0x0046C940 PC1.1 F0x0077DD90 PC1.0 F0x007FF000 XB1.0 ?.
MenuTopic* MenuTopicManager::GetFirstEntry()
{
    return lTopics.m_item;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 TESResponse::GetResponseTextLength() const
{
    return this->cResponseText.Length();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESTopicInfo::IsRunRumorResults()
{
    return (m_Data.flags & TIF_RUMORRESULTS) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESTopicInfo::SaidOnce()
{
    return bSaidOnce;
}
