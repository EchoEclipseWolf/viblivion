// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESTopicInfo.h).
#ifndef TESSHARED_TESTOPICINFO_H
#define TESSHARED_TESTOPICINFO_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESTopicDef.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESResponse.h"

// Choices and link-froms of a topic info (TCLT, TCLF).
// Type location src: OR PDB.
// CLASS TESConversationData. Name src: OR PDB
class TESConversationData
{
    friend class MenuTopicManager;
    friend class TESTopicInfo;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~TESConversationData() { ClearLists(); }
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00530500 XB1.2.1 ? PC1.2 0x00530140 PC1.1 - PC1.0 - XB1.0 ?.
    void ClearLists();
public:
    // Copies the choices of another info.
    void Copy(TESTopicInfo* owner, TESConversationData* other);
    // Resolves the choice and link-from topics after loading.
    void InitItem(TESForm* apOwner);

private:
    BSSimpleList<TESTopic*> m_listLinkFrom;    // 00 TCLT. Name src: OR PDB
    BSSimpleList<TESTopic*> m_listLinkTo;  // 08 TCLF. Name src: OR PDB
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESTopic*>* GetLinkToList() { return &m_listLinkTo; }
};

class TESFile;

class Script;

template <class T> class BSStringT;

class TESObjectREFR;

class FORM;

