// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESTopic.h).
#ifndef TESSHARED_TESTOPIC_H
#define TESSHARED_TESTOPIC_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESTopicDef.h"

class TESQuest;
class TESTopicInfo;
class TESObjectREFR;
class DialogueItem;
class Conversation;

class TESTopic;

// Topic whose record was saved last.

// Dialogue topic (DIAL).
// Infos of a topic added by one quest.
template <class T> class NiTLargeArray;

// The NiTLargeArray instantiation that holds the infos of a topic.
// Type location src: inferred.
// CLASS NiTLargeArray. Name src: EXE
template <>
class NiTLargeArray<TESTopicInfo*>
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTLargeArray(UInt32 initialSize = 0, UInt32 initialGrowBy = 1)
    {
        maxSize = initialSize;
        growBy = initialGrowBy;
        size = 0;
        eSize = 0;
        if (maxSize > 0)
            base = (TESTopicInfo**)FormHeap_Allocate(maxSize * sizeof(TESTopicInfo*));
        else
            base = 0;
    }
    // FUNCTION PC1.2.1 0x0052F450 XB1.2.1 0x82283EF0 PC1.2 0x0052F030 PC1.1 0x00523890 PC1.0 0x00523CF0 XB1.0 ?.
    virtual ~NiTLargeArray()
    {
        operator delete(base);
    }
    void SetSize(UInt32 maxSize);
    // Packs the used slots into a fresh buffer (NiTArray::Compact).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A56F0 XB1.2.1 0x8216FCB8 PC1.2 0x005A5560 PC1.1 0x0048D6E0 PC1.0 0x0048DA00 XB1.0 ?.
    void Compact();

    // Clears a slot and returns the old element.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESTopicInfo* RemoveAt(UInt32 index)
    {
        if (index >= size)
            return 0;
        TESTopicInfo* old = base[index];
        base[index] = 0;
        if (old)
            eSize--;
        if (index == size - 1)
            size = size - 1;
        return old;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESTopicInfo* GetAt(UInt32 index) const
    {
        return index < size ? base[index] : 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAt(UInt32 index, TESTopicInfo* element)
    {
        if (index >= size)
        {
            size = index + 1;
            if (element)
                eSize++;
        }
        else if (element)
        {
            if (!base[index])
                eSize++;
        }
        else if (base[index])
            eSize--;
        base[index] = element;
    }

    TESTopicInfo** base;            // 04. Name src: inferred
    UInt32 maxSize;                 // 08. Name src: inferred
    UInt32 size;                    // 0C one past the last used slot. Name src: inferred
    UInt32 eSize;                   // 10. Name src: inferred
    UInt32 growBy;                  // 14. Name src: inferred
};

// Type location src: OR PDB.
// CLASS TopicInfoArray. Name src: EXE
class TopicInfoArray : public NiTLargeArray<TESTopicInfo*>
{
};

typedef TopicInfoArray TopicQuestInfoArray;

// Type location src: FNV PDB.
// CLASS QUEST_INFO. Name src: OR PDB
struct QUEST_INFO
{
    TESQuest* pQuest;                // 00. Name src: OR PDB
    TopicQuestInfoArray infoArray;      // 04. Name src: OR PDB
    TESQuest* pRemovedQuest;  // 1C. quest form ID while unresolved. Name src: OR PDB
    bool bInitialized;                 // 20. Name src: OR PDB

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    QUEST_INFO()
    {
        this->pQuest = 0;
        pRemovedQuest = 0;
        this->bInitialized = 0;
    }
};

// CLASS TESTopic. Name src: EXE
// DATA chunk of a dialogue topic.
// Type location src: inferred.
// CLASS DIALOGUE_DATA. Name src: OR PDB
struct DIALOGUE_DATA
{
    char type;                      // 00. Name src: OR PDB
};

// Type location src: OR PDB.
class TESTopic : public TESForm, public TESFullName
{
    friend BSSimpleList<TESTopicInfo*>* MatchingInfoList();
    friend class Actor;
    friend class HighProcess;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetShowConversationStats(bool a);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetShowConversationStats();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0052EFE0 XB1.2.1 ? PC1.2 0x0052EC50 PC1.1 0x00523B20 PC1.0 0x00523F80 XB1.0 ?.
    static void ResetInfoIndexes(TopicQuestInfoArray* apInfoArray);
    // GLOBAL PC1.2.1 0x00B3650C XB1.2.1 0x82AF14F4 PC1.2 0x00B3650C PC1.1 0x00AF4BB4 PC1.0 0x00ADC104 XB1.0 ?. Name src: OR PDB
    static TESTopic* pLastTopic;
protected:
    // GLOBAL PC1.2.1 0x00B36510 XB1.2.1 0x82AF14F8 PC1.2 0x00B36510 PC1.1 0x00AF4BB8 PC1.0 0x00ADC108 XB1.0 ?. Name src: OR PDB
    static BSSimpleList<TESTopicInfo*>* pMatchingInfoList;
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052F830 XB1.2.1 0x822838E8 PC1.2 0x0052F410 PC1.1 0x005243E0 PC1.0 0x005247B0 XB1.0 ?.
    static UInt32 CreateConversation(TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, BSSimpleList<DialogueItem*>* apConversationList, TESTopic* apStartingTopic);
private:
    // GLOBAL PC1.2.1 0x00B36508 XB1.2.1 ? PC1.2 0x00B36508 PC1.1 0x00AF4BB0 PC1.0 0x00ADC100 XB1.0 ?. Name src: OR PDB
    static bool bShowConversationStats;
public:
    //
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0052FE90 XB1.2.1 0x82283048 PC1.2 0x0052FA70 PC1.1 0x00524CB0 PC1.0 0x00525080 XB1.0 ?.
    static void AddDefaultTopics();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0052ED10 XB1.2.1 ? PC1.2 0x0052E980 PC1.1 0x005237F0 PC1.0 0x00523C50 XB1.0 ?.
    static void RemoveDefaultTopics();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0052F690 XB1.2.1 0x822831D8 PC1.2 0x0052F270 PC1.1 0x005242A0 PC1.0 0x00524670 XB1.0 ?.
    static TESTopic* GetOwnerTopic(TESTopicInfo* pInfo);
    // Finds an info of the topic by form ID, searching from the back when abFromEnd is set.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0052F5D0 XB1.2.1 ? PC1.2 0x0052F1B0 PC1.1 0x005241F0 PC1.0 0x005245C0 XB1.0 ?.
    TESTopicInfo* GetInfoByID(UInt32 auiID, bool abFromEnd);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052EDB0 XB1.2.1 0x82282560 PC1.2 0x0052EA20 PC1.1 0x00523900 PC1.0 0x00523D60 XB1.0 ?.
    virtual bool Save(TESFile* file);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0052EC30 XB1.2.1 0x82282500 PC1.2 0x0052E940 PC1.1 0x00523710 PC1.0 0x00523B70 XB1.0 ?.
    virtual void Save();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x005301E0 XB1.2.1 0x82282618 PC1.2 0x0052FDC0 PC1.1 0x00524890 PC1.0 0x00524C60 XB1.0 ?.
    virtual bool Load(TESFile* file);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0052EC70 XB1.2.1 0x82282A58 PC1.2 0x0052FF40 PC1.1 0x00523750 PC1.0 0x00523BB0 XB1.0 ?.
    virtual bool SavesBefore(FORM* apGroupFORM);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0052FBA0 XB1.2.1 0x82282960 PC1.2 0x0052F780 PC1.1 0x005249E0 PC1.0 0x00524DB0 XB1.0 ?.
    virtual bool SavesBefore(TESForm* form);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052EC60 XB1.2.1 0x82282550 PC1.2 0x0052E970 PC1.1 0x00523740 PC1.0 0x00523BA0 XB1.0 ?.
    virtual bool SaveEdit(TESFile* file);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0052FB90 XB1.2.1 0x82283EA8 PC1.2 0x0052F770 PC1.1 0x00524880 PC1.0 0x00524C50 XB1.0 ?.
    virtual const char* GetFormEditorID();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0052F480 XB1.2.1 0x822821C0 PC1.2 0x0052F060 PC1.1 0x00523FC0 PC1.0 0x00524390 XB1.0 ?.
    virtual bool SetFormEditorID(const char* apEditorID);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0052EE30 XB1.2.1 0x82282810 PC1.2 0x0052EAA0 PC1.1 0x00523970 PC1.0 0x00523DD0 XB1.0 ?.
    virtual void InitItem();
    // FUNCTION PC1.2.1 0x00530050 XB1.2.1 0x82282370 PC1.2 0x0052FC30 PC1.1 0x005246F0 PC1.0 0x00524AC0 XB1.0 ?.
    virtual ~TESTopic();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052FB40 XB1.2.1 0x82282270 PC1.2 0x0052F720 PC1.1 0x00524C30 PC1.0 0x00525000 XB1.0 ?.
    TESTopic(DIALOGUE_TYPE arg);
    // Finds the entry of a quest (or its unresolved form ID), adding one when missing.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0052FC40 XB1.2.1 0x82282B50 PC1.2 0x0052F820 PC1.1 0x00524050 PC1.0 0x00524420 XB1.0 ?.
    QUEST_INFO* InsertQuest(TESQuest* apQuest, bool abReSort);
    // Infos of a quest in this topic.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0052EFA0 XB1.2.1 ? PC1.2 0x0052EC10 PC1.1 0x00523AE0 PC1.0 0x00523F40 XB1.0 ?.
    TopicQuestInfoArray* GetInfoArray(TESQuest* apQuest);
    // Stores each info's index in the quest's info array on the info.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0052F650 XB1.2.1 ? PC1.2 0x0052F230 PC1.1 0x00524270 PC1.0 0x00524640 XB1.0 ?.
    void ResetInfoIndexes(TESQuest* apQuest);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052FD20 XB1.2.1 0x82282CD8 PC1.2 0x0052F900 PC1.1 0x00524A80 PC1.0 0x00524E50 XB1.0 ?.
    bool InsertInfo(TESQuest* apQuest, TESTopicInfo* apInfo, UInt32 auiPrevInfoID);
    // Quest that adds an info to this topic.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0052F570 XB1.2.1 0x82282EF8 PC1.2 0x0052F150 PC1.1 0x00524190 PC1.0 0x00524560 XB1.0 ?.
    TESQuest* GetOwnerQuest(TESTopicInfo* info);
protected:
    // Finds the info a speaker says.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052F010 XB1.2.1 0x82283340 PC1.2 0x0052EC80 PC1.1 0x00523BF0 PC1.0 0x00524050 XB1.0 ?.
    TESTopicInfo* GetMatchingInfo(bool& abDispositionFailure, TESObjectREFR* speaker, TESObjectREFR* apTarget, bool abIsConversation, TESTopic* apPreviousTopic, BSSimpleList<DialogueItem*>* apConversationList);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052F770 XB1.2.1 ? PC1.2 0x0052F350 PC1.1 0x00524320 PC1.0 0x005246F0 XB1.0 ?.
    TESTopicInfo* GetMatchingInfo(bool& abDispositionFailure, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget);
    // Matching info, or null when the disposition check failed.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00530020 XB1.2.1 ? PC1.2 0x0052FC00 PC1.1 0x00524BF0 PC1.0 0x00524FC0 XB1.0 ?.
    TESTopicInfo* GetMatchingInfo(TESObjectREFR* apSpeaker, TESObjectREFR* apTarget);
    // Infos added by the quest that owns an info.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0052F520 XB1.2.1 ? PC1.2 0x0052F100 PC1.1 0x00524140 PC1.0 0x00524510 XB1.0 ?.
    QUEST_INFO* GetQuestInfoElement(TESTopicInfo* info);
    // Picks the info a speaker says for this topic.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0052F790 XB1.2.1 0x82283850 PC1.2 0x0052F370 PC1.1 0x00524340 PC1.0 0x00524710 XB1.0 ?.
    DialogueItem* CreateDialogueItem(TESObjectREFR* speaker, TESObjectREFR* apTarget, TESTopic* apPreviousTopic, BSSimpleList<DialogueItem*>* apConversationList);

    // Sorts the quest infos by descending quest priority.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0052F330 XB1.2.1 ? PC1.2 0x0052EFA0 PC1.1 0x00523EA0 PC1.0 0x00524300 XB1.0 ?.
    bool SortQuests();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052FAE0 XB1.2.1 ? PC1.2 0x0052F6C0 PC1.1 0x00524690 PC1.0 0x00524A60 XB1.0 ?.
    static bool SortQuestsOnAllTopics(TESQuest* apQuest);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool HasQuest(TESQuest* apQuest);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    DIALOGUE_TYPE GetDialogueType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static TESTopicInfo* GetInfoByIndex(QUEST_INFO* apQuestInfo, UInt32 auiIndex);
    // Name src: OR PDB
    TESTopicInfo* GetInfoByIndex(TESQuest*, UInt32);

private:
    DIALOGUE_DATA m_Data;            // 24 DATA dialogue type. Name src: OR PDB
public:
    UInt8 pad25;                    // 25. Name src: inferred
    UInt8 pad26[0x2];               // 26. Name src: inferred
private:
    BSSimpleList<QUEST_INFO*> m_listQuestInfo;  // 28. Name src: OR PDB
    SInt32 m_iJournalIndex;                   // 30. Name src: OR PDB
    BSStringT<char> cFormEditorID;             // 34. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052ED50 XB1.2.1 ? PC1.2 0x0052E9C0 PC1.1 0x00523830 PC1.0 0x00523C90 XB1.0 ?.
    static TESTopic* GetTopic(DIALOGUE_TYPE type, SInt32 index);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052F6D0 XB1.2.1 0x82283248 PC1.2 0x0052F2B0 PC1.1 0x00523B50 PC1.0 0x00523FB0 XB1.0 ?.
    static void SortTopics(BSSimpleList<TESTopic*>* apTopicList);
};

class TESTopicInfo;
class Script;

// Script of the dialogue result being run.
// GLOBAL PC1.2.1 0x00B36530 XB1.2.1 ? PC1.2 0x00B36530 PC1.1 0x00AF4C70 PC1.0 0x00ADC1C0 XB1.0 ?. Name src: OR PDB
extern Script cResultScript;

// TRDT subrecord.
// Type location src: inferred.
// CLASS RESPONSE_DATA. Name src: OR PDB
struct RESPONSE_DATA
{
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    RESPONSE_DATA()
    {
        eEmotion = DE_NEUTRAL;
        iEmotionValue = 50;
        pConversationTopic = 0;
        ucResponseID = 0;
    }

    DIALOGUE_EMOTION eEmotion;         // 00. Name src: OR PDB
    UInt32 iEmotionValue;        // 04. Name src: OR PDB
    TESTopic* pConversationTopic;               // 08. Name src: OR PDB
    UInt8 ucResponseID;       // 0C. Name src: OR PDB
    UInt8 pad0D[3];             // 0D. Name src: inferred
};

#include "TESShared/TESResponse.h"

#include "TESShared/TESTopicInfo.h"

// Default topic of a dialogue type.
// Type location src: inferred.
// CLASS DEFAULT_TOPIC. Name src: OR PDB
struct DEFAULT_TOPIC
{
    TESTopic* pTopic;               // 00. Name src: OR PDB
    UInt32 iID;                     // 04. Name src: OR PDB
    char* pEdID;              // 08. Name src: OR PDB
};

// Number of default topics of each dialogue type.
// GLOBAL PC1.2.1 0x00B110F4 XB1.2.1 ? PC1.2 0x00B110F4 PC1.1 0x00AD213C PC1.0 0x00ABCB3C XB1.0 ?. Name src: OR PDB
extern SInt32 topicCount[7];
// Default topics of each dialogue type.
// GLOBAL PC1.2.1 0x00B111B8 XB1.2.1 ? PC1.2 0x00B111B8 PC1.1 0x00AD2158 PC1.0 0x00ABCB58 XB1.0 ?. Name src: OR PDB
extern DEFAULT_TOPIC* defaultTopic[7];

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TESTopicInfo* TESTopic::GetInfoByIndex(QUEST_INFO* apQuestInfo, UInt32 auiIndex)
{
    return auiIndex < apQuestInfo->infoArray.size ? apQuestInfo->infoArray.base[auiIndex] : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052FB90 XB1.2.1 0x82283EA8 PC1.2 0x0052F770 PC1.1 0x00524880 PC1.0 0x00524C50 XB1.0 ?.
inline const char* TESTopic::GetFormEditorID()
{
    return cFormEditorID.c_str();
}

#endif
