#include "OBSE/obse_prefix.h"
#include "OBSE/Commands_AI.h"
#include "OBSE/Script.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/ScriptUtils.h"

#if OBLIVION

#include "OBSE/GameObjects.h"
#include "OBSE/GameExtraData.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameForms.h"
#include "OBSE/InternalSerialization.h"
#include "OBSE/Access.h"
#include "TESShared/TESNPC.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/ExpressionEvaluator.h"
#include "OBSE/StringVar.h"
#include "OBSE/Utilities.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/SummonCreatureEffect.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/Animation.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESAnimGroupDef.h"
#include "BSHavok/bhkCharacterController.h"
#include <algorithm>
#include <string>

// game's procedure name table (PROCEDURE_XXX)
extern const char* g_apszProcedureNames[44];

template <class T> static T* GetXData(ExtraDataList* list, UInt8 type) { return static_cast<T*>(list->GetExtraData(type)); }

// OBSE Visitor::Count: nodes up to the first empty item
template <class T> static UInt32 ListCount(BSSimpleList<T*>* list)
{
	UInt32 count = 0;
	for (; list && list->m_item; list = list->m_pkNext)
		count++;
	return count;
}

// OBSE Visitor::GetNthInfo
template <class T> static T* ListNth(BSSimpleList<T*>* list, UInt32 n)
{
	UInt32 count = 0;
	while (list && count < n && list->m_item) {
		count++;
		list = list->m_pkNext;
	}
	return (count == n && list) ? list->m_item : NULL;
}

// TESAIForm services (OBSE kService_XXX)
enum
{
	kService_Weapons	= 1 << 0,
	kService_Armor		= 1 << 1,
	kService_Clothing	= 1 << 2,
	kService_Books		= 1 << 3,
	kService_Ingredients= 1 << 4,
	kService_Lights		= 1 << 7,
	kService_Apparatus	= 1 << 8,
	kService_Misc		= 1 << 10,
	kService_Spells		= 1 << 11,
	kService_MagicItems = 1 << 12,
	kService_Potions	= 1 << 13,
	kService_Training	= 1 << 14,
	kService_Recharge	= 1 << 16,
	kService_Repair		= 1 << 17,
};

static AIDATA& AIDataOf(TESAIForm* ai) { return PRIV(ai, TESAIForm_AIData); }

static bool OffersServices(TESAIForm* ai, UInt32 serviceMask)
{
	return (AIDataOf(ai).iServiceFlags & serviceMask) == serviceMask;
}

// changes aren't saved
static void SetOffersServices(TESAIForm* ai, UInt32 serviceMask, bool bOffersService, bool bClearServices = false)
{
	UInt32& serviceFlags = AIDataOf(ai).iServiceFlags;
	if (bClearServices)
		serviceFlags = 0;
	if (bOffersService)
		serviceFlags |= serviceMask;
	else
		serviceFlags &= ~serviceMask;
}

static BSSimpleList<TESPackage*>* PackageListOf(TESAIForm* ai)
{
	return &PRIV(&PRIV(ai, TESAIForm_AIPackList), PackageList_listPackages);
}

// HighProcess state queries (OBSE HighProcess::IsAttacking etc.)
static bool IsAttacking(HighProcess* proc)
{
	ANIMATION_ACTION action = proc->GetAnimAction();
	return action >= ANIM_ACTION_ATTACK && action <= ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED;
}
static bool IsBlocking(HighProcess* proc) { return proc->GetAnimAction() == ANIM_ACTION_BLOCK; }
static bool IsRecoiling(HighProcess* proc) { return proc->GetAnimAction() == ANIM_ACTION_RECOIL; }
static bool IsStaggered(HighProcess* proc) { return proc->GetAnimAction() == ANIM_ACTION_STAGGER; }
static bool IsDodging(HighProcess* proc) { return proc->GetAnimAction() == ANIM_ACTION_DODGE; }

enum
{
	kMovement_Forward =		0x0001,
	kMovement_Backward =	0x0002,
	kMovement_Left =		0x0004,
	kMovement_Right =		0x0008,
	kMovement_TurnLeft =	0x0010,
	kMovement_TurnRight =	0x0020,
};

static bhkCharacterController* GetCharacterController(MiddleHighProcess* proc)
{
	return proc->GetCharController();
}

// OBSE ActorAnimData::FindAnimInRange / PathsInclude over the five current sequences
static bool FindAnimInRange(Animation* animData, UInt32 lowBound, UInt32 highBound = -1)
{
	if (highBound == -1)
		highBound = lowBound;

	BSAnimGroupSequence** seqs = PRIV(animData, Animation_pCurrentSequence);
	for (UInt32 idx = 0; idx < 5; idx++)
	{
		BSAnimGroupSequence* anim = seqs[idx];
		if (anim && anim->GetAnimGroup()) {
			UInt8 group = (UInt8)anim->GetAnimGroup()->GetAnimGroupType();
			if (group >= lowBound && group <= highBound)
				return true;
		}
	}
	return false;
}

static bool ci_equals(char ch1, char ch2)
{
	return tolower((unsigned char)ch1) == tolower((unsigned char)ch2);
}

static bool PathsInclude(Animation* animData, const char* subString)
{
	bool found = false;
	std::string subStr(subString);

	BSAnimGroupSequence** seqs = PRIV(animData, Animation_pCurrentSequence);
	for (UInt32 idx = 0; idx < 5 && !found; idx++)
	{
		BSAnimGroupSequence* anim = seqs[idx];
		if (anim && anim->GetName())
		{
			std::string pathStr(anim->GetName());
			found = (std::search(pathStr.begin(), pathStr.end(), subStr.begin(), subStr.end(), ci_equals) != pathStr.end());
		}
	}
	return found;
}

// OBSE Actor::GetCurrentPackage
static TESPackage* GetActorCurrentPackage(Actor* actor)
{
	TESPackage* pkg = NULL;
	BaseProcess* process = actor->GetCurrentAIProcess();
	if (process)
	{
		pkg = process->GetPackageThatIsRunning();
		// non-created packages may be overridden by an ExtraPackage
		if (pkg && !pkg->GetIsCreated())
		{
			ExtraPackage* xPkg = GetXData<ExtraPackage>(actor->GetExtra(), EXTRA_PACKAGE);
			if (xPkg && xPkg->pPack)
				pkg = xPkg->pPack;
		}
	}
	return pkg;
}

static bool Cmd_GetNumFollowers_Execute(COMMAND_ARGS)
{
	result = 0;

	if (!thisObj)
		return true;

	ExtraFollower* xFollower = GetXData<ExtraFollower>(thisObj->GetExtra(), EXTRA_FOLLOWER);
	if (xFollower)
		result = ListCount(xFollower->pActorlist);

	return true;
}

static bool Cmd_GetNthFollower_Execute(COMMAND_ARGS)
{
	UInt32 idx = 0;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &idx))
		return true;

	else if (!thisObj)
		return true;

	ExtraFollower* xFollowers = GetXData<ExtraFollower>(thisObj->GetExtra(), EXTRA_FOLLOWER);
	if (xFollowers)
	{
		Actor* follower = ListNth(xFollowers->pActorlist, idx);
		if (follower)
			*refResult = follower->GetFormID();
	}

	return true;
}

static bool Cmd_GetFollowers_Execute(COMMAND_ARGS)
{
	if (!ExpressionEvaluator::Active())
	{
		ShowRuntimeError(scriptObj, "GetFollowers cannot be called within a Set statement.");
		return true;
	}

	UInt32 arrID = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arrID;

	if (!thisObj)
		return true;

	// get normal followers
	ExtraFollower* xFollowers = GetXData<ExtraFollower>(thisObj->GetExtra(), EXTRA_FOLLOWER);
	UInt32 arrIdx = 0;
	if (xFollowers)
	{
		for (BSSimpleList<Actor*>* cur = xFollowers->pActorlist; cur; cur = cur->m_pkNext)
		{
			if (!cur->m_item)
				continue;
			g_ArrayMap.SetElementFormID(arrID, arrIdx++, cur->m_item->GetFormID());
		}
	}

	// get summons
	MagicTarget* target = thisObj->GetMagicTarget();
	if (target)
	{
		for (BSSimpleList<ActiveEffect*>* node = target->GetActiveEffectList(); node; node = node->m_pkNext)
		{
			if (!node->m_item)
				continue;

			SummonCreatureEffect* summon = OBLIVION_CAST(node->m_item, ActiveEffect, SummonCreatureEffect);
			if (summon && summon->GetSummonedCreature())
				g_ArrayMap.SetElementFormID(arrID, arrIdx++, summon->GetSummonedCreature()->GetFormID());
		}
	}

	return true;
}

static bool Cmd_GetNumDetectedActors_Execute(COMMAND_ARGS)
{
	result = 0;
	HighProcess* hiProc = NULL;
	Actor* actor = dynamic_cast<Actor*>((TESObjectREFR*)(thisObj));
	if (actor)
		hiProc = dynamic_cast<HighProcess*>(actor->GetCurrentAIProcess());

	if (hiProc && hiProc->pDetectedActorList)
		result = ListCount(hiProc->pDetectedActorList);

	if (IsConsoleMode())
		Console_Print("Num Detected Actors: %.0f", result);

	return true;
}

static bool Cmd_GetNthDetectedActor_Execute(COMMAND_ARGS)
{
	UInt32 whichN = 0;
	HighProcess* hiProc = NULL;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &whichN))
		return true;

	Actor* actor = dynamic_cast<Actor*>((TESObjectREFR*)(thisObj));
	if (actor)
		hiProc = dynamic_cast<HighProcess*>(actor->GetCurrentAIProcess());

	if (hiProc && hiProc->pDetectedActorList)
	{
		DetectionState* data = ListNth(hiProc->pDetectedActorList, whichN);
		if (data && data->pActor)
		{
			*refResult = data->pActor->GetFormID();
			if (IsConsoleMode())
				PrintItemType(data->pActor->GetObjectReference());
		}
	}

	return true;
}

