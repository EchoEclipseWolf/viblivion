#include "OBSE/obse_prefix.h"
#include "OBSE/Commands_Actor.h"
#include "OBSE/Hooks.h"
#include "OBSE/LuauActorValues.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Script.h"

#if OBLIVION

#include "OBSE/GameObjects.h"
#include "OBSE/GameExtraData.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameForms.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/ScriptUtils.h"
#include "OBSE/Utilities.h"
#include "OBSE/Hooks_Gameplay.h"
#include "OBSE/EventManager.h"
#include "OBSE/ExpressionEvaluator.h"
#include "OBSE/InventoryReference.h"
#include "OBSE/Commands_Player.h"
#include "OBSE/Access.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESEyes.h"
#include "TESShared/TESHair.h"
#include "TESShared/TESFaction.h"
#include "Oblivion/AI/Creature.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Animation.h"
#include "TESShared/BipedAnimDef.h"
#include "TESShared/Magic/EffectItem.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/ProcessLists.h"
#include "Oblivion/Magic/ActiveEffect.h"

// TESActorBaseData flag bits (OBSE's kFlag_*)
enum
{
	kActorBaseFlag_Female			= 0x00000001,
	kActorBaseFlag_Essential		= 0x00000002,
	kActorBaseFlag_Respawn			= 0x00000008,
	kActorBaseFlag_PCLevelOffset	= 0x00000080,
	kActorBaseFlag_NoLowProc		= 0x00000200,
	kActorBaseFlag_Summonable		= 0x00004000,
	kActorBaseFlag_NoPersuasion		= 0x00008000,
	kActorBaseFlag_CanCorpseCheck	= 0x00100000,
};

static bool IsActorBaseFlagSet(TESActorBaseData* data, UInt32 flag)
{
	return (*data->GetFlags() & flag) == flag;
}

static TESActorBase* BaseActorOfRef(TESObjectREFR* ref)
{
	return ref ? dynamic_cast<TESActorBase*>((TESForm*)ref->GetObjectReference()) : NULL;
}

// OBSE's Actor::GetEquippedItems: base objects of the worn stacks
static void GetEquippedItems(Actor* actor, std::vector<TESForm*>& items)
{
	InventoryChanges* changes = InvUtil::GetChanges(actor);
	if (!changes)
		return;
	for (InvUtil::EntryList* n = changes->pListofChanges; n; n = n->GetNext())
	{
		ItemChange* entry = n->GetItem();
		if (!entry || !InvUtil::EntryExtend(entry) || !InvUtil::EntryType(entry))
			continue;
		for (InvUtil::XList* x = InvUtil::EntryExtend(entry); x; x = x->GetNext())
			if (x->GetItem() && InvUtil::IsWorn(x->GetItem()))
				items.push_back(InvUtil::EntryType(entry));
	}
}

// OBSE's TESObjectREFR::Update3D
static bool Update3D(TESObjectREFR* ref)
{
	if (ref == pPlayer)
	{
		TESModel* model = dynamic_cast<TESModel*>((TESForm*)ref->GetObjectReference());
		return model ? PlayerCharacter_SetSkeletonPath(model->TESModel::GetModel()) : false;
	}

	ref->Set3D(NULL);
	pModelLoader->QueueReference(ref, (IO_TASK_PRIORITY)1);
	return true;
}

static bool HasSpell(TESForm* spell, TESActorBase* actor)
{
	for (BSSimpleList<SpellItem*>* cur = actor->GetSpellList(); cur && cur->m_item; cur = cur->m_pkNext)
		if (spell == (TESForm*)cur->m_item)
			return true;
	return false;
}

static bool Cmd_HasSpell_Eval(COMMAND_ARGS_EVAL)
{
	result = 0;
	TESActorBase* actor = BaseActorOfRef(thisObj);
	if (!actor) return true;
	TESForm* spell = (TESForm*)arg1;
	result = HasSpell(spell, actor) ? 1 : 0;
	return true;
}

static bool Cmd_HasSpell_Execute(COMMAND_ARGS)
{
	result = 0;
	TESActorBase* npc = BaseActorOfRef(thisObj);
	if (!npc) return true;

	TESForm* form = NULL;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &form)) return true;

	if (form && dynamic_cast<SpellItem*>(form))
		result = HasSpell(form, npc) ? 1 : 0;

	return true;
}

static bool IsDiseased(TESObjectREFR* thisObj)
{
	TESActorBase* actor = BaseActorOfRef(thisObj);
	if (!actor) return false;

	for (BSSimpleList<SpellItem*>* entry = actor->GetSpellList(); entry && entry->m_item; entry = entry->m_pkNext)
		if (entry->m_item->GetSpellType() == MagicSystem::DISEASE)
			return true;
	return false;
}

static bool Cmd_IsDiseased_Execute(COMMAND_ARGS)
{
	result = IsDiseased(thisObj) ? 1 : 0;
	return true;
}

static bool Cmd_IsDiseased_Eval(COMMAND_ARGS_EVAL)
{
	result = IsDiseased(thisObj) ? 1 : 0;
	return true;
}

static TESSpellList* SpellListOf(TESObjectREFR* thisObj)
{
	TESForm* baseForm = (TESForm*)(thisObj ? thisObj : (TESObjectREFR*)pPlayer)->GetObjectReference();
	return dynamic_cast<TESSpellList*>(baseForm);
}

static bool Cmd_GetSpellCount_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32 spellCount = 0;

	TESSpellList* spellList = SpellListOf(thisObj);
	if (!spellList) return true;

	for (BSSimpleList<SpellItem*>* cur = spellList->GetSpellList(); cur && cur->m_item; cur = cur->m_pkNext)
		++spellCount;
	result = spellCount;
	return true;
}

static bool Cmd_GetNthSpell_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	TESSpellList* spellList = SpellListOf(thisObj);
	if (!spellList) return true;

	UInt32 whichSpell = 0;
	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &whichSpell)) return true;

	UInt32 idx = 0;
	for (BSSimpleList<SpellItem*>* cur = spellList->GetSpellList(); cur; cur = cur->m_pkNext)
	{
		if (!cur->m_item)
			continue;
		if (idx++ == whichSpell)
		{
			*refResult = cur->m_item->GetFormID();
			break;
		}
	}
	return true;
}

static bool Cmd_RemoveAllSpells_Execute(COMMAND_ARGS)
{
	result = 0;
	if (thisObj) {
		TESSpellList* spellList = dynamic_cast<TESSpellList*>((TESForm*)thisObj->GetObjectReference());
		if (spellList) {
			spellList->GetSpellList()->RemoveAll();
			result = 1;
		}
	}
	return true;
}

static bool Cmd_GetActorValueC_Execute(COMMAND_ARGS)
{
	UInt32 type = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &type)) return true;

	if (thisObj && thisObj->IsActor())
	{
		Actor* actor = (Actor*)thisObj;
		if (type < kActorVal_OblivionMax) result = actor->GetActorValue((ActorValue::Index)type);
		else if (OBSEHooks::ReadCustomActorValue(actor, type, false, result)) result = std::trunc(result);

		if (IsConsoleMode()) {
			Console_Print("GetActorValueC >> %.2f", result);
		}
	}

	return true;
}

static bool Cmd_GetBaseActorValueC_Execute(COMMAND_ARGS)
{
	UInt32 type = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &type)) return true;

	if (thisObj && thisObj->IsActor())
	{
		Actor* actor = (Actor*)thisObj;
		if (type < kActorVal_OblivionMax) result = actor->GetBaseActorValue((ActorValue::Index)type);
		else OBSEHooks::ReadCustomActorValue(actor, type, true, result);
	}

	return true;
}

static bool Cmd_SetActorValueC_Execute(COMMAND_ARGS)
{
	UInt32 type = 0;
	int amount = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &type, &amount)) return true;

	if (thisObj && thisObj->IsActor())
	{
		Actor* actor = (Actor*)thisObj;
		if (type < kActorVal_OblivionMax) actor->SetActorValue((ActorValue::Index)type, (SInt32)amount);
		else {
			double ignored;
			LuauActorValues::Execute(actor, LuauActorValues::SetC, type, "base", float(amount), ignored);
		}
	}

	return true;
}

