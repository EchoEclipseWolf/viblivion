#include "OBSE/obse_prefix.h"
#include "OBSE/Commands_CombatStyle.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/GameForms.h"
#include "OBSE/GameObjects.h"
#include "OBSE/Utilities.h"

#if OBLIVION

#include "OBSE/GameAPI.h"
#include "OBSE/Access.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESCreature.h"

bool Cmd_GetCombatStyle_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32* refResult = (UInt32*)&result;
	TESCombatStyle* combatStyle = NULL;

	if (!thisObj)
		return true;

	else if (((TESForm*)thisObj->GetObjectReference())->GetFormType() == kFormType_Creature) {
		TESCreature* creature = (TESCreature *)OBLIVION_CAST(((TESForm*)thisObj->GetObjectReference()), TESForm, TESCreature);
		if ( creature )
			combatStyle = creature->GetCombatStyle();
	}
	else if (((TESForm*)thisObj->GetObjectReference())->GetFormType() == kFormType_NPC) {
		TESNPC* NPC = (TESNPC *)OBLIVION_CAST(((TESForm*)thisObj->GetObjectReference()), TESForm, TESNPC);
		if ( NPC )
			combatStyle = NPC->GetCombatStyle();
	}
	else
		return true;
	
	if ( combatStyle )
		*refResult = combatStyle->GetFormID();

	return true;
}

enum {
	kCombatStyle_dodgeChance = 0,
	kCombatStyle_LRChance,
	kCombatStyle_pad1A,
	kCombatStyle_dodgeLRTimerMin,
	kCombatStyle_dodgeLRTimerMax,
	kCombatStyle_dodgeFWTimerMin,
	kCombatStyle_dodgeFWTimerMax,
	kCombatStyle_dodgeBackTimerMin,
	kCombatStyle_dodgeBackTimerMax,
	kCombatStyle_idleTimerMin,
	kCombatStyle_idleTimerMax,
	kCombatStyle_blockChance,
	kCombatStyle_attackChance,
	kCombatStyle_pad3E,
	kCombatStyle_staggerBonusToAttack,
	kCombatStyle_KOBonusToAttack,
	kCombatStyle_H2HBonusToAttack,
	kCombatStyle_powerAttackChance,
	kCombatStyle_pad4D,
	kCombatStyle_staggerBonusToPower,
	kCombatStyle_KOBonusToPower,
	kCombatStyle_attackChoiceChances,
	kCombatStyle_pad5D,
	kCombatStyle_holdTimerMin,
	kCombatStyle_holdTimerMax,
	kCombatStyle_unk68,
	kCombatStyle_acroDodgeChance,
	kCombatStyle_pad6A,
	kCombatStyle_rangeMultOptimal,
	kCombatStyle_rangeMultMax,
	kCombatStyle_switchDistMelee,
	kCombatStyle_switchDistRanged,
	kCombatStyle_buffStandoffDist,
	kCombatStyle_rangedStandoffDist,
	kCombatStyle_groupStandoffDist,
	kCombatStyle_rushAttackChance,
	kCombatStyle_pad89,
	kCombatStyle_rushAttackDistMult,
	kCombatStyle_unk90,

	// Extra Settings (dynamically allocated)
	kCombatStyle_DynamicMin,

	kCombatStyle_dodgeFatigueModMult = kCombatStyle_DynamicMin,
	kCombatStyle_dodgeFatigueModBase,
	kCombatStyle_encumSpeedModBase,
	kCombatStyle_encumSpeedModMult,
	kCombatStyle_dodgeUnderAttackMult,
	kCombatStyle_dodgeNotUnderAttackMult,
	kCombatStyle_dodgeBackUnderAttackMult,
	kCombatStyle_dodgeBackNotUnderAttackMult,
	kCombatStyle_dodgeFWAttackingMult,
	kCombatStyle_dodgeFWNotAttackingMult,
	kCombatStyle_blockSkillModMult,
	kCombatStyle_blockSkillModBase,
	kCombatStyle_blockUnderAttackMult,
	kCombatStyle_blockNotUnderAttackMult,
	kCombatStyle_attackSkillModMult,
	kCombatStyle_attackSkillModBase,
	kCombatStyle_attackUnderAttackMult,
	kCombatStyle_attackNotUnderAttackMult,
	kCombatStyle_attackDuringBlockMult,
	kCombatStyle_powerAttackFatigueModBase,
	kCombatStyle_powerAttackFatigueModMult,
};

// advanced settings start from the game's defaults, as the game's loader does
static void InitExtraSettings(TESCombatStyle* style)
{
	if (style && !style->GetAdvancedData())
		PRIV(style, TESCombatStyle_pAdvancedData) = new AdvancedCombatStyleData();
}