class DetectedActorFinder
{
public:
	Actor* m_actorToFind = NULL;
	DetectedActorFinder(Actor* actor) : m_actorToFind(actor)
		{ }
	bool Accept(DetectionState* data)
	{
		if (data->pActor && data->pActor->GetFormID() == m_actorToFind->GetFormID())
			return true;

		return false;
	}
};

static bool Cmd_SetDetectionState_Execute(COMMAND_ARGS)
{
	HighProcess* hiProc = NULL;
	Actor* actor = NULL;
	UInt32 detectLevel = 0;
	result = 0;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &actor, &detectLevel))
		return true;

	Actor* callingActor = dynamic_cast<Actor*>((TESObjectREFR*)(thisObj));
	if (callingActor)
		hiProc = dynamic_cast<HighProcess*>(callingActor->GetCurrentAIProcess());

	if (hiProc && hiProc->pDetectedActorList && detectLevel < DETECTION_COUNT)
	{
		DetectedActorFinder finder(actor);
		for (BSSimpleList<DetectionState*>* node = hiProc->pDetectedActorList; node; node = node->m_pkNext)
		{
			if (node->m_item && finder.Accept(node->m_item))
			{
				node->m_item->eDetectionLevel = (DETECTION_LEVEL)detectLevel;
				break;
			}
		}
	}

	return true;
}

static bool GetServiceFlag_Execute(COMMAND_ARGS, UInt32 whichService)
{
	TESNPC* npc = NULL;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &npc))
		return false;
	if (!npc && thisObj)
		npc = dynamic_cast<TESNPC*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));

	if (npc)
		return OffersServices(npc, whichService);
	else
		return false;
}

static bool Cmd_OffersWeapons_Execute(COMMAND_ARGS)
{
	result = GetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Weapons) ? 1 : 0;
	return true;
}

static bool Cmd_OffersArmor_Execute(COMMAND_ARGS)
{
	result = GetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Armor) ? 1 : 0;
	return true;
}

static bool Cmd_OffersBooks_Execute(COMMAND_ARGS)
{
	result = GetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Books) ? 1 : 0;
	return true;
}

static bool Cmd_OffersClothing_Execute(COMMAND_ARGS)
{
	result = GetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Clothing) ? 1 : 0;
	return true;
}

static bool Cmd_OffersIngredients_Execute(COMMAND_ARGS)
{
	result = GetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Ingredients) ? 1 : 0;
	return true;
}

static bool Cmd_OffersLights_Execute(COMMAND_ARGS)
{
	result = GetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Lights) ? 1 : 0;
	return true;
}

static bool Cmd_OffersApparatus_Execute(COMMAND_ARGS)
{
	result = GetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Apparatus) ? 1 : 0;
	return true;
}

static bool Cmd_OffersMiscItems_Execute(COMMAND_ARGS)
{
	result = GetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Misc) ? 1 : 0;
	return true;
}

static bool Cmd_OffersSpells_Execute(COMMAND_ARGS)
{
	result = GetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Spells) ? 1 : 0;
	return true;
}

static bool Cmd_OffersMagicItems_Execute(COMMAND_ARGS)
{
	result = GetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_MagicItems) ? 1 : 0;
	return true;
}

static bool Cmd_OffersPotions_Execute(COMMAND_ARGS)
{
	result = GetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Potions) ? 1 : 0;
	return true;
}

static bool Cmd_OffersTraining_Execute(COMMAND_ARGS)
{
	result = GetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Training) ? 1 : 0;
	return true;
}

static bool Cmd_OffersRecharging_Execute(COMMAND_ARGS)
{
	result = GetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Recharge) ? 1 : 0;
	return true;
}

static bool Cmd_OffersRepair_Execute(COMMAND_ARGS)
{
	result = GetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Repair) ? 1 : 0;
	return true;
}

static bool Cmd_GetTrainerSkill_Execute(COMMAND_ARGS)
{
	TESNPC* npc = NULL;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &npc))
		return true;
	if (!npc && thisObj)
		npc = dynamic_cast<TESNPC*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));

	if (npc && OffersServices(npc, kService_Training))
		result = AIDataOf(npc).cTrainingSkill + kActorVal_Armorer;

	return true;
}

static bool Cmd_GetTrainerLevel_Execute(COMMAND_ARGS)
{
	TESNPC* npc = NULL;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &npc))
		return true;
	if (!npc && thisObj)
		npc = dynamic_cast<TESNPC*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));

	if (npc && OffersServices(npc, kService_Training))
		result = AIDataOf(npc).cTrainingLevel;

	return true;
}

static bool Cmd_OffersServicesC_Execute(COMMAND_ARGS)
{
	TESNPC* npc = NULL;
	UInt32 serviceMask = 0;
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &serviceMask, &npc))
		return true;

	if (!npc && thisObj)
		npc = dynamic_cast<TESNPC*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));

	if (serviceMask && npc && OffersServices(npc, serviceMask))
		result = 1;
	else
		result = 0;

	return true;
}

static void SetServiceFlag_Execute(COMMAND_ARGS, UInt32 whichService)
{
	TESNPC* npc = NULL;
	UInt32 bSetFlag = 0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &bSetFlag, &npc))
	{
		if (!npc && thisObj)
			npc = dynamic_cast<TESNPC*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));

		if (npc)
		{
			SetOffersServices(npc, whichService, bSetFlag ? true : false);
		}
	}
}

static bool Cmd_SetOffersWeapons_Execute(COMMAND_ARGS)
{
	SetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Weapons);
	return true;
}

static bool Cmd_SetOffersArmor_Execute(COMMAND_ARGS)
{
	SetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Armor);
	return true;
}

static bool Cmd_SetOffersClothing_Execute(COMMAND_ARGS)
{
	SetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Clothing);
	return true;
}

static bool Cmd_SetOffersBooks_Execute(COMMAND_ARGS)
{
	SetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Books);
	return true;
}

static bool Cmd_SetOffersIngredients_Execute(COMMAND_ARGS)
{
	SetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Ingredients);
	return true;
}

static bool Cmd_SetOffersLights_Execute(COMMAND_ARGS)
{
	SetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Lights);
	return true;
}

static bool Cmd_SetOffersApparatus_Execute(COMMAND_ARGS)
{
	SetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Apparatus);
	return true;
}

static bool Cmd_SetOffersMiscItems_Execute(COMMAND_ARGS)
{
	SetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Misc);
	return true;
}

static bool Cmd_SetOffersPotions_Execute(COMMAND_ARGS)
{
	SetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Potions);
	return true;
}

static bool Cmd_SetOffersSpells_Execute(COMMAND_ARGS)
{
	SetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Spells);
	return true;
}

static bool Cmd_SetOffersMagicItems_Execute(COMMAND_ARGS)
{
	SetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_MagicItems);
	return true;
}

static bool Cmd_SetOffersTraining_Execute(COMMAND_ARGS)
{
	SetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Training);
	return true;
}

static bool Cmd_SetOffersRecharging_Execute(COMMAND_ARGS)
{
	SetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Recharge);
	return true;
}

static bool Cmd_SetOffersRepair_Execute(COMMAND_ARGS)
{
	SetServiceFlag_Execute(PASS_COMMAND_ARGS, kService_Repair);
	return true;
}

static bool Cmd_GetServicesMask_Execute(COMMAND_ARGS)
{
	TESNPC* npc = NULL;
	result = 0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &npc))
	{
		if (!npc && thisObj)
			npc = dynamic_cast<TESNPC*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));
		if (npc)
			result = AIDataOf(npc).iServiceFlags;
	}
	return true;
}

static bool Cmd_SetServicesMask_Execute(COMMAND_ARGS)
{
	TESNPC* npc = NULL;
	UInt32 serviceMask = 0;

	result = 0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &serviceMask, &npc))
	{
		if (!npc && thisObj)
			npc = dynamic_cast<TESNPC*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));
		if (npc)
		{
			SetOffersServices(npc, serviceMask, true, true);
		}
	}
	return true;
}

static bool Cmd_SetTrainerSkill_Execute(COMMAND_ARGS)
{
	TESNPC* npc = NULL;
	UInt32 actorVal = 0;

	result = 0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &actorVal, &npc))
	{
		if (!npc && thisObj)
			npc = dynamic_cast<TESNPC*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));
		if (npc && actorVal >= kActorVal_Armorer && actorVal <= kActorVal_Speechcraft)
		{
			AIDataOf(npc).cTrainingSkill = actorVal - kActorVal_Armorer;
		}
	}
	return true;
}

static bool Cmd_SetTrainerLevel_Execute(COMMAND_ARGS)
{
	TESNPC* npc = NULL;
	UInt32 nuLevel = 0;

	result = 0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &nuLevel, &npc))
	{
		if (!npc && thisObj)
			npc = dynamic_cast<TESNPC*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));
		if (npc)
		{
			AIDataOf(npc).cTrainingLevel = nuLevel;
		}
	}
	return true;
}

static bool Cmd_GetNumPackages_Execute(COMMAND_ARGS)
{
	TESActorBase* actorBase = NULL;
	result = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &actorBase))
	{
		if (!actorBase && thisObj)
			actorBase = dynamic_cast<TESActorBase*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));
		if (actorBase)
			result = ListCount(PackageListOf(actorBase));
	}
	return true;
}

static bool Cmd_GetNthPackage_Execute(COMMAND_ARGS)
{
	TESActorBase* actorBase = NULL;
	UInt32 whichPackage = 0;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &whichPackage, &actorBase))
	{
		if (!actorBase && thisObj)
			actorBase = dynamic_cast<TESActorBase*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));
		if (actorBase)
		{
			TESPackage* pkg = ListNth(PackageListOf(actorBase), whichPackage);
			if (pkg)
				*refResult = pkg->GetFormID();
		}
	}
	return true;
}

static HighProcess* ExtractHighProcess(TESObjectREFR* thisObj)
{
	HighProcess* hiProc = NULL;
	MobileObject* mob = dynamic_cast<MobileObject*>((TESObjectREFR*)(thisObj));
	if (mob)
		hiProc = dynamic_cast<HighProcess*>(mob->GetCurrentAIProcess());

	return hiProc;
}

