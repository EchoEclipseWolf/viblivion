#include "OBSE/obse_prefix.h"
#include "OBSE/Commands_ActiveEffect.h"

#include "OBSE/Utilities.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Script.h"
#include "OBSE/ScriptUtils.h"

#if OBLIVION
#include "OBSE/GameObjects.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameForms.h"
#include "OBSE/GameActorValues.h"
#include "OBSE/ArrayVar.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/AssociatedItemEffect.h"
#include "Oblivion/Magic/SummonCreatureEffect.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Oblivion/Magic/ScriptEffect.h"
#include "Oblivion/Magic/TelekinesisEffect.h"
#include "OBSE/Access.h"

// OBSE's MagicItem::EType and SpellItem types
enum {
	kMIType_None = 0,
	kMIType_Spell,
	kMIType_Enchantment,
	kMIType_Alchemy,
	kMIType_Ingredient,
};

enum {
	kSpellType_Spell = 0,
	kSpellType_Disease,
	kSpellType_Power,
	kSpellType_LesserPower,
	kSpellType_Ability,
	kSpellType_All,
};

static UInt32 MagicItemTypeOf(MagicItem* magicItem)
{
	if (dynamic_cast<SpellItem*>(magicItem))
		return kMIType_Spell;
	if (dynamic_cast<EnchantmentItem*>(magicItem))
		return kMIType_Enchantment;
	if (dynamic_cast<AlchemyItem*>(magicItem))
		return kMIType_Alchemy;
	if (dynamic_cast<IngredientItem*>(magicItem))
		return kMIType_Ingredient;
	return kMIType_None;
}

static UInt32 SpellTypeOf(SpellItem* spell) { return (UInt32)PRIV(spell, SpellItem_data).iSpellType; }
static UInt32 EffectCodeOf(EffectItem* e) { return e ? (UInt32)e->GetEffectID() : 0; }

static UInt32 FormIDOf(TESForm* form) { return form ? form->GetFormID() : 0; }

// OBSE ActiveEffectVisitor over MagicTarget::GetEffectList(): the walk stops at the first empty node
typedef BSSimpleList<ActiveEffect*> AENode;

static AENode* EffectListOf(TESObjectREFR* refr)
{
	MagicTarget* target = refr ? refr->GetMagicTarget() : NULL;
	return target ? target->GetActiveEffectList() : NULL;
}

static UInt32 AECount(AENode* node)
{
	UInt32 count = 0;
	for (; node && node->m_item; node = node->m_pkNext)
		count++;
	return count;
}

static ActiveEffect* NthAE(AENode* node, UInt32 n)
{
	UInt32 count = 0;
	while (node && count < n && node->m_item) {
		++count;
		node = node->m_pkNext;
	}
	return (count == n && node) ? node->m_item : NULL;
}

template <class Op>
static void VisitAEs(AENode* node, Op& op)
{
	for (; node && node->m_item; node = node->m_pkNext)
		if (!op.Accept(node->m_item))
			break;
}

// testing stuff
static bool Cmd_DumpAE_Execute(COMMAND_ARGS)
{
	for (AENode* node = EffectListOf(thisObj); node && node->m_item; node = node->m_pkNext)
	{
		_MESSAGE("***************");
		DumpClass(node->m_item, sizeof(SummonCreatureEffect)/4);
	}
	return true;
}

enum {
	kAE_EffectCode = 0,
	kAE_Duration,
	kAE_TimeElapsed,
	kAE_MagicItem,
	kAE_Caster,
	kAE_Data,
	kAE_Magnitude,
	kAE_MagicItemIndex,
	kAE_Object,
	kAE_SummonRef,
	kAE_BoundItem,
	kAE_Applied,
	kAE_ActorValue
};

static bool IsBoundItemEffect(ActiveEffect* ae)
{
	// OBSE: effect code starting with "BA" or "BW"
	if (!ae->GetEffectItem() || !ae->GetEffectSetting())
		return false;
	UInt32 code = EffectCodeOf(ae->GetEffectItem()) & 0xFFFF;
	return code == MACRO_SWAP32('BA\0\0') || code == MACRO_SWAP32('BW\0\0');
}

