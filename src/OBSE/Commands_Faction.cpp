#include "OBSE/obse_prefix.h"
#include "OBSE/Commands_Faction.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Script.h"

#if OBLIVION

#include "OBSE/GameObjects.h"
#include "OBSE/GameExtraData.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameForms.h"
#include "OBSE/Access.h"
#include "TESShared/TESFaction.h"

// OBSE's TESFaction flag helpers over the decomp's FACTION_DATA
enum
{
	kFactionFlags_HiddenFromPC =	0x01,
	kFactionFlags_Evil =			0x02,
	kFactionFlags_SpecialCombat =	0x04,
	kModified_FactionFlags =		0x04,
};

static bool FactionFlag(TESFaction* fact, UInt32 flag)
{
	return (fact->GetData()->cFlags & flag) != 0;
}

static void SetFactionFlag(TESFaction* fact, UInt32 flag, bool bMod)
{
	char& flags = fact->GetData()->cFlags;
	flags = bMod ? (flags | flag) : (flags & ~flag);
	fact->AddChange(kModified_FactionFlags);
}

// OBSE's Visitor::Count: entries up to the first empty one
template <class T> static UInt32 ListCount(BSSimpleList<T>* list)
{
	UInt32 count = 0;
	for (; list && list->m_item; list = list->m_pkNext)
		++count;
	return count;
}

// OBSE's Visitor::GetNthInfo
template <class T> static T ListNth(BSSimpleList<T>* list, UInt32 n)
{
	UInt32 count = 0;
	while (list && count < n && list->m_item) {
		++count;
		list = list->m_pkNext;
	}
	return (count == n && list) ? list->m_item : 0;
}

static bool Cmd_IsFactionEvil_Execute(COMMAND_ARGS)
{
	TESFaction* fact = NULL;
	result = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &fact))
	{
		if (fact && FactionFlag(fact, kFactionFlags_Evil))
			result = 1;
	}

	return true;
}

static bool Cmd_IsFactionHidden_Execute(COMMAND_ARGS)
{
	TESFaction* fact = NULL;
	result = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &fact))
	{
		if (fact && FactionFlag(fact, kFactionFlags_HiddenFromPC))
			result = 1;
	}

	return true;
}

static bool Cmd_FactionHasSpecialCombat_Execute(COMMAND_ARGS)
{
	TESFaction* fact = NULL;
	result = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &fact))
	{
		if (fact && FactionFlag(fact, kFactionFlags_SpecialCombat))
			result = 1;
	}

	return true;
}

static bool Cmd_SetFactionEvil_Execute(COMMAND_ARGS)
{
	TESFaction* fact = NULL;
	UInt32 bMod = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &fact, &bMod))
	{
		if (fact)
			SetFactionFlag(fact, kFactionFlags_Evil, bMod ? true : false);
	}

	return true;
}

static bool Cmd_SetFactionHidden_Execute(COMMAND_ARGS)
{
	TESFaction* fact = NULL;
	UInt32 bMod = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &fact, &bMod))
	{
		if (fact)
			SetFactionFlag(fact, kFactionFlags_HiddenFromPC, bMod ? true : false);
	}

	return true;
}

static bool Cmd_SetFactionSpecialCombat_Execute(COMMAND_ARGS)
{
	TESFaction* fact = NULL;
	UInt32 bMod = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &fact, &bMod))
	{
		if (fact)
			SetFactionFlag(fact, kFactionFlags_SpecialCombat, bMod ? true : false);
	}

	return true;
}

static TESActorBase* ExtractActorBase(COMMAND_ARGS)
{
	TESActorBase* actorBase = NULL;
	TESForm* actorForm = NULL;

	ExtractArgs(PASS_EXTRACT_ARGS, &actorForm);
	if (!actorForm)
		if (thisObj)
			actorForm = ((TESForm*)thisObj->GetObjectReference());

	if (actorForm)
	{
		actorBase = dynamic_cast<TESActorBase*>((TESForm*)(actorForm));
	}

	return actorBase;
}

