// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Dialogue/MenuTopic.h).
#ifndef OBLIVION_MENUTOPIC_H
#define OBLIVION_MENUTOPIC_H

#include "TESShared/BSSimpleList.h"
#include "Types.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "TESShared/BSString.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/BSTimer.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "TESShared/MapMarkerData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "TESShared/ExtraDataList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

// Type location src: OR PDB.
// CLASS MenuTopic. Name src: OR PDB
class MenuTopic
{
    friend class ExtraDataList;
    friend class MenuTopicManager;
    friend class DialogMenu;
public:
    // FUNCTION PC1.2.1 0x006B8C80 XB1.2.1 ? PC1.2 0x006B8660 PC1.1 0x0069F9E0 PC1.0 0x0069F9C0 XB1.0 ?.
    MenuTopic();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B8E00 XB1.2.1 0x82474358 PC1.2 0x006B87E0 PC1.1 0x0069FA40 PC1.0 0x0069FA20 XB1.0 ?.
    MenuTopic(TESQuest* apQuest, TESTopic* apTopic, TESTopicInfo* apInfo, TESObjectREFR* apSpeaker, bool abInfoRefusal);
    // Reads the data from the save game.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B8950 XB1.2.1 0x824750E8 PC1.2 0x006B8330 PC1.1 0x0069F6A0 PC1.0 0x0069F680 XB1.0 ?.
    void LoadGame(TESObjectREFR* apSpeaker);
    // FUNCTION PC1.2.1 0x006B8F50 XB1.2.1 0x82474518 PC1.2 0x006B8930 PC1.1 0x0069FB80 PC1.0 0x0069FB60 XB1.0 ?.
    ~MenuTopic();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B86A0 XB1.2.1 ? PC1.2 0x006B8080 PC1.1 0x0069F2F0 PC1.0 0x0069F2D0 XB1.0 ?.
    UInt16 GetSaveSize();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B8750 XB1.2.1 0x82474EF8 PC1.2 0x006B8130 PC1.1 0x0069F3A0 PC1.0 0x0069F380 XB1.0 ?.
    void SaveGame();

private:
    // Rebuilds the response list in place for another speaker.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B8CF0 XB1.2.1 0x824745E0 PC1.2 0x006B86D0 PC1.1 0x0069F5A0 PC1.0 0x0069F580 XB1.0 ?.
    void FillResponseList(TESQuest* apQuest, TESTopic* apTopic, TESTopicInfo* apInfo, TESObjectREFR* apSpeaker);
public:
    // Name src: OR PDB
    void FillResponseList(TESObjectREFR*);
private:
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00422DF0 XB1.2.1 ? PC1.2 0x00422C00 PC1.1 - PC1.0 - XB1.0 ?.
    bool GetResponseListEmpty();
    // Rewinds to the first response and returns it. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B8560 XB1.2.1 ? PC1.2 0x006B7F40 PC1.1 0x0069F1B0 PC1.0 0x0069F190 XB1.0 ?.
    bool FirstResponse();
    // Advances the response iterator. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B8580 XB1.2.1 ? PC1.2 0x006B7F60 PC1.1 0x0069F1D0 PC1.0 0x0069F1B0 XB1.0 ?.
    bool NextResponse();
    // Response of the iterator. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B85B0 XB1.2.1 0x824746F8 PC1.2 0x006B7F90 PC1.1 0x0069F200 PC1.0 0x0069F1E0 XB1.0 ?.
    DialogueResponse* GetCurrentResponse();

private:
    BSStringT<char> cTopicText;              // 00. Name src: OR PDB
    bool bTopicIsChoice;                    // 08. Name src: OR PDB
public:
    UInt8 pad09[3];                 // 09. Name src: inferred
private:
    BSSimpleList<DialogueResponse*> lResponses;  // 0C. Name src: OR PDB
    TESQuest* pQuest;               // 14. Name src: OR PDB
    TESTopicInfo* pInfo;            // 18. Name src: OR PDB
public:
    BSSimpleList<DialogueResponse*>* pCurrentResponse;                   // 1C. Name src: OR PDB
    bool bGeneralTopic;                     // 20. Name src: OR PDB
    bool bTopicIsNew;                    // 21. Name src: OR PDB
    UInt8 pad22[2];                 // 22. Name src: inferred
    TESTopic* pTopic;               // 24. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSStringT<char>& GetTopicText();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESTopicInfo* GetInfo() { return pInfo; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESTopic* GetTopic() { return pTopic; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESQuest* GetQuest() { return pQuest; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsChoice() { return bTopicIsChoice; }
};

