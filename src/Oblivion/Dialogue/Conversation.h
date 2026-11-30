// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Dialogue/Conversation.h).
#ifndef OBLIVION_DIALOGUE_CONVERSATION_H
#define OBLIVION_DIALOGUE_CONVERSATION_H

#include "Oblivion/Dialogue/DialogueItem.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/Package.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"

// Type location src: OR PDB.
// CLASS Conversation. Name src: OR PDB
class Conversation
{
public:
    // FUNCTION PC1.2.1 0x006B7410 XB1.2.1 ? PC1.2 0x006B6DF0 PC1.1 0x0069E0C0 PC1.0 0x0069E0C0 XB1.0 ?.
    Conversation();
    // Builds the list from the pre-0x20 save data.
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7420 XB1.2.1 ? PC1.2 0x006B6E00 PC1.1 0x0069E0D0 PC1.0 0x0069E0D0 XB1.0 ?.
    Conversation(TESObjectREFR* speaker, TESObjectREFR* target, TESTopic* topic, UInt32 oldData);
    // FUNCTION PC1.2.1 0x006B7B90 XB1.2.1 ? PC1.2 0x006B7580 PC1.1 0x0069E800 PC1.0 0x0069E840 XB1.0 ?.
    ~Conversation();
private:
    // Deletes every dialogue item and empties the list.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7450 XB1.2.1 ? PC1.2 0x006B6E30 PC1.1 0x0069E100 PC1.0 0x0069E100 XB1.0 ?.
    void ClearList();
public:
    // Resolves form IDs after loading.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7B60 XB1.2.1 ? PC1.2 0x006B7550 PC1.1 0x0069E7D0 PC1.0 0x0069E810 XB1.0 ?.
    void InitLoadGame();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B74F0 XB1.2.1 ? PC1.2 0x006B6EE0 PC1.1 0x0069E8C0 PC1.0 0x0069E1B0 XB1.0 ?.
    void SetCurrentItem(DialogueItem* apDialogueItem);
    // Returns whether the list has a usable entry.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B74B0 XB1.2.1 ? PC1.2 0x006B6E90 PC1.1 0x0069E160 PC1.0 0x0069E160 XB1.0 ?.
    bool FirstItem();
    // Advances to the next entry; returns whether it is usable.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B74C0 XB1.2.1 ? PC1.2 0x006B6EA0 PC1.1 0x0069E170 PC1.0 0x0069E170 XB1.0 ?.
    bool NextItem();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7840 XB1.2.1 0x824737F0 PC1.2 0x006B7230 PC1.1 0x0069E4B0 PC1.0 0x0069E4F0 XB1.0 ?.
    void LoadGame();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7560 XB1.2.1 ? PC1.2 0x006B6F50 PC1.1 0x0069E1F0 PC1.0 0x0069E230 XB1.0 ?.
    DialogueItem* GetDialogueItemByIndex(SInt16 aiIndex);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B75B0 XB1.2.1 0x824734A0 PC1.2 0x006B6FA0 PC1.1 0x0069E240 PC1.0 0x0069E280 XB1.0 ?.
    UInt16 GetSaveSize();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7690 XB1.2.1 0x82473638 PC1.2 0x006B7080 PC1.1 0x0069E300 PC1.0 0x0069E340 XB1.0 ?.
    void SaveGame();
    // Index of an entry in the list; reports an error when missing.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7520 XB1.2.1 ? PC1.2 0x006B6F10 PC1.1 0x0069E1B0 PC1.0 0x0069E1F0 XB1.0 ?.
    UInt16 GetDialogueItemIndex(DialogueItem* apDialogueItem);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    DialogueItem* GetCurrentItem();

private:
    BSSimpleList<DialogueItem*> lDialogueItems; // 00. Name src: OR PDB
    BSSimpleList<DialogueItem*>* pCurrentItem;  // 08. Name src: OR PDB
    UInt32 iCreationTime;                       // 0C. Name src: OR PDB
};

#endif // OBLIVION_DIALOGUE_CONVERSATION_H
