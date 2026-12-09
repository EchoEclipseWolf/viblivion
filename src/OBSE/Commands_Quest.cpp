#include "OBSE/obse_prefix.h"
#include "OBSE/Hooks.h"
#include "OBSE/Commands_Quest.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Script.h"

#if OBLIVION

#include "OBSE/ScriptUtils.h"
#include "OBSE/GameAPI.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/GameForms.h"
#include "OBSE/GameObjects.h"
#include "OBSE/GameData.h"
#include "OBSE/Hooks_Gameplay.h"
#include "OBSE/Access.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESDataHandler.h"
#include <map>
#include <string>

// replacement log text set by SetStageText; TESQuestStageItem::GetLogEntry consults it
static std::map<TESQuestStageItem*, std::string> s_questStageTextMap;

const char* OBSE_GetQuestStageItemText(TESQuestStageItem* item)
{
	if (s_questStageTextMap.empty())
		return nullptr;
	const auto iter = s_questStageTextMap.find(item);
	return iter != s_questStageTextMap.end() ? iter->second.c_str() : nullptr;
}

static void SetQuestStageItemText(TESQuestStageItem* item, const char* text)
{
	if (item && text)
		s_questStageTextMap[item] = text;
}

static void UnsetQuestStageItemText(TESQuestStageItem* item)
{
	const auto iter = s_questStageTextMap.find(item);
	if (iter != s_questStageTextMap.end())
		s_questStageTextMap.erase(iter);
}

static TESQuest* GetQuestByEditorName(const char* questName)
{
	for (BSSimpleList<TESQuest*>* node = pDataHandler->GetQuestList(); node && node->m_item; node = node->m_pkNext)
	{
		const char* edid = node->m_item->GetFormEditorID();
		if (edid && !_stricmp(edid, questName))
			return node->m_item;
	}
	return NULL;
}

static TESQuestStage* GetStageEntry(TESQuest* quest, UInt32 index)
{
	for (BSSimpleList<TESQuestStage*>* node = quest->GetStageList(); node && node->m_item; node = node->m_pkNext)
		if (node->m_item->GetIndex() == index)
			return node->m_item;
	return NULL;
}

static TESQuestStageItem* GetNthStageItem(TESQuestStage* stage, UInt32 n)
{
	for (BSSimpleList<TESQuestStageItem*>* node = stage->GetStageItemList(); node; node = node->m_pkNext)
	{
		if (!n)
			return node->m_item;
		n--;
	}
	return NULL;
}

// OBSE's LogDate::Set: day of year from the game's month table, only once the entry is logged
static bool SetStageItemLogDate(TESQuestStageItem* item, UInt32 d, UInt32 m, UInt32 y)
{
	Date* date = item->GetLogDate();
	if (!date)
		return false;
	PRIV(date, Date_sYear) = y;
	PRIV(date, Date_sDate) = OBSEAccess::Date_DaysBeforeMonth(date)[m - 1] + d;
	return true;
}

static bool Cmd_QuestExists_Execute(COMMAND_ARGS)
{
	char questName[0x200] = { 0 };
	result = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &questName) && questName)
		result = GetQuestByEditorName(questName) ? 1 : 0;

	return true;
}

static bool Cmd_GetActiveQuest_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (pPlayer && pPlayer->GetActiveQuest())
		*refResult = pPlayer->GetActiveQuest()->GetFormID();

	return true;
}

static bool Cmd_SetActiveQuest_Execute(COMMAND_ARGS)
{
	TESQuest* quest = NULL;
	if (pPlayer && ExtractArgs(PASS_EXTRACT_ARGS, &quest) && quest)
		PRIV(pPlayer, PlayerCharacter_pActiveQuest) = quest;

	return true;
}

static bool Cmd_ClearActiveQuest_Execute(COMMAND_ARGS)
{
	if (pPlayer) {
		PRIV(pPlayer, PlayerCharacter_pActiveQuest) = NULL;
	}
	return true;
}

enum
{
	kQuestFlag_Active		= 1 << 0,
	kQuestFlag_Completed	= 1 << 1,
};

class QuestPredicate
{
public:
	virtual bool Accept(TESQuest* quest) const = 0;
};

class QuestStatePredicate : public QuestPredicate
{
public:
	QuestStatePredicate(UInt32 state) : m_state (state) { }
	virtual bool Accept(TESQuest* quest) const { return ((quest->GetData()->ucFlags & m_state) == m_state); }
private:
	UInt32	m_state;
};

static ArrayID GetQuestList_Execute(const QuestPredicate& pred, Script* scriptObj)
{
	ArrayID arr = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());

	double idx = 0.0;
	for (BSSimpleList<TESQuest*>* node = pDataHandler->GetQuestList(); node && node->m_item; node = node->m_pkNext)
	{
		TESQuest* quest = node->m_item;
		if (pred.Accept(quest)) {
			g_ArrayMap.SetElementFormID(arr, idx, quest->GetFormID());
			idx += 1.0;
		}
	}

	return arr;
}

