#include "OBSE/obse_prefix.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Commands_LeveledList.h"
#include "OBSE/Script.h"


#if OBLIVION

#include "OBSE/GameForms.h"
#include "OBSE/GameObjects.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/GameAPI.h"
#include "OBSE/Utilities.h"
#include "OBSE/Access.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESContainer.h"

// OBSE's TESLeveledList helpers on the decomp's BSSimpleList<LEVELED_OBJECT*>
typedef BSSimpleList<LEVELED_OBJECT*> LevNode;

static LevNode* LevList_Head(TESLeveledList* levList)
{
	return &PRIV(levList, TESLeveledList_leveledList);
}

// adds before the first entry of an equal or higher level
static void LevList_AddItem(TESLeveledList* levList, TESForm* form, UInt16 level, UInt16 count)
{
	LEVELED_OBJECT* obj = new LEVELED_OBJECT;
	obj->pForm = form;
	obj->sLevel = level;
	obj->sCount = count;
	obj->pad02 = obj->pad0A = 0;
	for (LevNode* node = LevList_Head(levList); node && node->m_item; node = node->m_pkNext) {
		if (node->m_item->sLevel >= level) {
			node->AddHead(obj);
			return;
		}
	}
	LevList_Head(levList)->AddTail(obj);
}

template <class Op>
static UInt32 LevList_RemoveIf(TESLeveledList* levList, Op&& op)
{
	UInt32 numRemoved = 0;
	LevNode* head = LevList_Head(levList);
	LevNode* prev = NULL;
	LevNode* node = head;
	while (node) {
		if (node->m_item && op(node->m_item)) {
			delete node->m_item;
			numRemoved++;
			if (node == head) {
				node->RemoveHead();
				continue;
			}
			prev->m_pkNext = node->m_pkNext;
			delete node;
			node = prev->m_pkNext;
		}
		else {
			prev = node;
			node = node->m_pkNext;
		}
	}
	return numRemoved;
}

static UInt32 LevList_Count(TESLeveledList* levList)
{
	UInt32 count = 0;
	for (LevNode* node = LevList_Head(levList); node && node->m_item; node = node->m_pkNext)
		count++;
	return count;
}

static LEVELED_OBJECT* LevList_GetNth(TESLeveledList* levList, UInt32 n)
{
	UInt32 count = 0;
	LevNode* node = LevList_Head(levList);
	while (node && count < n && node->m_item) {
		count++;
		node = node->m_pkNext;
	}
	return (count == n && node) ? node->m_item : NULL;
}

template <class Op>
static UInt32 LevList_GetIndexOf(TESLeveledList* levList, Op&& op)
{
	UInt32 idx = 0;
	LevNode* node = LevList_Head(levList);
	while (node && node->m_item && !op(node->m_item)) {
		idx++;
		node = node->m_pkNext;
	}
	return (node && node->m_item) ? idx : -1;
}

static bool LevList_RemoveNthItem(TESLeveledList* levList, UInt32 itemIndex)
{
	LevNode* head = LevList_Head(levList);
	if (itemIndex == 0) {
		delete head->m_item;
		head->RemoveHead();
		return true;
	}

	LevNode* cur = head;
	LevNode* prev = NULL;
	UInt32 idx;
	for (idx = 0; idx < itemIndex && cur; idx++, prev = cur, cur = cur->m_pkNext)
		;
	if (cur && idx == itemIndex) {
		prev->m_pkNext = cur->m_pkNext;
		delete cur->m_item;
		delete cur;
		return true;
	}
	return false;
}

static TESForm* LevList_GetElementByLevel(TESLeveledList* levList, UInt32 whichLevel)
{
	for (LevNode* node = LevList_Head(levList); node; node = node->m_pkNext)
		if (node->m_item && node->m_item->sLevel == whichLevel)
			return node->m_item->pForm;
	return NULL;
}