static bool GetActiveEffectInfo(ActiveEffect* ae, UInt32 whichVal, double& result)
{
	result = 0;
	UInt32* refResult = (UInt32*)&result;

	if (!ae) return true;

	switch(whichVal) {
		case kAE_Object:
			*refResult = FormIDOf(ae->GetEnchantmentSource());
			break;
		case kAE_EffectCode:
			result = (SInt32)EffectCodeOf(ae->GetEffectItem());
			break;
		case kAE_Duration:
			result = ae->GetDuration();
			break;
		case kAE_TimeElapsed:
			result = ae->GetElapsedTime();
			break;
		case kAE_MagicItem:
			{
				TESForm* form = ae->GetSpell() ? dynamic_cast<TESForm*>(ae->GetSpell()) : NULL;
				*refResult = FormIDOf(form);
				break;
			}
		case kAE_Caster:
			{
				TESObjectREFR* caster = ae->GetCaster() ? dynamic_cast<TESObjectREFR*>(ae->GetCaster()) : NULL;
				*refResult = FormIDOf(caster);
				break;
			}
		case kAE_Data:
			{
				// OBSE read the form at 0x34 (the hit effect list); the script is what it meant for script effects
				AssociatedItemEffect* assEff = dynamic_cast<AssociatedItemEffect*>(ae);
				ScriptEffect* scriptEff = dynamic_cast<ScriptEffect*>(ae);
				if (assEff && assEff->GetAssociatedItem())
					*refResult = assEff->GetAssociatedItem()->GetFormID();
				else if (scriptEff)
					*refResult = FormIDOf((TESForm*)PRIV(scriptEff, ScriptEffect_pScript));
				break;
			}
		case kAE_BoundItem:
			{
				AssociatedItemEffect* assEff = dynamic_cast<AssociatedItemEffect*>(ae);
				if (assEff && assEff->GetAssociatedItem() && IsBoundItemEffect(ae))
					*refResult = assEff->GetAssociatedItem()->GetFormID();
				break;
			}
		case kAE_SummonRef:
			{
				SummonCreatureEffect* sumEff = dynamic_cast<SummonCreatureEffect*>(ae);
				if (sumEff && sumEff->GetSummonedCreature())
					*refResult = sumEff->GetSummonedCreature()->GetFormID();
				break;
			}
		case kAE_Magnitude:
			result = ae->GetMagnitude();
			break;
		case kAE_MagicItemIndex:
			{
				UInt32 index = 0;
				bool bFound = false;
				for (BSSimpleList<EffectItem*>* node = ae->GetSpell(); node && node->m_item; node = node->m_pkNext) {
					if (node->m_item == ae->GetEffectItem()) {
						bFound = true;
						break;
					}
					++index;
				}
				result = bFound ? index : 255;
				break;
			}
		case kAE_Applied:
			result = ae->IsStarted() ? 1.0 : 0.0;
			break;
		case kAE_ActorValue:
			{
				ValueModifierEffect* avEff = dynamic_cast<ValueModifierEffect*>(ae);
				result = avEff ? (UInt32)PRIV(avEff, ValueModifierEffect_eWhichActorValue) : -1.0;
				break;
			}
		default:
			break;
	}
	return true;
}

static bool GetNthActiveEffectInfo_Execute(COMMAND_ARGS, UInt32 whichVal)
{
	result = 0;
	if (!thisObj) return true;
	MagicTarget* magicTarget = thisObj->GetMagicTarget();
	if (!magicTarget) return true;

	UInt32 whichEffect = 0;
	ExtractArgs(PASS_EXTRACT_ARGS, &whichEffect);

	ActiveEffect* ae = NthAE(magicTarget->GetActiveEffectList(), whichEffect);
	if (!ae) return true;

	return GetActiveEffectInfo(ae, whichVal, result);
}

static bool Cmd_GetActiveEffectCount_Execute(COMMAND_ARGS)
{
	result = 0;
	if (!thisObj) return true;
	MagicTarget* magicTarget = thisObj->GetMagicTarget();
	if (!magicTarget) return true;

	result = AECount(magicTarget->GetActiveEffectList());
	return true;
}

static bool Cmd_GetNthActiveEffectCode_Execute(COMMAND_ARGS)
{
	return GetNthActiveEffectInfo_Execute(PASS_COMMAND_ARGS, kAE_EffectCode);
}

static bool Cmd_GetNthActiveEffectDuration_Execute(COMMAND_ARGS)
{
	return GetNthActiveEffectInfo_Execute(PASS_COMMAND_ARGS, kAE_Duration);
}

static bool Cmd_GetNthActiveEffectTimeElapsed_Execute(COMMAND_ARGS)
{
	return GetNthActiveEffectInfo_Execute(PASS_COMMAND_ARGS, kAE_TimeElapsed);
}

static bool Cmd_GetNthActiveEffectMagicItem_Execute(COMMAND_ARGS)
{
	return GetNthActiveEffectInfo_Execute(PASS_COMMAND_ARGS, kAE_MagicItem);
}

