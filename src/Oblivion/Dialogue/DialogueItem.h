// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Dialogue/DialogueItem.h).
#ifndef OBLIVION_DIALOGUEITEM_H
#define OBLIVION_DIALOGUEITEM_H

#include "Oblivion/Dialogue/DialogueResponse.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESTopic.h"

class DialogueResponse;

class TESTopicInfo;

class TESObjectREFR;

class TESQuest;

// An info picked for a speaker, with its responses.
// Type location src: OR PDB.
// CLASS DialogueItem. Name src: OR PDB
class DialogueItem
{
public:
    // Resets the response iterator. Shared by several list iterators.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7BA0 XB1.2.1 ? PC1.2 0x006B7590 PC1.1 0x0069E810 PC1.0 0x0069E850 XB1.0 ?.
    bool FirstResponse();
    // Current response of the iterator. Shared by several list iterators.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7C20 XB1.2.1 ? PC1.2 0x006B6ED0 PC1.1 0x0069E1A0 PC1.0 0x0069E1A0 XB1.0 ?.
    DialogueResponse* GetCurrentResponse();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7C00 XB1.2.1 ? PC1.2 0x006B75F0 PC1.1 0x0069E8A0 PC1.0 0x0069E8E0 XB1.0 ?.
    bool NextResponse();
    // Frees the responses. Shared by several list destructors.
    // FUNCTION PC1.2.1 0x006B81D0 XB1.2.1 0x82283CB8 PC1.2 0x006B7BB0 PC1.1 0x0069EE80 PC1.0 0x0069EE80 XB1.0 ?.
    ~DialogueItem();
    // FUNCTION PC1.2.1 0x006B7BE0 XB1.2.1 ? PC1.2 0x006B75D0 PC1.1 0x0069E880 PC1.0 0x0069E8C0 XB1.0 ?.
    DialogueItem();
    // Builds the responses of an info.
    // Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B80D0 XB1.2.1 0x82473A20 PC1.2 0x006B7AB0 PC1.1 0x0069ED00 PC1.0 0x0069ED00 XB1.0 ?.
    DialogueItem(TESQuest* quest, TESTopic* topic, TESTopicInfo* info, TESObjectREFR* speaker);
    // Index of a response in the item; reports an error when missing.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7C60 XB1.2.1 ? PC1.2 0x006B7640 PC1.1 0x0069E900 PC1.0 0x0069E900 XB1.0 ?.
    UInt16 GetDialogueResponseIndex(DialogueResponse* apDialogueResponse);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7CA0 XB1.2.1 ? PC1.2 0x006B7680 PC1.1 0x0069E940 PC1.0 0x0069E940 XB1.0 ?.
    DialogueResponse* GetDialogueResponseByIndex(SInt16 aiIndex);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7CF0 XB1.2.1 ? PC1.2 0x006B76D0 PC1.1 0x0069E990 PC1.0 0x0069E990 XB1.0 ?.
    UInt16 GetSaveSize();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7D30 XB1.2.1 0x82473C48 PC1.2 0x006B7710 PC1.1 0x0069E9D0 PC1.0 0x0069E9D0 XB1.0 ?.
    void SaveGame();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7E50 XB1.2.1 0x82473DB8 PC1.2 0x006B7830 PC1.1 0x0069EAF0 PC1.0 0x0069EAF0 XB1.0 ?.
    void LoadGame();
    // Makes the given response current.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x006B74F0 XB1.2.1 ? PC1.2 F0x006B6EE0 PC1.1 F0x0069E8C0 PC1.0 F0x0069E1B0 XB1.0 ?.
    void SetCurrentResponse(DialogueResponse* apDialogueResponse);
    // Resolves the speaker form ID.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7BB0 XB1.2.1 ? PC1.2 0x006B75A0 PC1.1 0x0069E850 PC1.0 0x0069E890 XB1.0 ?.
    void InitLoadGame();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7C30 XB1.2.1 0x82473B18 PC1.2 0x006B7610 PC1.1 0x0069E820 PC1.0 0x0069E860 XB1.0 ?.
    void RunResult();

private:
    BSSimpleList<DialogueResponse*> lResponses;  // 00. Name src: OR PDB
    BSSimpleList<DialogueResponse*>* pCurrentResponse;   // 08. Name src: OR PDB
    TESTopicInfo* pInfo;             // 0C. Name src: OR PDB
    TESTopic* pTopic;                // 10. Name src: OR PDB
    TESQuest* pQuest;                // 14. Name src: OR PDB
    TESObjectREFR* pSpeaker;         // 18. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESTopicInfo* GetInfo() { return this->pInfo; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESTopic* GetTopic() { return this->pTopic; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* GetSpeaker() { return this->pSpeaker; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESQuest* GetQuest() { return this->pQuest; }
};

#endif