static bool Cmd_IsAttacking_Execute(COMMAND_ARGS)
{
	result = 0;
	HighProcess* hiProc = ExtractHighProcess(thisObj);
	if (hiProc)
		result = IsAttacking(hiProc) ? 1 : 0;

	return true;
}

static bool Cmd_IsBlocking_Execute(COMMAND_ARGS)
{
	result = 0;
	HighProcess* hiProc = ExtractHighProcess(thisObj);
	if (hiProc)
		result = IsBlocking(hiProc) ? 1 : 0;

	return true;
}

static bool Cmd_IsRecoiling_Execute(COMMAND_ARGS)
{
	result = 0;
	HighProcess* hiProc = ExtractHighProcess(thisObj);
	if (hiProc)
		result = IsRecoiling(hiProc) ? 1 : 0;

	return true;
}

static bool Cmd_IsDodging_Execute(COMMAND_ARGS)
{
	result = 0;
	HighProcess* hiProc = ExtractHighProcess(thisObj);
	if (hiProc)
		result = IsDodging(hiProc) ? 1 : 0;

	return true;
}

static bool Cmd_IsStaggered_Execute(COMMAND_ARGS)
{
	result = 0;
	HighProcess* hiProc = ExtractHighProcess(thisObj);
	if (hiProc)
		result = IsStaggered(hiProc) ? 1 : 0;

	return true;
}

static bool IsMovementFlagSet_Execute(TESObjectREFR* thisObj, UInt32 flag)
{
	HighProcess* hiProc = ExtractHighProcess(thisObj);
	if (hiProc && (hiProc->GetMoveMode() & flag) == flag)
		return true;
	else
		return false;
}

static bool Cmd_IsMovingForward_Execute(COMMAND_ARGS)
{
	result = IsMovementFlagSet_Execute(thisObj, kMovement_Forward) ? 1 : 0;
	return true;
}

static bool Cmd_IsMovingBackward_Execute(COMMAND_ARGS)
{
	result = IsMovementFlagSet_Execute(thisObj, kMovement_Backward) ? 1 : 0;
	return true;
}

static bool Cmd_IsMovingLeft_Execute(COMMAND_ARGS)
{
	result = IsMovementFlagSet_Execute(thisObj, kMovement_Left) ? 1 : 0;
	return true;
}

static bool Cmd_IsMovingRight_Execute(COMMAND_ARGS)
{
	result = IsMovementFlagSet_Execute(thisObj, kMovement_Right) ? 1 : 0;
	return true;
}

static bool Cmd_IsTurningLeft_Execute(COMMAND_ARGS)
{
	result = IsMovementFlagSet_Execute(thisObj, kMovement_TurnLeft) ? 1 : 0;
	return true;
}

static bool Cmd_IsTurningRight_Execute(COMMAND_ARGS)
{
	result = IsMovementFlagSet_Execute(thisObj, kMovement_TurnRight) ? 1 : 0;
	return true;
}

static bool Cmd_IsInAir_Execute(COMMAND_ARGS)
{
	result = 0;
	HighProcess* hiProc = ExtractHighProcess(thisObj);
	if (hiProc)
	{
		bhkCharacterController* ctrlr = GetCharacterController(hiProc);
		if (ctrlr && ctrlr->GetState() == HK_CHARACTER_IN_AIR)
			result = 1;
	}

	return true;
}

static bool Cmd_IsJumping_Execute(COMMAND_ARGS)
{
	result = 0;
	HighProcess* hiProc = ExtractHighProcess(thisObj);
	if (hiProc)
	{
		bhkCharacterController* ctrlr = GetCharacterController(hiProc);
		if (ctrlr && ctrlr->GetState() == HK_CHARACTER_JUMPING)
			result = 1;
	}

	return true;
}

static bool Cmd_IsOnGround_Execute(COMMAND_ARGS)
{
	result = 0;
	HighProcess* hiProc = ExtractHighProcess(thisObj);
	if (hiProc)
	{
		bhkCharacterController* ctrlr = GetCharacterController(hiProc);
		if (ctrlr && ctrlr->GetState() == HK_CHARACTER_ON_GROUND)
			result = 1;
	}

	return true;
}

static bool Cmd_IsFlying_Execute(COMMAND_ARGS)
{
	result = 0;
	HighProcess* hiProc = ExtractHighProcess(thisObj);
	if (hiProc)
	{
		bhkCharacterController* ctrlr = GetCharacterController(hiProc);
		if (ctrlr && ctrlr->GetState() == HK_CHARACTER_FLYING)
			result = 1;
	}

	return true;
}

static bool Cmd_GetFallTimer_Execute(COMMAND_ARGS)
{
	result = 0;

	HighProcess* hiProc = ExtractHighProcess(thisObj);
	if (hiProc)
	{
		bhkCharacterController* ctrlr = GetCharacterController(hiProc);
		if (ctrlr)
			result = ctrlr->fDamageTime;
	}

	return true;
}

static MiddleHighProcess* ExtractMiddleHighProcess(TESObjectREFR* thisObj)
{
	MiddleHighProcess* proc = NULL;
	MobileObject* mob = dynamic_cast<MobileObject*>((TESObjectREFR*)(thisObj));
	if (mob)
		proc = dynamic_cast<MiddleHighProcess*>(mob->GetCurrentAIProcess());

	return proc;
}

static Animation* GetActorAnimData(TESObjectREFR* callingObj)
{
	if (callingObj == pPlayer && !pPlayer->Is3rdPerson())
		return PRIV(pPlayer, PlayerCharacter_p1stPersonAnimation);
	else
	{
		MiddleHighProcess* proc = ExtractMiddleHighProcess(callingObj);
		if (proc)
			return proc->GetAnimation();
	}

	return NULL;
}

static bool Cmd_IsPowerAttacking_Execute(COMMAND_ARGS)
{
	result = 0;
	Animation* animData = GetActorAnimData(thisObj);
	if (animData)
	{
		if (FindAnimInRange(animData, ANIM_GROUP_ATTACK_NORMAL_POWER, ANIM_GROUP_ATTACK_RIGHT_POWER))
			result = 1;
	}
	return true;
}

static bool Cmd_IsCasting_Execute(COMMAND_ARGS)
{
	result = 0;
	Animation* animData = GetActorAnimData(thisObj);
	if (animData)
	{
		if (FindAnimInRange(animData, ANIM_GROUP_CAST_SELF, ANIM_GROUP_CAST_TARGET_ALT))
			result = 1;
	}
	return true;
}

static bool Cmd_IsAnimGroupPlaying_Execute(COMMAND_ARGS)
{
	UInt32 whichGroup = -1;
	result = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &whichGroup))
		return true;
	else if (whichGroup > ANIM_GROUP_COUNT)
		return true;

	Animation* animData = GetActorAnimData(thisObj);
	if (animData)
		result = (FindAnimInRange(animData, whichGroup)) ? 1 : 0;

	return true;
}

static bool Cmd_AnimPathIncludes_Execute(COMMAND_ARGS)
{
	char subStr[512] = { 0 };
	result = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &subStr))
		return true;

	Animation* animData = GetActorAnimData(thisObj);
	if (animData)
		result = (PathsInclude(animData, subStr)) ? 1 : 0;

	return true;
}

static bool Cmd_GetProcessLevel_Execute(COMMAND_ARGS)
{
	result = -1;
	if (thisObj)
	{
		MobileObject* mob = dynamic_cast<MobileObject*>((TESObjectREFR*)(thisObj));
		if (mob && mob->GetCurrentAIProcess())
			result = mob->GetCurrentAIProcess()->GetProcessLevel();
	}
	return true;
}

/*******************************************************
* OBSE TESPackage helpers over the decomp's package, schedule, location and target
*******************************************************/

enum
{
	kPackageFlag_OffersServices =			1 << 0,
	kPackageFlag_MustReachLocation =		1 << 1,
	kPackageFlag_MustComplete =				1 << 2,
	kPackageFlag_LockDoorsAtStart =			1 << 3,
	kPackageFlag_LockDoorsAtEnd =			1 << 4,
	kPackageFlag_LockDoorsAtLocation =		1 << 5,
	kPackageFlag_UnlockDoorsAtStart =		1 << 6,
	kPackageFlag_UnlockDoorsAtEnd =			1 << 7,
	kPackageFlag_UnlockDoorsAtLocation =	1 << 8,
	kPackageFlag_ContinueIfPCNear =			1 << 9,
	kPackageFlag_OncePerDay =				1 << 10,
	kPackageFlag_SkipFalloutBehavior =		1 << 12,
	kPackageFlag_AlwaysRun =				1 << 13,
	kPackageFlag_AlwaysSneak =				1 << 17,
	kPackageFlag_AllowSwimming =			1 << 18,
	kPackageFlag_AllowFalls =				1 << 19,
	kPackageFlag_ArmorUnequipped =			1 << 20,
	kPackageFlag_WeaponsUnequipped =		1 << 21,
	kPackageFlag_DefensiveCombat =			1 << 22,
	kPackageFlag_UseHorse =					1 << 23,
	kPackageFlag_NoIdleAnims =				1 << 24,
};

enum
{
	kPackType_MAX = 0x0E,

	kMonth_Winter = 15,
	kMonth_Any = 0xFF,
	kWeekday_TT = 10,
	kWeekday_Any = 0xFF,

	kObjectType_Activator = 0x01,
	kObjectType_Max = 0x24,

	kPackLocation_NearReference		= 0,
	kPackLocation_InCell			= 1,
	kPackLocation_CurrentLocation	= 2,
	kPackLocation_EditorLocation	= 3,
	kPackLocation_ObjectID			= 4,
	kPackLocation_ObjectType		= 5,
	kPackLocation_Max,

	kTargetType_Refr		= 0,
	kTargetType_BaseObject	= 1,
	kTargetType_TypeCode	= 2,

	kProcedure_AQUIRE = 3,
};