static void LevList_Dump(TESLeveledList* levList)
{
	for (LevNode* node = LevList_Head(levList); node && node->m_item; node = node->m_pkNext) {
		LEVELED_OBJECT* data = node->m_item;
		Console_Print("%32s (%0x) Level: %d Count: %d", GetFullName(data->pForm), data->pForm ? data->pForm->GetFormID() : 0, data->sLevel, data->sCount);
		_MESSAGE("%32s (%0x) Level: %d Count: %d", GetFullName(data->pForm), data->pForm ? data->pForm->GetFormID() : 0, data->sLevel, data->sCount);
	}
}

static TESForm* LevList_CalcElement(TESLeveledList* levList, UInt32 cLevel, bool useChanceNone, UInt32 levelDiff, bool noRecurse = false)
{
	LevNode* curEntry = LevList_Head(levList);
	UInt32 minLevel = 0;
	UInt32 maxLevel = 0;
	TESForm* item = NULL;

	if (useChanceNone && MersenneTwister::genrand_int32() % 100 < levList->GetChanceNone())
		return NULL;

	// find max/min for level range
	if (!levList->GetCalcAllBelow() && !noRecurse) {
		while (curEntry && curEntry->m_item && curEntry->m_item->sLevel <= cLevel) {
			maxLevel = curEntry->m_item->sLevel;
			curEntry = curEntry->m_pkNext;
		}
		if (maxLevel > levelDiff)
			minLevel = maxLevel - levelDiff;
	}
	else
		maxLevel = cLevel;

	// skip entries below minLevel
	curEntry = LevList_Head(levList);
	while (curEntry && curEntry->m_item && curEntry->m_item->sLevel < minLevel)
		curEntry = curEntry->m_pkNext;

	// pick an item with 1/numMatches probability
	UInt32 numMatches = 0;
	while (curEntry && curEntry->m_item && curEntry->m_item->sLevel <= maxLevel) {
		if (MersenneTwister::genrand_int32() % ++numMatches == 0)
			item = curEntry->m_item->pForm;
		curEntry = curEntry->m_pkNext;
	}

	// recurse if a nested leveled item was chosen, unless otherwise specified
	if (!noRecurse) {
		TESLeveledList* nestedList = dynamic_cast<TESLeveledList*>(item);
		if (nestedList)
			item = LevList_CalcElement(nestedList, cLevel, useChanceNone, levelDiff);
	}

	return item;
}

static bool Cmd_AddToLeveledList_Execute(COMMAND_ARGS)
{
	TESForm*	list = NULL;
	TESForm*	form = NULL;
	UInt32		level = 1;	
	UInt32		count = 1;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &list, &form, &level, &count)) {
		TESLeveledList*	levList = dynamic_cast<TESLeveledList*>((TESForm*)(list));
		if (!levList || !form)
		{
			return true;
		}

		LevList_AddItem(levList, form, level, count);
	}

	return true;
}

static bool Cmd_RemoveFromLeveledList_Execute(COMMAND_ARGS)
{	
	TESForm*	list = NULL;
	TESForm*	form = NULL;
	result = 0;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &list, &form);
	TESLeveledList*	levList = dynamic_cast<TESLeveledList*>((TESForm*)(list));
	if (!levList || !form)
	{
		return true;
	}

	result = (double)(LevList_RemoveIf(levList, [form](LEVELED_OBJECT* data) { return data->pForm == form; }));
	return true;
}

static bool CalcLevItem_Execute(COMMAND_ARGS, bool noRecurse)
{
	TESForm* list = NULL;
	SInt32 level = -1;
	UInt32 useChanceNone = 1;
	SInt32 levelDiff = -1;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &list, &level, &useChanceNone, &levelDiff);
	if (level == -1)	//param omitted
		return true;

	TESLeveledList* levList = dynamic_cast<TESLeveledList*>((TESForm*)(list));
	if (!levList || level == -1)
		return true;

	if (levelDiff == -1)	//param omitted so use default
	{
		levelDiff = TESLevItem::iLevItemLevelDifferenceMax.uValue.i;
	}

	TESForm* item = LevList_CalcElement(levList, level, (useChanceNone ? true : false), levelDiff, noRecurse);
	if (item)
		*refResult = item->GetFormID();

	return true;
}