static bool Cmd_GetNthActiveEffectCaster_Execute(COMMAND_ARGS)
{
	return GetNthActiveEffectInfo_Execute(PASS_COMMAND_ARGS, kAE_Caster);
}

static bool Cmd_GetNthActiveEffectData_Execute(COMMAND_ARGS)
{
	return GetNthActiveEffectInfo_Execute(PASS_COMMAND_ARGS, kAE_Data);
}

static bool Cmd_GetNthActiveEffectBoundItem_Execute(COMMAND_ARGS)
{
	return GetNthActiveEffectInfo_Execute(PASS_COMMAND_ARGS, kAE_BoundItem);
}

static bool Cmd_GetNthActiveEffectSummonRef_Execute(COMMAND_ARGS)
{
	return GetNthActiveEffectInfo_Execute(PASS_COMMAND_ARGS, kAE_SummonRef);
}

static bool Cmd_GetNthActiveEffectMagnitude_Execute(COMMAND_ARGS)
{
	return GetNthActiveEffectInfo_Execute(PASS_COMMAND_ARGS, kAE_Magnitude);
}

static bool Cmd_GetNthActiveEffectMagicItemIndex_Execute(COMMAND_ARGS)
{
	return GetNthActiveEffectInfo_Execute(PASS_COMMAND_ARGS, kAE_MagicItemIndex);
}

static bool Cmd_IsNthActiveEffectApplied_Execute(COMMAND_ARGS)
{
	return GetNthActiveEffectInfo_Execute(PASS_COMMAND_ARGS, kAE_Applied);
}

const bool bForModT = true;
const bool bForModF = false;

static bool ChangeNthActiveEffectValue_Execute(COMMAND_ARGS, UInt32 whichVal, bool bForMod)
{
	result = 0;
	if (!thisObj) return true;
	MagicTarget* magicTarget = thisObj->GetMagicTarget();
	if (!magicTarget) return true;

	float floatVal = 0.0;
	UInt32 whichEffect = 0;
	ExtractArgs(PASS_EXTRACT_ARGS, &floatVal, &whichEffect);

	ActiveEffect* ae = NthAE(magicTarget->GetActiveEffectList(), whichEffect);
	if (!ae) return true;

	if (whichVal == kAE_Magnitude)
		ae->SetMagnitude(bForMod ? ae->GetMagnitude() + floatVal : floatVal);
	return true;
}

static bool Cmd_SetNthActiveEffectMagnitude_Execute(COMMAND_ARGS)
{
	return ChangeNthActiveEffectValue_Execute(PASS_COMMAND_ARGS, kAE_Magnitude, bForModF);
}

static bool Cmd_ModNthActiveEffectMagnitude_Execute(COMMAND_ARGS)
{
	return ChangeNthActiveEffectValue_Execute(PASS_COMMAND_ARGS, kAE_Magnitude, bForModT);
}

class AEMagnitudeCounter
{
	UInt32 m_effectCode;
	UInt32 m_actorVal;
	float m_magnitude;
	UInt8 m_majorType;
	UInt8 m_minorType;

	enum EFilter{
		eAllowAll = 0,
		eAllowAllButAbilities = 1,
		eAllowOnly = 2,
	};

	UInt8 m_filter;
	bool m_bAppliedEffectsOnly;

	bool MatchesExactly(MagicItem* magicItem) const {
		switch(m_majorType) {
			case kMIType_Spell:
				{
					SpellItem* spell = magicItem ? dynamic_cast<SpellItem*>(magicItem) : NULL;
					if (!spell) return false;
					if (m_minorType == kSpellType_All) return true;
					return (SpellTypeOf(spell) == m_minorType);
				}
			default:
				return MagicItemTypeOf(magicItem) == m_majorType;
		}
	}

public:
	AEMagnitudeCounter(UInt8 majorType = 0, UInt8 minorType = 0) : m_effectCode(0), m_actorVal(kActorVal_OblivionMax), m_magnitude(0), m_majorType(majorType), m_minorType(minorType), m_bAppliedEffectsOnly(false)
	{
		if (m_majorType == 0) {
			m_filter = (m_minorType == kSpellType_Ability) ? eAllowAllButAbilities : eAllowAll;
		} else {
			m_filter = eAllowOnly;
		}
	}

	void SetEffectCode(UInt32 effectCode) { m_effectCode = effectCode; }
	void SetActorVal(UInt32 actorVal) { m_actorVal = actorVal; }
	void SetIgnoreUnappliedEffects(bool bIgnore) { m_bAppliedEffectsOnly = bIgnore; }