static TESActorBase* ExtractSetActorBase(COMMAND_ARGS, UInt32* bMod)
{
	TESActorBase* actorBase = NULL;
	TESForm* actorForm = NULL;
	*bMod = 0;

	ExtractArgs(PASS_EXTRACT_ARGS, bMod, &actorForm);
	if (!actorForm)
		if (thisObj)
			actorForm = ((TESForm*)thisObj->GetObjectReference());

	if (actorForm)
	{
		actorBase = dynamic_cast<TESActorBase*>((TESForm*)(actorForm));
	}
	return actorBase;
}

static bool Cmd_GetNumFactions_Execute(COMMAND_ARGS)
{
	result = 0;
	TESActorBase* actorBase = ExtractActorBase(PASS_COMMAND_ARGS);
	if (actorBase)
	{
		result = ListCount(actorBase->GetFactionList());
	}

	return true;
}

static bool Cmd_GetNthFaction_Execute(COMMAND_ARGS)
{
	UInt32 factionIdx = 0;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	TESActorBase* actorBase = ExtractSetActorBase(PASS_COMMAND_ARGS, &factionIdx);
	if (actorBase)
	{
		FACTION_RANK* data = ListNth(actorBase->GetFactionList(), factionIdx);
		if (data && data->pFaction)
			*refResult = data->pFaction->GetFormID();
	}

	return true;
}

static bool Cmd_GetNumRanks_Execute(COMMAND_ARGS)
{
	TESFaction* fact = NULL;
	result = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &fact) && fact)
		result = ListCount(&PRIV(fact, TESFaction_m_rankDataList));

	return true;
}

#endif

static ParamInfo kParams_OneIntOneOptionalActorBase[2] =
{
	{	"bool",			kParamType_Integer,		0	},
	{	"base actor",	kParamType_ActorBase,	1	},
};

CommandInfo kCommandInfo_GetNumFactions =
{
	"GetNumFactions", "",
	0,
	"returns the number of factions to which an actor belongs",
	0,
	1,
	kParams_OneOptionalActorBase,
	HANDLER(Cmd_GetNumFactions_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthFaction =
{
	"GetNthFaction", "",
	0,
	"returns the nth faction to which an actor belongs",
	0,
	2,
	kParams_OneIntOneOptionalActorBase,
	HANDLER(Cmd_GetNthFaction_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_OneFaction[1] =
{
	{ "faction",	kParamType_Faction,	0	},
};

CommandInfo kCommandInfo_IsFactionEvil =
{
	"IsFactionEvil", "",
	0,
	"returns true if the faction is marked as evil",
	0,
	1,
	kParams_OneFaction,
	HANDLER(Cmd_IsFactionEvil_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsFactionHidden =
{
	"IsFactionHidden", "",
	0,
	"returns true if the faction is marked as hidden",
	0,
	1,
	kParams_OneFaction,
	HANDLER(Cmd_IsFactionHidden_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_FactionHasSpecialCombat =
{
	"FactionHasSpecialCombat", "",
	0,
	"returns true if the faction has special combat",
	0,
	1,
	kParams_OneFaction,
	HANDLER(Cmd_FactionHasSpecialCombat_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetFactionFlag[2] =
{
	{	"faction",	kParamType_Faction,	0	},
	{	"bool",		kParamType_Integer,	0	},
};

CommandInfo kCommandInfo_SetFactionEvil =
{
	"SetFactionEvil", "",
	0,
	"changes the evil flag on the faction",
	0,
	2,
	kParams_SetFactionFlag,
	HANDLER(Cmd_SetFactionEvil_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetFactionHidden =
{
	"SetFactionHidden", "",
	0,
	"changes the hidden flag on the faction",
	0,
	2,
	kParams_SetFactionFlag,
	HANDLER(Cmd_SetFactionHidden_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetFactionSpecialCombat =
{
	"SetFactionSpecialCombat", "",
	0,
	"changes the special combat flag on the faction",
	0,
	2,
	kParams_SetFactionFlag,
	HANDLER(Cmd_SetFactionSpecialCombat_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNumRanks =
{
	"GetNumRanks", 
	"GetNumFactionRanks",
	0,
	"returns the number of ranks in the faction",
	0,
	1,
	kParams_OneFaction,
	HANDLER(Cmd_GetNumRanks_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};