static bool Cmd_GetCurrentQuests_Execute(COMMAND_ARGS)
{
	result = GetQuestList_Execute(QuestStatePredicate(kQuestFlag_Active), scriptObj);
	return true;
}

static bool Cmd_GetCompletedQuests_Execute(COMMAND_ARGS)
{
	result = GetQuestList_Execute(QuestStatePredicate(kQuestFlag_Completed), scriptObj);
	return true;
}

static bool Cmd_UncompleteQuest_Execute(COMMAND_ARGS)
{
	result = 0;
	TESQuest* quest = NULL;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &quest) && quest) {
		quest->SetCompleted(false);
		result = 1;
	}

	return true;
}

static bool Cmd_IsQuestCompleted_Execute(COMMAND_ARGS)
{
	result = 0;
	TESQuest* quest = NULL;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &quest) && quest) {
		result = quest->GetCompleted() ? 1.0 : 0.0;
	}

	if(IsConsoleMode())
		Console_Print("IsQuestCompleted >> %.0f", result);

	return true;
}

static bool Cmd_GetStageIDs_Execute(COMMAND_ARGS)
{
	class Counter {
	public:
		Counter(ArrayID arrID) : m_arrID(arrID), m_curIndex(0) { }

		bool Accept(TESQuestStage* entry) {
			if (entry == NULL)
				return false;

			g_ArrayMap.SetElementNumber(m_arrID, m_curIndex++, entry->GetIndex());
			return true;
		}

#if _DEBUG
		~Counter() {
			g_ArrayMap.DumpArray(m_arrID);
		}
#endif
	private:
		ArrayID m_arrID;
		UInt32	m_curIndex;
	};

	TESQuest* quest = NULL;
	ArrayID stageArray = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = stageArray;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &quest) && quest) {
		Counter counter(stageArray);
		for (BSSimpleList<TESQuestStage*>* node = quest->GetStageList(); node; node = node->m_pkNext)
			if (!counter.Accept(node->m_item))
				break;
	}

	return true;
}

static bool Cmd_GetStageEntries_Execute(COMMAND_ARGS)
{
	class EntryVisitor {
	public:
		EntryVisitor(UInt32 modIndex, ArrayID arrID) : m_curIdx(0), m_arrID(arrID), m_modIndex(modIndex) { }

		bool Accept(TESQuestStageItem* item) {
			if (item == NULL)
				return false;

			ArrayID id = g_ArrayMap.Create(kDataType_String, false, m_modIndex);
			UInt16 day = 0, year = 0;
			UInt32 month = 0;
			if (Date* logDate = item->GetLogDate()) {
				day = logDate->GetDay();
				month = logDate->GetMonth();
				year = logDate->GetYear();
			}

			g_ArrayMap.SetElementNumber(id, "day", day);
			g_ArrayMap.SetElementNumber(id, "month", month);
			g_ArrayMap.SetElementNumber(id, "year", year);

			const char* text = item->GetLogEntry(item->GetOwner());
			if (!text)
				text = "";

			g_ArrayMap.SetElementString(id, "text", text);

			g_ArrayMap.SetElementArray(m_arrID, m_curIdx++, id);

			DEBUG_PRINT("%d/%d/%d %s",	day, month, year, text);

			return true;
		}
	private:
		UInt32	m_curIdx;
		ArrayID	m_arrID;
		UInt32	m_modIndex;
	};

	ArrayID arrID = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arrID;

	TESQuest* quest = NULL;
	UInt32 stage;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &quest, &stage)) {
		if (quest) {
			TESQuestStage* stageEntry = GetStageEntry(quest, stage);
			if (stageEntry) {
				EntryVisitor visitor(scriptObj->GetModIndex(), arrID);
				for (BSSimpleList<TESQuestStageItem*>* node = stageEntry->GetStageItemList(); node; node = node->m_pkNext)
					if (!visitor.Accept(node->m_item))
						break;
			}
		}
	}

	return true;
}

static bool Cmd_SetStageText_Execute(COMMAND_ARGS)
{
	TESQuest* quest = NULL;
	UInt32 stageID, itemID;
	char text[kMaxMessageLength] = { 0 };

	TESQuestStageItem* stageItem = NULL;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &quest, &stageID, &itemID, text) && quest) {
		TESQuestStage* stageEntry = GetStageEntry(quest, stageID);
		if (stageEntry) {
			stageItem = GetNthStageItem(stageEntry, itemID);
			if (stageItem) {
				SetQuestStageItemText(stageItem, text);
				result = 1.0;
			}
		}
	}

	if (IsConsoleMode()) {
		Console_Print("SetStageText >> %.0f", result);
	}

	if (stageItem) {
		DEBUG_PRINT("Set text to %s", stageItem->GetLogEntry(stageItem->GetOwner()));
	}

	return true;
}

