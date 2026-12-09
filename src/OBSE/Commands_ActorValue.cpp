#include "OBSE/obse_prefix.h"
#include "OBSE/Commands_ActorValue.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Script.h"

#if OBLIVION

#include "OBSE/GameObjects.h"
#include "OBSE/GameExtraData.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameForms.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/ScriptUtils.h"
#include "OBSE/Access.h"
#include "OBSE/FunctionScripts.h"
#include "OBSE/LuauActorValues.h"
#include "OBSE/Serialization.h"
#include <chrono>
#include "NativeMods/NativeMods.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/GamePlayFormulas.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/LowProcess.h"

extern SettingT<GameSettingCollection> fActorLuckSkillMult;
extern SettingT<GameSettingCollection> iActorLuckSkillBase;

float GetLuckModifiedSkill(SInt32 skill, SInt32 luck, bool capped)
{
	if (capped == false)
		return GamePlayFormulas::GetLuckModifiedSkill(skill, luck);

	float result = luck * fActorLuckSkillMult.uValue.f;
	result += (iActorLuckSkillBase.uValue.i + skill) * 1.0f;
	if (result > 100)
		result = 100;
	else if (result < 0)
		result = 0;
	return result;
}

UInt32 GetSkillMasteryLevel(UInt32 level)
{
	return SkillLevel::GetSkillLevel(level);
}

static TESSkill* SkillForActorVal(UInt32 valSkill)
{
	return pDataHandler->GetSkill(valSkill - kActorVal_Armorer);
}

// OBSE's Actor::GetAVModifier: the player keeps its own arrays, other actors use the process lists
static float GetAVModifier(Actor* actor, eAVModifier mod, UInt32 avCode)
{
	float result = 0;
	if (mod == kAVModifier_Invalid)
		return result;

	ActorValue::Index av = (ActorValue::Index)avCode;
	if (PlayerCharacter* pc = OBLIVION_CAST(actor, Actor, PlayerCharacter))
		return pc->GetModifier((PlayerCharacter::ModifierGroup)mod, av);

	BaseProcess* process = actor->GetCurrentAIProcess();
	switch (mod)
	{
	case kAVModifier_Max:
		if (process)
			result = process->GetMagicModifier(av);
		break;
	case kAVModifier_Offset:
		result = actor->pScriptModifiers.GetModifier(avCode);
		break;
	case kAVModifier_Damage:
		if (LowProcess* proc = OBLIVION_CAST(process, BaseProcess, LowProcess))
			result = PRIV(proc, LowProcess_pGameModifiers).GetModifier(avCode);
		break;
	default:
		break;
	}
	return result;
}

static bool Cmd_GetSkillUseIncrement_Execute(COMMAND_ARGS)
{
	result = 0;

	UInt32 valSkill = 0;
	UInt32 whichUse = 0;
	ExtractArgs(PASS_EXTRACT_ARGS, &valSkill, &whichUse);
	if (!IsSkill(valSkill)) return true;

	TESSkill *skill = SkillForActorVal(valSkill);
	if (skill) {
		result = PRIV(skill, TESSkill_data).fActionValue[(whichUse == 1) ? 1 : 0];
	}
	return true;
}

static bool Cmd_SetSkillUseIncrement_Execute(COMMAND_ARGS)
{
	result = 0;
	float nuVal = 0.0;
	UInt32 valSkill = 0;
	UInt32 whichUse = 0;
	ExtractArgs(PASS_EXTRACT_ARGS, &nuVal, &valSkill, &whichUse);
	if (!IsSkill(valSkill)) return true;

	TESSkill *skill = SkillForActorVal(valSkill);
	if (skill) {
		PRIV(skill, TESSkill_data).fActionValue[(whichUse == 1) ? 1 : 0] = nuVal;
	}
	return true;
}


static bool Cmd_GetSkillGoverningAttribute_Execute(COMMAND_ARGS)
{
	result = -1;
	UInt32 skillCode = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &skillCode) && skillCode >= kActorVal_Armorer && skillCode <= kActorVal_Speechcraft)
	{
		TESSkill* skill = SkillForActorVal(skillCode);
		if (skill)
		{
			result = skill->GetAttribute();
		}
	}

	return true;
}

static bool Cmd_ActorValueToCode_Execute(COMMAND_ARGS)
{
	UInt32 actorVal = -1;
	ExtractArgs(PASS_EXTRACT_ARGS, &actorVal);
	result = actorVal;
	return true;
}

static bool Cmd_SetSkillGoverningAttribute_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32 skillCode = 0;
	UInt32 attrCode = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &skillCode, &attrCode))
	{
		if (skillCode >= kActorVal_Armorer && skillCode <= kActorVal_Speechcraft && attrCode < kActorVal_Luck)
		{
			TESSkill* skill = SkillForActorVal(skillCode);
			if (skill)
			{
				PRIV(skill, TESSkill_data).eAttribute = (ActorValue::Index)attrCode;
				result = 1;
			}
		}
	}

	return true;
}