static bool Cmd_CalcLeveledItem_Execute(COMMAND_ARGS)
{
	CalcLevItem_Execute(PASS_COMMAND_ARGS, false);
	return true;
}

static bool Cmd_CalcLeveledItemNR_Execute(COMMAND_ARGS)
{
	CalcLevItem_Execute(PASS_COMMAND_ARGS, true);
	return true;
}

static bool Cmd_GetLevItemByLevel_Execute(COMMAND_ARGS)
{
	UInt32 lev = 0;
	TESForm* form = NULL;
	TESLeveledList* levList = NULL;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &lev, &form))
		levList = dynamic_cast<TESLeveledList*>((TESForm*)(form));

	if (levList)
	{
		form = LevList_GetElementByLevel(levList, lev);
		if (form)
			*refResult = form->GetFormID();
	}

	return true;
}

static bool Cmd_SetChanceNone_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	UInt32 newChance = 0;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &newChance, &form))
	{
		TESLeveledList* levList = OBLIVION_CAST(form, TESForm, TESLeveledList);
		if (levList && newChance <= 100)
			levList->SetChanceNone(newChance);
	}

	return true;
}

static bool Cmd_RemoveLevItemByLevel_Execute(COMMAND_ARGS)
{
	UInt32 lev = 0;
	TESForm* form = NULL;
	TESLeveledList* levList = NULL;
	result = 0;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &lev, &form))
		levList = dynamic_cast<TESLeveledList*>((TESForm*)(form));

	if (levList)
		result = LevList_RemoveIf(levList, [lev](LEVELED_OBJECT* data) { return data->sLevel == lev; });

	return true;
}

static TESLeveledList* ExtractLeveledList(COMMAND_ARGS)
{
	TESForm* form = NULL;
	TESLeveledList* levList = NULL;
	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form))
		levList = dynamic_cast<TESLeveledList*>((TESForm*)(form));

	return levList;
}

static bool Cmd_GetChanceNone_Execute(COMMAND_ARGS)
{
	result = -1;

	TESLeveledList* levList = ExtractLeveledList(PASS_COMMAND_ARGS);
	if (levList)
		result = levList->GetChanceNone();

	return true;
}

static bool Cmd_GetCalcAllLevels_Execute(COMMAND_ARGS)
{
	result = 0;

	TESLeveledList* levList = ExtractLeveledList(PASS_COMMAND_ARGS);
	if (levList && levList->GetCalcAllBelow())
		result = 1;

	return true;
}

static bool Cmd_GetCalcEachInCount_Execute(COMMAND_ARGS)
{
	result = 0;

	TESLeveledList* levList = ExtractLeveledList(PASS_COMMAND_ARGS);
	if (levList && levList->GetMultCalc())
		result = 1;

	return true;
}

static bool Cmd_GetNumLevItems_Execute(COMMAND_ARGS)
{
	result = 0;

	TESLeveledList* levList = ExtractLeveledList(PASS_COMMAND_ARGS);
	if (levList)
		result = LevList_Count(levList);

	if (IsConsoleMode())
		Console_Print("GetNumLevitems >> %.0f", result);

	return true;
}

static bool Cmd_GetNthLevItem_Execute(COMMAND_ARGS)
{
	UInt32 index = 0;
	TESForm* form = NULL;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &index, &form))
		return true;

	TESLeveledList* levList = dynamic_cast<TESLeveledList*>((TESForm*)(form));
	if (levList)
	{
		LEVELED_OBJECT* data = LevList_GetNth(levList, index);
		if (data && data->pForm)
		{
			*refResult = data->pForm->GetFormID();
			if (IsConsoleMode())
				Console_Print("GetNthLevItem >> %s (%08x)", GetFullName(data->pForm), *refResult);
		}
	}

	return true;
}