static UInt32& PackageFlags(TESPackage* pkg) { return PRIV(pkg, TESPackage_PackData).iPackFlags; }

static bool IsFlagSet(TESPackage* pkg, UInt32 flag)
{
	return (PackageFlags(pkg) & flag) == flag;
}

static void SetFlag(TESPackage* pkg, UInt32 flag, bool bSet)
{
	if (bSet)
		PackageFlags(pkg) |= flag;
	else
		PackageFlags(pkg) &= ~flag;

	// handle either-or flags
	switch (flag)
	{
	case kPackageFlag_LockDoorsAtStart:
		if (IsFlagSet(pkg, kPackageFlag_UnlockDoorsAtStart) == bSet)
			SetFlag(pkg, kPackageFlag_UnlockDoorsAtStart, !bSet);
		break;
	case kPackageFlag_UnlockDoorsAtStart:
		if (IsFlagSet(pkg, kPackageFlag_LockDoorsAtStart) == bSet)
			SetFlag(pkg, kPackageFlag_LockDoorsAtStart, !bSet);
		break;
	case kPackageFlag_LockDoorsAtEnd:
		if (IsFlagSet(pkg, kPackageFlag_UnlockDoorsAtEnd) == bSet)
			SetFlag(pkg, kPackageFlag_UnlockDoorsAtEnd, !bSet);
		break;
	case kPackageFlag_UnlockDoorsAtEnd:
		if (IsFlagSet(pkg, kPackageFlag_LockDoorsAtEnd) == bSet)
			SetFlag(pkg, kPackageFlag_LockDoorsAtEnd, !bSet);
		break;
	case kPackageFlag_LockDoorsAtLocation:
		if (IsFlagSet(pkg, kPackageFlag_UnlockDoorsAtLocation) == bSet)
			SetFlag(pkg, kPackageFlag_UnlockDoorsAtLocation, !bSet);
		break;
	case kPackageFlag_UnlockDoorsAtLocation:
		if (IsFlagSet(pkg, kPackageFlag_LockDoorsAtLocation) == bSet)
			SetFlag(pkg, kPackageFlag_LockDoorsAtLocation, !bSet);
		break;
	}
}

static const char* TESPackage_ObjectTypeStrings[kObjectType_Max] =
{
	"NONE", "Activators", "Apparatus", "Armor", "Books", "Clothing", "Containers", "Doors", "Ingredients", "Lights", "Miscellaneous", "Flora", "Furniture",
	"Weapons: Any", "Ammo", "NPCs", "Creatures", "Soulgems", "Keys", "Alchemy", "Food", "All: Combat Wearable", "All: Wearable", "Weapons: NONE", "Weapons: Melee",
	"Weapons: Ranged", "Spells: Any", "Spells: Range Target", "Spells: Range Touch", "Spells: Range Self", "Spells: School Alteration",
	"Spells: School Conjuration", "Spells: School Destruction", "Spells: School Illusion", "Spells: School Mysticism", "Spells: School Restoration"
};

// add 1 to code before indexing
static const char* TESPackage_DayStrings[] = {
	"Any", "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Weekdays", "Weekends", "MWF", "TT"
};

// add 1
static const char* TESPackage_MonthString[] = {
	"Any", "January", "February", "March", "April", "May", "June", "July", "August", "September",
	"October", "November", "December", "Spring", "Summer", "Autumn", "Winter"
};

static const char* TESPackage_LocationStrings[] = {
	"Reference", "Cell", "Current", "Editor", "Object", "ObjectType"
};

static const char* TESPackage_TypeStrings[] = {
	"Find", "Follow", "Escort", "Eat", "Sleep", "Wander", "Travel", "Accompany", "UseItemAt", "Ambush",
	"FleeNotCombat", "Cast", "Combat", "Unk0D"
};

static const char* StringForPackageType(UInt32 pkgType)
{
	return pkgType < kPackType_MAX ? TESPackage_TypeStrings[pkgType] : "";
}

static const char* StringForObjectCode(UInt8 objCode)
{
	return objCode < kObjectType_Max ? TESPackage_ObjectTypeStrings[objCode] : "";
}

static UInt8 ObjectCodeForString(const char* objString)
{
	for (UInt32 i = 0; i < kObjectType_Max; i++) {
		if (!_stricmp(objString, TESPackage_ObjectTypeStrings[i]))
			return i;
	}
	return kObjectType_Max;
}

static bool IsValidObjectCode(UInt8 o) { return o < kObjectType_Max; }

static const char* StringForProcedureCode(SInt32 proc)
{
	static const size_t prefixLen = 10;	// "PROCEDURE_"

	const char* name = NULL;
	// special-case "AQUIRE" (sic) to fix typo in game executable
	if (proc == kProcedure_AQUIRE)
		name = "PROCEDURE_ACQUIRE";
	else if (proc >= 0 && proc < (SInt32)_countof(g_apszProcedureNames))
		name = g_apszProcedureNames[proc];

	return name ? name + prefixLen : NULL;
}

// OBSE sized these loops with sizeof (bytes); _countof keeps them in bounds
static const char* DayForCode(UInt8 dayCode)
{
	dayCode += 1;
	return dayCode < _countof(TESPackage_DayStrings) ? TESPackage_DayStrings[dayCode] : "";
}

static const char* MonthForCode(UInt8 monthCode)
{
	monthCode += 1;
	return monthCode < _countof(TESPackage_MonthString) ? TESPackage_MonthString[monthCode] : "";
}

static UInt8 CodeForDay(const char* dayStr)
{
	for (UInt8 i = 0; i < _countof(TESPackage_DayStrings); i++) {
		if (!_stricmp(dayStr, TESPackage_DayStrings[i]))
			return i - 1;
	}
	return kWeekday_Any;
}

static UInt8 CodeForMonth(const char* monthStr)
{
	for (UInt8 i = 0; i < _countof(TESPackage_MonthString); i++) {
		if (!_stricmp(monthStr, TESPackage_MonthString[i]))
			return i - 1;
	}
	return kMonth_Any;
}

static bool IsValidMonth(UInt8 m) { return (m + 1) <= kMonth_Winter; }
static bool IsValidTime(UInt8 t) { return (t + 1) <= 24; }
static bool IsValidDay(UInt8 d) { return (d + 1) <= kWeekday_TT; }
static bool IsValidDate(UInt8 d) { return d <= 31; }

static const char* StringForLocationCode(UInt8 locCode)
{
	return locCode < kPackLocation_Max ? TESPackage_LocationStrings[locCode] : "";
}

static UInt8 LocationCodeForString(const char* locStr)
{
	for (UInt32 i = 0; i < kPackLocation_Max; i++)
		if (!_stricmp(locStr, TESPackage_LocationStrings[i]))
			return i;
	return kPackLocation_Max;
}

static bool IsValidLocationType(UInt8 locCode) { return locCode < kPackLocation_Max; }

static const char* StringForTargetCode(UInt8 targetCode)
{
	switch (targetCode) {
		case kTargetType_Refr:
			return "Reference";
		case kTargetType_BaseObject:
			return "Object";
		case kTargetType_TypeCode:
			return "ObjectType";
		default:
			return NULL;
	}
}

static UInt8 TargetCodeForString(const char* targetStr)
{
	if (!_stricmp(targetStr, "REFERENCE"))
		return kTargetType_Refr;
	else if (!_stricmp(targetStr, "OBJECT"))
		return kTargetType_BaseObject;
	else if (!_stricmp(targetStr, "OBJECTTYPE"))
		return kTargetType_TypeCode;
	else
		return 0xFF;
}

static bool IsValidTargetCode(UInt8 c) { return c <= kTargetType_TypeCode; }

// OBSE TargetData::Create / LocationData::Create defaults (as the editor uses)
static PackageTarget* GetTargetData(TESPackage* pkg)
{
	PackageTarget*& target = PRIV(pkg, TESPackage_pPackTarg);
	if (!target) {
		target = new PackageTarget;
		PRIV(target, PackageTarget_iValue) = 0;
		PRIV(target, PackageTarget_eObjType) = (PACKAGE_OBJECT_TYPE)kObjectType_Activator;
		PRIV(target, PackageTarget_eTargType) = kTargetType_TypeCode;
	}
	return target;
}

static PackageLocation* GetLocationData(TESPackage* pkg)
{
	PackageLocation*& loc = PRIV(pkg, TESPackage_pPackLoc);
	if (!loc) {
		loc = new PackageLocation;
		PRIV(loc, PackageLocation_eLocType) = kPackLocation_CurrentLocation;
		PRIV(loc, PackageLocation_pObject) = NULL;
		PRIV(loc, PackageLocation_iRad) = 0;
	}
	return loc;
}

static void SetTarget(TESPackage* pkg, TESObjectREFR* refr)
{
	PackageTarget* tdata = GetTargetData(pkg);
	PRIV(tdata, PackageTarget_eTargType) = kTargetType_Refr;
	PRIV(tdata, PackageTarget_pObject) = refr;
	PRIV(tdata, PackageTarget_iValue) = 1;
}

static void SetTarget(TESPackage* pkg, TESForm* baseForm, UInt32 count)
{
	PackageTarget* tdata = GetTargetData(pkg);
	PRIV(tdata, PackageTarget_eTargType) = kTargetType_BaseObject;
	PRIV(tdata, PackageTarget_iValue) = count;
	PRIV(tdata, PackageTarget_pObject) = baseForm;
}

static void SetTargetType(TESPackage* pkg, UInt8 typeCode, UInt32 count)
{
	if (typeCode > 0 && typeCode < kObjectType_Max)
	{
		PackageTarget* tdata = GetTargetData(pkg);
		PRIV(tdata, PackageTarget_eTargType) = kTargetType_TypeCode;
		PRIV(tdata, PackageTarget_eObjType) = (PACKAGE_OBJECT_TYPE)typeCode;
		PRIV(tdata, PackageTarget_iValue) = count;
	}
}