static bool GetCombatStyleValue(TESCombatStyle* style, UInt32 whichValue, double& result)
{
	if (!style)
		return true;

	// no advanced settings: the game's defaults
	const AdvancedCombatStyleData defaults;
	const AdvancedCombatStyleData* adv = style->GetAdvancedData() ? style->GetAdvancedData() : &defaults;

	result = 0;

	if (style) {
		switch(whichValue) {
			case kCombatStyle_dodgeChance:
				result = (UInt8)style->GetData()->cDodgeChance;
				break;

			case kCombatStyle_LRChance:
				result = (UInt8)style->GetData()->cDodgeLeftRightChance;
				break;

			case kCombatStyle_dodgeLRTimerMin:
				result = style->GetData()->fDodgeLeftRightMinTime;
				break;

			case kCombatStyle_dodgeLRTimerMax:
				result = style->GetData()->fDodgeLeftRightMaxTime;
				break;

			case kCombatStyle_dodgeFWTimerMin:
				result = style->GetData()->fDodgeForwardMinTime;
				break;

			case kCombatStyle_dodgeFWTimerMax:
				result = style->GetData()->fDodgeForwardMaxTime;
				break;

			case kCombatStyle_dodgeBackTimerMin:
				result = style->GetData()->fDodgeBackwardMinTime;
				break;

			case kCombatStyle_dodgeBackTimerMax:
				result = style->GetData()->fDodgeBackwardMaxTime;
				break;

			case kCombatStyle_idleTimerMin:
				result = style->GetData()->fIdleMinTime;
				break;

			case kCombatStyle_idleTimerMax:
				result = style->GetData()->fIdleMaxTime;
				break;

			case kCombatStyle_blockChance:
				result = (UInt8)style->GetData()->cBlockChance;
				break;

			case kCombatStyle_attackChance:
				result = (UInt8)style->GetData()->cAttackChance;
				break;

			case kCombatStyle_staggerBonusToAttack:
				result = style->GetData()->fAttackDuringRecoilStaggerBonus;
				break;

			case kCombatStyle_KOBonusToAttack:
				result = style->GetData()->fAttackDuringUnconsciousBonus;
				break;

			case kCombatStyle_H2HBonusToAttack:
				result = style->GetData()->fAttackHandBonus;
				break;

			case kCombatStyle_powerAttackChance:
				result = (UInt8)style->GetData()->cPowerAttackChance;
				break;

			case kCombatStyle_staggerBonusToPower:
				result = style->GetData()->fPowerAttackRecoilStaggerBonus;
				break;

			case kCombatStyle_KOBonusToPower:
				result = style->GetData()->fPowerAttackUnconsciousBonus;
				break;

/*			case kCombatStyle_attackChoiceChances:
				result = style->GetData()->cPowerAttackNormalChance; what is this?
				break;*/

			case kCombatStyle_holdTimerMin:
				result = style->GetData()->fHoldMinTime;
				break;

			case kCombatStyle_holdTimerMax:
				result = style->GetData()->fHoldMaxTime;
				break;

			case kCombatStyle_acroDodgeChance:
				result = (UInt8)style->GetData()->cAcrobaticDodgeChance;
				break;

			case kCombatStyle_rangeMultOptimal:
				result = style->GetData()->fOptimalRangeMult;
				break;

			case kCombatStyle_rangeMultMax:
				result = style->GetData()->fMaximumRangeMult;
				break;

			case kCombatStyle_switchDistMelee:
				result = style->GetData()->fSwitchToMeleeDistance;
				break;

			case kCombatStyle_switchDistRanged:
				result = style->GetData()->fSwitchToRangedDistance;
				break;

			case kCombatStyle_buffStandoffDist:
				result = style->GetData()->fBuffStandoffDistance;
				break;

			case kCombatStyle_rangedStandoffDist:
				result = style->GetData()->fRangedStandoffDistance;
				break;

			case kCombatStyle_groupStandoffDist:
				result = style->GetData()->fGroupStandoffDistance;
				break;

			case kCombatStyle_rushAttackChance:
				result = (UInt8)style->GetData()->cRushingAttackPercentChance;
				break;

			case kCombatStyle_rushAttackDistMult:
				result = style->GetData()->fRushingAttackDistanceMult;
				break;

			case kCombatStyle_dodgeFatigueModMult:
				result = adv->fDodgeFatigueMult;
				break;

			case kCombatStyle_dodgeFatigueModBase:
				result = adv->fDodgeFatigueBase;
				break;

			case kCombatStyle_encumSpeedModBase:
				result = adv->fDodgeSpeedBase;
				break;

			case kCombatStyle_encumSpeedModMult:
				result = adv->fDodgeSpeedMult;
				break;

			case kCombatStyle_dodgeUnderAttackMult:
				result = adv->fDodgeDuringAttackMult;
				break;

			case kCombatStyle_dodgeNotUnderAttackMult:
				result = adv->fDodgeNoAttackMult;
				break;

			case kCombatStyle_dodgeBackUnderAttackMult:
				result = adv->fDodgeBackDuringAttackMult;
				break;

			case kCombatStyle_dodgeBackNotUnderAttackMult:
				result = adv->fDodgeBackNoAttackMult;
				break;

			case kCombatStyle_dodgeFWAttackingMult:
				result = adv->fDodgeForwardWhileAttackingMult;
				break;

			case kCombatStyle_dodgeFWNotAttackingMult:
				result = adv->fDodgeForwardNotAttackingMult;
				break;

			case kCombatStyle_blockSkillModMult:
				result = adv->fBlockSkillMult;
				break;

			case kCombatStyle_blockSkillModBase:
				result = adv->fBlockSkillBase;
				break;

			case kCombatStyle_blockUnderAttackMult:
				result = adv->fBlockDuringAttackMult;
				break;

			case kCombatStyle_blockNotUnderAttackMult:
				result = adv->fBlockNoAttackMult;
				break;

			case kCombatStyle_attackSkillModMult:
				result = adv->fAttackSkillMult;
				break;

			case kCombatStyle_attackSkillModBase:
				result = adv->fAttackSkillBase;
				break;

			case kCombatStyle_attackUnderAttackMult:
				result = adv->fAttackDuringAttackMult;
				break;

			case kCombatStyle_attackNotUnderAttackMult:
				result = adv->fAttackNoAttackMult;
				break;

			case kCombatStyle_attackDuringBlockMult:
				result = adv->fAttackDuringBlockMult;
				break;

			case kCombatStyle_powerAttackFatigueModBase:
				result = adv->fPowerAttackFatigueBase;
				break;

			case kCombatStyle_powerAttackFatigueModMult:
				result = adv->fPowerAttackFatigueMult;
				break;
		}
	}
	return true;
}

static bool GetCombatStyleValue_Execute(COMMAND_ARGS, UInt32 whichValue)
{
	result = 0;
	TESCombatStyle* style = NULL;
	if(!ExtractArgs(PASS_EXTRACT_ARGS, &style)) return true;
	return GetCombatStyleValue(style, whichValue, result);
}

static bool Cmd_GetCombatStyleDodgeChance_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeChance);
}

static bool Cmd_GetCombatStyleDodgeLRChance_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_LRChance);
}

static bool Cmd_GetCombatStyleDodgeLRTimerMin_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeLRTimerMin);
}

static bool Cmd_GetCombatStyleDodgeLRTimerMax_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeLRTimerMax);
}

static bool Cmd_GetCombatStyleDodgeFWTimerMin_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeFWTimerMin);
}

static bool Cmd_GetCombatStyleDodgeFWTimerMax_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeFWTimerMax);
}

static bool Cmd_GetCombatStyleDodgeBackTimerMin_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeBackTimerMin);
}

static bool Cmd_GetCombatStyleDodgeBackTimerMax_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeBackTimerMax);
}

static bool Cmd_GetCombatStyleIdleTimerMin_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_idleTimerMin);
}

static bool Cmd_GetCombatStyleIdleTimerMax_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_idleTimerMax);
}

static bool Cmd_GetCombatStyleBlockChance_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_blockChance);
}

static bool Cmd_GetCombatStyleAttackChance_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_attackChance);
}

static bool Cmd_GetCombatStyleStaggerBonusToAttack_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_staggerBonusToAttack);
}

static bool Cmd_GetCombatStyleKOBonusToAttack_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_KOBonusToAttack);
}

static bool Cmd_GetCombatStyleH2HBonusToAttack_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_H2HBonusToAttack);
}

static bool Cmd_GetCombatStylePowerAttackChance_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_powerAttackChance);
}

static bool Cmd_GetCombatStyleStaggerBonusToPowerAttack_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_staggerBonusToPower);
}

static bool Cmd_GetCombatStyleKOBonusToPowerAttack_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_KOBonusToPower);
}
/*
static bool Cmd_GetCombatStyleAttackChoiceChances_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_attackChoiceChances);
}
*/
static bool Cmd_GetCombatStyleHoldTimerMin_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_holdTimerMin);
}

static bool Cmd_GetCombatStyleHoldTimerMax_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_holdTimerMax);
}

static bool Cmd_GetCombatStyleAcrobaticsDodgeChance_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_acroDodgeChance);
}

static bool Cmd_GetCombatStyleRangeOptimalMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_rangeMultOptimal);
}

static bool Cmd_GetCombatStyleRangeMaxMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_rangeMultMax);
}

static bool Cmd_GetCombatStyleSwitchDistMelee_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_switchDistMelee);
}

static bool Cmd_GetCombatStyleSwitchDistRanged_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_switchDistRanged);
}

static bool Cmd_GetCombatStyleBuffStandoffDist_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_buffStandoffDist);
}

static bool Cmd_GetCombatStyleRangedStandoffDist_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_rangedStandoffDist);
}

static bool Cmd_GetCombatStyleGroupStandoffDist_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_groupStandoffDist);
}

static bool Cmd_GetCombatStyleRushAttackChance_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_rushAttackChance);
}

static bool Cmd_GetCombatStyleRushAttackDistMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_rushAttackDistMult);
}

static bool Cmd_GetCombatStyleDodgeFatigueModMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeFatigueModMult);
}