// Owning list of response copies.
// Type location src: OR PDB.
// CLASS ResponseListWrapper. Name src: OR PDB
class ResponseListWrapper
{
friend class DialogueItem;
    friend class MenuTopic;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ResponseListWrapper() {}
    // FUNCTION PC1.2.1 0x006B80C0 XB1.2.1 ? PC1.2 0x006B7AA0 PC1.1 0x0069ECF0 PC1.0 0x0069ECF0 XB1.0 ?.
    ~ResponseListWrapper() { ClearResponseList(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005308E0 XB1.2.1 0x82285D00 PC1.2 0x00530520 PC1.1 0x00525170 PC1.0 0x00525620 XB1.0 ?.
    void ClearResponseList();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00530930 XB1.2.1 0x82285C10 PC1.2 0x00530570 PC1.1 0x005251D0 PC1.0 0x00525680 XB1.0 ?.
    void CopyResponseList(BSSimpleList<TESResponse*>* apList);

private:
    BSSimpleList<TESResponse*> m_listResponses; // 00. Name src: OR PDB
};

// DATA subrecord.
// Type location src: inferred.
// CLASS TOPIC_INFO_DATA. Name src: OR PDB
struct TOPIC_INFO_DATA
{

    char type;                 // 00. Name src: OR PDB
    char nextSpeaker;          // 01. Name src: OR PDB
    char flags;                 // 02. Name src: OR PDB
};

// Dialogue response (INFO).
// Type location src: OR PDB.
// CLASS TESTopicInfo. Name src: EXE
class TESTopicInfo : public TESForm
{
    friend class TESDataHandler;
    friend class TESTopic;
public:

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInfoIndex(UInt16 iIdx) { iInfoIndex = iIdx; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool SaidOnce();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum TOPIC_INFO_FLAGS
    {
        TIF_GOODBYE = 1,
        TIF_RANDOM = 2,
        TIF_SAYONCE = 4,
        TIF_RUNIMMEDIATELY = 8,
        TIF_INFOREFUSAL = 16,
        TIF_RANDOM_END = 32,
        TIF_RUMORRESULTS = 64,
    };
    virtual void LoadGame(UInt32 mask, UInt32 unk);
    virtual void Revert(UInt32 arg);
    // FUNCTION PC1.2.1 0x00531880 XB1.2.1 0x822C4430 PC1.2 0x005314C0 PC1.1 0x00526220 PC1.0 0x00526750 XB1.0 ?.
    virtual ~TESTopicInfo();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00530AE0 XB1.2.1 ? PC1.2 0x00530720 PC1.1 0x005254E0 PC1.0 0x005259D0 XB1.0 ?.
    TESTopicInfo(DIALOGUE_TYPE aeType);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00530560 XB1.2.1 0x82284380 PC1.2 0x005301A0 PC1.1 0x00524E40 PC1.0 0x00525210 XB1.0 ?.
    virtual void InitializeData();
    virtual void SetAltered(bool set);
    virtual bool SavesBefore(TESForm* apForm);
    virtual bool SavesBefore(FORM* apGroupFORM);
    virtual bool BelongsInGroup(FORM* group, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM* group, FORM_GROUP* parent);
    virtual bool Load(TESFile* file);
    // Copies the choices of another info, or resets them.
    void SetConversationData(TESConversationData* apConversationData);
    void SetInfoConditions(TESCondition* other);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00531290 XB1.2.1 0x82285848 PC1.2 0x00530ED0 PC1.1 0x00525C40 PC1.0 0x00526150 XB1.0 ?.
    Script* GetResultScript();
    virtual void Copy(TESForm* apCopy);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00530590 XB1.2.1 0x822844A8 PC1.2 0x005301D0 PC1.1 0x005252B0 PC1.0 0x00525760 XB1.0 ?.
    void RemoveInfoFromTopic(TESTopic* apTopic);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00530620 XB1.2.1 0x82284670 PC1.2 0x00530260 PC1.1 0x00525340 PC1.0 0x00525830 XB1.0 ?.
    void ClearResponseList();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00530690 XB1.2.1 0x82284710 PC1.2 0x005302D0 PC1.1 0x005253A0 PC1.0 0x00525890 XB1.0 ?.
    void ClearAddTopicList();
public:
    BSSimpleList<TESTopic*>* GetAddTopicList();
protected:
    // Loads the responses of the info.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00530C40 XB1.2.1 0x82285658 PC1.2 0x00530880 PC1.1 0x00525640 PC1.0 0x00525B30 XB1.0 ?.
    BSSimpleList<TESResponse*>* GetResponseList();
public:
    void CloneResponseList(ResponseListWrapper& arList);
    virtual void GetFormDetailedString(BSStringT<char>& dst);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1: non-virtual, called by the owning topic (no vtable entry in 1.0).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00526280 PC1.0 0x005267B0 XB1.0 ?.
    void InitItem(class TESTopic* apTopic);
#else
    virtual void InitItem();
#endif
    // Writes the response text to out.
    void GetInfoDisplayText(BSStringT<char>& aString, bool abFirstOnly);
    // Marks the info as said by a speaker.
    void RunResult(TESObjectREFR* apRef);
    // Whether the info can be said in the quest.
    bool CheckCondition(bool& abDispositionFailure, class TESQuest* apQuest, TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef);
    // Name src: OR PDB
    bool CheckCondition(TESQuest*, TESObjectREFR*, TESObjectREFR*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsGoodbye() { return (m_Data.flags & 0x1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsRandom();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsSayOnce() { return (m_Data.flags & 0x4) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsRunImmediately() { return (m_Data.flags & 0x8) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsInfoRefusal() { return (m_Data.flags & 0x10) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsRandomEnd();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsRunRumorResults();
    void SetRandom(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    DIALOGUE_SPEAKER GetNextSpeaker();
    // Passes the info's added topics to the player.
    void AddTopicList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00530DB0 XB1.2.1 0x822843B0 PC1.2 0x005309F0 PC1.1 0x005257A0 PC1.0 0x00525CB0 XB1.0 ?.
    virtual void ClearData();

private:
    TESCondition objConditions;        // 18. Name src: OR PDB
    UInt16 iInfoIndex;                   // 20. Name src: OR PDB
    bool bSaidOnce;                 // 22. Name src: OR PDB

    TOPIC_INFO_DATA m_Data;                  // 23. Name src: OR PDB
public:
    UInt8 pad26[2];                 // 26. Name src: inferred
private:
    BSSimpleList<TESTopic*> m_listAddTopics;  // 28 NAME. Name src: OR PDB
    TESConversationData* m_pConversationData;      // 30. Name src: OR PDB
    UInt32 iFileOffset;                   // 34. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetInfoIndex() { return iInfoIndex; }
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TOPIC_INFO_DATA* GetData() { return &m_Data; }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESConversationData* GetConversationData() { return m_pConversationData; }
};

extern TESTopicInfo* pCurrentResponsesInfo;
extern TESTopicInfo* pCurrentResultScriptInfo;

#endif