static bool Cmd_ModActorValue2_Execute(COMMAND_ARGS)
{
	UInt32 type = 0;
	int amount = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &type, &amount)) return true;

	if (thisObj && thisObj->IsActor())
	{
		Actor* actor = (Actor*)thisObj;
		if (type < kActorVal_OblivionMax) actor->GameModActorValue((ActorValue::Index)type, (SInt32)amount, NULL);
		else if (paramInfo[0].eParamType == kParamType_Integer) {
			double ignored;
			LuauActorValues::Execute(actor, LuauActorValues::ModC, type, "damage", float(amount), ignored);
		}
	}

	return true;
}

static bool Cmd_IsRefEssential_Execute(COMMAND_ARGS)
{
	if (!thisObj) return true;

	result = 0;

	TESActorBaseData* actorBaseData = dynamic_cast<TESActorBaseData*>((TESForm*)thisObj->GetObjectReference());
	if (actorBaseData) {
		result = actorBaseData->GetEssential();
	}

	return true;
}

static bool Cmd_SetRefEssential_Execute(COMMAND_ARGS)
{
	if (!thisObj) return true;

	result = 0;

	UInt32 setEssential;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &setEssential)) return true;

	TESActorBaseData* actorBaseData = dynamic_cast<TESActorBaseData*>((TESForm*)thisObj->GetObjectReference());
	if (actorBaseData) {
		bool bEssential = (setEssential != 0) ? true : false;
		actorBaseData->SetFlag(kActorBaseFlag_Essential, bEssential);
	}

	return true;
}

static float GetActorLightAmount(Actor* act)
{
	return act->GetCurrentAIProcess()->CalculateLightValue(act, false);
}

static bool Cmd_GetActorLightAmount_Eval(COMMAND_ARGS_EVAL)
{
	result = 100.0f;
	if (!thisObj) return true;
	if (!thisObj->IsActor()) return true;

	Actor* actor = (Actor*)thisObj;
	if (!actor->GetCurrentAIProcess()) return true;
	result = GetActorLightAmount(actor);
	return true;
}

static bool Cmd_GetActorLightAmount_Execute(COMMAND_ARGS)
{
	result = 100.0f;
	if (!thisObj) return true;
	if (!thisObj->IsActor()) return true;
	Actor* actor = (Actor*)thisObj;
	if (!actor->GetCurrentAIProcess()) return true;
	result = GetActorLightAmount(actor);
	return true;
}

static bool Cmd_GetMerchantContainer_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32* refResult = (UInt32*)&result;
	if (!thisObj) return true;

	if (TESObjectREFR* container = thisObj->GetMerchantContainer())
		*refResult = container->GetFormID();
	return true;
}

static bool Cmd_SetMerchantContainer_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (!thisObj) return true;
	TESObjectREFR* objectRef = NULL;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &objectRef))
		return true;
	if (!thisObj) return true;

	// as in OBSE: the reference itself is cast to TESNPC, so this never gets further
	TESNPC* npc = dynamic_cast<TESNPC*>((TESForm*)thisObj);
	if (!npc) return true;

	if (((TESForm*)objectRef->GetObjectReference())->GetFormType() != kFormType_Container) return true;

	ExtraMerchantContainer* xContainer = (ExtraMerchantContainer*)thisObj->GetExtraData(EXTRA_MERCHANTCONTAINER);
	if (xContainer) {
		*refResult = xContainer->pContainer ? xContainer->pContainer->GetFormID() : 0;
		xContainer->pContainer = objectRef;
	}
	return true;
}

static bool Cmd_IsUnderWater_Execute(COMMAND_ARGS)
{
	result = 0;
	if (!thisObj) return true;
	TESObjectCELL* cell = thisObj->GetParentCell();
	if (!cell) return true;

	// OBSE: exteriors always have water; the height is the cell's own, else 0
	if (cell->GetInterior() && !cell->HasWater()) return true;

	float waterHeight = cell->GetExtraDataList()->GetWaterHeight();
	float bottom = thisObj->GetLocationOnReference().z;
	bool bIsSwimming = false;
	MobileObject* mobile = dynamic_cast<MobileObject*>(thisObj);
	if (mobile && mobile->GetCurrentAIProcess()) {
		UInt32 moveFlags = mobile->GetCurrentAIProcess()->GetMoveMode();
		bIsSwimming = (moveFlags & 0x800) != 0;
	}

	float scale = thisObj->GetScale();
	float standingHeight = scale * 128.0;	// base height = 128
	float factor = (bIsSwimming) ? .9 : .73;
	float height = standingHeight * factor;
	float top = bottom + height;
	result = (top < waterHeight) ? 1 : 0;

	return true;
}

static bool Cmd_CopyEyes_Execute(COMMAND_ARGS)
{
	TESNPC* copyFrom = NULL;
	TESNPC* copyTo = NULL;
	result = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &copyFrom, &copyTo))
		return true;

	if (!copyFrom)
		return true;

	if (!copyTo)
	{
		if (!thisObj)
			return true;
		copyTo = dynamic_cast<TESNPC*>((TESForm*)thisObj->GetObjectReference());
		if (!copyTo)
			return true;
	}

	copyTo->SetEyeColor(copyFrom->GetEyeColor());
	result = 1;

	return true;
}

static bool Cmd_SetEyes_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	TESForm* npcF = NULL;
	result = 0;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form, &npcF);
	if (!form)
		return true;

	TESEyes* eyes = dynamic_cast<TESEyes*>(form);

	if (!eyes)
		return true;
	else if (!npcF)
	{
		if (!thisObj)
			return true;
		npcF = (TESForm*)thisObj->GetObjectReference();
	}

	TESNPC* npc = dynamic_cast<TESNPC*>(npcF);

	if (!npc)
		return true;

	npc->SetEyeColor(eyes);

	result = 1;
	return true;
}

static bool Cmd_SetHair_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	TESForm* npcF = NULL;
	result = 0;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form, &npcF);
	if (!form)
		return true;

	TESHair* hair = dynamic_cast<TESHair*>(form);
	if (!hair)
		return true;
	else if (!npcF)
	{
		if (!thisObj)
			return true;
		npcF = (TESForm*)thisObj->GetObjectReference();
	}

	TESNPC* npc = dynamic_cast<TESNPC*>(npcF);

	if (!npc)
		return true;
	PRIV(npc, TESNPC_pHair) = hair;

	result = 1;
	return true;
}

static bool Cmd_CopyHair_Execute(COMMAND_ARGS)
{
	TESNPC* copyFrom = NULL;
	TESNPC* copyTo = NULL;
	result = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &copyFrom, &copyTo))
		return true;

	if (!copyFrom)
		return true;

	if (!copyTo)
	{
		if (!thisObj)
			return true;
		copyTo = dynamic_cast<TESNPC*>((TESForm*)thisObj->GetObjectReference());
		if (!copyTo)
			return true;
	}

	PRIV(copyTo, TESNPC_pHair) = copyFrom->GetHair();
	copyTo->SetHairLength(copyFrom->GetHairLength());
	copyTo->SetHairColor(copyFrom->GetHairColor());

	result = 1;

	return true;
}

static TESActorBase* ExtractActorBase(COMMAND_ARGS)
{
	TESActorBase* actorBase = NULL;
	TESForm* actorForm = NULL;

	ExtractArgs(PASS_EXTRACT_ARGS, &actorForm);
	if (!actorForm)
		if (thisObj)
			actorForm = (TESForm*)thisObj->GetObjectReference();

	if (actorForm)
		actorBase = dynamic_cast<TESActorBase*>(actorForm);

	return actorBase;
}

static bool Cmd_IsActorRespawning_Execute(COMMAND_ARGS)
{
	result = 0;

	TESActorBase* actorBase = ExtractActorBase(PASS_COMMAND_ARGS);
	if (actorBase && IsActorBaseFlagSet(actorBase, kActorBaseFlag_Respawn))
		result = 1;

	return true;
}

static bool Cmd_IsPCLevelOffset_Execute(COMMAND_ARGS)
{
	result = 0;

	TESActorBase* actorBase = ExtractActorBase(PASS_COMMAND_ARGS);
	if (actorBase && IsActorBaseFlagSet(actorBase, kActorBaseFlag_PCLevelOffset))
		result = 1;

	return true;
}