static bool Cmd_StringToActorValue_Execute(COMMAND_ARGS)
{
	result = 0;
	char avString[256] = { 0 };

	if(!ExtractArgs(PASS_EXTRACT_ARGS, &avString))
		return true;
	
	UInt32 av = GetActorValueForString(avString);
	result = av;
#if _DEBUG
	Console_Print("%s: %i", avString, av);
#endif
	return true;
}

static eAVModifier GetAVModifierForString(const char* str)
{
	if (!_stricmp(str, "script"))
		return kAVModifier_Offset;
	else if (!_stricmp(str, "damage"))
		return kAVModifier_Damage;
	else if (!_stricmp(str, "max"))
		return kAVModifier_Max;
	else
		return kAVModifier_Invalid;
}

#include "OBSE/LuauActorValuesSave.inl"
#include "OBSE/LuauActorValues.inl"

static bool Cmd_GetAVMod_Execute(COMMAND_ARGS)
{
	// float actor.GetAVMod actorValue {"script"|"damage"|"max"}
	UInt32 avCode = kActorVal_OblivionMax;
	char buf[0x8000] = { 0 };
	result = 0;

	Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
	if (!actor) {
		return true;
	}

	if (ExtractArgs(PASS_EXTRACT_ARGS, &avCode, buf)) {
		if (avCode < kActorVal_OblivionMax) {
			eAVModifier mod = GetAVModifierForString(buf);
			result = GetAVModifier(actor, mod, avCode);
			if (mod == kAVModifier_Invalid && paramInfo[0].eParamType == kParamType_Integer)
				LuauActorValues::Execute(actor, LuauActorValues::GetModC, avCode, buf, 0, result);
		} else if (paramInfo[0].eParamType == kParamType_Integer) {
			LuauActorValues::Execute(actor, LuauActorValues::GetModC, avCode, buf, 0, result);
		}
	}

	return true;
}

#if defined(_WIN64)
static LegacyAVModifierHandler s_legacyAVModifier;

void SetLegacyAVModifierHandler(LegacyAVModifierHandler handler)
{
	s_legacyAVModifier = handler;
}
#endif

static bool ModAVMod_Execute(COMMAND_ARGS, bool bSet)
{
	// float actor.ModAVMod actorval {script|damage|max} amt
	UInt32 avCode = kActorVal_OblivionMax;
	char buf[0x8000] = { 0 };
	float amt = 0;
	result = 0;

	Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
	if (actor && ExtractArgs(PASS_EXTRACT_ARGS, &avCode, buf, &amt)) {
		if (avCode < kActorVal_OblivionMax) {
			eAVModifier mod = GetAVModifierForString(buf);
			if (mod != kAVModifier_Invalid) {
				if (bSet) {
					amt -= GetAVModifier(actor, mod, avCode);
				}

				switch (mod) {
					case kAVModifier_Max:
						actor->MagicModActorValue((ActorValue::Index)avCode, amt, NULL);
						break;
					case kAVModifier_Offset:
						actor->ScriptModActorValue((ActorValue::Index)avCode, amt, NULL);
						break;
					case kAVModifier_Damage:
						actor->GameModActorValue((ActorValue::Index)avCode, amt, NULL);
						break;
				}
			
				// return the new value of the modifier
				result = GetAVModifier(actor, mod, avCode);
			} else if (paramInfo[0].eParamType == kParamType_Integer) {
				LuauActorValues::Execute(actor, bSet ? LuauActorValues::SetC : LuauActorValues::ModC, avCode, buf, amt, result);
			}
#if defined(_WIN64)
		} else if (!bSet && paramInfo[0].eParamType == kParamType_Integer && s_legacyAVModifier) {
			return s_legacyAVModifier(thisObj, avCode, buf, amt, result);
#endif
		} else if (paramInfo[0].eParamType == kParamType_Integer) {
			LuauActorValues::Execute(actor, bSet ? LuauActorValues::SetC : LuauActorValues::ModC, avCode, buf, amt, result);
		}
	}

	return true;
}

static bool Cmd_ModAVMod_Execute(COMMAND_ARGS)
{
	return ModAVMod_Execute(PASS_COMMAND_ARGS, false);
}

static bool Cmd_SetAVMod_Execute(COMMAND_ARGS)
{
	return ModAVMod_Execute(PASS_COMMAND_ARGS, true);
}