static bool Cmd_GetCombatStyleDodgeFatigueModBase_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeFatigueModBase);
}

static bool Cmd_GetCombatStyleEncumberedSpeedModBase_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_encumSpeedModBase);
}

static bool Cmd_GetCombatStyleEncumberedSpeedModMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_encumSpeedModMult);
}

static bool Cmd_GetCombatStyleDodgeUnderAttackMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeUnderAttackMult);
}

static bool Cmd_GetCombatStyleDodgeNotUnderAttackMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeNotUnderAttackMult);
}

static bool Cmd_GetCombatStyleDodgeBackUnderAttackMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeBackUnderAttackMult);
}

static bool Cmd_GetCombatStyleDodgeBackNotUnderAttackMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeBackNotUnderAttackMult);
}

static bool Cmd_GetCombatStyleDodgeFWAttackingMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeFWAttackingMult);
}

static bool Cmd_GetCombatStyleDodgeFWNotAttackingMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeFWNotAttackingMult);
}

static bool Cmd_GetCombatStyleBlockSkillModMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_blockSkillModMult);
}

static bool Cmd_GetCombatStyleBlockSkillModBase_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_blockSkillModBase);
}

static bool Cmd_GetCombatStyleBlockUnderAttackMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_blockUnderAttackMult);
}

static bool Cmd_GetCombatStyleBlockNotUnderAttackMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_blockNotUnderAttackMult);
}

static bool Cmd_GetCombatStyleAttackSkillModMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_attackSkillModMult);
}

static bool Cmd_GetCombatStyleAttackSkillModBase_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_attackSkillModBase);
}

static bool Cmd_GetCombatStyleAttackUnderAttackMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_attackUnderAttackMult);
}

static bool Cmd_GetCombatStyleAttackNotUnderAttackMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_attackNotUnderAttackMult);
}

static bool Cmd_GetCombatStyleAttackDuringBlockMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_attackDuringBlockMult);
}

static bool Cmd_GetCombatStylePowerAttackFatigueModBase_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_powerAttackFatigueModBase);
}

static bool Cmd_GetCombatStylePowerAttackFatigueModMult_Execute(COMMAND_ARGS)
{
	return GetCombatStyleValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_powerAttackFatigueModMult);
}

static bool SetCombatStyleIntValue(TESCombatStyle* style, UInt32 whichValue, int newValue, double& result)
{
	result = 0;

	if (style) {
		// we may need to allocate extraSettings if none already defined for this style
		if (whichValue >= kCombatStyle_DynamicMin && !style->GetAdvancedData()) {
			InitExtraSettings(style);
		}

		switch(whichValue) {
			case kCombatStyle_dodgeChance:
				style->GetData()->cDodgeChance = newValue;
				result = 1;
				break;

			case kCombatStyle_LRChance:
				style->GetData()->cDodgeLeftRightChance = newValue;
				result = 1;
				break;

			case kCombatStyle_blockChance:
				style->GetData()->cBlockChance = newValue;
				result = 1;
				break;

			case kCombatStyle_attackChance:
				style->GetData()->cAttackChance = newValue;
				result = 1;
				break;

			case kCombatStyle_powerAttackChance:
				style->GetData()->cPowerAttackChance = newValue;
				result = 1;
				break;

	/*		case kCombatStyle_attackChoiceChances
				style->GetData()->cPowerAttackNormalChance = newValue;
				result = 1;
				break;*/

			case kCombatStyle_acroDodgeChance:
				style->GetData()->cAcrobaticDodgeChance = newValue;
				result = 1;
				break;

			case kCombatStyle_rushAttackChance:
				style->GetData()->cRushingAttackPercentChance = newValue;
				result = 1;
				break;
		}
	}
	return true;
}

static bool SetCombatStyleIntValue_Execute(COMMAND_ARGS, UInt32 whichValue)
{
	result = 0;
	TESCombatStyle* style = NULL;
	int newValue = 0;
	if(!ExtractArgs(PASS_EXTRACT_ARGS, &newValue, &style)) return true;
	return SetCombatStyleIntValue(style, whichValue, newValue, result);
}