static bool Cmd_GetActorBaseLevel_Execute(COMMAND_ARGS)
{
	// is level offset or absolute level, depending on PCLevelOffset flag
	result = 0.0;
	TESActorBase* actorBase = ExtractActorBase(PASS_COMMAND_ARGS);
	if (actorBase) {
		TESActorBaseData* data = actorBase;
		result = PRIV(data, TESActorBaseData_actorData).sLevel;
	}
	return true;
}

static bool Cmd_GetActorMinLevel_Execute(COMMAND_ARGS)
{
	result = 0;

	TESActorBase* actorBase = ExtractActorBase(PASS_COMMAND_ARGS);
	if (actorBase && IsActorBaseFlagSet(actorBase, kActorBaseFlag_PCLevelOffset))
		result = actorBase->GetCalcLevelMin();

	return true;
}

static bool Cmd_GetActorMaxLevel_Execute(COMMAND_ARGS)
{
	result = 0;

	TESActorBase* actorBase = ExtractActorBase(PASS_COMMAND_ARGS);
	if (actorBase && IsActorBaseFlagSet(actorBase, kActorBaseFlag_PCLevelOffset))
		result = actorBase->GetCalcLevelMax();

	return true;
}

static bool Cmd_HasLowLevelProcessing_Execute(COMMAND_ARGS)
{
	result = 0;

	TESActorBase* actorBase = ExtractActorBase(PASS_COMMAND_ARGS);
	if (actorBase && !IsActorBaseFlagSet(actorBase, kActorBaseFlag_NoLowProc))
		result = 1;

	return true;
}

static bool Cmd_IsSummonable_Execute(COMMAND_ARGS)
{
	result = 0;

	TESActorBase* actorBase = ExtractActorBase(PASS_COMMAND_ARGS);
	if (actorBase && IsActorBaseFlagSet(actorBase, kActorBaseFlag_Summonable))
		result = 1;

	return true;
}

static bool Cmd_HasNoPersuasion_Execute(COMMAND_ARGS)
{
	result = 0;

	TESActorBase* actorBase = ExtractActorBase(PASS_COMMAND_ARGS);
	if (actorBase && IsActorBaseFlagSet(actorBase, kActorBaseFlag_NoPersuasion))
		result = 1;

	return true;
}

static bool Cmd_CanCorpseCheck_Execute(COMMAND_ARGS)
{
	result = 0;

	TESActorBase* actorBase = ExtractActorBase(PASS_COMMAND_ARGS);
	if (actorBase && IsActorBaseFlagSet(actorBase, kActorBaseFlag_CanCorpseCheck))
		result = 1;

	return true;
}

static bool Cmd_IsFemale_Execute(COMMAND_ARGS)
{
	result = 0;

	TESActorBase* actorBase = ExtractActorBase(PASS_COMMAND_ARGS);
	if (actorBase && IsActorBaseFlagSet(actorBase, kActorBaseFlag_Female))
		result = 1;

	return true;
}

static TESActorBase* ExtractSetActorBase(COMMAND_ARGS, UInt32* bMod)
{
	TESActorBase* actorBase = NULL;
	TESForm* actorForm = NULL;
	*bMod = 0;

	ExtractArgs(PASS_EXTRACT_ARGS, bMod, &actorForm);
	if (!actorForm)
		if (thisObj)
			actorForm = (TESForm*)thisObj->GetObjectReference();

	if (actorForm)
		actorBase = OBLIVION_CAST(actorForm, TESForm, TESActorBase);
	return actorBase;
}

// TESActorBaseData::SetFlag marks the base data changed, as OBSE's MarkAsModified(kModified_ActorBaseFlags)
static bool SetActorBaseFlag_Execute(COMMAND_ARGS, UInt32 flag, bool bInvert)
{
	UInt32 bMod = 0;
	result = 0;
	TESActorBase* actorBase = ExtractSetActorBase(PASS_COMMAND_ARGS, &bMod);
	if (actorBase)
	{
		bool bSet = bMod ? true : false;
		actorBase->SetFlag(flag, bInvert ? !bSet : bSet);
		result = 1;
	}

	return true;
}

static bool Cmd_SetFemale_Execute(COMMAND_ARGS)
{
	return SetActorBaseFlag_Execute(PASS_COMMAND_ARGS, kActorBaseFlag_Female, false);
}

static bool Cmd_SetActorRespawns_Execute(COMMAND_ARGS)
{
	UInt32 bMod = 0;
	result = 0;
	TESActorBase* actorBase = ExtractSetActorBase(PASS_COMMAND_ARGS, &bMod);
	if (actorBase)
	{
		actorBase->SetFlag(kActorBaseFlag_Respawn, bMod ? true : false);	// marks the base data changed
		result = 1;
	}

	return true;
}

static bool Cmd_SetLowLevelProcessing_Execute(COMMAND_ARGS)
{
	UInt32 bMod = 0;
	result = 0;
	TESActorBase* actorBase = ExtractSetActorBase(PASS_COMMAND_ARGS, &bMod);
	if (actorBase)
	{
		actorBase->SetFlag(kActorBaseFlag_NoLowProc, !bMod);
		result = 1;
	}

	return true;
}

static bool Cmd_SetNoPersuasion_Execute(COMMAND_ARGS)
{
	return SetActorBaseFlag_Execute(PASS_COMMAND_ARGS, kActorBaseFlag_NoPersuasion, false);
}

static bool Cmd_SetSummonable_Execute(COMMAND_ARGS)
{
	return SetActorBaseFlag_Execute(PASS_COMMAND_ARGS, kActorBaseFlag_Summonable, false);
}

static bool Cmd_SetCanCorpseCheck_Execute(COMMAND_ARGS)
{
	return SetActorBaseFlag_Execute(PASS_COMMAND_ARGS, kActorBaseFlag_CanCorpseCheck, false);
}

static bool Cmd_SetPCLevelOffset_Execute(COMMAND_ARGS)
{
	UInt32 minLevel = -1;
	UInt32 maxLevel = -1;
	UInt32 bMod = 0;
	TESActorBase* actorBase = NULL;
	TESForm* actorForm = NULL;

	ExtractArgs(PASS_EXTRACT_ARGS, &bMod, &minLevel, &maxLevel, &actorForm);
	if (!actorForm)
		if (thisObj)
			actorForm = (TESForm*)thisObj->GetObjectReference();

	if (actorForm)
		actorBase = dynamic_cast<TESActorBase*>(actorForm);

	if (actorBase)
	{
		actorBase->SetFlag(kActorBaseFlag_PCLevelOffset, bMod ? true : false);
		if (bMod)
		{
			if (minLevel != -1)
				actorBase->SetCalcLevelMin(minLevel);
			if (maxLevel != -1)
				actorBase->SetCalcLevelMax(maxLevel);
		}
	}

	return true;
}

static bool Cmd_GetHorse_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (thisObj)
	{
		Character* actor = dynamic_cast<Character*>(thisObj);
		if (actor && actor->GetHorse())
			*refResult = actor->GetHorse()->GetFormID();
	}

	return true;
}

static TESNPC* NPCOfRef(TESObjectREFR* thisObj)
{
	if (thisObj && ((TESForm*)thisObj->GetObjectReference())->GetFormType() == kFormType_NPC)
		return dynamic_cast<TESNPC*>((TESForm*)thisObj->GetObjectReference());
	return NULL;
}

static bool Cmd_GetHair_Execute(COMMAND_ARGS)
{
	TESNPC* npc = 0;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &npc))
		return true;

	if (!npc && !(npc = NPCOfRef(thisObj)))
		return true;

	if (npc && npc->GetHair())
		*refResult = npc->GetHair()->GetFormID();

	return true;
}

static bool Cmd_GetEyes_Execute(COMMAND_ARGS)
{
	TESNPC* npc = 0;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &npc))
		return true;

	if (!npc)
		npc = NPCOfRef(thisObj);

	if (npc && npc->GetEyeColor())
		*refResult = npc->GetEyeColor()->GetFormID();

	return true;
}