static bool Cmd_UnsetStageText_Execute(COMMAND_ARGS)
{
	TESQuest* quest = NULL;
	UInt32 stageID, itemID;

	TESQuestStageItem* stageItem = NULL;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &quest, &stageID, &itemID) && quest) {
		TESQuestStage* stageEntry = GetStageEntry(quest, stageID);
		if (stageEntry) {
			stageItem = GetNthStageItem(stageEntry, itemID);
			if (stageItem) {
				UnsetQuestStageItemText(stageItem);
				result = 1.0;
			}
		}
	}

	if (IsConsoleMode()) {
		Console_Print("UnsetStageText >> %.0f", result);
	}

	return true;
}

static bool Cmd_SetStageDate_Execute(COMMAND_ARGS)
{
	TESQuest* quest = NULL;
	UInt32 stageID, itemID, d, m, y;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &quest, &stageID, &itemID, &d, &m, &y) && quest) {
		if (d > 0 && d <= 32 && m > 0 && m <= 12 && y <= 0xFFFF) {
			TESQuestStage* stageEntry = GetStageEntry(quest, stageID);
			if (stageEntry) {
				TESQuestStageItem* stageItem = GetNthStageItem(stageEntry, itemID);
				if (stageItem && SetStageItemLogDate(stageItem, d, m, y)) {
					result = 1.0;
				}
			}
		}
	}

	if (IsConsoleMode()) {
		Console_Print("SetStageDate >> %.0f", result);
	}

	return true;
}

#endif

DEFINE_COMMAND(QuestExists, returns 1 if a quest exists with the specified editorID, 0, 1, kParams_OneString);
DEFINE_COMMAND(GetActiveQuest, "returns the player's active quest, if any", 0, 0, NULL);
DEFINE_COMMAND(SetActiveQuest, sets the players active quest, 0, 1, kParams_OneQuest);
DEFINE_COMMAND(GetCurrentQuests, returns a list of all currently active (uncompleted) quests. Note that this list includes quests which do not appear in the journal,
			   0, 0, NULL);
DEFINE_COMMAND(GetCompletedQuests, returns a list of all completed quests, 0, 0, NULL);
DEFINE_COMMAND(IsQuestCompleted, returns 1 if the specified quest has been completed, 0, 1, kParams_OneQuest);
DEFINE_COMMAND(UncompleteQuest, marks a quest as not having been completed, 0, 1, kParams_OneQuest);
DEFINE_COMMAND(ClearActiveQuest, clears the players active quest, 0, 0, NULL);

DEFINE_COMMAND(GetStageIDs, returns an array of stage IDs for a quest, 0, 1, kParams_OneQuest);

static ParamInfo kParams_OneQuest_OneInt[2] =
{
	{ "quest", kParamType_Quest, 0 },
	{ "int", kParamType_Integer, 0 }
};

DEFINE_COMMAND(GetStageEntries, returns an array of structures representing the entries for a quest stage,
			   0, 2, kParams_OneQuest_OneInt);

static ParamInfo kParams_SetStageText[4] =
{
	{ "quest", kParamType_Quest, 0 },
	{ "stage", kParamType_Integer, 0 },
	{ "index", kParamType_Integer, 0 },
	{ "text", kParamType_String, 0 }
};

DEFINE_COMMAND(SetStageText, sets the text associated with a log entry in a quest stage, 0, 4, kParams_SetStageText);

static ParamInfo kParams_QuestStageItem[3] =
{
	{ "quest", kParamType_Quest, 0 },
	{ "stage", kParamType_Integer, 0 },
	{ "index", kParamType_Integer, 0 }
};

DEFINE_COMMAND(UnsetStageText, reverts any changes to log entry text, 0, 3, kParams_QuestStageItem);

static ParamInfo kParams_SetStageDate[6] =
{
	{ "quest", kParamType_Quest, 0 },
	{ "stage", kParamType_Integer, 0 },
	{ "index", kParamType_Integer, 0 },
	{ "day", kParamType_Integer, 0 },
	{ "month", kParamType_Integer, 0 },
	{ "year", kParamType_Integer, 0 }
};

DEFINE_COMMAND(SetStageDate, sets the log date for a quest log entry, 0, 6, kParams_SetStageDate);

const char* OBSEHooks::QuestStageText(TESQuestStageItem* item)
{
	return OBSE_GetQuestStageItemText(item);
}