static bool SetCombatStyleFloatValue(TESCombatStyle* style, UInt32 whichValue, float newValue, double& result)
{
	result = 0;

	if (style) {
		// we may need to allocate extraSettings if none already defined for this style
		if (whichValue >= kCombatStyle_DynamicMin && !style->GetAdvancedData()) {
			InitExtraSettings(style);
		}

		switch(whichValue) {
			case kCombatStyle_dodgeLRTimerMin:
				style->GetData()->fDodgeLeftRightMinTime = newValue;
				result = 1;
				break;

			case kCombatStyle_dodgeLRTimerMax:
				style->GetData()->fDodgeLeftRightMaxTime = newValue;
				result = 1;
				break;

			case kCombatStyle_dodgeFWTimerMin:
				style->GetData()->fDodgeForwardMinTime = newValue;
				result = 1;
				break;

			case kCombatStyle_dodgeFWTimerMax:
				style->GetData()->fDodgeForwardMaxTime = newValue;
				result = 1;
				break;

			case kCombatStyle_dodgeBackTimerMin:
				style->GetData()->fDodgeBackwardMinTime = newValue;
				result = 1;
				break;

			case kCombatStyle_dodgeBackTimerMax:
				style->GetData()->fDodgeBackwardMaxTime = newValue;
				result = 1;
				break;

			case kCombatStyle_idleTimerMin:
				style->GetData()->fIdleMinTime = newValue;
				result = 1;
				break;

			case kCombatStyle_idleTimerMax:
				style->GetData()->fIdleMaxTime = newValue;
				result = 1;
				break;

			case kCombatStyle_staggerBonusToAttack:
				style->GetData()->fAttackDuringRecoilStaggerBonus = newValue;
				result = 1;
				break;

			case kCombatStyle_KOBonusToAttack:
				style->GetData()->fAttackDuringUnconsciousBonus = newValue;
				result = 1;
				break;

			case kCombatStyle_staggerBonusToPower:
				style->GetData()->fPowerAttackRecoilStaggerBonus = newValue;
				result = 1;
				break;

			case kCombatStyle_KOBonusToPower:
				style->GetData()->fPowerAttackUnconsciousBonus = newValue;
				result = 1;
				break;

			case kCombatStyle_holdTimerMin:
				style->GetData()->fHoldMinTime = newValue;
				result = 1;
				break;

			case kCombatStyle_rangeMultOptimal:
				style->GetData()->fOptimalRangeMult = newValue;
				result = 1;
				break;

			case kCombatStyle_rangeMultMax:
				style->GetData()->fMaximumRangeMult = newValue;
				result = 1;
				break;

			case kCombatStyle_switchDistMelee:
				style->GetData()->fSwitchToMeleeDistance = newValue;
				result = 1;
				break;

			case kCombatStyle_switchDistRanged:
				style->GetData()->fSwitchToRangedDistance = newValue;
				result = 1;
				break;

			case kCombatStyle_buffStandoffDist:
				style->GetData()->fBuffStandoffDistance = newValue;
				result = 1;
				break;

			case kCombatStyle_rangedStandoffDist:
				style->GetData()->fRangedStandoffDistance = newValue;
				result = 1;
				break;

			case kCombatStyle_rushAttackDistMult:
				style->GetData()->fRushingAttackDistanceMult = newValue;
				result = 1;
				break;

			case kCombatStyle_dodgeFatigueModMult:
				style->GetAdvancedData()->fDodgeFatigueMult = newValue;
				result = 1;
				break;

			case kCombatStyle_dodgeFatigueModBase:
				style->GetAdvancedData()->fDodgeFatigueBase = newValue;
				result = 1;
				break;

			case kCombatStyle_encumSpeedModBase:
				style->GetAdvancedData()->fDodgeSpeedBase = newValue;
				result = 1;
				break;

			case kCombatStyle_encumSpeedModMult:
				style->GetAdvancedData()->fDodgeSpeedMult = newValue;
				result = 1;
				break;

			case kCombatStyle_dodgeUnderAttackMult:
				style->GetAdvancedData()->fDodgeDuringAttackMult = newValue;
				result = 1;
				break;

			case kCombatStyle_dodgeNotUnderAttackMult:
				style->GetAdvancedData()->fDodgeNoAttackMult = newValue;
				result = 1;
				break;

			case kCombatStyle_dodgeBackUnderAttackMult:
				style->GetAdvancedData()->fDodgeBackDuringAttackMult = newValue;
				result = 1;
				break;

			case kCombatStyle_dodgeBackNotUnderAttackMult:
				style->GetAdvancedData()->fDodgeBackNoAttackMult = newValue;
				result = 1;
				break;

			case kCombatStyle_dodgeFWAttackingMult:
				style->GetAdvancedData()->fDodgeForwardWhileAttackingMult = newValue;
				result = 1;
				break;

			case kCombatStyle_dodgeFWNotAttackingMult:
				style->GetAdvancedData()->fDodgeForwardNotAttackingMult = newValue;
				result = 1;
				break;

			case kCombatStyle_blockSkillModMult:
				style->GetAdvancedData()->fBlockSkillMult = newValue;
				result = 1;
				break;

			case kCombatStyle_blockSkillModBase:
				style->GetAdvancedData()->fBlockSkillBase = newValue;
				result = 1;
				break;

			case kCombatStyle_blockUnderAttackMult:
				style->GetAdvancedData()->fBlockDuringAttackMult = newValue;
				result = 1;
				break;

			case kCombatStyle_blockNotUnderAttackMult:
				style->GetAdvancedData()->fBlockNoAttackMult = newValue;
				result = 1;
				break;

			case kCombatStyle_attackSkillModMult:
				style->GetAdvancedData()->fAttackSkillMult = newValue;
				result = 1;
				break;

			case kCombatStyle_attackSkillModBase:
				style->GetAdvancedData()->fAttackSkillBase = newValue;
				result = 1;
				break;

			case kCombatStyle_attackUnderAttackMult:
				style->GetAdvancedData()->fAttackDuringAttackMult = newValue;
				result = 1;
				break;

			case kCombatStyle_attackNotUnderAttackMult:
				style->GetAdvancedData()->fAttackNoAttackMult = newValue;
				result = 1;
				break;

			case kCombatStyle_attackDuringBlockMult:
				style->GetAdvancedData()->fAttackDuringBlockMult = newValue;
				result = 1;
				break;

			case kCombatStyle_powerAttackFatigueModBase:
				style->GetAdvancedData()->fPowerAttackFatigueBase = newValue;
				result = 1;
				break;

			case kCombatStyle_powerAttackFatigueModMult:
				style->GetAdvancedData()->fPowerAttackFatigueMult = newValue;
				result = 1;
				break;
		}
	}
	return true;
}

static bool SetCombatStyleFloatValue_Execute(COMMAND_ARGS, UInt32 whichValue)
{
	result = 0;
	TESCombatStyle* style = NULL;
	float newValue = 0;
	if(!ExtractArgs(PASS_EXTRACT_ARGS, &newValue, &style)) return true;
	return SetCombatStyleFloatValue(style, whichValue, newValue, result);
}

static bool Cmd_SetCombatStyleDodgeChance_Execute(COMMAND_ARGS)
{
	return SetCombatStyleIntValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeChance);
}

static bool Cmd_SetCombatStyleDodgeLRChance_Execute(COMMAND_ARGS)
{
	return SetCombatStyleIntValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_LRChance);
}

static bool Cmd_SetCombatStyleDodgeLRTimerMin_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeLRTimerMin);
}

static bool Cmd_SetCombatStyleDodgeLRTimerMax_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeLRTimerMax);
}

static bool Cmd_SetCombatStyleDodgeFWTimerMin_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeFWTimerMin);
}

static bool Cmd_SetCombatStyleDodgeFWTimerMax_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeFWTimerMax);
}

static bool Cmd_SetCombatStyleDodgeBackTimerMin_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeBackTimerMin);
}

static bool Cmd_SetCombatStyleDodgeBackTimerMax_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeBackTimerMax);
}

static bool Cmd_SetCombatStyleIdleTimerMin_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_idleTimerMin);
}

static bool Cmd_SetCombatStyleIdleTimerMax_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_idleTimerMax);
}

static bool Cmd_SetCombatStyleBlockChance_Execute(COMMAND_ARGS)
{
	return SetCombatStyleIntValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_blockChance);
}

static bool Cmd_SetCombatStyleAttackChance_Execute(COMMAND_ARGS)
{
	return SetCombatStyleIntValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_attackChance);
}

static bool Cmd_SetCombatStyleStaggerBonusToAttack_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_staggerBonusToAttack);
}

static bool Cmd_SetCombatStyleKOBonusToAttack_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_KOBonusToAttack);
}

static bool Cmd_SetCombatStyleH2HBonusToAttack_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_H2HBonusToAttack);
}

static bool Cmd_SetCombatStylePowerAttackChance_Execute(COMMAND_ARGS)
{
	return SetCombatStyleIntValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_powerAttackChance);
}

static bool Cmd_SetCombatStyleStaggerBonusToPowerAttack_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_staggerBonusToPower);
}

static bool Cmd_SetCombatStyleKOBonusToPowerAttack_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_KOBonusToPower);
}
/*
static bool Cmd_SetCombatStyleAttackChoiceChances_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_attackChoiceChances);
}
*/
static bool Cmd_SetCombatStyleHoldTimerMin_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_holdTimerMin);
}

static bool Cmd_SetCombatStyleHoldTimerMax_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_holdTimerMax);
}

static bool Cmd_SetCombatStyleAcrobaticsDodgeChance_Execute(COMMAND_ARGS)
{
	return SetCombatStyleIntValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_acroDodgeChance);
}

static bool Cmd_SetCombatStyleRangeOptimalMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_rangeMultOptimal);
}

static bool Cmd_SetCombatStyleRangeMaxMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_rangeMultMax);
}

static bool Cmd_SetCombatStyleSwitchDistMelee_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_switchDistMelee);
}

static bool Cmd_SetCombatStyleSwitchDistRanged_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_switchDistRanged);
}

static bool Cmd_SetCombatStyleBuffStandoffDist_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_buffStandoffDist);
}

static bool Cmd_SetCombatStyleRangedStandoffDist_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_rangedStandoffDist);
}

static bool Cmd_SetCombatStyleGroupStandoffDist_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_groupStandoffDist);
}

static bool Cmd_SetCombatStyleRushAttackChance_Execute(COMMAND_ARGS)
{
	return SetCombatStyleIntValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_rushAttackChance);
}

static bool Cmd_SetCombatStyleRushAttackDistMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_rushAttackDistMult);
}

static bool Cmd_SetCombatStyleDodgeFatigueModMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeFatigueModMult);
}