static bool Cmd_GetHairColor_Execute(COMMAND_ARGS)
{
	TESNPC* npc = 0;
	UInt32 whichColor = 0;
	result = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &whichColor, &npc))
		return true;

	if (!npc)
		npc = NPCOfRef(thisObj);

	// hairColorRGB[] is the RGBA bytes of the color
	if (npc && whichColor < 3)
		result = (npc->GetHairColor() >> (whichColor * 8)) & 0xFF;

	return true;
}

static bool Cmd_GetRace_Execute(COMMAND_ARGS)
{
	TESNPC* npc = 0;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &npc))
		return true;

	if (!npc && !(npc = NPCOfRef(thisObj)))
		return true;

	if (npc->GetRace())
		*refResult = npc->GetRace()->GetFormID();
	return true;
}

// this command can have unpredictable results if used on an actor reference whose base form is not unique
// It copies the race from another NPC rather than accepting a race directly, because it needs to change the skeleton path
static bool Cmd_CopyRace_Execute(COMMAND_ARGS)
{
	TESNPC* npc = NULL;
	TESForm* fromArg = NULL;

	if (thisObj)
		npc = dynamic_cast<TESNPC*>((TESForm*)thisObj->GetObjectReference());

	if (!npc)
		return true;

	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &fromArg))
		return true;

	TESNPC* fromNPC = dynamic_cast<TESNPC*>(fromArg);
	if (!fromNPC)
		return true;

	npc->SetFormRace(fromNPC->GetRace());
	npc->TESModel::SetModel(fromNPC->TESModel::GetModel());
	Update3D(thisObj);

	return true;
}

static bool Cmd_GetEquippedItems_Execute(COMMAND_ARGS)
{
	if (!ExpressionEvaluator::Active())
	{
		ShowRuntimeError(scriptObj, "GetEquippedItems must be called within the context of an OBSE expression");
		return false;
	}

	// create temp array to hold the items
	UInt32 arrID = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arrID;

	// get the items
	Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
	if (!actor)
		return true;

	std::vector<TESForm*> eqItems;
	GetEquippedItems(actor, eqItems);

	// store items in array
	for (UInt32 i = 0; i < eqItems.size(); i++)
		g_ArrayMap.SetElementFormID(arrID, i, eqItems[i] ? eqItems[i]->GetFormID() : 0);

	return true;
}

static bool Cmd_GetActorAlpha_Execute(COMMAND_ARGS)
{
	result = 1;
	Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
	if (actor && actor->GetCurrentAIProcess())
		result = actor->GetCurrentAIProcess()->GetAlphaMult();	// 1 below middle high

	return true;
}

static BSSimpleList<ActiveEffect*>* EffectListOf(Actor* actor)
{
	MagicTarget* target = actor->GetMagicTarget();
	return target ? target->GetActiveEffectList() : NULL;
}

//DEPRECATED
static bool Cmd_GetBaseAV2_Execute(COMMAND_ARGS)
{
	// only differs from vanilla cmd for player, and only for attributes and health

	UInt32 actorVal = -1;
	Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
	if (!actor)
		return true;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &actorVal))
	{
		result = actor->GetBaseActorValue((ActorValue::Index)actorVal);
		if (actor == pPlayer)
		{
			if (actorVal <= kActorVal_Luck)
			{
				TESAttributes* attr = dynamic_cast<TESAttributes*>((TESForm*)pPlayer->GetObjectReference());
				result = attr->GetAttributeValue((ActorValue::Index)actorVal);
			}
			else if (actorVal == kActorVal_Health)
			{
				// OBSE's ActiveEffectModifierRemover
				UInt32 fixedValue = result;
				for (BSSimpleList<ActiveEffect*>* cur = EffectListOf(actor); cur; cur = cur->m_pkNext)
				{
					ActiveEffect* info = cur->m_item;
					if (!info || info->GetSpellType() != MagicSystem::ABILITY)
						continue;
					if (info->GetEffectItem()->GetEffectID() == MagicSystem::DRAIN_HEALTH)
						fixedValue += info->GetMagnitude();
					else if (info->GetEffectItem()->GetEffectID() == MagicSystem::FORTIFY_HEALTH)
						fixedValue -= info->GetMagnitude();
				}
				result = fixedValue;
			}
		}
	}

	return true;
}

static double GetBaseAV3(UInt32 actorValue, Actor* actor)
{
	double val = actor->GetBaseActorValue((ActorValue::Index)actorValue);
	for (BSSimpleList<ActiveEffect*>* list = EffectListOf(actor); list; list = list->m_pkNext)
	{
		ActiveEffect* data = list->m_item;
		if (data == NULL)
			continue;
		if (data->GetSpellType() != MagicSystem::ABILITY)
			continue;
		EffectItem* effectItem = data->GetEffectItem();
		UInt32 effectCode = effectItem->GetEffectID();
		float magnitude = effectItem->GetMagnitude();
		if (actorValue <= kActorVal_Luck) {
			if (effectItem->GetActorValueIndex() == actorValue) {
				if (effectCode == MACRO_SWAP32('DRAT'))
					val += magnitude;
				else if (effectCode == MACRO_SWAP32('FOAT'))
					val -= magnitude;
			}
		}
		else if (actorValue == kActorVal_Health) {
			if (effectCode == MACRO_SWAP32('DRHE'))
				val += magnitude;
			else if (effectCode == MACRO_SWAP32('FOHE'))
				val -= magnitude;
		}
		else if (actorValue == kActorVal_Magicka) {
			if (effectCode == MACRO_SWAP32('DRSP'))
				val += magnitude;
			else if (effectCode == MACRO_SWAP32('FOSP'))
				val -= magnitude;
		}
		else if (actorValue == kActorVal_Energy) {	// as in OBSE (not Fatigue)
			if (effectCode == MACRO_SWAP32('DRFA'))
				val += magnitude;
			else if (effectCode == MACRO_SWAP32('FOFA'))
				val -= magnitude;
		}
	}
	return val;
}

static bool Cmd_GetBaseAV3_Eval(COMMAND_ARGS_EVAL)
{
	result = 0;
	Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
	UInt32 actorVal = (UInt32)(uintptr_t)arg1;	// condition params arrive by value
	if (actor) result = GetBaseAV3(actorVal, actor);
	return true;
}

static bool Cmd_GetBaseAV3_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32 actorVal = -1;
	Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
	if (!actor) return true;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &actorVal)) result = GetBaseAV3(actorVal, actor);
	//Truncate negative optionally
	if (result < 0) result = 0;
	if (IsConsoleMode()) Console_Print("GetBaseAV3 :  %f ", result);
	return true;
}

//Return true if actor has no LowerBody armour or clothing equipped and optionally for UpperBody.
static UInt32 IsNaked(Actor* npc, bool requiredUpperBody)
{
	std::vector<TESForm*> list;
	GetEquippedItems(npc, list);
	bool foundLower = false;
	bool foundUpper = requiredUpperBody ? false : true;
	for (size_t i = 0; i < list.size(); i++) {
		TESForm* eq = list[i];
		if (!eq) continue;
		TESBipedModelForm* biped = NULL;
		if (TESObjectARMO* armor = dynamic_cast<TESObjectARMO*>(eq))
			biped = armor;
		else if (TESObjectCLOT* cloth = dynamic_cast<TESObjectCLOT*>(eq))
			biped = cloth;
		if (!biped) continue;	// weapons
		if (foundLower == false) foundLower = biped->FillsBipedSlot(BO_LOWER_BODY, false);
		if (foundUpper == false) foundUpper = biped->FillsBipedSlot(BO_UPPER_BODY, false);
		if (foundLower == true && foundUpper == true)
			return 0;
	}
	return 1;
}

static bool Cmd_IsNaked_Eval(COMMAND_ARGS_EVAL)
{
	result = 0;
	Actor* act = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
	if (!act) return true;
	bool requireUpperBody = false;
	requireUpperBody = (UInt32)(uintptr_t)arg1 != 0;	// condition params arrive by value
	result = IsNaked(act, requireUpperBody);
	return true;
}