class TESTopic;
class TESObjectREFR;
class MenuTopic;

// Topic choices shown in the dialog menu.
// Type location src: OR PDB.
// CLASS MenuTopicManager. Name src: OR PDB
class MenuTopicManager
{
    // GLOBAL PC1.2.1 0x00B3C218 XB1.2.1 0x82AF16C4 PC1.2 0x00B3C218 PC1.1 0x00B004E8 PC1.0 0x00AE6888 XB1.0 ?. Name src: OR PDB
    static MenuTopicManager* pInstance;
public:
private:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MenuTopicManager() { pCurrentTopic = 0; pSpeaker = 0; }
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~MenuTopicManager() { ClearData(); }

    // Deletes the lazily created instance.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B94E0 XB1.2.1 0x824747F0 PC1.2 0x006B8EC0 PC1.1 0x006A0130 PC1.0 0x006A0110 XB1.0 ?.
    static void Destroy();

    // Lazily created list instance.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B8660 XB1.2.1 0x82474858 PC1.2 0x006B8040 PC1.1 0x0069F2B0 PC1.0 0x0069F290 XB1.0 ?.
    static MenuTopicManager* Instance();
    // Resets the iterator, optionally past the head.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B85C0 XB1.2.1 ? PC1.2 0x006B7FA0 PC1.1 0x0069F210 PC1.0 0x0069F1F0 XB1.0 ?.
    UInt32 FirstTopic(bool abSkipGreeting);
private:
    // Deletes the topic entries.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B9250 XB1.2.1 0x82474718 PC1.2 0x006B8C30 PC1.1 0x0069FE80 PC1.0 0x0069FE60 XB1.0 ?.
    void ClearTopicList(bool abClearGreeting);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearData() { pSpeaker = 0; ClearTopicList(true); }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B9010 XB1.2.1 0x82474B98 PC1.2 0x006B89F0 PC1.1 0x0069FC40 PC1.0 0x0069FC20 XB1.0 ?.
    void FillTopicList(BSSimpleList<TESTopic*>* apList);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B93B0 XB1.2.1 0x824748C8 PC1.2 0x006B8D90 PC1.1 0x0069FFF0 PC1.0 0x0069FFD0 XB1.0 ?.
    bool Initialize(TESObjectREFR* apSpeaker, TESTopic* apForceGreeting);
    // Advances the iterator.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B85F0 XB1.2.1 ? PC1.2 0x006B7FD0 PC1.1 0x0069F240 PC1.0 0x0069F220 XB1.0 ?.
    UInt32 NextTopic();
    // Moves the iterator to an index.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B8610 XB1.2.1 ? PC1.2 0x006B7FF0 PC1.1 0x0069F260 PC1.0 0x0069F240 XB1.0 ?.
    UInt32 GoToTopic(SInt32 aiIndex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B8650 XB1.2.1 0x824747D0 PC1.2 0x006B8030 PC1.1 0x0069F2A0 PC1.0 0x0069F280 XB1.0 ?.
    MenuTopic* GetCurrentTopic();
    // Applies the topic choice.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B92C0 XB1.2.1 0x82474A38 PC1.2 0x006B8CA0 PC1.1 0x0069FF00 PC1.0 0x0069FEE0 XB1.0 ?.
    bool Update(bool abApplyCurrentTopic, bool abNoChoices);
    // First topic entry. Shares its code with ItemChange::GetCount.
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x004B2460 XB1.2.1 ? PC1.2 F0x0046C940 PC1.1 F0x0077DD90 PC1.0 F0x007FF000 XB1.0 ?.
    MenuTopic* GetFirstEntry();

    BSSimpleList<MenuTopic*>* pCurrentTopic;    // 00. Name src: OR PDB
    BSSimpleList<MenuTopic*> lTopics;   // 04. Name src: OR PDB
private:
    TESObjectREFR* pSpeaker;                  // 0C. Name src: OR PDB
};

#endif
