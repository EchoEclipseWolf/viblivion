// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Dialogue/DialogueResponse.h).
#ifndef OBLIVION_DIALOGUERESPONSE_H
#define OBLIVION_DIALOGUERESPONSE_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"

// The destructor is compiler-generated;

// A spoken response of a dialogue item.
// Type location src: OR PDB.
// CLASS DialogueResponse. Name src: OR PDB
class DialogueResponse
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSStringT<char>& GetVoice() { return cVoice; }
    // Writes the response to the save.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B84A0 XB1.2.1 0x824740F0 PC1.2 0x006B7E80 PC1.1 0x0069EF20 PC1.0 0x0069EF20 XB1.0 ?.
    void SaveGame();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B83B0 XB1.2.1 0x82474048 PC1.2 0x006B7D90 PC1.1 0x0069F0F0 PC1.0 0x0069F0F0 XB1.0 ?.
    DialogueResponse(TESQuest* apQuest, TESTopic* apTopic, TESTopicInfo* apInfo, TESObjectREFR* apSpeaker,
                     TESResponse* apResponse);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B8460 XB1.2.1 ? PC1.2 0x006B7E40 PC1.1 0x0069EEE0 PC1.0 0x0069EEE0 XB1.0 ?.
    UInt16 GetSaveSize();
    // FUNCTION PC1.2.1 0x006B8390 XB1.2.1 ? PC1.2 0x006B7D70 PC1.1 0x0069F0D0 PC1.0 0x0069F0D0 XB1.0 ?.
    DialogueResponse();
    // Reads the response from the save.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B8280 XB1.2.1 0x824741E8 PC1.2 0x006B7C60 PC1.1 0x0069EFD0 PC1.0 0x0069EFD0 XB1.0 ?.
    void LoadGame();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    DIALOGUE_EMOTION GetEmotion() { return eEmotion; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetEmotionValue() { return uiEmotion; }

private:
    BSStringT<char> cText;                 // 00. Name src: OR PDB
    DIALOGUE_EMOTION eEmotion;                   // 08 emotion type. Name src: OR PDB
    UInt32 uiEmotion;                   // 0C emotion value. Name src: OR PDB
    BSStringT<char> cVoice;        // 10. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSStringT<char>& GetText() { return this->cText; }
};

#endif