static bool Cmd_IsNaked_Execute(COMMAND_ARGS)
{
	result = 0;
	Actor* act = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
	UInt32 requireUpper = 0;
	if (!act) return true;
	ExtractArgs(PASS_EXTRACT_ARGS, &requireUpper);
	bool requireUpperBody = requireUpper != 0 ? true : false;
	result = IsNaked(act, requireUpperBody);
	if (IsConsoleMode()) Console_Print("IsNaked:  %f", result);
	return true;
}

static bool Cmd_ToggleSpecialAnim_Execute(COMMAND_ARGS)
{
	// [actor].ToggleSpecialAnim animPath bOnOff [actorBase]
	char animPath[512];
	TESActorBase* actorBase = NULL;
	UInt32 bToggleOn = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, animPath, &bToggleOn, &actorBase))
	{
		TESAnimation* anim = actorBase;
		if (!anim && thisObj)
			anim = dynamic_cast<TESAnimation*>((TESForm*)thisObj->GetObjectReference());

		if (anim)
		{
			if (bToggleOn)
			{
				if (!anim->IsKFFileInList(animPath))
				{
					anim->AddKFFile(animPath);
					result = 1;
				}
			}
			else
			{
				result = 0;
				BSSimpleList<const char*>* files = anim->GetKFFiles();
				for (BSSimpleList<const char*>* cur = files; cur && cur->m_item; cur = cur->m_pkNext)
				{
					if (!_stricmp(cur->m_item, animPath))
					{
						const char* name = cur->m_item;
						files->Remove(name);
						delete[] name;
						result = 1;
						break;
					}
				}
			}
		}
	}

	if (IsConsoleMode())
		Console_Print("ToggleSpecialAnim %d >> %.0f", bToggleOn, result);

	return true;
}

static bool Cmd_GetSpecialAnims_Execute(COMMAND_ARGS)
{
	ArrayID arrID = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arrID;

	TESActorBase* actorBase = NULL;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &actorBase))
	{
		TESAnimation* anim = actorBase;
		if (!anim && thisObj)
			anim = dynamic_cast<TESAnimation*>((TESForm*)thisObj->GetObjectReference());

		if (anim)
		{
			double idx = 0;
			for (BSSimpleList<const char*>* cur = anim->GetKFFiles(); cur && cur->m_item; cur = cur->m_pkNext)
			{
				g_ArrayMap.SetElementString(arrID, idx, cur->m_item);
				idx += 1.0;
			}
		}
	}

	return true;
}

static bool CanCastGreaterPower(Actor* actor, SpellItem* power)
{
	return OBSEAccess::Actor_GetCastPowerItem(actor, power) == NULL;
}

static void SetCanUseGreaterPower(Actor* actor, SpellItem* power, bool bAllowUse, float timer = -1)
{
	CastPowerItem* found = OBSEAccess::Actor_GetCastPowerItem(actor, power);
	if (bAllowUse && found)
	{
		PRIV(actor, Actor_CastPowers).Remove(found);
		::operator delete(found);
	}
	else if (!bAllowUse && !found && power)
	{
		OBSEAccess::Actor_AddCastPower(actor, power);	// timer of a game day
		if (timer != -1)
			if (CastPowerItem* added = OBSEAccess::Actor_GetCastPowerItem(actor, power))
				added->fTimeRemaining = timer;
	}
}

static bool Cmd_CanCastPower_Execute(COMMAND_ARGS)
{
	result = 0;
	SpellItem* power = NULL;

	Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
	if (ExtractArgs(PASS_EXTRACT_ARGS, &power) && actor)
	{
		if (CanCastGreaterPower(actor, power))
			result = 1;
	}

	if (IsConsoleMode())
		Console_Print("CanCastPower >> %.0f", result);

	return true;
}

static bool Cmd_SetCanCastPower_Execute(COMMAND_ARGS)
{
	result = 0;
	SpellItem* power = NULL;
	UInt32 bAllowUse = 1;

	Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
	if (actor && ExtractArgs(PASS_EXTRACT_ARGS, &power, &bAllowUse))
		SetCanUseGreaterPower(actor, power, bAllowUse ? true : false);

	return true;
}

static bool Cmd_GetUsedPowers_Execute(COMMAND_ARGS)
{
	// returns an array of arrays:
	// Powers[n]["power"] := spellitem
	// Powers[n]["timer"] := seconds until power is usable again

	result = 0;
	if (!ExpressionEvaluator::Active())
	{
		ShowRuntimeError(scriptObj, "GetUsedPowers must be called within an OBSE expression.");
		return true;
	}

	ArrayID arr = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arr;

	Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
	if (!actor)
		return true;

	// populate the array
	UInt32 idx = 0;
	for (BSSimpleList<CastPowerItem*>* entry = &PRIV(actor, Actor_CastPowers); entry && entry->m_item; entry = entry->m_pkNext)
	{
		ArrayID inner = g_ArrayMap.Create(kDataType_String, false, scriptObj->GetModIndex());
		g_ArrayMap.SetElementFormID(inner, "power", entry->m_item->pPower ? entry->m_item->pPower->GetFormID() : 0);
		g_ArrayMap.SetElementNumber(inner, "timer", entry->m_item->fTimeRemaining);
		g_ArrayMap.SetElementArray(arr, idx, inner);
		idx++;
	}

	return true;
}

static bool Cmd_SetPowerTimer_Execute(COMMAND_ARGS)
{
	result = 0;
	Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
	if (!actor)
		return true;

	SpellItem* power = NULL;
	float timer = 0;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &power, &timer) || !power)
		return true;

	SetCanUseGreaterPower(actor, power, false, timer);
	result = 1;

	return true;
}

static CombatController* GetCombatController(TESObjectREFR* thisObj)
{
	Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
	if (actor)
		return actor->GetCombatController();

	return NULL;
}

enum {
	kCombatController_Allies,
	kCombatController_Targets,
	kCombatController_SelectedSpells,
	kCombatController_AvailableSpells,
};

static bool GetCombatControllerData_Execute(COMMAND_ARGS, UInt32 type)
{
	ArrayID arr = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arr;

	CombatController* controller = GetCombatController(thisObj);
	if (controller) {
		double idx = 0;

		switch (type) {
			case kCombatController_Allies:
				for (BSSimpleList<Actor*>* cur = &PRIV(controller, CombatController_CurrentAllies); cur && cur->m_item; cur = cur->m_pkNext) {
					g_ArrayMap.SetElementFormID(arr, idx, cur->m_item->GetFormID());
					idx += 1;
				}
				break;
			case kCombatController_Targets:
				for (BSSimpleList<CombatTarget*>* cur = PRIV(controller, CombatController_pTargetList); cur && cur->m_item && cur->m_item->pTargetActor; cur = cur->m_pkNext) {
					g_ArrayMap.SetElementFormID(arr, idx, cur->m_item->pTargetActor->GetFormID());
					idx += 1;
				}
				break;
			case kCombatController_SelectedSpells:
				{
					CombatMagicItem* spells[] = {
						PRIV(controller, CombatController_pChosenBoundArmorMagic),
						PRIV(controller, CombatController_pChosenBoundWeaponMagic),
						PRIV(controller, CombatController_pChosenBuffMagic),
						PRIV(controller, CombatController_pMeleeMagic),
						PRIV(controller, CombatController_pRangedMagic),
						PRIV(controller, CombatController_pRestoreMagic),
						PRIV(controller, CombatController_pChosenSummoningMagic)
					};

					for (UInt32 i = 0; i < sizeof(spells) / sizeof(CombatMagicItem*); i++) {
						if (spells[i] && spells[i]->pMagicItem) {
							g_ArrayMap.SetElementFormID(arr, idx, (OBLIVION_CAST(spells[i]->pMagicItem, MagicItem, TESForm))->GetFormID());
							idx += 1;
						}
					}
				}
				break;
			case kCombatController_AvailableSpells:
				// ranged spells only, as in OBSE
				for (BSSimpleList<CombatMagicItem*>* list = PRIV(controller, CombatController_pRangeMagicItems); list && list->m_item && list->m_item->pMagicItem; list = list->m_pkNext) {
					TESForm* magicForm = OBLIVION_CAST(list->m_item->pMagicItem, MagicItem, TESForm);
					g_ArrayMap.SetElementFormID(arr, idx, magicForm->GetFormID());
					idx += 1;
				}
				break;
		}
	}

	return true;
}