static bool Cmd_SetCombatStyleDodgeFatigueModBase_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeFatigueModBase);
}

static bool Cmd_SetCombatStyleEncumberedSpeedModBase_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_encumSpeedModBase);
}

static bool Cmd_SetCombatStyleEncumberedSpeedModMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_encumSpeedModMult);
}

static bool Cmd_SetCombatStyleDodgeUnderAttackMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeUnderAttackMult);
}

static bool Cmd_SetCombatStyleDodgeNotUnderAttackMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeNotUnderAttackMult);
}

static bool Cmd_SetCombatStyleDodgeBackUnderAttackMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeBackUnderAttackMult);
}

static bool Cmd_SetCombatStyleDodgeBackNotUnderAttackMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeBackNotUnderAttackMult);
}

static bool Cmd_SetCombatStyleDodgeFWAttackingMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeFWAttackingMult);
}

static bool Cmd_SetCombatStyleDodgeFWNotAttackingMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_dodgeFWNotAttackingMult);
}

static bool Cmd_SetCombatStyleBlockSkillModMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_blockSkillModMult);
}

static bool Cmd_SetCombatStyleBlockSkillModBase_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_blockSkillModBase);
}

static bool Cmd_SetCombatStyleBlockUnderAttackMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_blockUnderAttackMult);
}

static bool Cmd_SetCombatStyleBlockNotUnderAttackMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_blockNotUnderAttackMult);
}

static bool Cmd_SetCombatStyleAttackSkillModMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_attackSkillModMult);
}

static bool Cmd_SetCombatStyleAttackSkillModBase_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_attackSkillModBase);
}

static bool Cmd_SetCombatStyleAttackUnderAttackMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_attackUnderAttackMult);
}

static bool Cmd_SetCombatStyleAttackNotUnderAttackMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_attackNotUnderAttackMult);
}

static bool Cmd_SetCombatStyleAttackDuringBlockMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_attackDuringBlockMult);
}

static bool Cmd_SetCombatStylePowerAttackFatigueModBase_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_powerAttackFatigueModBase);
}

static bool Cmd_SetCombatStylePowerAttackFatigueModMult_Execute(COMMAND_ARGS)
{
	return SetCombatStyleFloatValue_Execute(PASS_COMMAND_ARGS, kCombatStyle_powerAttackFatigueModMult);
}

// xOBSE's style flag names; the values are the game's CombatStyleFlags
enum {
	kFlag_IgnoreAlliesInArea	= TESCombatStyle::IGNORE_ALLIES_IN_AREA,
	kFlag_WillYield				= TESCombatStyle::YIELD_ENABLED,
	kFlag_RejectsYields			= TESCombatStyle::REJECT_YIELD,
	kFlag_FleeingDisabled		= TESCombatStyle::FLEE_DISABLED,
	kFlag_PrefersRanged			= TESCombatStyle::PREFER_RANGED,
	kFlag_MeleeAlertOK			= TESCombatStyle::MELEE_ALERT_ALLOWED,
};

static bool GetSetCombatStyleFlag(COMMAND_ARGS, UInt8 flag, bool bSet)
{
	TESCombatStyle* style = NULL;
	UInt32 newVal = 1;
	result = 0;

	bool bExtracted = false;
	if (bSet)
		bExtracted = ExtractArgs(PASS_EXTRACT_ARGS, &newVal, &style);
	else
		bExtracted = ExtractArgs(PASS_EXTRACT_ARGS, &style);

	if (bExtracted && style)
	{
		if (bSet)
		{
			if (newVal)
				style->GetData()->cFlags |= flag;
			else
				style->GetData()->cFlags &= ~flag;
		}
		else
			result = (style->GetData()->cFlags & flag) ? 1 : 0;
	}

	return true;
}