static bool Cmd_GetMaxAV_Execute(COMMAND_ARGS)
{
	result = 0;
	Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
	UInt32 avCode = kActorVal_OblivionMax;

	if (actor && ExtractArgs(PASS_EXTRACT_ARGS, &avCode)) {
		if (avCode < kActorVal_OblivionMax) {
			result = actor->GetBaseActorFloatValue((ActorValue::Index)avCode) + GetAVModifier(actor, kAVModifier_Max, avCode);
		} else if (paramInfo[0].eParamType == kParamType_Integer) {
			LuauActorValues::Execute(actor, LuauActorValues::MaxC, avCode, "", 0, result);
		}
	}

	return true;
}

static bool Cmd_GetAVForBaseActor_Execute(COMMAND_ARGS)
{
	UInt32 avCode = kActorVal_OblivionMax;
	TESActorBase* base = NULL;
	result = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &avCode, &base)) {
		if (!base && thisObj) {
			base = OBLIVION_CAST(((TESForm*)thisObj->GetObjectReference()), TESForm, TESActorBase);
		}

		if (base && avCode < kActorVal_OblivionMax) {
			result = base->GetActorValue((ActorValue::Index)avCode);
		}
	}

	return true;
}	

static bool Cmd_GetAVModC_Execute(COMMAND_ARGS)
{
	return Cmd_GetAVMod_Execute(PASS_COMMAND_ARGS);
}

static bool Cmd_ModAVModC_Execute(COMMAND_ARGS)
{
	return Cmd_ModAVMod_Execute(PASS_COMMAND_ARGS);
}

static bool Cmd_SetAVModC_Execute(COMMAND_ARGS)
{
	return Cmd_SetAVMod_Execute(PASS_COMMAND_ARGS);
}

static bool Cmd_GetMaxAVC_Execute(COMMAND_ARGS)
{
	return Cmd_GetMaxAV_Execute(PASS_COMMAND_ARGS);
}

static bool Cmd_GetAVForBaseActorC_Execute(COMMAND_ARGS)
{
	return Cmd_GetAVForBaseActor_Execute(PASS_COMMAND_ARGS);
}

static bool Cmd_GetLuckModifiedSkill_Execute(COMMAND_ARGS)
{
	UInt32 skill, luck, capped = 1;
	result = -1.0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &skill, &luck, &capped)) {
		result = GetLuckModifiedSkill(skill, luck, capped);
	}

	if (IsConsoleMode()) {
		Console_Print("GetLuckModifiedSkill >> %.2f", result);
	}

	return true;
}

static bool Cmd_GetAVSkillMasteryLevel_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32 skillCode = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &skillCode) && thisObj)
	{
		if (skillCode >= kActorVal_Armorer && skillCode <= kActorVal_Speechcraft)
		{
			Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
			if (actor)
			{
				result = GetSkillMasteryLevel(actor->GetBaseActorValue((ActorValue::Index)skillCode));

				if (IsConsoleMode()) {
					Console_Print("GetAVSkillMasteryLevel >> %.2f", result);
				}
			}
		}
	}

	return true;
}

#endif


static ParamInfo kParams_SkillUseIncrement[2] =
{
	{	"skill", kParamType_ActorValue, 0 },
	{	"index", kParamType_Integer, 1 },
};