static bool Cmd_GetAllies_Execute(COMMAND_ARGS)
{
	return GetCombatControllerData_Execute(PASS_COMMAND_ARGS, kCombatController_Allies);
}

static bool Cmd_GetTargets_Execute(COMMAND_ARGS)
{
	return GetCombatControllerData_Execute(PASS_COMMAND_ARGS, kCombatController_Targets);
}

static bool Cmd_GetSelectedSpells_Execute(COMMAND_ARGS)
{
	return GetCombatControllerData_Execute(PASS_COMMAND_ARGS, kCombatController_SelectedSpells);
}

static bool Cmd_GetCombatSpells_Execute(COMMAND_ARGS)
{
	return GetCombatControllerData_Execute(PASS_COMMAND_ARGS, kCombatController_AvailableSpells);
}

static bool Cmd_PlayIdle_Execute(COMMAND_ARGS)
{
	UInt32 bForceIdle = 0;
	Actor* callingActor = NULL;
	TESForm* idleForm = NULL;
	result = 0;

	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &idleForm, &bForceIdle))
		return true;

	if (!thisObj)
		return true;
	switch (thisObj->GetFormType())
	{
	case kFormType_ACHR:
	case kFormType_ACRE:
		callingActor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
		break;
	default:
		return true;
	}

	if (callingActor && callingActor->GetCurrentAIProcess())
	{
		TESIdleForm* idle = OBLIVION_CAST(idleForm, TESForm, TESIdleForm);
		const char* path = idle ? idle->TESModel::GetModel() : NULL;

		if (path)
		{
			std::string str(path);
			if (str.find(".kf") != std::string::npos)
			{
				Animation* animData = callingActor->GetAnimation();
				if (animData)
				{
					// OBSE's raw checks here amount to: forced, or the current special idle is not done, or one is set
					if (bForceIdle || !animData->SpecialIdleDonePlaying() || animData->pAnimIdle)
					{
						animData->SpecialIdleAuto(idle, callingActor, idle->GetIdleAnimGroupSection(), (AnimIdle::PLAY_TYPE_ENUM)3);
						if (IsConsoleMode()) {
							Console_Print("PlayIdle >> %s on %08X", path, idle->GetFormID());
						}
						result = 1;
					}
				}
			}
		}
	}

	return true;
}

static bool GetActorsInList(BSSimpleList<MobileObject*>* list, Script* scriptObj, double& result)
{
	ArrayID arr = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arr;
	double idx = 0.0;
	for (; list; list = list->m_pkNext) {
		MobileObject* actor = list->m_item;
		if (actor) {
			g_ArrayMap.SetElementFormID(arr, idx, actor->GetFormID());
			idx += 1.0;
		}
	}

	return true;
}

static bool Cmd_GetHighActors_Execute(COMMAND_ARGS)
{
	return GetActorsInList(g_processManager.HighReferenceProcessList.GetMobList(), scriptObj, result);
}

static bool Cmd_GetMiddleHighActors_Execute(COMMAND_ARGS)
{
	return GetActorsInList(PRIV(&g_processManager, ProcessLists_MiddleHighReferenceProcessList).GetMobList(), scriptObj, result);
}

static bool Cmd_GetLowActors_Execute(COMMAND_ARGS)
{
	return GetActorsInList(PRIV(&g_processManager, ProcessLists_LowReferenceProcessList).GetMobList(), scriptObj, result);
}

// ToggleSkillPerk: OBSE patched the game's perk checks; the game asks SkillPerkEnabled instead
static bool s_blockJourneymanPerk = true;
static bool s_mercantileJourneymanPerk = true;
static bool s_mercantileMasterPerk = true;

bool OBSEHooks::SkillPerkEnabled(UInt32 actorVal, UInt32 mastery)
{
	switch (actorVal) {
		case kActorVal_Block:
			return mastery != kMasteryLevel_Journeyman || s_blockJourneymanPerk;
		case kActorVal_Mercantile:
			if (mastery == kMasteryLevel_Journeyman)
				return s_mercantileJourneymanPerk;
			if (mastery == kMasteryLevel_Master)
				return s_mercantileMasterPerk;
			return true;
	}
	return true;
}

static bool ToggleSkillPerk(UInt32 actorVal, UInt32 mastery, bool bEnable)
{
	// currently Journeyman Block and Journeyman/Master Mercantile
	if (mastery < kMasteryLevel_MAX) {
		switch (actorVal) {
			case kActorVal_Block:
				if (mastery == kMasteryLevel_Journeyman) {
					s_blockJourneymanPerk = bEnable;
					return true;
				}
				return false;
			case kActorVal_Mercantile:
				if (mastery == kMasteryLevel_Journeyman) {
					s_mercantileJourneymanPerk = bEnable;
					return true;
				}
				if (mastery == kMasteryLevel_Master) {
					s_mercantileMasterPerk = bEnable;
					return true;
				}
				return false;
		}
	}

	return false;
}

static bool Cmd_ToggleSkillPerk_Execute(COMMAND_ARGS)
{
	UInt32 actorVal = 0;
	UInt32 mastery = 0;
	UInt32 bEnable = 0;
	result = 0.0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &actorVal, &mastery, &bEnable)) {
		if (ToggleSkillPerk(actorVal, mastery, bEnable ? true : false)) {
			result = 1.0;
		}
	}

	return true;
}

static bool Cmd_GetFactions_Execute(COMMAND_ARGS)
{
	TESActorBase* actor = NULL;
	ArrayID arr = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arr;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &actor)) {
		if (actor == NULL && thisObj && (((TESForm*)thisObj->GetObjectReference())->GetFormType() == kFormType_Creature || ((TESForm*)thisObj->GetObjectReference())->GetFormType() == kFormType_NPC))
			actor = OBLIVION_CAST(((TESForm*)thisObj->GetObjectReference()), TESForm, TESActorBase);

		if (actor) {
			UInt32 curIndex = 0;
			for (BSSimpleList<FACTION_RANK*>* cur = actor->GetFactionList(); cur && cur->m_item; cur = cur->m_pkNext)
				g_ArrayMap.SetElementFormID(arr, curIndex++, cur->m_item->pFaction->GetFormID());
		}
	}

	return true;
}

// swim breath (OBSE's EventManager keeps the overrides; Actor::Update applies them)
static Actor* HighProcessActor(TESObjectREFR* thisObj)
{
	Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
	BaseProcess* process = actor ? actor->GetCurrentAIProcess() : NULL;
	return (process && process->GetProcessLevel() == PROCESS_TYPE_HIGH) ? actor : NULL;
}

static bool Cmd_GetActorSwimBreath_Execute(COMMAND_ARGS)
{
	result = 0;
	if (Actor* actor = HighProcessActor(thisObj))
		result = actor->GetCurrentAIProcess()->GetBreathTimer();
	return true;
}

static bool Cmd_SetActorSwimBreath_Execute(COMMAND_ARGS)
{
	float nuBreath = 0;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &nuBreath))
		return true;
	if (Actor* actor = HighProcessActor(thisObj))
		actor->GetCurrentAIProcess()->SetBreathTimer(nuBreath);
	return true;
}

static bool Cmd_GetActorMaxSwimBreath_Execute(COMMAND_ARGS)
{
	result = 0;
	if (Actor* actor = HighProcessActor(thisObj))
		result = EventManager::GetActorMaxSwimBreath(actor);
	return true;
}

static bool Cmd_SetActorMaxSwimBreath_Execute(COMMAND_ARGS)
{
	float nuMax = 0;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &nuMax))
		return true;
	if (Actor* actor = HighProcessActor(thisObj))
		EventManager::SetActorMaxSwimBreath(actor, nuMax);
	return true;
}

static bool Cmd_OverrideActorSwimBreath_Execute(COMMAND_ARGS)
{
	UInt32 state = 0;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &state))
		return true;
	if (Actor* actor = HighProcessActor(thisObj))
		EventManager::SetActorSwimBreathOverride(actor, state);
	return true;
}

#endif

static ParamInfo kParams_OneNPC[1] =
{
	{	"NPC",	kParamType_NPC,	1	},
};