static bool Cmd_GetNthLevItemCount_Execute(COMMAND_ARGS)
{
	UInt32 index = 0;
	TESForm* form = NULL;
	result = 0;

	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &index, &form))
		return true;

	TESLeveledList* levList = dynamic_cast<TESLeveledList*>((TESForm*)(form));
	if (levList)
	{
		LEVELED_OBJECT* data = LevList_GetNth(levList, index);
		if (data)
			result = data->sCount;
	}
	return true;
}

static bool Cmd_GetNthLevItemLevel_Execute(COMMAND_ARGS)
{
	UInt32 index = 0;
	TESForm* form = NULL;
	result = 0;

	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &index, &form))
		return true;

	TESLeveledList* levList = dynamic_cast<TESLeveledList*>((TESForm*)(form));
	if (levList)
	{
		LEVELED_OBJECT* data = LevList_GetNth(levList, index);
		if (data)
			result = data->sLevel;
	}
	return true;
}

static bool Cmd_ClearLeveledList_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form))
		return true;

	TESLeveledList* levList = dynamic_cast<TESLeveledList*>((TESForm*)(form));
	if (levList && LevList_Head(levList)->m_item)
		levList->FreeLeveledList();

	return true;
}

static bool Cmd_RemoveNthLevItem_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	UInt32 index = 0;
	TESLeveledList* levList = NULL;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &index, &form))
		levList = dynamic_cast<TESLeveledList*>((TESForm*)(form));

	if (levList)
		LevList_RemoveNthItem(levList, index);

	return true;
}

static bool Cmd_GetLevItemIndexByLevel_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	UInt32 level = 0;
	TESLeveledList* levList = NULL;
	result = -1;
	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &level, &form))
		levList = dynamic_cast<TESLeveledList*>((TESForm*)(form));

	if (levList)
	{
		UInt32 idx = LevList_GetIndexOf(levList, [level](LEVELED_OBJECT* data) { return data->sLevel == level; });
		if (idx != -1)
			result = idx;
	}

	return true;
}

static bool Cmd_GetLevItemIndexByForm_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	TESForm* formToMatch = NULL;
	TESLeveledList* levList = NULL;
	result = -1;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form, &formToMatch))
		levList = dynamic_cast<TESLeveledList*>((TESForm*)(form));
	
	if (levList && formToMatch)
	{
		UInt32 idx = LevList_GetIndexOf(levList, [formToMatch](LEVELED_OBJECT* data) { return data->pForm == formToMatch; });
		if (idx != -1)
			result = idx;
	}

	return true;
}

static bool Cmd_DumpLevList_Execute(COMMAND_ARGS)
{
	TESLeveledList* levList = ExtractLeveledList(PASS_COMMAND_ARGS);
	if (levList)
		LevList_Dump(levList);

	return true;
}

static bool Cmd_CalcLevItems_Execute(COMMAND_ARGS)
{
	TESForm* levItemForm = NULL;
	UInt32 level = 0;
	UInt32 count = 1;

	ArrayID arrID = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arrID;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &levItemForm, &level, &count) && levItemForm)
	{
		TESLevItem* levItem = OBLIVION_CAST(levItemForm, TESForm, TESLevItem);
		if (levItem)
		{
			TESContainer cont;
			levItem->CalculateCurrentFormList(level, count, &cont);

			// copy items to the array
			UInt32 idx = 0;
			for (BSSimpleList<ContainerObject*>* cur = &PRIV(&cont, TESContainer_objectList); cur && cur->m_item; cur = cur->m_pkNext)
			{
				if (cur->m_item->i_count > 0)
				{
					ArrayID smap = g_ArrayMap.Create(kDataType_String, false, scriptObj->GetModIndex());
					g_ArrayMap.SetElementFormID(smap, "item", ((TESForm*)cur->m_item->pObj)->GetFormID());
					g_ArrayMap.SetElementNumber(smap, "count", cur->m_item->i_count);
					g_ArrayMap.SetElementArray(arrID, idx, smap);
					idx++;
				}
			}
		}
	}

	return true;
}