	bool Accept(ActiveEffect* ae) {
		if (ae) {
			EffectItem* effectItem = ae->GetEffectItem();
			if (m_bAppliedEffectsOnly && !ae->IsStarted()) return true;
			if (EffectCodeOf(effectItem) != m_effectCode) return true;
			if (m_actorVal != kActorVal_OblivionMax && (UInt32)effectItem->GetActorValueIndex() != m_actorVal) return true;
			bool bMatches = false;
			MagicItem* magicItem = ae->GetSpell();
			switch(m_filter) {
				case eAllowAll:
					bMatches = true;
					break;
				case eAllowAllButAbilities:
					{
						SpellItem* spell = magicItem ? dynamic_cast<SpellItem*>(magicItem) : NULL;
						bMatches = (spell && SpellTypeOf(spell) == kSpellType_Ability) ? false : true;
						break;
					}
				case eAllowOnly:
					bMatches = MatchesExactly(magicItem);
					break;
			}
			if (bMatches) {
				m_magnitude += ae->GetMagnitude();
			}
		}
		return true;
	}

	float Magnitude() const {
		return m_magnitude;
	}
};

static bool GetTotalActiveEffectMagnitude(MagicTarget* magicTarget, AEMagnitudeCounter& counter, UInt32 effectCode, UInt32 actorVal, double& result)
{
	if (!magicTarget) return true;
	counter.SetEffectCode(effectCode);
	if (actorVal != kActorVal_OblivionMax) {
		counter.SetActorVal(actorVal);
	}
	VisitAEs(magicTarget->GetActiveEffectList(), counter);
	result = counter.Magnitude();
	return true;
}

static bool GetTotalActiveEffectMagnitude_Execute(COMMAND_ARGS, AEMagnitudeCounter& counter)
{
	result = 0;
	if (!thisObj) return true;

	TESForm* magicEffect = NULL;
	UInt32 actorVal = kActorVal_OblivionMax;
	UInt32 bIgnoreUnapplied = 0;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &magicEffect, &actorVal, &bIgnoreUnapplied))
		return true;

	EffectSetting* setting = magicEffect ? dynamic_cast<EffectSetting*>(magicEffect) : NULL;
	if (!setting) return true;

	MagicTarget* magicTarget = thisObj->GetMagicTarget();
	if (!magicTarget) return true;

	if (bIgnoreUnapplied)
		counter.SetIgnoreUnappliedEffects(true);

	return GetTotalActiveEffectMagnitude(magicTarget, counter, setting->GetEffectID(), actorVal, result);
}

static bool Cmd_GetTotalActiveEffectMagnitude_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter;
	return GetTotalActiveEffectMagnitude_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAENonAbilityMagnitude_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(0, kSpellType_Ability);
	return GetTotalActiveEffectMagnitude_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAEAbilityMagnitude_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(kMIType_Spell, kSpellType_Ability);
	return GetTotalActiveEffectMagnitude_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAESpellMagnitude_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(kMIType_Spell, kSpellType_Spell);
	return GetTotalActiveEffectMagnitude_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAEDiseaseMagnitude_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(kMIType_Spell, kSpellType_Disease);
	return GetTotalActiveEffectMagnitude_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAELesserPowerMagnitude_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(kMIType_Spell, kSpellType_LesserPower);
	return GetTotalActiveEffectMagnitude_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAEPowerMagnitude_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(kMIType_Spell, kSpellType_Power);
	return GetTotalActiveEffectMagnitude_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAEAllSpellsMagnitude_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(kMIType_Spell, kSpellType_All);
	return GetTotalActiveEffectMagnitude_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAEEnchantmentMagnitude_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(kMIType_Enchantment);
	return GetTotalActiveEffectMagnitude_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAEAlchemyMagnitude_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(kMIType_Alchemy);
	return GetTotalActiveEffectMagnitude_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAEIngredientMagnitude_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(kMIType_Ingredient);
	return GetTotalActiveEffectMagnitude_Execute(PASS_COMMAND_ARGS, counter);
}

static bool GetTotalActiveEffectMagnitudeC_Execute(COMMAND_ARGS, AEMagnitudeCounter& counter)
{
	result = 0;
	if (!thisObj) return true;

	UInt32 effectCode = 0;
	UInt32 actorVal = kActorVal_OblivionMax;
	UInt32 bIgnoreUnapplied = 0;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &effectCode, &actorVal, &bIgnoreUnapplied))
		return true;

	if (effectCode == 0)
		return true;
	counter.SetIgnoreUnappliedEffects(bIgnoreUnapplied ? true : false);
	MagicTarget* magicTarget = thisObj->GetMagicTarget();
	if (!magicTarget) return true;

	return GetTotalActiveEffectMagnitude(magicTarget, counter, effectCode, actorVal, result);
}