static bool Cmd_SetPackageTarget_Execute(COMMAND_ARGS)
{
	// SetPackageTarget package target [count]

	ExpressionEvaluator eval(PASS_COMMAND_ARGS);
	if (eval.ExtractArgs() && eval.NumArgs() > 1)
	{
		TESPackage* pack = OBLIVION_CAST(eval.Arg(0)->GetTESForm(), TESForm, TESPackage);
		if (!pack)
			return true;

		UInt32 count = 1;
		if (eval.Arg(2) && eval.Arg(2)->CanConvertTo(kTokenType_Number))		// did we get an optional count?
			count = eval.Arg(2)->GetNumber();

		TESForm* form = eval.Arg(1)->GetTESForm();
		if (form)
		{
			// is it a base object or a reference?
			TESObjectREFR* refr = OBLIVION_CAST(form, TESForm, TESObjectREFR);
			if (refr)
			{
				if (!(refr->GetFormFlags() & TESObjectREFR::kFlags_Persistent))
				{
					ShowRuntimeError(scriptObj, "Non-persistent reference cannot be used as a package target.");
					return true;
				}

				SetTarget(pack, refr);
				return true;
			}

			// it's a base object
			SetTarget(pack, form, count);
			return true;
		}
		else if (eval.Arg(1)->CanConvertTo(kTokenType_Number))		// a type code
			SetTargetType(pack, (UInt8)eval.Arg(1)->GetNumber(), count);
	}

	return true;
}

static bool GetPackageFlagFunc_Eval(COMMAND_ARGS_EVAL, UInt32 flag)
{
	TESPackage* pkg = (TESPackage*)arg1;
	result = 0;

	if (!pkg && thisObj)
	{
		Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
		if (actor)
		{
			// try to locate an ExtraPackage first
			// (during dialog/combat editor package overridden by dynamic package and stored in ExtraPackage)
			ExtraPackage* xPack = GetXData<ExtraPackage>(actor->GetExtra(), EXTRA_PACKAGE);
			if (xPack && xPack->pPack)
				pkg = xPack->pPack;
			else
				pkg = GetActorCurrentPackage(actor);
		}
	}

	if (pkg)
		result = IsFlagSet(pkg, flag) ? 1 : 0;

	return true;
}

static bool GetPackageFlagFunc_Execute(COMMAND_ARGS, UInt32 flag)
{
	TESPackage* pkg = NULL;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &pkg))
		return GetPackageFlagFunc_Eval(thisObj, (void*)pkg, NULL, result, flag);

	return true;
}

static bool SetPackageFlagFunc_Execute(COMMAND_ARGS, UInt32 flag)
{
	TESPackage* pkg = NULL;
	UInt32 bSetFlag = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &bSetFlag, &pkg))
	{
		if (!pkg && thisObj)
		{
			Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
			if (actor)
			{
				// try to locate an ExtraPackage first
				// (during dialog/combat editor package overridden by dynamic package and stored in ExtraPackage)
				ExtraPackage* xPack = GetXData<ExtraPackage>(actor->GetExtra(), EXTRA_PACKAGE);
				if (xPack && xPack->pPack)
					pkg = xPack->pPack;
				else
					pkg = GetActorCurrentPackage(actor);
			}
		}

		if (pkg)
			SetFlag(pkg, flag, bSetFlag ? true : false);
	}

	return true;
}

#define DEFINE_PKG_FLAG_FUNC(x) \
	static bool Cmd_GetPackage ## x ## _Eval(COMMAND_ARGS_EVAL) \
{ \
	return GetPackageFlagFunc_Eval(thisObj, arg1, arg2, result, kPackageFlag_ ## x); \
} \
	static bool Cmd_GetPackage ## x ## _Execute(COMMAND_ARGS) \
{ \
	return GetPackageFlagFunc_Execute(PASS_COMMAND_ARGS, kPackageFlag_ ## x); \
} \
	static bool Cmd_SetPackage ## x ## _Execute(COMMAND_ARGS) \
{ \
	return SetPackageFlagFunc_Execute(PASS_COMMAND_ARGS, kPackageFlag_ ## x); \
}

DEFINE_PKG_FLAG_FUNC(OffersServices)
DEFINE_PKG_FLAG_FUNC(MustReachLocation)
DEFINE_PKG_FLAG_FUNC(MustComplete)
DEFINE_PKG_FLAG_FUNC(LockDoorsAtStart)
DEFINE_PKG_FLAG_FUNC(LockDoorsAtEnd)
DEFINE_PKG_FLAG_FUNC(LockDoorsAtLocation)
DEFINE_PKG_FLAG_FUNC(UnlockDoorsAtStart)
DEFINE_PKG_FLAG_FUNC(UnlockDoorsAtEnd)
DEFINE_PKG_FLAG_FUNC(UnlockDoorsAtLocation)
DEFINE_PKG_FLAG_FUNC(ContinueIfPCNear)
DEFINE_PKG_FLAG_FUNC(OncePerDay)
DEFINE_PKG_FLAG_FUNC(SkipFalloutBehavior)
DEFINE_PKG_FLAG_FUNC(AlwaysRun)
DEFINE_PKG_FLAG_FUNC(AlwaysSneak)
DEFINE_PKG_FLAG_FUNC(AllowSwimming)
DEFINE_PKG_FLAG_FUNC(AllowFalls)
DEFINE_PKG_FLAG_FUNC(ArmorUnequipped)
DEFINE_PKG_FLAG_FUNC(WeaponsUnequipped)
DEFINE_PKG_FLAG_FUNC(DefensiveCombat)
DEFINE_PKG_FLAG_FUNC(UseHorse)
DEFINE_PKG_FLAG_FUNC(NoIdleAnims)

static bool Cmd_GetActorPackages_Execute(COMMAND_ARGS)
{
	ArrayID arr = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arr;

	TESActorBase* actorBase = NULL;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &actorBase))
	{
		if (!actorBase && thisObj)
			actorBase = OBLIVION_CAST(((TESForm*)thisObj->GetObjectReference()), TESForm, TESActorBase);

		if (actorBase)
		{
			double idx = 0.0;
			for (BSSimpleList<TESPackage*>* cur = PackageListOf(actorBase); cur && cur->m_item; cur = cur->m_pkNext)
			{
				g_ArrayMap.SetElementFormID(arr, idx, cur->m_item->GetFormID());
				idx += 1;
			}
		}
	}

	return true;
}

static bool GetCurrentPackage_Execute(COMMAND_ARGS, bool bGetEditorPackage)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (thisObj && thisObj->IsActor())
	{
		Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
		TESPackage* pkg = NULL;

		if (actor)
		{
			if (bGetEditorPackage)
			{
				ExtraPackage* xPack = GetXData<ExtraPackage>(actor->GetExtra(), EXTRA_PACKAGE);
				if (xPack && xPack->pPack)
					pkg = xPack->pPack;
			}

			if (!pkg)
				pkg = GetActorCurrentPackage(actor);

			if (pkg)
				*refResult = pkg->GetFormID();
		}
	}

	if (IsConsoleMode())
		Console_Print("GetCurrentPackage >> %08X", *refResult);

	return true;
}

static bool Cmd_GetCurrentPackage_Execute(COMMAND_ARGS)
{
	return GetCurrentPackage_Execute(PASS_COMMAND_ARGS, false);
}

static bool Cmd_GetCurrentEditorPackage_Execute(COMMAND_ARGS)
{
	return GetCurrentPackage_Execute(PASS_COMMAND_ARGS, true);
}

/*******************************************************
*
* TESPackage is complex enough to prohibit individual getters/setters for each field, particularly
* because several fields are implemented as unions
* So instead, return the relevant fields in a stringmap, and accept a stringmap as argument for modifying fields
* Prefer strings (matching those used by editor) to numeric type codes
*
* Layout:
*	Schedule:stringmap
*		Day:string
*		Month:string
*		Date:numeric
*		Time:numeric
*		Durtion:numeric
*	Target:stringmap
*		Type:string
*		Radius:string
*		Object:form OR ObjectType:string
*	Location:stringmap
*		Type:string
*		Value:numeric
*		Object:form OR ObjectType:string
*
*******************************************************/

static PACK_SCHED_DATA& ScheduleOf(TESPackage* pkg)
{
	return PRIV(pkg->GetPackageSchedule(), PackageSchedule_PSData);
}

static ArrayID ScheduleForPackage(TESPackage* pkg, Script* scriptObj)
{
	ArrayID arr = g_ArrayMap.Create(kDataType_String, false, scriptObj->GetModIndex());
	PACK_SCHED_DATA& time = ScheduleOf(pkg);
	g_ArrayMap.SetElementString(arr, "Day", DayForCode((UInt8)time.eDayOfWeek));
	g_ArrayMap.SetElementString(arr, "Month", MonthForCode((UInt8)time.eMonth));
	g_ArrayMap.SetElementNumber(arr, "Date", (UInt8)time.cDate);
	g_ArrayMap.SetElementNumber(arr, "Time", (UInt8)time.cTime);
	g_ArrayMap.SetElementNumber(arr, "Duration", (UInt32)time.iDuration);

	return arr;
}

static ArrayID LocationForPackage(TESPackage* pkg, Script* scriptObj)
{
	PackageLocation* loc = PRIV(pkg, TESPackage_pPackLoc);
	if (!loc)
		return 0;

	UInt8 locationType = (UInt8)PRIV(loc, PackageLocation_eLocType);
	ArrayID arr = g_ArrayMap.Create(kDataType_String, false, scriptObj->GetModIndex());
	g_ArrayMap.SetElementString(arr, "Type", StringForLocationCode(locationType));
	g_ArrayMap.SetElementNumber(arr, "Radius", PRIV(loc, PackageLocation_iRad));
	switch (locationType) {
		case kPackLocation_InCell:
		case kPackLocation_NearReference:
		case kPackLocation_ObjectID:
			if (PRIV(loc, PackageLocation_pObject))
				g_ArrayMap.SetElementFormID(arr, "Object", PRIV(loc, PackageLocation_pObject)->GetFormID());
			else
				g_ArrayMap.SetElementFormID(arr, "Object", 0);
			break;
		case kPackLocation_ObjectType:
			g_ArrayMap.SetElementString(arr, "ObjectType", StringForObjectCode((UInt8)PRIV(loc, PackageLocation_eObjType)));
	}

	return arr;
}