static bool Cmd_GetLevCreatureTemplate_Execute(COMMAND_ARGS)
{
	TESForm* levCreature = NULL;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &levCreature)) {
		if (levCreature)	{
			TESLevCreature* base = OBLIVION_CAST(levCreature, TESForm, TESLevCreature);

			if (base && base->GetTemplateActorBase()) {
				*refResult = ((TESForm*)base->GetTemplateActorBase())->GetFormID();
			}
		}
	}

	return true;
}

static bool Cmd_SetLevCreatureTemplate_Execute(COMMAND_ARGS)
{
	TESForm* levCreature = NULL;
	TESForm* templateActor = NULL;
	result = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &levCreature, &templateActor)) {
		if (levCreature)	{
			TESLevCreature* base = OBLIVION_CAST(levCreature, TESForm, TESLevCreature);
			TESActorBase* temp = OBLIVION_CAST(templateActor, TESForm, TESActorBase);

			if (base) {
				PRIV(base, TESLevCreature_pTemplate) = temp;
			}
		}
	}

	return true;
}

static bool Cmd_SetCalcAllLevels_Execute(COMMAND_ARGS)
{
	result = 0;

	TESForm* list = NULL;
	UInt32 state = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &list, &state)) {
		if (list)	{
			TESLeveledList* levList = OBLIVION_CAST(list, TESForm, TESLeveledList);

			if (levList) {
				levList->SetCalcAllBelow(state != 0);
			}
		}
	}
	
	return true;
}

#endif

static ParamInfo kParams_TwoInventoryObjects_TwoOptionalInts[4] =
{
	{	"leveled list", kParamType_InventoryObject, 0 },
	{	"item to add",	kParamType_InventoryObject, 0 },
	{	"level",		kParamType_Integer,			1 },
	{	"count",		kParamType_Integer,			1},
};