CommandInfo kCommandInfo_GetSkillUseIncrement =
{
	"GetSkillUseIncrement",
	"",
	0,
	"returns the skill experience use increment for the specified skill",
	0,
	2,
	kParams_SkillUseIncrement,
	HANDLER(Cmd_GetSkillUseIncrement_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SkillUseIncrementC[2] =
{
	{	"skill", kParamType_Integer, 0 },
	{	"index", kParamType_Integer, 1 },
};

CommandInfo kCommandInfo_GetSkillUseIncrementC =
{
	"GetSkillUseIncrementC",
	"",
	0,
	"returns the skill experience use increment for the specified skill",
	0,
	2,
	kParams_SkillUseIncrementC,
	HANDLER(Cmd_GetSkillUseIncrement_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetSkillUseIncrement[3] =
{
	{	"nuVal", kParamType_Float, 0 },
	{	"skill", kParamType_ActorValue, 0 },
	{	"index", kParamType_Integer, 1 },
};

CommandInfo kCommandInfo_SetSkillUseIncrement =
{
	"SetSkillUseIncrement",
	"",
	0,
	"sets the skill experience use increment for the specified skill",
	0,
	3,
	kParams_SetSkillUseIncrement,
	HANDLER(Cmd_SetSkillUseIncrement_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetSkillUseIncrementC[3] =
{
	{	"nuVal", kParamType_Float, 0 },
	{	"skill", kParamType_Integer, 0 },
	{	"index", kParamType_Integer, 1 },
};

CommandInfo kCommandInfo_SetSkillUseIncrementC =
{
	"SetSkillUseIncrementC",
	"",
	0,
	"sets the skill experience use increment for the specified skill",
	0,
	3,
	kParams_SetSkillUseIncrementC,
	HANDLER(Cmd_SetSkillUseIncrement_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_COMMAND(GetSkillGoverningAttribute, returns the governing attribute of a skill given an actor value, 0, 1, kParams_OneActorValue);
DEFINE_COMMAND(SetSkillGoverningAttribute, sets the governing attribute of a skill, 0, 2, kParams_TwoActorValues);

CommandInfo kCommandInfo_GetSkillGoverningAttributeC =
{
	"GetSkillGoverningAttributeC",
	"",
	0,
	"returns the governing attribute of a skill passed as an actor value code",
	0,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetSkillGoverningAttribute_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetSkillGoverningAttributeC =
{
	"SetSkillGoverningAttributeC",
	"",
	0,
	"sets the governing attribute of a skill",
	0,
	2,
	kParams_TwoInts,
	HANDLER(Cmd_SetSkillGoverningAttribute_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ActorValueToCode =
{
	"ActorValueToCode",
	"AVtoC",
	0,
	"returns the integer code for an actor value",
	0,
	1,
	kParams_OneActorValue,
	HANDLER(Cmd_ActorValueToCode_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_StringToActorValue =
{
	"StringToActorValue",
	"StringAV",
	0,
	"returns actor value code of the string",
	0,
	1,
	kParams_OneString,
	HANDLER(Cmd_StringToActorValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_GetAVMod[] =
{
	{	"actor value",	kParamType_ActorValue,	0	},
	{	"modifier",		kParamType_String,		0	},
};

static ParamInfo kParams_GetAVModC[] =
{
	{	"actor value",	kParamType_Integer,		0	},
	{	"modifier",		kParamType_String,		0	},
};

static ParamInfo kParams_ModAVMod[] =
{
	{	"actor value",	kParamType_ActorValue,	0	},
	{	"modifier",		kParamType_String,		0	},
	{	"amount",		kParamType_Float,		0	},
};	

static ParamInfo kParams_ModAVModC[] =
{
	{	"actor value",	kParamType_Integer,		0	},
	{	"modifier",		kParamType_String,		0	},
	{	"amount",		kParamType_Float,		0	},
};	

static ParamInfo kParams_GetAVForBaseActor[] =
{
	{	"actor value",	kParamType_ActorValue,	0	},
	{	"base actor",	kParamType_ActorBase,	1	},
};

static ParamInfo kParams_GetAVForBaseActorC[] =
{
	{	"actor value",	kParamType_Integer,		0	},
	{	"base actor",	kParamType_ActorBase,	1	},
};

DEFINE_COMMAND(GetAVMod, 
			   returns the specified modifier affecting the specified actor value for the calling actor,
			   1, 2, kParams_GetAVMod);

DEFINE_COMMAND(ModAVMod,
			   "modifies the calling actor's modifier for the specified actor value",
			   1, 3, kParams_ModAVMod);

DEFINE_COMMAND(SetAVMod,
			   "sets the calling actor's modifier for the specified actor value",
			   1, 3, kParams_ModAVMod);

DEFINE_COMMAND(GetMaxAV, returns the maximum value of the actor value for the calling actor, 1, 1, kParams_OneActorValue);
DEFINE_COMMAND(GetAVForBaseActor, returns the actor value defined for the base actor, 0, 2, kParams_GetAVForBaseActor);

DEFINE_COMMAND(GetAVModC, 
			   "returns the damage, max, or script modifier affecting the specified actor value for the calling actor",
			   1, 2, kParams_GetAVModC);

DEFINE_COMMAND(ModAVModC,
			   "modifies the calling actor's modifier for the specified actor value",
			   1, 3, kParams_ModAVModC);

DEFINE_COMMAND(SetAVModC,
			   "sets the calling actor's modifier for the specified actor value",
			   1, 3, kParams_ModAVModC);

DEFINE_COMMAND(GetMaxAVC, returns the maximum value of the actor value for the calling actor, 1, 1, kParams_OneInt);
DEFINE_COMMAND(GetAVForBaseActorC, returns the actor value defined for the base actor, 0, 2, kParams_GetAVForBaseActorC);

static ParamInfo kParams_GetLuckModifiedSkill[] =
{
	{	"skill level",	kParamType_Integer,		0	},
	{	"luck",			kParamType_Integer,		0	},
	{	"capped",		kParamType_Integer,		1	},
};

DEFINE_COMMAND(GetLuckModifiedSkill, returns the skill modified for luck, 0, 3, kParams_GetLuckModifiedSkill);

DEFINE_COMMAND(GetAVSkillMasteryLevel, returns the mastery level of the skill, 1, 1, kParams_OneActorValue);
CommandInfo kCommandInfo_GetAVSkillMasteryLevelC =
{
	"GetAVSkillMasteryLevelC",
	"",
	0,
	"returns the mastery level of the skills",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetAVSkillMasteryLevel_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};