static ArrayID TargetForPackage(TESPackage* pkg, Script* scriptObj)
{
	PackageTarget* target = PRIV(pkg, TESPackage_pPackTarg);
	if (!target)
		return 0;

	UInt8 targetType = PRIV(target, PackageTarget_eTargType);
	ArrayID arr = g_ArrayMap.Create(kDataType_String, false, scriptObj->GetModIndex());
	g_ArrayMap.SetElementString(arr, "Type", StringForTargetCode(targetType));
	g_ArrayMap.SetElementNumber(arr, "Value", (UInt32)PRIV(target, PackageTarget_iValue));
	if (targetType == kTargetType_TypeCode) {
		g_ArrayMap.SetElementString(arr, "ObjectType", StringForObjectCode((UInt8)PRIV(target, PackageTarget_eObjType)));
	}
	else {
		TESForm* form = PRIV(target, PackageTarget_pObject);
		g_ArrayMap.SetElementFormID(arr, "Object", form ? form->GetFormID() : 0);
	}

	return arr;
}

static bool Cmd_GetPackageData_Execute(COMMAND_ARGS)
{
	TESPackage* pkg = NULL;
	result = 0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &pkg) && pkg) {
		ArrayID arr = g_ArrayMap.Create(kDataType_String, false, scriptObj->GetModIndex());
		g_ArrayMap.SetElementArray(arr, "Schedule", ScheduleForPackage(pkg, scriptObj));
		g_ArrayMap.SetElementArray(arr, "Location", LocationForPackage(pkg, scriptObj));
		g_ArrayMap.SetElementArray(arr, "Target", TargetForPackage(pkg, scriptObj));
		g_ArrayMap.SetElementString(arr, "Type", StringForPackageType((UInt8)PRIV(pkg, TESPackage_PackData).cPackType));
		result = arr;
	}

	return true;
}

static bool Cmd_GetPackageScheduleData_Execute(COMMAND_ARGS)
{
	TESPackage* pkg = NULL;
	result = 0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &pkg) && pkg)
		result = ScheduleForPackage(pkg, scriptObj);
	return true;
}

static bool Cmd_GetPackageTargetData_Execute(COMMAND_ARGS)
{
	TESPackage* pkg = NULL;
	result = 0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &pkg) && pkg)
		result = TargetForPackage(pkg, scriptObj);
	return true;
}

static bool Cmd_GetPackageLocationData_Execute(COMMAND_ARGS)
{
	TESPackage* pkg = NULL;
	result = 0;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &pkg) && pkg)
		result = LocationForPackage(pkg, scriptObj);
	return true;
}

static bool SetPackageScheduleData(TESPackage* pkg, ArrayID src)
{
	if (!g_ArrayMap.Exists(src) || g_ArrayMap.GetKeyType(src) != kDataType_String)
		return false;

	PACK_SCHED_DATA& time = ScheduleOf(pkg);
	double val = 0;
	std::string str;

	if (g_ArrayMap.GetElementNumber(src, "time", &val) && IsValidTime(val))
		time.cTime = (UInt8)val;

	if (g_ArrayMap.GetElementNumber(src, "date", &val) && IsValidDate(val))
		time.cDate = (UInt8)val;

	if (g_ArrayMap.GetElementNumber(src, "duration", &val))
		time.iDuration = (UInt32)val;

	if (g_ArrayMap.GetElementString(src, "day", str)) {
		UInt8 day = CodeForDay(str.c_str());
		if (IsValidDay(day))
			time.eDayOfWeek = day;
	}

	if (g_ArrayMap.GetElementString(src, "month", str)) {
		UInt8 month = CodeForMonth(str.c_str());
		if (IsValidMonth(month))
			time.eMonth = month;
	}

	return true;
}

static bool SetPackageLocationData(TESPackage* pkg, ArrayID src)
{
	if (!g_ArrayMap.Exists(src) || g_ArrayMap.GetKeyType(src) != kDataType_String)
		return false;

	double val = 0;
	std::string str;
	TESForm* form = NULL;

	// first make sure we've got a valid set of values
	if (!g_ArrayMap.GetElementString(src, "type", str))
		return false;

	UInt8 type = LocationCodeForString(str.c_str());
	if (!IsValidLocationType(type))
		return false;

	g_ArrayMap.GetElementForm(src, "object", &form);
	UInt8 objCode = kObjectType_Max;

	// validate location type matches object
	switch (type) {
		case kPackLocation_InCell:
			if (!form || !OBLIVION_CAST(form, TESForm, TESObjectCELL))
				return false;
			break;
		case kPackLocation_NearReference:
			if (!form || !OBLIVION_CAST(form, TESForm, TESObjectREFR))
				return false;
			break;
		case kPackLocation_ObjectID:
			if (!form)
				return false;
			break;
		case kPackLocation_ObjectType:
			if (g_ArrayMap.GetElementString(src, "objecttype", str)) {
				objCode = ObjectCodeForString(str.c_str());
				if (!IsValidObjectCode(objCode))
					return false;
			}
			break;
		default:	// editor/current location
			break;
	}

	// okay, good to go.
	PackageLocation* loc = GetLocationData(pkg);

	PRIV(loc, PackageLocation_eLocType) = type;
	if (g_ArrayMap.GetElementNumber(src, "radius", &val))
		PRIV(loc, PackageLocation_iRad) = (UInt32)val;

	switch (type) {
		case kPackLocation_InCell:
		case kPackLocation_NearReference:
		case kPackLocation_ObjectID:
			PRIV(loc, PackageLocation_pObject) = form;
			break;
		case kPackLocation_ObjectType:
			PRIV(loc, PackageLocation_eObjType) = (PACKAGE_OBJECT_TYPE)objCode;
			break;
		default:	// editor/current
			PRIV(loc, PackageLocation_pObject) = NULL;
	}

	return true;
}

static bool SetPackageTargetData(TESPackage* pkg, ArrayID src)
{
	if (!g_ArrayMap.Exists(src) || g_ArrayMap.GetKeyType(src) != kDataType_String)
		return false;

	double val = 0;
	std::string str;
	TESForm* form = NULL;
	PackageTarget* target = NULL;

	// make sure passed data is consistent
	if (!g_ArrayMap.GetElementString(src, "type", str))
		return false;

	UInt8 type = TargetCodeForString(str.c_str());
	if (!IsValidTargetCode(type))
		return false;

	g_ArrayMap.GetElementForm(src, "object", &form);
	switch (type) {
		case kTargetType_TypeCode:
			if (g_ArrayMap.GetElementString(src, "objecttype", str)) {
				UInt8 objCode = ObjectCodeForString(str.c_str());
				if (!IsValidObjectCode(objCode))
					return false;

				// good to go
				target = GetTargetData(pkg);
				PRIV(target, PackageTarget_eObjType) = (PACKAGE_OBJECT_TYPE)objCode;
			}
			else
				return false;
			break;
		case kTargetType_Refr:
			// make sure it IS a reference
			if (!form || !OBLIVION_CAST(form, TESForm, TESObjectREFR))
				return false;
		case kTargetType_BaseObject:	// fall-through intentional
			if (!form)
				return false;
			// ok, good
			target = GetTargetData(pkg);
			PRIV(target, PackageTarget_pObject) = form;
	}

	if (target) {
		if (g_ArrayMap.GetElementNumber(src, "value", &val))
			PRIV(target, PackageTarget_iValue) = (UInt32)val;
		PRIV(target, PackageTarget_eTargType) = type;
		return true;
	}

	return false;
}

enum {
	kPackData_All,
	kPackData_Schedule,
	kPackData_Location,
	kPackData_Target
};

static bool SetPackageData_Execute(COMMAND_ARGS, UInt32 whichData)
{
	result = 0;
	bool bResult = false;

	ExpressionEvaluator eval(PASS_COMMAND_ARGS);
	if (!eval.ExtractArgs() || eval.NumArgs() != 2)
		return true;

	TESPackage* pkg = (TESPackage*)OBLIVION_CAST(eval.Arg(0)->GetTESForm(), TESForm, TESPackage);
	ArrayID arr = eval.Arg(1)->GetArray();
	if (pkg && arr) {
		switch (whichData) {
			case kPackData_Schedule:
				bResult = SetPackageScheduleData(pkg, arr);
				break;
			case kPackData_Location:
				bResult = SetPackageLocationData(pkg, arr);
				break;
			case kPackData_Target:
				bResult = SetPackageTargetData(pkg, arr);
				// fall through, as xOBSE does
			case kPackData_All:
				{
					ArrayID sub = 0;
					bResult = true;
					// user can pass any or all of the following sub-arrays
					if (g_ArrayMap.GetElementArray(arr, "schedule", &sub) && !SetPackageScheduleData(pkg, sub))
						bResult = false;
					if (g_ArrayMap.GetElementArray(arr, "target", &sub) && !SetPackageTargetData(pkg, sub))
						bResult = false;
					if (g_ArrayMap.GetElementArray(arr, "location", &sub) && !SetPackageLocationData(pkg, sub))
						bResult = false;
				}
				break;
		}
	}

	result = bResult ? 1.0 : 0.0;
	return true;
}

static bool Cmd_SetPackageData_Execute(COMMAND_ARGS)
{
	return SetPackageData_Execute(PASS_COMMAND_ARGS, kPackData_All);
}

static bool Cmd_SetPackageScheduleData_Execute(COMMAND_ARGS)
{
	return SetPackageData_Execute(PASS_COMMAND_ARGS, kPackData_Schedule);
}

static bool Cmd_SetPackageLocationData_Execute(COMMAND_ARGS)
{
	return SetPackageData_Execute(PASS_COMMAND_ARGS, kPackData_Location);
}

static bool Cmd_SetPackageTargetData_Execute(COMMAND_ARGS)
{
	return SetPackageData_Execute(PASS_COMMAND_ARGS, kPackData_Target);
}