static bool Cmd_GetTotalActiveEffectMagnitudeC_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter;
	return GetTotalActiveEffectMagnitudeC_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAENonAbilityMagnitudeC_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(0, kSpellType_Ability);
	return GetTotalActiveEffectMagnitudeC_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAEAbilityMagnitudeC_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(kMIType_Spell, kSpellType_Ability);
	return GetTotalActiveEffectMagnitudeC_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAESpellMagnitudeC_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(kMIType_Spell, kSpellType_Spell);
	return GetTotalActiveEffectMagnitudeC_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAEDiseaseMagnitudeC_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(kMIType_Spell, kSpellType_Disease);
	return GetTotalActiveEffectMagnitudeC_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAELesserPowerMagnitudeC_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(kMIType_Spell, kSpellType_LesserPower);
	return GetTotalActiveEffectMagnitudeC_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAEPowerMagnitudeC_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(kMIType_Spell, kSpellType_Power);
	return GetTotalActiveEffectMagnitudeC_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAEAllSpellsMagnitudeC_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(kMIType_Spell, kSpellType_All);
	return GetTotalActiveEffectMagnitudeC_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAEEnchantmentMagnitudeC_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(kMIType_Enchantment);
	return GetTotalActiveEffectMagnitudeC_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAEAlchemyMagnitudeC_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(kMIType_Alchemy);
	return GetTotalActiveEffectMagnitudeC_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetTotalAEIngredientMagnitudeC_Execute(COMMAND_ARGS)
{
	AEMagnitudeCounter counter(kMIType_Ingredient);
	return GetTotalActiveEffectMagnitudeC_Execute(PASS_COMMAND_ARGS, counter);
}

static bool Cmd_GetScriptActiveEffectIndex_Execute(COMMAND_ARGS)
{
	// default return value changed from 0 to -1 in OBSE 0019
	// otherwise no means to distinguish 'not found' or general failure from AE index 0
	result = -1.0;

	if (thisObj && eventList) {
		MagicTarget* magicTarget = thisObj->GetMagicTarget();
		if (magicTarget) {
			UInt32 idx = 0;
			for (AENode* node = magicTarget->GetActiveEffectList(); node; node = node->m_pkNext)
			{
				ScriptEffect* effect = node->m_item ? dynamic_cast<ScriptEffect*>(node->m_item) : NULL;
				if (effect && PRIV(effect, ScriptEffect_pEffectLocals) == eventList)
				{
					result = idx;
					break;
				}
				idx++;
			}
		}
	}

	return true;
}

static bool Cmd_DispelNthActiveEffect_Execute(COMMAND_ARGS)
{
	// returns 1 on success, 0 if not dispelled
	// ###TODO: doesn't dispel abilities, some (?) bound item effects. works on summons

	result = 0;
	if (!thisObj)
		return true;

	MagicTarget* magicTarget = thisObj->GetMagicTarget();
	if (!magicTarget)
		return true;

	UInt32 whichEffect = 0;
	ExtractArgs(PASS_EXTRACT_ARGS, &whichEffect);

	ActiveEffect* ae = NthAE(magicTarget->GetActiveEffectList(), whichEffect);
	if (ae)
	{
		ae->Dispel(false);
		result = 1;
	}

	return true;
}

enum eAEDataType
{
	kAEData_EffectCode,
	kAEData_Caster
};

static bool GetActiveEffectArray_Execute(COMMAND_ARGS, eAEDataType type)
{
	UInt32 arrID = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arrID;

	UInt32 idx = 0;
	for (AENode* cur = EffectListOf(thisObj); cur && cur->m_item; cur = cur->m_pkNext)
	{
		ActiveEffect* ae = cur->m_item;
		switch (type)
		{
		case kAEData_EffectCode:
			g_ArrayMap.SetElementNumber(arrID, ArrayKey(idx), EffectCodeOf(ae->GetEffectItem()));
			break;
		case kAEData_Caster:
			{
				TESObjectREFR* caster = ae->GetCaster() ? dynamic_cast<TESObjectREFR*>(ae->GetCaster()) : NULL;
				g_ArrayMap.SetElementFormID(arrID, ArrayKey(idx), FormIDOf(caster));
				break;
			}
		}

		idx++;
	}

	return true;
}

