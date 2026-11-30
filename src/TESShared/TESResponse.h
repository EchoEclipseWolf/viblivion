// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESResponse.h).
#ifndef TESSHARED_TESRESPONSE_H
#define TESSHARED_TESRESPONSE_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESTopicDef.h"

// One response of a topic info (TRDT, NAM1, NAM2).
// Type location src: OR PDB.
// CLASS TESResponse. Name src: OR PDB
class TESResponse
{
friend class DialogueResponse;
public:
    // GLOBAL PC1.2.1 0x00B10D68 XB1.2.1 ? PC1.2 0x00B10D68 PC1.1 0x00AF4AF0 PC1.0 0x00ADC098 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> sFileTypeSource;
    // GLOBAL PC1.2.1 0x00B10D70 XB1.2.1 ? PC1.2 0x00B10D70 PC1.1 0x00AF4AF8 PC1.0 0x00ADC0A0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> sFileTypeLip;
    // GLOBAL PC1.2.1 0x00B10D78 XB1.2.1 ? PC1.2 0x00B10D78 PC1.1 0x00AF4AC0 PC1.0 0x00ADC068 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> sFileTypeLTF;
    // GLOBAL PC1.2.1 0x00B10D60 XB1.2.1 ? PC1.2 0x00B10D60 PC1.1 0x00AF4B10 PC1.0 0x00ADC0B8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> sFileTypeGame;
    // FUNCTION PC1.2.1 0x0052E150 XB1.2.1 0x822814F0 PC1.2 0x0052DE60 PC1.1 0x00522D00 PC1.0 0x00523160 XB1.0 ?.
    TESResponse();
    // Copies another response.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052E110 XB1.2.1 ? PC1.2 0x0052DE20 PC1.1 0x00522CC0 PC1.0 0x00523120 XB1.0 ?.
    void Copy(TESResponse* other);
    // FUNCTION PC1.2.1 0x0052E1C0 XB1.2.1 ? PC1.2 0x0052DED0 PC1.1 0x00522D60 PC1.0 0x005231C0 XB1.0 ?.
    ~TESResponse();
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052E100 XB1.2.1 ? PC1.2 0x0052DE10 PC1.1 0x00522CB0 PC1.0 0x00523110 XB1.0 ?.
const char* GetResponseText() const;
    // Builds the voice file name "quest_topic_infoID_number" of a response.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 have no info ID override (ret 0x10).
    void GetAudioFilename(class TESQuest* apOwnerQuest, class TESTopic* apOwnerTopic, class TESTopicInfo* apOwnerInfo, BSStringT<char>& aFilename);
#else
    void GetAudioFilename(class TESQuest* apOwnerQuest, class TESTopic* apOwnerTopic, class TESTopicInfo* apOwnerInfo, BSStringT<char>& aFilename, UInt32 auiInfoID);
#endif
    // Finds the voice file of a response for a speaker.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052E410 XB1.2.1 0x822816E0 PC1.2 0x0052E120 PC1.1 0x00522F90 PC1.0 0x005233F0 XB1.0 ?.
    bool GetAudioFullPath(class TESObjectREFR* apSpeaker, TESQuest* apQuest, TESTopic* apOwnerTopic, class TESTopicInfo* apOwnerInfo, BSStringT<char>& aFullPath);
protected:
    // Builds a voice file path and tests that it exists.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0052E1E0 XB1.2.1 0x82281550 PC1.2 0x0052DEF0 PC1.1 0x00522D80 PC1.0 0x005231E0 XB1.0 ?.
    bool TestAudioFullPath(BSStringT<char>& aFullPath, const char* apDirPath, const char* apMPFileName,
                                  const char* apRaceName, const char* apSexName, const char* apFileName,
                                  const char* apFileExt);

public:
    // Reads the TRDT subrecord.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052E0D0 XB1.2.1 ? PC1.2 0x0052DDE0 PC1.1 0x00522C80 PC1.0 0x005230E0 XB1.0 ?.
    void Load(TESFile* apFile);

private:
    RESPONSE_DATA Data;             // 00 TRDT. Name src: OR PDB
    BSStringT<char> cResponseText;                 // 10 NAM1. Name src: OR PDB

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetResponseID() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetResponseTextLength() const;
    void SetResponseText(const char* apText);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    RESPONSE_DATA* GetData() { return &Data; }
};

#endif // TESSHARED_TESRESPONSE_H