static bool Cmd_GetPackageType_Execute(COMMAND_ARGS)
{
	const char* typeStr = "";
	TESPackage* pkg = NULL;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &pkg) && pkg) {
		typeStr = StringForPackageType((UInt8)PRIV(pkg, TESPackage_PackData).cPackType);
	}

	AssignToStringVar(PASS_COMMAND_ARGS, typeStr);
	return true;
}

static bool Cmd_GetCurrentPackageProcedure_Execute(COMMAND_ARGS)
{
	const char* procName = "NONE";
	Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
	BaseProcess* process = actor ? actor->GetCurrentAIProcess() : NULL;
	if (process && process->GetPackageThatIsRunning()) {
		const char* name = StringForProcedureCode(process->GetProcedureIndexPackingRunning());
		if (name) {
			procName = name;
		}
	}

	AssignToStringVar(PASS_COMMAND_ARGS, procName);
	if (IsConsoleMode()) {
		Console_Print("GetCurrentPackageProcedure >> %s", procName);
	}

	return true;
}

static bool Cmd_GetGroundSurfaceMaterial_Execute(COMMAND_ARGS)
{
	result = -1;

	Actor* actor = OBLIVION_CAST(thisObj, TESObjectREFR, Actor);
	if (actor && actor->GetCurrentAIProcess())
	{
		MiddleHighProcess* midHigProcess = OBLIVION_CAST(actor->GetCurrentAIProcess(), BaseProcess, MiddleHighProcess);
		if (midHigProcess)
		{
			bhkCharacterController* hkController = GetCharacterController(midHigProcess);
			if (hkController)
			{
				UInt32 material = PRIV(static_cast<bhkCharacterListener*>(hkController), bhkCharacterListener_eSupportMaterial);
				result = material;
				if (IsConsoleMode())
					Console_Print("GetGroundSurfaceMaterial >> %d", material);
			}
		}
	}

	return true;
}

#endif

static ParamInfo kParams_OneNPC[1] =
{
	{	"NPC",	kParamType_NPC,	1	},
};

static ParamInfo kParams_OneIntOneOptionalNPC[2] =
{
	{	"RGB value",	kParamType_Integer,	0	},
	{	"NPC",			kParamType_NPC,		1	},
};