#include "OBSE/LuauMenuQueQuest.h"
#include "OBSE/PortableSkills.inl"
#include "OBSE/Commands_Menu.h"
#include "TESShared/TESQuestTarget.h"

namespace LuauMenuQueQuest {
namespace {
bool MatchesState(TESQuest* quest, UInt32 state)
{
    if (state == 5) return true;
    if (state == 4) return quest->GetCompleted();
    if (!quest->GetEnabled() || state > 3) return false;
    if (state == 0) return true;

    bool hasEntry = false;
    for (auto* node = quest->GetStageList(); node && node->m_item; node = node->m_pkNext) {
        auto* stage = node->m_item;
        for (auto* entry = stage->GetStageItemList(); entry && entry->m_item; entry = entry->m_pkNext) {
            if (entry->m_item->HasLogEntry()) {
                hasEntry = true;
                if (state == 1 || state == 3) return state == 1;
            }
            if (hasEntry && stage->GetDone() && state == 2) return true;
        }
    }
    return state == 3 && !hasEntry;
}

bool CurrentQuests(COMMAND_ARGS)
{
    UInt32 state = 2;
    const ArrayID quests = g_ArrayMap.CreateArray(scriptObj->GetModIndex());
    result = quests;
    if (!ExtractArgs(PASS_EXTRACT_ARGS, &state) || !pDataHandler) return true;
    double index = 0;
    for (auto* node = pDataHandler->GetQuestList(); node && node->m_item; node = node->m_pkNext) {
        if (MatchesState(node->m_item, state))
            g_ArrayMap.SetElementFormID(quests, index++, node->m_item->GetFormID());
    }
    return true;
}

bool ActiveTargets(COMMAND_ARGS)
{
    const UInt32 mod = scriptObj->GetModIndex();
    const ArrayID targets = g_ArrayMap.CreateArray(mod);
    result = targets;
    if (!pPlayer) return true;
    double index = 0;
    for (auto* node = pPlayer->GetCurrentTargetList(); node && node->m_item; node = node->m_pkNext) {
        auto* ref = node->m_item->GetReference(false);
        auto* door = node->m_item->GetClosestLoadDoor();
        const ArrayID row = g_ArrayMap.CreateStringMap(mod);
        g_ArrayMap.SetElementFormID(row, "target", ref ? ref->GetFormID() : 0);
        g_ArrayMap.SetElementFormID(row, "door", door ? door->GetFormID() : 0);
        g_ArrayMap.SetElementArray(targets, index++, row);
    }
    return true;
}
}

void Describe(PortableCommands& commands)
{
    PortableSkills::Describe(commands);
    // v16b itself forwards these nine opcodes to the engine's existing handlers.
    static CommandInfo selectedClass = PortableAlias(0x25D1, "mqGetSelectedClass", kCommandInfo_GetClassMenuSelectedClass);
    static CommandInfo highlightedClass = PortableAlias(0x25D2, "mqGetHighlightedClass", kCommandInfo_GetClassMenuHighlightedClass);
    static CommandInfo enchantedItem = PortableAlias(0x25D4, "mqGetEnchMenuBaseItem", kCommandInfo_GetEnchMenuBaseItem);
    static CommandInfo mapMarkers = PortableAlias(0x25D5, "mqGetMapMarkers", kCommandInfo_GetMapMarkers);
    static CommandInfo completed = PortableAlias(0x25E6, "mqGetCompletedQuests", kCommandInfo_GetCompletedQuests);
    static CommandInfo active = PortableAlias(0x25E7, "mqGetActiveQuest", kCommandInfo_GetActiveQuest);
    static CommandInfo setActive = PortableAlias(0x25E8, "mqSetActiveQuest", kCommandInfo_SetActiveQuest);
    static CommandInfo isComplete = PortableAlias(0x25E9, "mqGetQuestCompleted", kCommandInfo_IsQuestCompleted);
    static CommandInfo clearComplete = PortableAlias(0x25EA, "mqUncompleteQuest", kCommandInfo_UncompleteQuest);
    static ParamInfo filter[] = {{"state", kParamType_Integer, 1}};
    static CommandInfo current = {"mqGetCurrentQuests", "", 0x25E5, "", 0, 1, filter, CurrentQuests};
    static CommandInfo targets = {"mqGetActiveQuestTargets", "", 0x25EB, "", 0, 0, nullptr, ActiveTargets};
    commands.insert(commands.end(), {
        {&selectedClass, kRetnType_Form}, {&highlightedClass, kRetnType_Form}, {&enchantedItem, kRetnType_Form},
        {&mapMarkers, kRetnType_Array}, {&current, kRetnType_Array}, {&completed, kRetnType_Array},
        {&active, kRetnType_Form}, {&setActive}, {&isComplete}, {&clearComplete}, {&targets, kRetnType_Array}
    });
}
}