#define DEFINE_CS_FLAG_FUNC(x) \
	static bool Cmd_GetCombatStyle ## x ## _Execute(COMMAND_ARGS) \
{ \
	return GetSetCombatStyleFlag(PASS_COMMAND_ARGS, kFlag_ ## x, false); \
} \
	static bool Cmd_SetCombatStyle ## x ## _Execute(COMMAND_ARGS) \
{ \
	return GetSetCombatStyleFlag(PASS_COMMAND_ARGS, kFlag_ ## x, true); \
}

DEFINE_CS_FLAG_FUNC(IgnoreAlliesInArea)
DEFINE_CS_FLAG_FUNC(WillYield)
DEFINE_CS_FLAG_FUNC(RejectsYields)
DEFINE_CS_FLAG_FUNC(FleeingDisabled)
DEFINE_CS_FLAG_FUNC(PrefersRanged)
DEFINE_CS_FLAG_FUNC(MeleeAlertOK)


#ifdef DEBUG 
bool Cmd_DumpCombatStyle_Execute(COMMAND_ARGS)
{
	result = 1;

	TESForm* style1 = NULL;
	style1 = LookupFormByID(0x00067196);
	TESForm* style2 = NULL;
	style2 = LookupFormByID(0x00041056);

	if ( style1 )
	    DumpClass(style1, 0x98 / 4);                    // sizeof(TESCombatStyle) is 0x98 bytes
	if ( style2 )
	    DumpClass(style2, 0x98 / 4);
    return true;
}
#endif

#endif

CommandInfo kCommandInfo_GetCombatStyle = 
{
	"GetCombatStyle",
	"",
	0,
	"returns the Combat Style of the actor",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetCombatStyle_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleDodgeChance = 
{
	"GetCombatStyleDodgeChance",
	"",
	0,
	"returns the combat style's Dodge Chance",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleDodgeChance_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleDodgeLRChance = 
{
	"GetCombatStyleDodgeLRChance",
	"",
	0,
	"returns the combat style's Left/Right Dodge Chance",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleDodgeLRChance_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleDodgeLRTimerMin = 
{
	"GetCombatStyleDodgeLRTimerMin",
	"",
	0,
	"returns the combat style's Left/Right Dodge Timer Minimum",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleDodgeLRTimerMin_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleDodgeLRTimerMax = 
{
	"GetCombatStyleDodgeLRTimerMax",
	"",
	0,
	"returns the combat style's Left/Right Dodge Timer Maximum",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleDodgeLRTimerMax_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleDodgeFWTimerMin = 
{
	"GetCombatStyleDodgeFWTimerMin",
	"",
	0,
	"returns the combat style's Forward Dodge Timer Minimum",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleDodgeFWTimerMin_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleDodgeFWTimerMax = 
{
	"GetCombatStyleDodgeFWTimerMax",
	"",
	0,
	"returns the combat style's Forward Dodge Timer Maximum",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleDodgeFWTimerMax_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleDodgeBackTimerMin = 
{
	"GetCombatStyleDodgeBackTimerMin",
	"",
	0,
	"returns the combat style's Backward Dodge Timer Minimum",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleDodgeBackTimerMin_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleDodgeBackTimerMax = 
{
	"GetCombatStyleDodgeBackTimerMax",
	"",
	0,
	"returns the combat style's Backward Dodge Timer Maximum",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleDodgeBackTimerMax_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleIdleTimerMin = 
{
	"GetCombatStyleIdleTimerMin",
	"",
	0,
	"returns the combat style's Minimum Idle Timer",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleIdleTimerMin_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleIdleTimerMax = 
{
	"GetCombatStyleIdleTimerMax",
	"",
	0,
	"returns the combat style's Maximum Idle Timer",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleIdleTimerMax_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleBlockChance = 
{
	"GetCombatStyleBlockChance",
	"",
	0,
	"returns the combat style's Block Chance",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleBlockChance_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleAttackChance = 
{
	"GetCombatStyleAttackChance",
	"",
	0,
	"returns the combat style's Attack Chance",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleAttackChance_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleStaggerBonusToAttack = 
{
	"GetCombatStyleStaggerBonusToAttack",
	"",
	0,
	"returns the combat style's Stagger/Recoil Bonus to Attack",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleStaggerBonusToAttack_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleKOBonusToAttack = 
{
	"GetCombatStyleKOBonusToAttack",
	"",
	0,
	"returns the combat style's Unconscious Bonus to Attack",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleKOBonusToAttack_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleH2HBonusToAttack = 
{
	"GetCombatStyleH2HBonusToAttack",
	"",
	0,
	"returns the combat style's Hand-to-Hand Bonus to Attack",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleH2HBonusToAttack_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStylePowerAttackChance = 
{
	"GetCombatStylePowerAttackChance",
	"",
	0,
	"returns the combat style's Power Attack Chance",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStylePowerAttackChance_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleStaggerBonusToPowerAttack = 
{
	"GetCombatStyleStaggerBonusToPowerAttack",
	"",
	0,
	"returns the combat style's Stagger/Recoil Bonus to Power Attack",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleStaggerBonusToPowerAttack_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleKOBonusToPowerAttack = 
{
	"GetCombatStyleKOBonusToPowerAttack",
	"",
	0,
	"returns the combat style's Unconscious Bonus to Power Attack",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleKOBonusToPowerAttack_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};
/*
CommandInfo kCommandInfo_GetCombatStyleAttackChoiceChances = 
{
	"GetCombatStyleAttackChoiceChances",
	"",
	0,
	"returns the combat style's ",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleAttackChoiceChances_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};
*/
CommandInfo kCommandInfo_GetCombatStyleHoldTimerMin = 
{
	"GetCombatStyleHoldTimerMin",
	"",
	0,
	"returns the combat style's Hold Timer Minimum",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleHoldTimerMin_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleHoldTimerMax = 
{
	"GetCombatStyleHoldTimerMax",
	"",
	0,
	"returns the combat style's Hold Timer Maximum",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleHoldTimerMax_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleAcrobaticsDodgeChance = 
{
	"GetCombatStyleAcrobaticsDodgeChance",
	"",
	0,
	"returns the combat style's Acrobatic Dodge Chance",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleAcrobaticsDodgeChance_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleRangeOptimalMult = 
{
	"GetCombatStyleRangeOptimalMult",
	"",
	0,
	"returns the combat style's Optimal Range Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleRangeOptimalMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleRangeMaxMult = 
{
	"GetCombatStyleRangeMaxMult",
	"",
	0,
	"returns the combat style's Maximum Range Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleRangeMaxMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleSwitchDistMelee = 
{
	"GetCombatStyleSwitchDistMelee",
	"",
	0,
	"returns the combat style's Melee Switch Distance",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleSwitchDistMelee_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleSwitchDistRanged = 
{
	"GetCombatStyleSwitchDistRanged",
	"",
	0,
	"returns the combat style's Ranged Switch Distance",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleSwitchDistRanged_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleBuffStandoffDist = 
{
	"GetCombatStyleBuffStandoffDist",
	"",
	0,
	"returns the combat style's Buff Standoff Distance",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleBuffStandoffDist_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleRangedStandoffDist = 
{
	"GetCombatStyleRangedStandoffDist",
	"",
	0,
	"returns the combat style's Ranged Standoff Distance",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleRangedStandoffDist_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleGroupStandoffDist = 
{
	"GetCombatStyleGroupStandoffDist",
	"",
	0,
	"returns the combat style's Group Standoff Distance",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleGroupStandoffDist_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleRushAttackChance = 
{
	"GetCombatStyleRushAttackChance",
	"",
	0,
	"returns the combat style's Chance to Rush Attack",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleRushAttackChance_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleRushAttackDistMult = 
{
	"GetCombatStyleRushAttackDistMult",
	"",
	0,
	"returns the combat style's Rush Attack Distance Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleRushAttackDistMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleDodgeFatigueModMult = 
{
	"GetCombatStyleDodgeFatigueModMult",
	"",
	0,
	"returns the combat style's Dodge Fatigue Mod Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleDodgeFatigueModMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleDodgeFatigueModBase = 
{
	"GetCombatStyleDodgeFatigueModBase",
	"",
	0,
	"returns the combat style's Dodge Fatigue Mod Base",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleDodgeFatigueModBase_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleEncumberedSpeedModBase = 
{
	"GetCombatStyleEncumberedSpeedModBase",
	"",
	0,
	"returns the combat style's Encumbered Speed Mod Base",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleEncumberedSpeedModBase_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleEncumberedSpeedModMult = 
{
	"GetCombatStyleEncumberedSpeedModMult",
	"",
	0,
	"returns the combat style's Encumbered Speed Mod Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleEncumberedSpeedModMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleDodgeUnderAttackMult = 
{
	"GetCombatStyleDodgeUnderAttackMult",
	"",
	0,
	"returns the combat style's Dodge while Under Attack Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleDodgeUnderAttackMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleDodgeNotUnderAttackMult = 
{
	"GetCombatStyleDodgeNotUnderAttackMult",
	"",
	0,
	"returns the combat style's Dodge while Not Attacked Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleDodgeNotUnderAttackMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleDodgeBackUnderAttackMult = 
{
	"GetCombatStyleDodgeBackUnderAttackMult",
	"",
	0,
	"returns the combat style's Dodge Backward while Under Attack Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleDodgeBackUnderAttackMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleDodgeBackNotUnderAttackMult = 
{
	"GetCombatStyleDodgeBackNotUnderAttackMult",
	"",
	0,
	"returns the combat style's Dodge Backward while Not Attacked Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleDodgeBackNotUnderAttackMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleDodgeFWAttackingMult = 
{
	"GetCombatStyleDodgeFWAttackingMult",
	"",
	0,
	"returns the combat style's Dodge Forward while Attacking Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleDodgeFWAttackingMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleDodgeFWNotAttackingMult = 
{
	"GetCombatStyleDodgeFWNotAttackingMult",
	"",
	0,
	"returns the combat style's Dodge Forward while Not Attacking Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleDodgeFWNotAttackingMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleBlockSkillModMult = 
{
	"GetCombatStyleBlockSkillModMult",
	"",
	0,
	"returns the combat style's Block Skill Mod Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleBlockSkillModMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleBlockSkillModBase = 
{
	"GetCombatStyleBlockSkillModBase",
	"",
	0,
	"returns the combat style's Block Skill Mod Base",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleBlockSkillModBase_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleBlockUnderAttackMult = 
{
	"GetCombatStyleBlockUnderAttackMult",
	"",
	0,
	"returns the combat style's Block while Under Attack Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleBlockUnderAttackMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleBlockNotUnderAttackMult = 
{
	"GetCombatStyleBlockNotUnderAttackMult",
	"",
	0,
	"returns the combat style's Block while Not Attacked Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleBlockNotUnderAttackMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleAttackSkillModMult = 
{
	"GetCombatStyleAttackSkillModMult",
	"",
	0,
	"returns the combat style's Attack Skill Mod Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleAttackSkillModMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleAttackSkillModBase = 
{
	"GetCombatStyleAttackSkillModBase",
	"",
	0,
	"returns the combat style's Attack Skill Mod Base",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleAttackSkillModBase_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleAttackUnderAttackMult = 
{
	"GetCombatStyleAttackUnderAttackMult",
	"",
	0,
	"returns the combat style's Attack while Under Attack Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleAttackUnderAttackMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleAttackNotUnderAttackMult = 
{
	"GetCombatStyleAttackNotUnderAttackMult",
	"",
	0,
	"returns the combat style's Attack while Not Attacked Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleAttackNotUnderAttackMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStyleAttackDuringBlockMult = 
{
	"GetCombatStyleAttackDuringBlockMult",
	"",
	0,
	"returns the combat style's Attack During Block Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStyleAttackDuringBlockMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStylePowerAttackFatigueModBase = 
{
	"GetCombatStylePowerAttackFatigueModBase",
	"",
	0,
	"returns the combat style's Power Attack Fatigue Mod Base",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStylePowerAttackFatigueModBase_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCombatStylePowerAttackFatigueModMult = 
{
	"GetCombatStylePowerAttackFatigueModMult",
	"",
	0,
	"returns the combat style's Power Attack Fatigue Mod Mult",
	0,
	1,
	kParams_OneCombatStyle,
	HANDLER(Cmd_GetCombatStylePowerAttackFatigueModMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_OneInt_OneCombatStyle[2] = 
{
	{	"int",			kParamType_Integer,		0	},
	{	"combat style",	kParamType_CombatStyle,	0	},
};

static ParamInfo kParams_OneFloat_OneCombatStyle[2] = 
{
	{	"float",		kParamType_Float,		0	},
	{	"combat style",	kParamType_CombatStyle,	0	},
};

CommandInfo kCommandInfo_SetCombatStyleDodgeChance = 
{
	"SetCombatStyleDodgeChance",
	"",
	0,
	"sets the combat style's Dodge Chance",
	0,
	2,
	kParams_OneInt_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleDodgeChance_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleDodgeLRChance = 
{
	"SetCombatStyleDodgeLRChance",
	"",
	0,
	"sets the combat style's Left/Right Dodge Chance",
	0,
	2,
	kParams_OneInt_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleDodgeLRChance_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleDodgeLRTimerMin = 
{
	"SetCombatStyleDodgeLRTimerMin",
	"",
	0,
	"sets the combat style's Left/Right Dodge Timer Minimum",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleDodgeLRTimerMin_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleDodgeLRTimerMax = 
{
	"SetCombatStyleDodgeLRTimerMax",
	"",
	0,
	"sets the combat style's Left/Right Dodge Timer Maximum",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleDodgeLRTimerMax_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleDodgeFWTimerMin = 
{
	"SetCombatStyleDodgeFWTimerMin",
	"",
	0,
	"sets the combat style's Forward Dodge Timer Minimum",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleDodgeFWTimerMin_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleDodgeFWTimerMax = 
{
	"SetCombatStyleDodgeFWTimerMax",
	"",
	0,
	"sets the combat style's Forward Dodge Timer Maximum",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleDodgeFWTimerMax_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleDodgeBackTimerMin = 
{
	"SetCombatStyleDodgeBackTimerMin",
	"",
	0,
	"sets the combat style's Backward Dodge Timer Minimum",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleDodgeBackTimerMin_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleDodgeBackTimerMax = 
{
	"SetCombatStyleDodgeBackTimerMax",
	"",
	0,
	"sets the combat style's Backward Dodge Timer Maximum",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleDodgeBackTimerMax_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleIdleTimerMin = 
{
	"SetCombatStyleIdleTimerMin",
	"",
	0,
	"sets the combat style's Minimum Idle Timer",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleIdleTimerMin_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleIdleTimerMax = 
{
	"SetCombatStyleIdleTimerMax",
	"",
	0,
	"sets the combat style's Maximum Idle Timer",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleIdleTimerMax_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleBlockChance = 
{
	"SetCombatStyleBlockChance",
	"",
	0,
	"sets the combat style's Block Chance",
	0,
	2,
	kParams_OneInt_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleBlockChance_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleAttackChance = 
{
	"SetCombatStyleAttackChance",
	"",
	0,
	"sets the combat style's Attack Chance",
	0,
	2,
	kParams_OneInt_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleAttackChance_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleStaggerBonusToAttack = 
{
	"SetCombatStyleStaggerBonusToAttack",
	"",
	0,
	"sets the combat style's Stagger/Recoil Bonus to Attack",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleStaggerBonusToAttack_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleKOBonusToAttack = 
{
	"SetCombatStyleKOBonusToAttack",
	"",
	0,
	"sets the combat style's Unconscious Bonus to Attack",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleKOBonusToAttack_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleH2HBonusToAttack = 
{
	"SetCombatStyleH2HBonusToAttack",
	"",
	0,
	"sets the combat style's Hand-to-Hand Bonus to Attack",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleH2HBonusToAttack_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStylePowerAttackChance = 
{
	"SetCombatStylePowerAttackChance",
	"",
	0,
	"sets the combat style's Power Attack Chance",
	0,
	2,
	kParams_OneInt_OneCombatStyle,
	HANDLER(Cmd_SetCombatStylePowerAttackChance_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleStaggerBonusToPowerAttack = 
{
	"SetCombatStyleStaggerBonusToPowerAttack",
	"",
	0,
	"sets the combat style's Stagger/Recoil Bonus to Power Attack",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleStaggerBonusToPowerAttack_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleKOBonusToPowerAttack = 
{
	"SetCombatStyleKOBonusToPowerAttack",
	"",
	0,
	"sets the combat style's Unconscious Bonus to Power Attack",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleKOBonusToPowerAttack_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};
/*
CommandInfo kCommandInfo_SetCombatStyleAttackChoiceChances = 
{
	"SetCombatStyleAttackChoiceChances",
	"",
	0,
	"sets the combat style's ",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleAttackChoiceChances_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};
*/
CommandInfo kCommandInfo_SetCombatStyleHoldTimerMin = 
{
	"SetCombatStyleHoldTimerMin",
	"",
	0,
	"sets the combat style's Hold Timer Minimum",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleHoldTimerMin_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleHoldTimerMax = 
{
	"SetCombatStyleHoldTimerMax",
	"",
	0,
	"sets the combat style's Hold Timer Maximum",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleHoldTimerMax_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleAcrobaticsDodgeChance = 
{
	"SetCombatStyleAcrobaticsDodgeChance",
	"",
	0,
	"sets the combat style's Acrobatic Dodge Chance",
	0,
	2,
	kParams_OneInt_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleAcrobaticsDodgeChance_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleRangeOptimalMult = 
{
	"SetCombatStyleRangeOptimalMult",
	"",
	0,
	"sets the combat style's Optimal Range Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleRangeOptimalMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleRangeMaxMult = 
{
	"SetCombatStyleRangeMaxMult",
	"",
	0,
	"sets the combat style's Maximum Range Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleRangeMaxMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleSwitchDistMelee = 
{
	"SetCombatStyleSwitchDistMelee",
	"",
	0,
	"sets the combat style's Melee Switch Distance",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleSwitchDistMelee_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleSwitchDistRanged = 
{
	"SetCombatStyleSwitchDistRanged",
	"",
	0,
	"sets the combat style's Ranged Switch Distance",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleSwitchDistRanged_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleBuffStandoffDist = 
{
	"SetCombatStyleBuffStandoffDist",
	"",
	0,
	"sets the combat style's Buff Standoff Distance",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleBuffStandoffDist_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleRangedStandoffDist = 
{
	"SetCombatStyleRangedStandoffDist",
	"",
	0,
	"sets the combat style's Ranged Standoff Distance",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleRangedStandoffDist_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleGroupStandoffDist = 
{
	"SetCombatStyleGroupStandoffDist",
	"",
	0,
	"sets the combat style's Group Standoff Distance",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleGroupStandoffDist_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleRushAttackChance = 
{
	"SetCombatStyleRushAttackChance",
	"",
	0,
	"sets the combat style's Chance to Rush Attack",
	0,
	2,
	kParams_OneInt_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleRushAttackChance_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleRushAttackDistMult = 
{
	"SetCombatStyleRushAttackDistMult",
	"",
	0,
	"sets the combat style's Rush Attack Distance Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleRushAttackDistMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleDodgeFatigueModMult = 
{
	"SetCombatStyleDodgeFatigueModMult",
	"",
	0,
	"sets the combat style's Dodge Fatigue Mod Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleDodgeFatigueModMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleDodgeFatigueModBase = 
{
	"SetCombatStyleDodgeFatigueModBase",
	"",
	0,
	"sets the combat style's Dodge Fatigue Mod Base",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleDodgeFatigueModBase_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleEncumberedSpeedModBase = 
{
	"SetCombatStyleEncumberedSpeedModBase",
	"",
	0,
	"sets the combat style's Encumbered Speed Mod Base",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleEncumberedSpeedModBase_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleEncumberedSpeedModMult = 
{
	"SetCombatStyleEncumberedSpeedModMult",
	"",
	0,
	"sets the combat style's Encumbered Speed Mod Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleEncumberedSpeedModMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleDodgeUnderAttackMult = 
{
	"SetCombatStyleDodgeUnderAttackMult",
	"",
	0,
	"sets the combat style's Dodge while Under Attack Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleDodgeUnderAttackMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleDodgeNotUnderAttackMult = 
{
	"SetCombatStyleDodgeNotUnderAttackMult",
	"",
	0,
	"sets the combat style's Dodge while Not Attacked Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleDodgeNotUnderAttackMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleDodgeBackUnderAttackMult = 
{
	"SetCombatStyleDodgeBackUnderAttackMult",
	"",
	0,
	"sets the combat style's Dodge Backward while Under Attack Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleDodgeBackUnderAttackMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleDodgeBackNotUnderAttackMult = 
{
	"SetCombatStyleDodgeBackNotUnderAttackMult",
	"",
	0,
	"sets the combat style's Dodge Backward while Not Attacked Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleDodgeBackNotUnderAttackMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleDodgeFWAttackingMult = 
{
	"SetCombatStyleDodgeFWAttackingMult",
	"",
	0,
	"sets the combat style's Dodge Forward while Attacking Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleDodgeFWAttackingMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleDodgeFWNotAttackingMult = 
{
	"SetCombatStyleDodgeFWNotAttackingMult",
	"",
	0,
	"sets the combat style's Dodge Forward while Not Attacking Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleDodgeFWNotAttackingMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleBlockSkillModMult = 
{
	"SetCombatStyleBlockSkillModMult",
	"",
	0,
	"sets the combat style's Block Skill Mod Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleBlockSkillModMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleBlockSkillModBase = 
{
	"SetCombatStyleBlockSkillModBase",
	"",
	0,
	"sets the combat style's Block Skill Mod Base",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleBlockSkillModBase_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleBlockUnderAttackMult = 
{
	"SetCombatStyleBlockUnderAttackMult",
	"",
	0,
	"sets the combat style's Block while Under Attack Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleBlockUnderAttackMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleBlockNotUnderAttackMult = 
{
	"SetCombatStyleBlockNotUnderAttackMult",
	"",
	0,
	"sets the combat style's Block while Not Attacked Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleBlockNotUnderAttackMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleAttackSkillModMult = 
{
	"SetCombatStyleAttackSkillModMult",
	"",
	0,
	"sets the combat style's Attack Skill Mod Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleAttackSkillModMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleAttackSkillModBase = 
{
	"SetCombatStyleAttackSkillModBase",
	"",
	0,
	"sets the combat style's Attack Skill Mod Base",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleAttackSkillModBase_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleAttackUnderAttackMult = 
{
	"SetCombatStyleAttackUnderAttackMult",
	"",
	0,
	"sets the combat style's Attack while Under Attack Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleAttackUnderAttackMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleAttackNotUnderAttackMult = 
{
	"SetCombatStyleAttackNotUnderAttackMult",
	"",
	0,
	"sets the combat style's Attack while Not Attacked Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleAttackNotUnderAttackMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStyleAttackDuringBlockMult = 
{
	"SetCombatStyleAttackDuringBlockMult",
	"",
	0,
	"sets the combat style's Attack During Block Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStyleAttackDuringBlockMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStylePowerAttackFatigueModBase = 
{
	"SetCombatStylePowerAttackFatigueModBase",
	"",
	0,
	"sets the combat style's Power Attack Fatigue Mod Base",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStylePowerAttackFatigueModBase_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCombatStylePowerAttackFatigueModMult = 
{
	"SetCombatStylePowerAttackFatigueModMult",
	"",
	0,
	"sets the combat style's Power Attack Fatigue Mod Mult",
	0,
	2,
	kParams_OneFloat_OneCombatStyle,
	HANDLER(Cmd_SetCombatStylePowerAttackFatigueModMult_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_OneCombatStyle_OneInt[2] =
{
	{	"combat style",	kParamType_CombatStyle,	0	},
	{	"int",			kParamType_Integer,		0	},
};


DEFINE_COMMAND(GetCombatStyleIgnoreAlliesInArea, gets a combat style flag, 0, 1, kParams_OneCombatStyle);
DEFINE_COMMAND(GetCombatStyleWillYield, gets a combat style flag, 0, 1, kParams_OneCombatStyle);
DEFINE_COMMAND(GetCombatStyleRejectsYields, gets a combat style flag, 0, 1, kParams_OneCombatStyle);
DEFINE_COMMAND(GetCombatStyleFleeingDisabled, gets a combat style flag, 0, 1, kParams_OneCombatStyle);
DEFINE_COMMAND(GetCombatStylePrefersRanged, gets a combat style flag, 0, 1, kParams_OneCombatStyle);
DEFINE_COMMAND(GetCombatStyleMeleeAlertOK, gets a combat style flag, 0, 1, kParams_OneCombatStyle);

DEFINE_COMMAND(SetCombatStyleIgnoreAlliesInArea, sets a combat style flag, 0, 2, kParams_OneInt_OneCombatStyle);
DEFINE_COMMAND(SetCombatStyleWillYield, sets a combat style flag, 0, 2, kParams_OneInt_OneCombatStyle);
DEFINE_COMMAND(SetCombatStyleRejectsYields, sets a combat style flag, 0, 2, kParams_OneInt_OneCombatStyle);
DEFINE_COMMAND(SetCombatStyleFleeingDisabled, sets a combat style flag, 0, 2, kParams_OneInt_OneCombatStyle);
DEFINE_COMMAND(SetCombatStylePrefersRanged, sets a combat style flag, 0, 2, kParams_OneInt_OneCombatStyle);
DEFINE_COMMAND(SetCombatStyleMeleeAlertOK, sets a combat style flag, 0, 2, kParams_OneInt_OneCombatStyle);