static bool Cmd_GetActiveEffectCodes_Execute(COMMAND_ARGS)
{
	return GetActiveEffectArray_Execute(PASS_COMMAND_ARGS, kAEData_EffectCode);
}

static bool Cmd_GetActiveEffectCasters_Execute(COMMAND_ARGS)
{
	return GetActiveEffectArray_Execute(PASS_COMMAND_ARGS, kAEData_Caster);
}

static bool Cmd_GetTelekinesisRef_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	for (AENode* cur = EffectListOf(pPlayer); cur && cur->m_item; cur = cur->m_pkNext)
	{
		ActiveEffect* ae = cur->m_item;
		if (ae->GetEffectItem() && EffectCodeOf(ae->GetEffectItem()) == MACRO_SWAP32('TELE'))
		{
			TelekinesisEffect* tele = dynamic_cast<TelekinesisEffect*>(ae);
			if (tele && PRIV(tele, TelekinesisEffect_pRef))
				*refResult = PRIV(tele, TelekinesisEffect_pRef)->GetFormID();
			break;
		}
	}

	if (IsConsoleMode())
		Console_Print("GetTelekinesisRef >> %08x", *refResult);

	return true;
}

static bool Cmd_GetNthActiveEffectEnchantObject_Execute(COMMAND_ARGS)
{
	return GetNthActiveEffectInfo_Execute(PASS_COMMAND_ARGS, kAE_Object);
}

static bool Cmd_GetNthActiveEffectActorValue_Execute(COMMAND_ARGS)
{
	return GetNthActiveEffectInfo_Execute(PASS_COMMAND_ARGS, kAE_ActorValue);
}

#endif