CommandInfo kCommandInfo_HasSpell =
{
	"HasSpell",
	"hspl",
	0,
	"returns 1 if the actor has the spell",
	1,
	1,
	kParams_OneSpellItem,  //TODO force CS to handle this or change to OneMagicItem
	HANDLER(Cmd_HasSpell_Execute),
	Cmd_Default_Parse,
	HANDLER_EVAL(Cmd_HasSpell_Eval),
	0
};

CommandInfo kCommandInfo_IsDiseased = {
    "IsDiseased",
    "",
    0,
    "Return 1 if given actor is diseased",
    1,
    0,
    NULL,
    HANDLER(Cmd_IsDiseased_Execute),
    Cmd_Default_Parse,
    HANDLER_EVAL(Cmd_IsDiseased_Eval)
};

CommandInfo kCommandInfo_GetMerchantContainer =
{
	"GetMerchantContainer",
	"",
	0,
	"returns the merchant container of the reference",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetMerchantContainer_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_ModActorValue2[2] =
{
	{	"actor value", kParamType_ActorValue, 0 },
	{	"amount", kParamType_Integer, 0 },
};

CommandInfo kCommandInfo_ModActorValue2 =
{
	"ModActorValue2", "ModAV2",
	0,
	"Modify an actor's value in a non-permanent fashion. [player.modabv luck, -10]",
	1, 2, kParams_ModActorValue2,
	HANDLER(Cmd_ModActorValue2_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetActorValueC =
{
	"GetActorValueC", "GetAVC",
	0,
	"Return an actor's value by code",
	1, 1, kParams_OneInt,
	HANDLER(Cmd_GetActorValueC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetBaseActorValueC =
{
	"GetBaseActorValueC", "GetBAVC",
	0,
	"Return an actor's base value by code",
	1, 1, kParams_OneInt,
	HANDLER(Cmd_GetBaseActorValueC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetBaseAVC =
{
	"GetBaseAVC", "",
	0,
	"Return an actor's base value by code",
	1, 1, kParams_OneInt,
	HANDLER(Cmd_GetBaseActorValueC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetModActorValueC[2] =
{
	{	"actor value", kParamType_Integer, 0 },
	{	"amount", kParamType_Integer, 0 },
};

CommandInfo kCommandInfo_SetActorValueC =
{
	"SetActorValueC", "SetAVC",
	0,
	"Set an actor's value by code. ",
	1, 2, kParams_SetModActorValueC,
	HANDLER(Cmd_SetActorValueC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModActorValueC =
{
	"ModActorValueC", "ModAVC",
	0,
	"Modify an actor's value in a non-permanent fashion.",
	1, 2, kParams_SetModActorValueC,
	HANDLER(Cmd_ModActorValue2_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsRefEssential =
{
	"IsRefEssential",
	"",
	0,
	"returns 1 if the calling reference is essential",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsRefEssential_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetRefEssential =
{
	"SetRefEssential",
	"",
	0,
	"changes the calling reference to esential",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_SetRefEssential_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetActorLightAmount =
{
	"GetActorLightAmount",
	"",
	0,
	"returns a float describing the amount of light falling on an actor, or 100 if the actor is not in high/medium-high process",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetActorLightAmount_Execute),
	Cmd_Default_Parse,
	HANDLER_EVAL(Cmd_GetActorLightAmount_Eval),
	0
};

CommandInfo kCommandInfo_SetMerchantContainer =
{
	"SetMerchantContainer",
	"",
	0,
	"sets the merchant container of the reference",
	1,
	1,
	kParams_OneObjectRef,
	HANDLER(Cmd_SetMerchantContainer_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsUnderWater =
{
	"IsUnderWater",
	"",
	0,
	"returns 1 if the object is under the cell's water level",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsUnderWater_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_CopyNPCBodyData[2] =
{
	{	"copy from",	kParamType_NPC,		0	},
	{	"copy to",		kParamType_NPC,		1	},
};

CommandInfo kCommandInfo_CopyHair =
{
	"CopyHair",
	"",
	0,
	"copies hair from source to target",
	0,
	2,
	kParams_CopyNPCBodyData,
	HANDLER(Cmd_CopyHair_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_CopyEyes =
{
	"CopyEyes",
	"",
	0,
	"copies eyes from source to target",
	0,
	2,
	kParams_CopyNPCBodyData,
	HANDLER(Cmd_CopyEyes_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetNPCBodyData[2] =
{
	{	"body data",	kParamType_InventoryObject,	0	},
	{	"base NPC",		kParamType_NPC,				1	},
};

CommandInfo kCommandInfo_SetHair =
{
	"SetHair",
	"",
	0,
	"sets the hair of the NPC",
	0,
	2,
	kParams_SetNPCBodyData,
	HANDLER(Cmd_SetHair_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetEyes =
{
	"SetEyes",
	"",
	0,
	"sets the hair of the NPC",
	0,
	2,
	kParams_SetNPCBodyData,
	HANDLER(Cmd_SetEyes_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_GetActorBaseFlag[1] =
{
	{	"base actor",	kParamType_ActorBase,	1	},
};

static ParamInfo kParams_SetActorBaseFlag[2] =
{
	{	"bool",			kParamType_Integer,		0	},
	{	"base actor",	kParamType_ActorBase,	1	},
};

static ParamInfo kParams_SetPCLevelOffset[4] =
{
	{	"bool",			kParamType_Integer,		0	},
	{	"min level",	kParamType_Integer,		1	},
	{	"max level",	kParamType_Integer,		1	},
	{	"base actor",	kParamType_ActorBase,	1	},
};

CommandInfo kCommandInfo_IsActorRespawning =
{
	"IsActorRespawning",
	"",
	0,
	"returns true if the actor respawns",
	0,
	1,
	kParams_GetActorBaseFlag,
	HANDLER(Cmd_IsActorRespawning_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsPCLevelOffset =
{
	"IsPCLevelOffset",
	"",
	0,
	"returns true if the actor's level is relative to the player's level",
	0,
	1,
	kParams_GetActorBaseFlag,
	HANDLER(Cmd_IsPCLevelOffset_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_HasLowLevelProcessing =
{
	"HasLowLevelProcessing",
	"HasLowLevProc",
	0,
	"returns true if the actor has low level processing",
	0,
	1,
	kParams_GetActorBaseFlag,
	HANDLER(Cmd_HasLowLevelProcessing_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsSummonable =
{
	"IsSummonable",
	"",
	0,
	"returns true if the actor is summonable",
	0,
	1,
	kParams_GetActorBaseFlag,
	HANDLER(Cmd_IsSummonable_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_HasNoPersuasion =
{
	"HasNoPersuasion",
	"",
	0,
	"returns true if the actor has no persuasion",
	0,
	1,
	kParams_GetActorBaseFlag,
	HANDLER(Cmd_HasNoPersuasion_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_CanCorpseCheck =
{
	"CanCorpseCheck",
	"",
	0,
	"returns true if the actor can corpse check",
	0,
	1,
	kParams_GetActorBaseFlag,
	HANDLER(Cmd_CanCorpseCheck_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsFemale =
{
	"IsFemale", "",
	0,
	"returns true if the actor is female",
	0,
	1,
	kParams_GetActorBaseFlag,
	HANDLER(Cmd_IsFemale_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_COMMAND(GetActorBaseLevel, returns the level or level offset of the specified actor, 0, 1, kParams_GetActorBaseFlag);

CommandInfo kCommandInfo_GetActorMinLevel =
{
	"GetActorMinLevel",
	"GetMinLevel",
	0,
	"returns the minimum level of the actor",
	0,
	1,
	kParams_GetActorBaseFlag,
	HANDLER(Cmd_GetActorMinLevel_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetActorMaxLevel =
{
	"GetActorMaxLevel",
	"GetMaxLevel",
	0,
	"returns the maximum level of the actor",
	0,
	1,
	kParams_GetActorBaseFlag,
	HANDLER(Cmd_GetActorMaxLevel_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetFemale =
{
	"SetFemale",
	"",
	0,
	"toggles female flag on the actor",
	0,
	2,
	kParams_SetActorBaseFlag,
	HANDLER(Cmd_SetFemale_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetActorRespawns =
{
	"SetActorRespawns",
	"",
	0,
	"toggles respawn flag on the actor",
	0,
	2,
	kParams_SetActorBaseFlag,
	HANDLER(Cmd_SetActorRespawns_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetLowLevelProcessing =
{
	"SetLowLevelProcessing",
	"SetLowLevProc",
	0,
	"toggles low level processing flag on the actor",
	0,
	2,
	kParams_SetActorBaseFlag,
	HANDLER(Cmd_SetLowLevelProcessing_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetSummonable =
{
	"SetSummonable",
	"",
	0,
	"toggles summonable flag on the actor",
	0,
	2,
	kParams_SetActorBaseFlag,
	HANDLER(Cmd_SetSummonable_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetNoPersuasion =
{
	"SetNoPersuasion",
	"",
	0,
	"toggles no persuasion flag on the actor",
	0,
	2,
	kParams_SetActorBaseFlag,
	HANDLER(Cmd_SetNoPersuasion_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetCanCorpseCheck =
{
	"SetCanCorpseCheck",
	"SetCorpseCheck",
	0,
	"toggles can corpse check flag on the actor",
	0,
	2,
	kParams_SetActorBaseFlag,
	HANDLER(Cmd_SetCanCorpseCheck_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetPCLevelOffset =
{
	"SetPCLevelOffset",
	"",
	0,
	"toggles PC level offset flag and optionally sets min/max levels",
	0,
	4,
	kParams_SetPCLevelOffset,
	HANDLER(Cmd_SetPCLevelOffset_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetHorse =
{
	"GetHorse", "",
	0,
	"returns a reference to the horse currently ridden by the calling actor",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetHorse_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetRace =
{
	"GetRace",
	"",
	0,
	"returns the race of the specified NPC",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_GetRace_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetHair =
{
	"GetHair",
	"",
	0,
	"returns the refID of the NPC's hair",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_GetHair_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_OneIntOneOptionalNPC[2] =
{
	{	"RGB value",	kParamType_Integer,	0	},
	{	"NPC",			kParamType_NPC,		1	},
};

CommandInfo kCommandInfo_GetHairColor =
{
	"GetHairColor",
	"",
	0,
	"returns the R G or B value of the NPC's hair color",
	0,
	2,
	kParams_OneIntOneOptionalNPC,
	HANDLER(Cmd_GetHairColor_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetEyes =
{
	"GetEyes",
	"",
	0,
	"returns the refID of the NPC's eyes",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_GetEyes_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_COMMAND(GetEquippedItems,
			   "returns an array containing the calling actor's equipped items",
			   1, 0, NULL);

DEFINE_COMMAND(GetBaseAV2, 	"returns the base actor value without magical modifiers (DEPRECATED)", 1, 1, kParams_OneActorValue);
CommandInfo kCommandInfo_GetBaseAV2C =
{
	"GetBaseAV2C",
	"",
	0,
	"returns the base actor value without magical modifiers",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetBaseAV2_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};


DEFINE_COMMAND_CONDITIONAL(GetBaseAV3, "returns the base actor value without magical modifiers", 1, 1, kParams_OneActorValue);
CommandInfo kCommandInfo_GetBaseAV3C =
{
	"GetBaseAV3C",
	"",
	0,
	"returns the base actor value without magical modifiers",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetBaseAV3_Execute),
	Cmd_Default_Parse,
	HANDLER_EVAL(Cmd_GetBaseAV3_Eval),
	0
};

static ParamInfo kParams_ToggleSpecialAnim[3] =
{
	{	"animPath",		kParamType_String,		0	},
	{	"bToggleOn",	kParamType_Integer,		0	},
	{	"actor base",	kParamType_ActorBase,	1	},
};

DEFINE_COMMAND(ToggleSpecialAnim, adds or removes a special anim from an actor, 0, 3, kParams_ToggleSpecialAnim);
DEFINE_COMMAND(GetSpecialAnims, returns an array of special anims for an actor, 0, 1, kParams_OneOptionalActorBase);

DEFINE_COMMAND(GetActorAlpha, returns the actors alpha, 1, 0, NULL);

static ParamInfo kParams_SetCanCastPower[2] =
{
	{	"greater power",	kParamType_SpellItem,	0	},
	{	"bCanCast",			kParamType_Integer,		1	},
};

DEFINE_COMMAND(CanCastPower, returns 1 if the actor is allowed to cast the greater power, 1, 1, kParams_OneSpellItem);
DEFINE_COMMAND(SetCanCastPower, allows or disallows the actor from casting the greater power, 1, 2, kParams_SetCanCastPower);

DEFINE_COMMAND(GetUsedPowers, "returns an array containing info about the greater powers an actor has used", 1, 0, NULL);

static ParamInfo kParams_SetPowerTimer[2] =
{
	{	"greater power",	kParamType_SpellItem,	0	},
	{	"timer",			kParamType_Float,		0	},
};

DEFINE_COMMAND(SetPowerTimer, "sets the time until a power becomes castable again", 1, 2, kParams_SetPowerTimer);

CommandInfo kCommandInfo_GetPlayerSpellCount =
{
	"GetPlayerSpellCount",
	"GetSpellCount",
	0,
	"returns the number of spells in the player's spell list",
	0,
	0,
	NULL,
	HANDLER(Cmd_GetSpellCount_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthPlayerSpell =
{
	"GetNthPlayerSpell",
	"GetNthSpell",
	0,
	"returns the spell at the specified slot in the list",
	0,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetNthSpell_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_RemoveAllSpells =
{
	"RemoveAllSpells",
	"RemSpells",
	0,
	"removes all of the spells from the reference",
	1,
	0,
	0,
	HANDLER(Cmd_RemoveAllSpells_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_COMMAND(GetAllies, returns an actors allies in combat, 1, 0, NULL);
DEFINE_COMMAND(GetTargets, returns an actors targets in combat, 1, 0, NULL);
DEFINE_COMMAND(GetSelectedSpells, returns an actors selected spells in combat, 1, 0, NULL);
DEFINE_COMMAND(GetCombatSpells, returns an actors spell list in combat, 1, 0, NULL);

static ParamInfo kParams_PlayIdle[2] =
{
	{	"idle form",  kParamType_InventoryObject, 0},
	{	"force idle", kParamType_Integer, 1},
};

DEFINE_COMMAND(PlayIdle, plays a specific idle on the calling actor, 1, 2, kParams_PlayIdle);

DEFINE_COMMAND(GetHighActors, returns all high process actors, 0, 0, NULL);
DEFINE_COMMAND(GetMiddleHighActors, returns all middle-high process actors, 0, 0, NULL);

static ParamInfo kParams_ToggleSkillPerk[3] =
{
	{	"skill",	kParamType_ActorValue,	0	},
	{	"mastery",	kParamType_Integer,		0	},
	{	"bEnable",	kParamType_Integer,		0	},
};

DEFINE_COMMAND(ToggleSkillPerk, toggles a skill perk on or off, 0, 3, kParams_ToggleSkillPerk);

DEFINE_COMMAND(CopyRace, sets the race of the calling npc, 1, 1, kParams_OneNPC);

static ParamInfo kParams_GetFactions[1] =
{
	{	"actor", kParamType_ActorBase, 1}
};

DEFINE_COMMAND(GetFactions, gets the factions of the calling actor, 0, 1, kParams_GetFactions);
DEFINE_COMMAND(GetLowActors, returns all low process actors, 0, 0, NULL);

DEFINE_COMMAND(GetActorSwimBreath, returns an actors breath left in seconds, 1, 0, NULL);
DEFINE_COMMAND(SetActorSwimBreath, sets an actors breath left in seconds, 1, 1, kParams_OneFloat);

DEFINE_COMMAND(GetActorMaxSwimBreath, returns an actors maximum breath in seconds, 1, 0, NULL);
DEFINE_COMMAND(SetActorMaxSwimBreath, sets an actors maximum breath in seconds, 1, 1, kParams_OneFloat);

DEFINE_COMMAND(OverrideActorSwimBreath, overrides breath behaviour with a few possible options, 1, 1, kParams_OneInt);

DEFINE_COMMAND_CONDITIONAL(IsNaked, "Return 1 if the actor doesn't have a lowerbody model equipped, or an upperbody with argument 1, 0 otherwise" , 1, 1, kParams_OneOptionalInt);