CommandInfo kCommandInfo_AddToLeveledList =
{
	"AddToLeveledList",
	"AddLevList",
	0,
	"adds an object to a leveled list",
	0,
	4,
	kParams_TwoInventoryObjects_TwoOptionalInts,
	HANDLER(Cmd_AddToLeveledList_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_TwoInventoryObjects[2] =
{
	{	"leveled list",		kParamType_InventoryObject, 0 },
	{	"item to remove",	kParamType_InventoryObject, 0 },
};

CommandInfo kCommandInfo_RemoveFromLeveledList =
{
	"RemoveFromLeveledList",
	"RemLevList",
	0,
	"removes all occurrences of an object from a leveled list",
	0,
	2,
	kParams_TwoInventoryObjects,
	HANDLER(Cmd_RemoveFromLeveledList_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_CalcLeveledItem[4] = 
{
	{	"leveled list",			kParamType_InventoryObject, 0	},
	{	"level",				kParamType_Integer,			0	},
	{	"chance none flag",		kParamType_Integer,			1	},
	{	"min level difference",	kParamType_Integer,			1	},
};

CommandInfo kCommandInfo_CalcLeveledItem = 
{
	"CalcLeveledItem",
	"CalcLevItem",
	0,
	"chooses a random item for a given level from the list",
	0,
	4,
	kParams_CalcLeveledItem,
	HANDLER(Cmd_CalcLeveledItem_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_CalcLeveledItemNR = 
{
	"CalcLeveledItemNR",
	"CalcLevItemNR",
	0,
	"returns the index of an randomly chosen element from a leveled list",
	0,
	4,
	kParams_CalcLeveledItem,
	HANDLER(Cmd_CalcLeveledItemNR_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetChanceNone =
{
	"GetChanceNone",
	"",
	0,
	"returns the chance a leveled list will return nothing",
	0,
	1,
	kParams_OneInventoryObject,
	HANDLER(Cmd_GetChanceNone_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCalcAllLevels =
{
	"GetCalcAllLevels",
	"",
	0,
	"returns 1 if the Calc All Levels flag is set on the leveled list",
	0,
	1,
	kParams_OneInventoryObject,
	HANDLER(Cmd_GetCalcAllLevels_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCalcEachInCount =
{
	"GetCalcEachInCount",
	"",
	0,
	"returns 1 if the Calc Each In Count flag is set for the leveled list",
	0,
	1,
	kParams_OneInventoryObject,
	HANDLER(Cmd_GetCalcEachInCount_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNumLevItems =
{
	"GetNumLevItems",
	"",
	0,
	"returns the number of elements in a leveled list",
	0,
	1,
	kParams_OneInventoryObject,
	HANDLER(Cmd_GetNumLevItems_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_GetNthLevItem[2] =
{
	{	"index",		kParamType_Integer,			0	},
	{	"leveled list",	kParamType_InventoryObject,	0	},
};

CommandInfo kCommandInfo_GetNthLevItem =
{
	"GetNthLevItem",
	"",
	0,
	"returns the nth element of a leveled list",
	0,
	2,
	kParams_GetNthLevItem,
	HANDLER(Cmd_GetNthLevItem_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_COMMAND(ClearLeveledList,
			   clears all data from a leveled list,
			   0,
			   1,
			   kParams_OneInventoryObject);

DEFINE_COMMAND(GetNthLevItemCount,
			   returns the count of the nth element of a leveled list,
			   0,
			   2,
			   kParams_GetNthLevItem);
DEFINE_COMMAND(GetNthLevItemLevel,
			   returns the level of the nth element of a leveled list,
			   0,
			   2,
			   kParams_GetNthLevItem);

DEFINE_COMMAND(GetLevItemByLevel,
			   returns the first element of the specified level,
			   0,
			   2,
			   kParams_GetNthLevItem);

DEFINE_COMMAND(RemoveLevItemByLevel,
			   removes all elements of the specified level,
			   0,
			   2,
			   kParams_GetNthLevItem);

DEFINE_COMMAND(RemoveNthLevItem,
			   removes the nth element of a leveled list,
			   0,
			   2,
			   kParams_GetNthLevItem);

DEFINE_COMMAND(GetLevItemIndexByLevel,
			   returns the index of the first item in the list with the specified level,
			   0,
			   2,
			   kParams_GetNthLevItem);

DEFINE_COMMAND(GetLevItemIndexByForm,
			   returns the index of the first occurrence of the specified form in a leveled list,
			   0,
			   2,
			   kParams_TwoInventoryObjects);

DEFINE_COMMAND(DumpLevList,
			   dumps the contents of a list to the console for debugging,
			   0,
			   1,
			   kParams_OneInventoryObject);

DEFINE_COMMAND(SetChanceNone,
			   sets the chance that a leveled list returns no object,
			   0,
			   2,
			   kParams_GetNthLevItem);

static ParamInfo kParams_CalcLevItems[3] =
{
	{	"leveledItemList",	kParamType_InventoryObject,	0	},
	{	"level",			kParamType_Integer,			0	},
	{	"count",			kParamType_Integer,			1	},
};

DEFINE_COMMAND(CalcLevItems, returns an Array containing items calculated from a leveled item list,
			   0, 3, kParams_CalcLevItems);

static ParamInfo kParams_GetLevCreatureTemplate[1] =
{
	{	"leveledCreature",		kParamType_TESObject,	0	},
};

static ParamInfo kParams_SetLevCreatureTemplate[2] =
{
	{	"leveledCreature",		kParamType_TESObject,	0	},
	{	"template",				kParamType_ActorBase,	1	}
};

static ParamInfo kParams_SetCalcAllLevels[2] =
{
	{	"leveledlist",			kParamType_TESObject,	0	},
	{	"state",				kParamType_Integer,	0	}
};

DEFINE_COMMAND(GetLevCreatureTemplate, gets the template of the leveled creature, 0, 1, kParams_GetLevCreatureTemplate);
DEFINE_COMMAND(SetLevCreatureTemplate, sets the template of the leveled creature, 0, 2, kParams_SetLevCreatureTemplate);
DEFINE_COMMAND(SetCalcAllLevels, sets the Calc On All Levels flag on the leveled list, 0, 2, kParams_SetCalcAllLevels);