CommandInfo kCommandInfo_GetActiveEffectCount =
{
	"GetActiveEffectCount",
	"GetAECount",
	0,
	"returns the number of active effects on the reference",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetActiveEffectCount_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthActiveEffectCode = 
{
	"GetNthActiveEffectCode",
	"GetNthAECode",
	0,
	"returns the effect code of the nth active effect",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetNthActiveEffectCode_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthActiveEffectMagnitude =
{
	"GetNthActiveEffectMagnitude",
	"GetNthAEMagnitude",
	0,
	"returns the magnitude of the nth active effect",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetNthActiveEffectMagnitude_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthActiveEffectDuration =
{
	"GetNthActiveEffectDuration",
	"GetNthAEDuration",
	0,
	"returns the duration of the nth active effect",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetNthActiveEffectDuration_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthActiveEffectTimeElapsed =
{
	"GetNthActiveEffectTimeElapsed",
	"GetNthAETime",
	0,
	"returns the time elapsed of the nth active effect",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetNthActiveEffectTimeElapsed_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthActiveEffectMagicItem =
{
	"GetNthActiveEffectMagicItem",
	"GetNthAEMagicItem",
	0,
	"returns the magic item of the nth active effect",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetNthActiveEffectMagicItem_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthActiveEffectCaster =
{
	"GetNthActiveEffectCaster",
	"GetNthAECaster",
	0,
	"returns the caster of the nth active effect",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetNthActiveEffectCaster_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthActiveEffectData =
{
	"GetNthActiveEffectData",
	"GetNthAEData",
	0,
	"returns the data of the nth active effect",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetNthActiveEffectData_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthActiveEffectBoundItem =
{
	"GetNthActiveEffectBoundItem",
	"GetNthAEBoundItem",
	0,
	"returns the bound item of the nth active effect",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetNthActiveEffectBoundItem_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthActiveEffectSummonRef =
{
	"GetNthActiveEffectSummonRef",
	"GetNthAESummonRef",
	0,
	"returns a reference to the summoned creature associated with the nth active effect",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetNthActiveEffectSummonRef_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthActiveEffectMagicItemIndex =
{
	"GetNthActiveEffectMagicItemIndex",
	"GetNthAEIndex",
	0,
	"returns the index in the MagicItem of the nth active effect",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetNthActiveEffectMagicItemIndex_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_CMD_ALT(IsNthActiveEffectApplied, IsNthAEApplied, returns 1 if the active effect has been applied to the target,
			   1, kParams_OneInt);

static ParamInfo kParams_SetNthAEFloat[2] =
{
	{	"value", kParamType_Float, 0 },
	{	"which", kParamType_Integer, 0 },
};

CommandInfo kCommandInfo_SetNthActiveEffectMagnitude =
{
	"SetNthActiveEffectMagnitude",
	"SetNthAEMagnitude",
	0,
	"sets the magnitude of the Nth active effect",
	1,
	2,
	kParams_SetNthAEFloat,
	HANDLER(Cmd_SetNthActiveEffectMagnitude_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModNthActiveEffectMagnitude =
{
	"ModNthActiveEffectMagnitude",
	"ModNthAEMagnitude",
	0,
	"mods the magnitude of the Nth active effect",
	1,
	2,
	kParams_SetNthAEFloat,
	HANDLER(Cmd_ModNthActiveEffectMagnitude_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_GetTotalAE[3] =
{
	{	"magic effect", kParamType_MagicEffect, 0 },
	{	"actor value", kParamType_ActorValue, 1},
	{	"bIgnoreUnappliedEffects", kParamType_Integer, 1},
};


CommandInfo kCommandInfo_GetTotalActiveEffectMagnitude =
{
	"GetTotalActiveEffectMagnitude",
	"GetTotalAEMagnitude",
	0,
	"returns the magnitude of the all active effect",
	1,
	3,
	kParams_GetTotalAE,
	HANDLER(Cmd_GetTotalActiveEffectMagnitude_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTotalAENonAbilityMagnitude =
{
	"GetTotalAENonAbilityMagnitude",
	"",
	0,
	"returns the magnitude of the all active effects except abilities",
	1,
	3,
	kParams_GetTotalAE,
	HANDLER(Cmd_GetTotalAENonAbilityMagnitude_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTotalAEAbilityMagnitude =
{
	"GetTotalAEAbilityMagnitude",
	"",
	0,
	"returns the magnitude of the all active abilities",
	1,
	3,
	kParams_GetTotalAE,
	HANDLER(Cmd_GetTotalAEAbilityMagnitude_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTotalAESpellMagnitude =
{
	"GetTotalAESpellMagnitude",
	"",
	0,
	"returns the magnitude of the all active spells",
	1,
	3,
	kParams_GetTotalAE,
	HANDLER(Cmd_GetTotalAESpellMagnitude_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTotalAEDiseaseMagnitude =
{
	"GetTotalAEDiseaseMagnitude",
	"",
	0,
	"returns the magnitude of the all active diseases",
	1,
	3,
	kParams_GetTotalAE,
	HANDLER(Cmd_GetTotalAEDiseaseMagnitude_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTotalAELesserPowerMagnitude =
{
	"GetTotalAELesserPowerMagnitude",
	"",
	0,
	"returns the magnitude of the all active lesser powers",
	1,
	3,
	kParams_GetTotalAE,
	HANDLER(Cmd_GetTotalAELesserPowerMagnitude_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTotalAEPowerMagnitude =
{
	"GetTotalAEPowerMagnitude",
	"",
	0,
	"returns the magnitude of the all active greater powers",
	1,
	3,
	kParams_GetTotalAE,
	HANDLER(Cmd_GetTotalAEPowerMagnitude_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTotalAEAllSpellsMagnitude =
{
	"GetTotalAEAllSpellsMagnitude",
	"",
	0,
	"returns the magnitude of the all active spells",
	1,
	3,
	kParams_GetTotalAE,
	HANDLER(Cmd_GetTotalAEAllSpellsMagnitude_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTotalAEEnchantmentMagnitude =
{
	"GetTotalAEEnchantmentMagnitude",
	"",
	0,
	"returns the magnitude of the all active enchantments",
	1,
	3,
	kParams_GetTotalAE,
	HANDLER(Cmd_GetTotalAEEnchantmentMagnitude_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};


CommandInfo kCommandInfo_GetTotalAEAlchemyMagnitude =
{
	"GetTotalAEAlchemyMagnitude",
	"",
	0,
	"returns the magnitude of the all active alchemy items",
	1,
	3,
	kParams_GetTotalAE,
	HANDLER(Cmd_GetTotalAEAlchemyMagnitude_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTotalAEIngredientMagnitude =
{
	"GetTotalAEIngredientMagnitude",
	"",
	0,
	"returns the magnitude of the all active ingredients",
	1,
	3,
	kParams_GetTotalAE,
	HANDLER(Cmd_GetTotalAEIngredientMagnitude_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_GetTotalAEC[3] =
{
	{	"int", kParamType_Integer, 0 },
	{	"int", kParamType_Integer, 1 },
	{	"bIgnoreUnappliedEffects", kParamType_Integer, 1},
};

CommandInfo kCommandInfo_GetTotalActiveEffectMagnitudeC =
{
	"GetTotalActiveEffectMagnitudeC",
	"GetTotalAEMagnitudeC",
	0,
	"returns the magnitude of the all active effect",
	1,
	3,
	kParams_GetTotalAEC,
	HANDLER(Cmd_GetTotalActiveEffectMagnitudeC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTotalAENonAbilityMagnitudeC =
{
	"GetTotalAENonAbilityMagnitudeC",
	"",
	0,
	"returns the magnitude of the all active effects except abilities",
	1,
	3,
	kParams_GetTotalAEC,
	HANDLER(Cmd_GetTotalAENonAbilityMagnitudeC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTotalAEAbilityMagnitudeC =
{
	"GetTotalAEAbilityMagnitudeC",
	"",
	0,
	"returns the magnitude of the all active abilities",
	1,
	3,
	kParams_GetTotalAEC,
	HANDLER(Cmd_GetTotalAEAbilityMagnitudeC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTotalAESpellMagnitudeC =
{
	"GetTotalAESpellMagnitudeC",
	"",
	0,
	"returns the magnitude of the all active spells",
	1,
	3,
	kParams_GetTotalAEC,
	HANDLER(Cmd_GetTotalAESpellMagnitudeC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTotalAEDiseaseMagnitudeC =
{
	"GetTotalAEDiseaseMagnitudeC",
	"",
	0,
	"returns the magnitude of the all active diseases",
	1,
	3,
	kParams_GetTotalAEC,
	HANDLER(Cmd_GetTotalAEDiseaseMagnitudeC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTotalAELesserPowerMagnitudeC =
{
	"GetTotalAELesserPowerMagnitudeC",
	"",
	0,
	"returns the magnitude of the all active lesser powers",
	1,
	3,
	kParams_GetTotalAEC,
	HANDLER(Cmd_GetTotalAELesserPowerMagnitudeC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTotalAEPowerMagnitudeC =
{
	"GetTotalAEPowerMagnitudeC",
	"",
	0,
	"returns the magnitude of the all active greater powers",
	1,
	3,
	kParams_GetTotalAEC,
	HANDLER(Cmd_GetTotalAEPowerMagnitudeC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTotalAEAllSpellsMagnitudeC =
{
	"GetTotalAEAllSpellsMagnitudeC",
	"",
	0,
	"returns the magnitude of the all active spells",
	1,
	3,
	kParams_GetTotalAEC,
	HANDLER(Cmd_GetTotalAEAllSpellsMagnitudeC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTotalAEEnchantmentMagnitudeC =
{
	"GetTotalAEEnchantmentMagnitudeC",
	"",
	0,
	"returns the magnitude of the all active enchantments",
	1,
	3,
	kParams_GetTotalAEC,
	HANDLER(Cmd_GetTotalAEEnchantmentMagnitudeC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};


CommandInfo kCommandInfo_GetTotalAEAlchemyMagnitudeC =
{
	"GetTotalAEAlchemyMagnitudeC",
	"",
	0,
	"returns the magnitude of the all active alchemy items",
	1,
	3,
	kParams_GetTotalAEC,
	HANDLER(Cmd_GetTotalAEAlchemyMagnitudeC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTotalAEIngredientMagnitudeC =
{
	"GetTotalAEIngredientMagnitudeC",
	"",
	0,
	"returns the magnitude of the all active ingredients",
	1,
	3,
	kParams_GetTotalAEC,
	HANDLER(Cmd_GetTotalAEIngredientMagnitudeC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetScriptActiveEffectIndex =
{
	"GetScriptActiveEffectIndex",
	"GetSAEIndex",
	0,
	"returns the ActiveEffect index of the running script effect",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetScriptActiveEffectIndex_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_COMMAND(DumpAE, nothing, 1, 0, NULL);

CommandInfo kCommandInfo_DispelNthActiveEffect = 
{
	"DispelNthActiveEffect",
	"DispelNthAE",
	0,
	"terminates the specified active effect on the calling actor",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_DispelNthActiveEffect_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_COMMAND(GetActiveEffectCodes, returns an array containing the codes of the actors active effects, 1, 0, NULL);
DEFINE_COMMAND(GetActiveEffectCasters, returns an array containing the casters of the actors active effects, 1, 0, NULL);
DEFINE_COMMAND(GetTelekinesisRef, returns the object currently targeted by telekinesis, 0, 0, NULL);

CommandInfo kCommandInfo_GetNthActiveEffectEnchantObject =
{
	"GetNthActiveEffectEnchantObject",
	"GetNthAEEnchantObject",
	0,
	"returns the enchanted object of the nth active effect",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetNthActiveEffectEnchantObject_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_CMD_ALT(GetNthActiveEffectActorValue, GetNthAEAV, returns the actor value associated with the active effect,
			   1, kParams_OneInt);