CommandInfo kCommandInfo_GetNumFollowers =
{
	"GetNumFollowers", "", 0,
	"returns the number of characters following the calling actor",
	1, 0, NULL,
	HANDLER(Cmd_GetNumFollowers_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthFollower =
{
	"GetNthFollower", "", 0,
	"returns the nth actor following the calling actor",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetNthFollower_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthDetectedActor =
{
	"GetNthDetectedActor",
	"",
	0,
	"returns the nth actor detected by the calling actor",
	1,
	1,
	kParams_OneInt,
	HANDLER(Cmd_GetNthDetectedActor_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNumDetectedActors =
{
	"GetNumDetectedActors",
	"",
	0,
	"returns the number of actors detected by the calling actor",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetNumDetectedActors_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetDetectionState[2] =
{
	{	"actor",	kParamType_Actor,	0	},
	{	"level",	kParamType_Integer,	0	},
};

CommandInfo kCommandInfo_SetDetectionState =
{
	"SetDetectionState", "",
	0,
	"sets the level at which the calling actor detects the specified actor",
	1, 2, kParams_SetDetectionState,
	HANDLER(Cmd_SetDetectionState_Execute),
	Cmd_Default_Parse,
	NULL, 0
};

CommandInfo kCommandInfo_OffersWeapons =
{
	"OffersWeapons",
	"",
	0,
	"returns 1 if the calling actor offers the specified service",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_OffersWeapons_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_OffersArmor =
{
	"OffersArmor",
	"",
	0,
	"returns 1 if the calling actor offers the specified service",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_OffersArmor_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_OffersBooks =
{
	"OffersBooks",
	"",
	0,
	"returns 1 if the calling actor offers the specified service",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_OffersBooks_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_OffersClothing =
{
	"OffersClothing",
	"",
	0,
	"returns 1 if the calling actor offers the specified service",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_OffersClothing_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_OffersIngredients =
{
	"OffersIngredients",
	"",
	0,
	"returns 1 if the calling actor offers the specified service",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_OffersIngredients_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_OffersLights =
{
	"OffersLights",
	"",
	0,
	"returns 1 if the calling actor offers the specified service",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_OffersLights_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_OffersApparatus =
{
	"OffersApparatus",
	"",
	0,
	"returns 1 if the calling actor offers the specified service",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_OffersApparatus_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_OffersMiscItems =
{
	"OffersMiscItems",
	"",
	0,
	"returns 1 if the calling actor offers the specified service",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_OffersMiscItems_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_OffersMagicItems =
{
	"OffersMagicItems",
	"",
	0,
	"returns 1 if the calling actor offers the specified service",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_OffersMagicItems_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_OffersSpells =
{
	"OffersSpells",
	"",
	0,
	"returns 1 if the calling actor offers the specified service",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_OffersSpells_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_OffersRecharging =
{
	"OffersRecharging",
	"",
	0,
	"returns 1 if the calling actor offers the specified service",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_OffersRecharging_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_OffersTraining =
{
	"OffersTraining",
	"",
	0,
	"returns 1 if the calling actor offers the specified service",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_OffersTraining_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_OffersPotions =
{
	"OffersPotions",
	"",
	0,
	"returns 1 if the calling actor offers the specified service",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_OffersPotions_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_OffersRepair =
{
	"OffersRepair",
	"",
	0,
	"returns 1 if the calling actor offers the specified service",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_OffersRepair_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTrainerSkill =
{
	"GetTrainerSkill",
	"",
	0,
	"returns the skill in which the actor offers training",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_GetTrainerSkill_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetTrainerLevel =
{
	"GetTrainerLevel",
	"",
	0,
	"returns the level at which the actor offers training",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_GetTrainerLevel_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_OffersServicesC =
{
	"OffersServicesC",
	"",
	0,
	"returns 1 if the calling actor offers the specified services",
	0,
	2,
	kParams_OneIntOneOptionalNPC,
	HANDLER(Cmd_OffersServicesC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetOffersWeapons =
{
	"SetOffersWeapons",
	"",
	0,
	"sets the specified offers services flag for the NPC",
	0,
	2,
	kParams_OneIntOneOptionalNPC,
	HANDLER(Cmd_SetOffersWeapons_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetOffersArmor =
{
	"SetOffersArmor",
	"",
	0,
	"sets the specified offers services flag for the NPC",
	0,
	2,
	kParams_OneIntOneOptionalNPC,
	HANDLER(Cmd_SetOffersArmor_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetOffersClothing =
{
	"SetOffersClothing",
	"",
	0,
	"sets the specified offers services flag for the NPC",
	0,
	2,
	kParams_OneIntOneOptionalNPC,
	HANDLER(Cmd_SetOffersClothing_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetOffersBooks =
{
	"SetOffersBooks",
	"",
	0,
	"sets the specified offers services flag for the NPC",
	0,
	2,
	kParams_OneIntOneOptionalNPC,
	HANDLER(Cmd_SetOffersBooks_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetOffersLights =
{
	"SetOffersLights",
	"",
	0,
	"sets the specified offers services flag for the NPC",
	0,
	2,
	kParams_OneIntOneOptionalNPC,
	HANDLER(Cmd_SetOffersLights_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetOffersPotions =
{
	"SetOffersPotions",
	"",
	0,
	"sets the specified offers services flag for the NPC",
	0,
	2,
	kParams_OneIntOneOptionalNPC,
	HANDLER(Cmd_SetOffersPotions_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetOffersSpells =
{
	"SetOffersSpells",
	"",
	0,
	"sets the specified offers services flag for the NPC",
	0,
	2,
	kParams_OneIntOneOptionalNPC,
	HANDLER(Cmd_SetOffersSpells_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetOffersIngredients =
{
	"SetOffersIngredients",
	"",
	0,
	"sets the specified offers services flag for the NPC",
	0,
	2,
	kParams_OneIntOneOptionalNPC,
	HANDLER(Cmd_SetOffersIngredients_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetOffersApparatus =
{
	"SetOffersApparatus",
	"",
	0,
	"sets the specified offers services flag for the NPC",
	0,
	2,
	kParams_OneIntOneOptionalNPC,
	HANDLER(Cmd_SetOffersApparatus_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetOffersMiscItems =
{
	"SetOffersMiscItems",
	"",
	0,
	"sets the specified offers services flag for the NPC",
	0,
	2,
	kParams_OneIntOneOptionalNPC,
	HANDLER(Cmd_SetOffersMiscItems_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetOffersMagicItems =
{
	"SetOffersMagicItems",
	"",
	0,
	"sets the specified offers services flag for the NPC",
	0,
	2,
	kParams_OneIntOneOptionalNPC,
	HANDLER(Cmd_SetOffersMagicItems_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetOffersTraining =
{
	"SetOffersTraining",
	"",
	0,
	"sets the specified offers services flag for the NPC",
	0,
	2,
	kParams_OneIntOneOptionalNPC,
	HANDLER(Cmd_SetOffersTraining_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetOffersRepair =
{
	"SetOffersRepair",
	"",
	0,
	"sets the specified offers services flag for the NPC",
	0,
	2,
	kParams_OneIntOneOptionalNPC,
	HANDLER(Cmd_SetOffersRepair_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetOffersRecharging =
{
	"SetOffersRecharging",
	"",
	0,
	"sets the specified offers services flag for the NPC",
	0,
	2,
	kParams_OneIntOneOptionalNPC,
	HANDLER(Cmd_SetOffersRecharging_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetTrainerLevel =
{
	"SetTrainerLevel",
	"",
	0,
	"sets the level at which the NPC offers training",
	0,
	2,
	kParams_OneIntOneOptionalNPC,
	HANDLER(Cmd_SetTrainerLevel_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetTrainerSkill[2] =
{
	{	"skill",	kParamType_ActorValue,	0	},
	{	"npc",		kParamType_NPC,			1	},
};

CommandInfo kCommandInfo_SetTrainerSkill =
{
	"SetTrainerSkill",
	"",
	0,
	"sets the skill in which the NPC offers training",
	0,
	2,
	kParams_SetTrainerSkill,
	HANDLER(Cmd_SetTrainerSkill_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetOffersServicesC =
{
	"SetServicesMask",
	"SetOffersServicesC",
	0,
	"sets the services offered by the npc",
	0,
	2,
	kParams_OneIntOneOptionalNPC,
	HANDLER(Cmd_SetServicesMask_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetServicesMask =
{
	"GetServicesMask",
	"GetServicesC",
	0,
	"returns the code for all services offered by the npc",
	0,
	1,
	kParams_OneNPC,
	HANDLER(Cmd_GetServicesMask_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_OneIntOneOptionalActorBase[2] =
{
	{	"int",		kParamType_Integer,		0	},
	{	"actor",	kParamType_ActorBase,	1	},
};

CommandInfo kCommandInfo_GetNumPackages =
{
	"GetNumPackages",
	"",
	0,
	"returns the number of packages in the actor's package list",
	0,
	1,
	kParams_OneOptionalActorBase,
	HANDLER(Cmd_GetNumPackages_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthPackage =
{
	"GetNthPackage",
	"",
	0,
	"returns the nth package in the actor's package list",
	0,
	2,
	kParams_OneIntOneOptionalActorBase,
	HANDLER(Cmd_GetNthPackage_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsAttacking =
{
	"IsAttacking",
	"",
	0,
	"returns true if the calling actor is attacking",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsAttacking_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsBlocking =
{
	"IsBlocking",
	"",
	0,
	"returns true if the calling actor is Blocking",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsBlocking_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsDodging =
{
	"IsDodging",
	"",
	0,
	"returns true if the calling actor is Dodging",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsDodging_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsRecoiling =
{
	"IsRecoiling",
	"",
	0,
	"returns true if the calling actor is Recoiling",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsRecoiling_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsStaggered =
{
	"IsStaggered",
	"",
	0,
	"returns true if the calling actor is Staggered",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsStaggered_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsMovingForward =
{
	"IsMovingForward",
	"",
	0,
	"returns 1 if the calling actor is performing the specified movement",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsMovingForward_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsMovingBackward =
{
	"IsMovingBackward",
	"",
	0,
	"returns 1 if the calling actor is performing the specified movement",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsMovingBackward_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsMovingLeft =
{
	"IsMovingLeft",
	"",
	0,
	"returns 1 if the calling actor is performing the specified movement",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsMovingLeft_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsMovingRight =
{
	"IsMovingRight",
	"",
	0,
	"returns 1 if the calling actor is performing the specified movement",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsMovingRight_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsTurningLeft =
{
	"IsTurningLeft",
	"",
	0,
	"returns 1 if the calling actor is performing the specified movement",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsTurningLeft_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsTurningRight =
{
	"IsTurningRight",
	"",
	0,
	"returns 1 if the calling actor is performing the specified movement",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsTurningRight_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsInAir =
{
	"IsInAir",
	"",
	0,
	"returns 1 if the calling actor is in the air",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsInAir_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsJumping =
{
	"IsJumping",
	"",
	0,
	"returns 1 if the calling actor is jumping",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsJumping_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsOnGround =
{
	"IsOnGround",
	"",
	0,
	"returns 1 if the calling actor is on the ground",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsOnGround_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsFlying =
{
	"IsFlying",
	"",
	0,
	"returns 1 if the calling actor is flying",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsFlying_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetFallTimer =
{
	"GetFallTimer",
	"GetFallDamageTimer",
	0,
	"returns the length of time for which the calling actor has been falling",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetFallTimer_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsCasting =
{
	"IsCasting",
	"",
	0,
	"returns true if the calling actor is casting a spell",
	1,
	0,
	NULL,
	HANDLER(Cmd_IsCasting_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_OneAnimGroup[1] =
{
	{	"anim group",	kParamType_AnimationGroup,	0	},
};

DEFINE_COMMAND(IsPowerAttacking,
			   returns true if the calling actor is executing a power attack,
			   1,
			   0,
			   NULL);

DEFINE_COMMAND(IsAnimGroupPlaying,
			   returns true if the actor is playing the specified anim group,
			   1,
			   1,
			   kParams_OneAnimGroup);

DEFINE_COMMAND(AnimPathIncludes,
			   returns true if the actor is playing an anim containing the substring,
			   1,
			   1,
			   kParams_OneString);

static ParamInfo kParams_Package[1] =
{
	{	"package",	kParamType_AIPackage,	0	},
};

DEFINE_COMMAND(GetProcessLevel,
			   returns the process level of the calling reference,
			   1,
			   0,
			   NULL);

CommandInfo kCommandInfo_GetFollowers =
{
	"GetFollowers",
	"",
	0,
	"returns an array containing all actors currently following the calling ref",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetFollowers_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kOBSEParams_SetPackageTarget[3] =
{
	{	"package",	kOBSEParamType_Form,		0	},
	{	"target",	kOBSEParamType_FormOrNumber,0	},
	{	"count",	kOBSEParamType_Number,		1	},
};

CommandInfo kCommandInfo_SetPackageTarget =
{
	"SetPackageTarget",
	"",
	0,
	"sets the target of a package",
	0,
	3,
	kOBSEParams_SetPackageTarget,
	HANDLER(Cmd_SetPackageTarget_Execute),
	Cmd_Expression_Parse,
	NULL,
	0
};

static ParamInfo kParams_OneOptionalPackage[1] =
{
	{	"package",	kParamType_AIPackage,	1	},
};

static ParamInfo kParams_OneInt_OneOptionalPackage[2] =
{
	{	"int",		kParamType_Integer,		0	},
	{	"package",	kParamType_AIPackage,	1	},
};

DEFINE_CMD_COND(GetPackageOffersServices, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageMustReachLocation, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageMustComplete, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageLockDoorsAtStart, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageLockDoorsAtEnd, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageLockDoorsAtLocation, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageUnlockDoorsAtStart, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageUnlockDoorsAtEnd, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageUnlockDoorsAtLocation, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageContinueIfPCNear, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageOncePerDay, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageSkipFalloutBehavior, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageAlwaysRun, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageAlwaysSneak, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageAllowSwimming, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageAllowFalls, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageArmorUnequipped, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageWeaponsUnequipped, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageDefensiveCombat, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageUseHorse, gets a package flag, 0, kParams_OneOptionalPackage);
DEFINE_CMD_COND(GetPackageNoIdleAnims, gets a package flag, 0, kParams_OneOptionalPackage);

DEFINE_COMMAND(SetPackageOffersServices, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageMustReachLocation, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageMustComplete, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageLockDoorsAtStart, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageLockDoorsAtEnd, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageLockDoorsAtLocation, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageUnlockDoorsAtStart, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageUnlockDoorsAtEnd, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageUnlockDoorsAtLocation, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageContinueIfPCNear, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageOncePerDay, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageSkipFalloutBehavior, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageAlwaysRun, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageAlwaysSneak, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageAllowSwimming, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageAllowFalls, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageArmorUnequipped, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageWeaponsUnequipped, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageDefensiveCombat, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageUseHorse, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);
DEFINE_COMMAND(SetPackageNoIdleAnims, sets a package flag, 0, 2, kParams_OneInt_OneOptionalPackage);

DEFINE_COMMAND(GetActorPackages, returns the actors package list as an array, 0, 1, kParams_OneOptionalActorBase);
DEFINE_COMMAND(GetCurrentPackage, returns the actor refs currently executing package, 1, 0, NULL);
DEFINE_COMMAND(GetCurrentEditorPackage, returns the actor refs executing non-dynamic editor package, 1, 0, NULL);

DEFINE_COMMAND(GetPackageData, returns a stringmap containing info about a package, 0, 1, kParams_OnePackage);
DEFINE_COMMAND(GetPackageScheduleData, returns a stringmap containing info about a package schedule, 0, 1, kParams_OnePackage);
DEFINE_COMMAND(GetPackageLocationData, returns a stringmap containing info about a package location, 0, 1, kParams_OnePackage);
DEFINE_COMMAND(GetPackageTargetData, returns a stringmap containing info about a package target, 0, 1, kParams_OnePackage);

static ParamInfo kOBSEParams_SetPackageData[2] =
{
	{	"package",	kOBSEParamType_Form,		0	},
	{	"target",	kOBSEParamType_Array,		0	},
};

CommandInfo kCommandInfo_SetPackageData =
{
	"SetPackageData",
	"",
	0,
	"sets the target, schedule, and/or location of a package",
	0,
	2,
	kOBSEParams_SetPackageData,
	HANDLER(Cmd_SetPackageData_Execute),
	Cmd_Expression_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetPackageTargetData =
{
	"SetPackageTargetData",
	"",
	0,
	"sets the target of a package",
	0,
	2,
	kOBSEParams_SetPackageData,
	HANDLER(Cmd_SetPackageTargetData_Execute),
	Cmd_Expression_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetPackageScheduleData =
{
	"SetPackageScheduleData",
	"",
	0,
	"sets the schedule of a package",
	0,
	2,
	kOBSEParams_SetPackageData,
	HANDLER(Cmd_SetPackageScheduleData_Execute),
	Cmd_Expression_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetPackageLocationData =
{
	"SetPackageLocationData",
	"",
	0,
	"sets the location of a package",
	0,
	2,
	kOBSEParams_SetPackageData,
	HANDLER(Cmd_SetPackageLocationData_Execute),
	Cmd_Expression_Parse,
	NULL,
	0
};

DEFINE_COMMAND(GetPackageType, returns the type of a package as a string, 0, 1, kParams_OnePackage);

DEFINE_COMMAND(GetCurrentPackageProcedure, returns the actors current package procedure as a string, 1, 0, NULL);
DEFINE_COMMAND(GetGroundSurfaceMaterial, returns the surface type the actor is currently standing on, 1, 0, NULL);