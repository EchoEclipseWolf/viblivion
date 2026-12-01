#include "OBSE/obse_prefix.h"
#include "OBSE/Commands_Creature.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Script.h"
#include "OBSE/ScriptUtils.h"

#if OBLIVION

#include "OBSE/GameObjects.h"
#include "OBSE/GameExtraData.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameForms.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/Access.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESSound.h"
#include "Oblivion/AI/Creature.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"

// OBSE's TESActorBaseData creature flags
enum
{
	kFlag_IsCreatureBiped =			0x00000001,
	kFlag_CreatureWeaponAndShield =	0x00000004,
	kFlag_CreatureSwims =			0x00000010,
	kFlag_CreatureFlies =			0x00000020,
	kFlag_CreatureWalks =			0x00000040,
	kFlag_CreatureHasSounds =		0x00000100,	// else inherits its sounds from a sound base
	kFlag_CreatureNoHead =			0x00008000,
	kFlag_CreatureNoRightArm =		0x00010000,
	kFlag_CreatureNoLeftArm =		0x00020000,
	kFlag_CreatureNoCombatInWater =	0x00040000,
};

enum
{
	eCreatureType_Horse = TESCreature::kType_Horse,
	eCreatureType_MAX = TESCreature::kType_Giant + 1,
	eCreatureSound_MAX = CREA_SOUND_COUNT,
};

static bool CreatureFlag(TESCreature* creature, UInt32 flag)
{
	return (*static_cast<TESActorBaseData*>(creature)->GetFlags() & flag) != 0;
}

static bool CreatureHasNoMovement(TESCreature* creature)
{
	return CreatureFlag(creature, kFlag_IsCreatureBiped) && !CreatureFlag(creature, kFlag_CreatureWalks)
		&& !CreatureFlag(creature, kFlag_CreatureFlies) && !CreatureFlag(creature, kFlag_CreatureSwims);
}

// OBSE's TESCreature sound helpers
static bool CreatureHasSounds(TESCreature* creature)
{
	return CreatureFlag(creature, kFlag_CreatureHasSounds);
}

static TESCreature* CreatureGetSoundBase(TESCreature* creature)
{
	return CreatureHasSounds(creature) ? creature : PRIV(creature, TESCreature_pSoundCreature);
}

static bool CreatureSetSoundBase(TESCreature* creature, TESCreature* base)
{
	// only a creature without its own sounds takes a base; the base must be null or define its own
	if (!CreatureHasSounds(creature)) {
		if (!base || CreatureHasSounds(base)) {
			PRIV(creature, TESCreature_pSoundCreature) = base;
			return true;
		}
	}
	return false;
}

static TESSound* CreatureGetSound(TESCreature* creature, UInt32 whichSound)
{
	TESSound* sound = NULL;
	if (whichSound < eCreatureSound_MAX && PRIV(creature, TESCreature_pSoundCreature))
	{
		CreatureSounds* sounds = CreatureGetSoundBase(creature)->GetCreatureSounds();
		if (sounds)
		{
			BSSimpleList<CREATURE_SOUND*>* list = PRIV(sounds, CreatureSounds_pSoundListArray)[whichSound];
			if (list && list->m_item)
				sound = list->m_item->pSound;
		}
	}
	return sound;
}

// OBSE's TESModelList::FindNifPath, case insensitive
static bool ModelListHas(TESModelList* models, const char* path)
{
	for (BSSimpleList<const char*>* cur = models->GetNIFFileList(); cur && cur->m_item; cur = cur->m_pkNext) {
		if (!_stricmp(cur->m_item, path))
			return true;
	}
	return false;
}

// OBSE's TESModelList::AddEntry
static bool ModelListAdd(TESModelList* models, const char* path)
{
	if (ModelListHas(models, path))
		return false;
	models->AddNIFFile(path);
	return true;
}

// OBSE's TESModelList::RemoveEntry; the game allocates the paths with new[]
static bool ModelListRemove(TESModelList* models, const char* path)
{
	BSSimpleList<const char*>* head = models->GetNIFFileList();
	BSSimpleList<const char*>* prev = NULL;
	for (BSSimpleList<const char*>* cur = head; cur && cur->m_item; prev = cur, cur = cur->m_pkNext) {
		if (_stricmp(cur->m_item, path))
			continue;
		delete[] cur->m_item;
		if (cur == head)
			head->RemoveHead();
		else {
			prev->m_pkNext = cur->m_pkNext;
			cur->m_pkNext = NULL;
			cur->m_item = NULL;
			delete cur;
		}
		return true;
	}
	return false;
}

class PrintAnimation
{
public:
	PrintAnimation() : index(0) {}
	UInt32 index;

	bool Accept(char* animName)
	{
		Console_Print("%d> %s", index, animName);
		_MESSAGE("%d> %s", index, animName);
		++index;
		return true;
	}
};

static bool Cmd_IsCreature_Execute(COMMAND_ARGS)
{
	result = 0;
	TESActorBase* actorBase = NULL;
	ExtractArgs(PASS_EXTRACT_ARGS, &actorBase);

	if (!actorBase) {
		if (!thisObj) return true;
		actorBase = dynamic_cast<TESActorBase*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));
		if (!actorBase) return true;
	}

	TESCreature* creature = dynamic_cast<TESCreature*>((TESActorBase*)(actorBase));
	if (creature) {
		result = 1;
	}
	return true;
}

enum {
	kCreature_Type = 0,
	kCreature_CombatSkill,
	kCreature_MagicSkill,
	kCreature_StealthSkill,
	kCreature_Reach,
	kCreature_BaseScale,
	kCreature_SoulLevel,
	kCreature_Walks,
	kCreature_Swims,
	kCreature_Flies,
	kCreature_Biped,
	kCreature_WeaponAndShield,
	kCreature_NoHead,
	kCreature_NoLArm,
	kCreature_NoRArm,
	kCreature_NoCombatInWater,
	kCreature_NoMovement,
};

static bool GetCreatureValue(COMMAND_ARGS, UInt32 whichVal)
{
	result = 0;
	TESActorBase* actorBase = NULL;
	ExtractArgs(PASS_EXTRACT_ARGS, &actorBase);

	if (!actorBase) {
		if (!thisObj) return true;
		actorBase = dynamic_cast<TESActorBase*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));
		if (!actorBase) return true;
	}

	TESCreature* creature = dynamic_cast<TESCreature*>((TESActorBase*)(actorBase));
	switch(whichVal) {
		case kCreature_Type: 
			{
				result = (creature) ? (UInt8)PRIV(creature, TESCreature_Data).eType : -1;
				break;
			}

		case kCreature_CombatSkill:
			{
				result = (creature) ? PRIV(creature, TESCreature_Data).iCombat : 0;
				break;
			}

		case kCreature_MagicSkill:
			{
				result = (creature) ? PRIV(creature, TESCreature_Data).iMagic : 0;
				break;
			}

		case kCreature_StealthSkill:
			{
				result = (creature) ? PRIV(creature, TESCreature_Data).iStealth : 0;
				break;
			}
		case kCreature_Reach:
			{
				result = (creature) ? PRIV(creature, TESCreature_cHandReach) : 0;
				break;
			}

		case kCreature_BaseScale:
			{
				result = (creature) ? PRIV(creature, TESCreature_fBaseScale) : 1.0;
				break;
			}
		case kCreature_SoulLevel:
			{
				if (creature) {
					result = (UInt8)PRIV(creature, TESCreature_Data).iSoul;
				} else {
					TESNPC* npc = dynamic_cast<TESNPC*>((TESActorBase*)(actorBase));
					if (npc) result = 5;
				}
				break;
			}

		case kCreature_Walks:
			{
				result = (creature && CreatureFlag(creature, kFlag_CreatureWalks)) ? 1 : 0;
				break;
			}

		case kCreature_Swims:
			{
				result = (creature && CreatureFlag(creature, kFlag_CreatureSwims)) ? 1 : 0;
				break;
			}
		case kCreature_Flies:
			{
				result = (creature && CreatureFlag(creature, kFlag_CreatureFlies)) ? 1 : 0;
				break;
			}
		case kCreature_Biped:
			{
				result = (creature && CreatureFlag(creature, kFlag_IsCreatureBiped)) ? 1 : 0;
				break;
			}
		case kCreature_WeaponAndShield:
			{
				result = (creature && CreatureFlag(creature, kFlag_CreatureWeaponAndShield)) ? 1 : 0;
				break;
			}
		case kCreature_NoHead:
			{
				result = (creature && CreatureFlag(creature, kFlag_CreatureNoHead)) ? 1 : 0;
				break;
			}
		case kCreature_NoLArm:
			{
				result = (creature && CreatureFlag(creature, kFlag_CreatureNoLeftArm)) ? 1 : 0;
				break;
			}
		case kCreature_NoRArm:
			{
				result = (creature && CreatureFlag(creature, kFlag_CreatureNoRightArm)) ? 1 : 0;
				break;
			}
		case kCreature_NoCombatInWater:
			{
				result = (creature && CreatureFlag(creature, kFlag_CreatureNoCombatInWater)) ? 1 : 0;
				break;
			}
		case kCreature_NoMovement:
			{
				result = (creature && CreatureHasNoMovement(creature)) ? 1 : 0;
				break;
			}

		default:
			result = 0;
	}
	return true;
}

static bool Cmd_GetCreatureType_Execute(COMMAND_ARGS)
{
	return GetCreatureValue(PASS_COMMAND_ARGS, kCreature_Type);
}

static bool Cmd_SetCreatureType_Execute(COMMAND_ARGS)
{
	// cmd is a little flaky and probably doesn't do what 90% of users would want it to (make non-horse creatures ridable), but works for the purpose it was requested for
	// problems can arise with mountable creatures: if we set type to something other than horse while creature is ridden, rider can't dismount
	// if we set type to horse for a creature without an ActorParent node, weirdness occurs if actor tries to mount
	// both mostly addressed below
	UInt32 newType;
	Creature* creatureRef = OBLIVION_CAST(thisObj, TESObjectREFR, Creature);
	if (creatureRef && ExtractArgs(PASS_EXTRACT_ARGS, &newType) && newType < eCreatureType_MAX)
	{
		TESCreature* creatureBase = dynamic_cast<TESCreature*>((TESForm*)(((TESForm*)creatureRef->GetObjectReference())));
		if (!creatureBase)
			return true;

		// don't change creature type while creature is being ridden
		if (creatureRef->GetRider())
			return true;

		// don't change to horse-type unless it is ridable
		if (newType == eCreatureType_Horse) {
			NiAVObject* node = creatureRef->Get3D();
			if (!node || !node->GetObjectByName("ActorParent"))
				return true;
		}

		// what we *can't* feasibly check is if another reference to this base object exists in the world and is currently being ridden by an actor.
		// So ideally this cmd should only be used on a mountable creature if the creature is unique
		PRIV(creatureBase, TESCreature_Data).eType = newType;
		result = 1.0;
	}

	return true;
}

static bool Cmd_GetCreatureCombatSkill_Execute(COMMAND_ARGS)
{
	return GetCreatureValue(PASS_COMMAND_ARGS, kCreature_CombatSkill);
}

static bool Cmd_GetCreatureMagicSkill_Execute(COMMAND_ARGS)
{
	return GetCreatureValue(PASS_COMMAND_ARGS, kCreature_MagicSkill);
}

static bool Cmd_GetCreatureStealthSkill_Execute(COMMAND_ARGS)
{
	return GetCreatureValue(PASS_COMMAND_ARGS, kCreature_StealthSkill);
}

static bool Cmd_GetCreatureReach_Execute(COMMAND_ARGS)
{
	return GetCreatureValue(PASS_COMMAND_ARGS, kCreature_Reach);
}

static bool Cmd_GetCreatureBaseScale_Execute(COMMAND_ARGS)
{
	return GetCreatureValue(PASS_COMMAND_ARGS, kCreature_BaseScale);
}

static bool Cmd_GetCreatureSoulLevel_Execute(COMMAND_ARGS)
{
	return GetCreatureValue(PASS_COMMAND_ARGS, kCreature_SoulLevel);
}

static bool Cmd_GetCreatureWalks_Execute(COMMAND_ARGS)
{
	return GetCreatureValue(PASS_COMMAND_ARGS, kCreature_Walks);
}

static bool Cmd_GetCreatureSwims_Execute(COMMAND_ARGS)
{
	return GetCreatureValue(PASS_COMMAND_ARGS, kCreature_Swims);
}

static bool Cmd_GetCreatureFlies_Execute(COMMAND_ARGS)
{
	return GetCreatureValue(PASS_COMMAND_ARGS, kCreature_Flies);
}

static bool Cmd_IsCreatureBiped_Execute(COMMAND_ARGS)
{
	return GetCreatureValue(PASS_COMMAND_ARGS, kCreature_Biped);
}

static bool Cmd_CreatureUsesWeaponAndShield_Execute(COMMAND_ARGS)
{
	return GetCreatureValue(PASS_COMMAND_ARGS, kCreature_WeaponAndShield);
}

static bool Cmd_CreatureHasNoHead_Execute(COMMAND_ARGS)
{
	return GetCreatureValue(PASS_COMMAND_ARGS, kCreature_NoHead);
}

static bool Cmd_CreatureHasNoLeftArm_Execute(COMMAND_ARGS)
{
	return GetCreatureValue(PASS_COMMAND_ARGS, kCreature_NoLArm);
}

static bool Cmd_CreatureHasNoRightArm_Execute(COMMAND_ARGS)
{
	return GetCreatureValue(PASS_COMMAND_ARGS, kCreature_NoRArm);
}

static bool Cmd_CreatureNoCombatInWater_Execute(COMMAND_ARGS)
{
	return GetCreatureValue(PASS_COMMAND_ARGS, kCreature_NoCombatInWater);
}

static bool Cmd_CreatureHasNoMovement_Execute(COMMAND_ARGS)
{
	return GetCreatureValue(PASS_COMMAND_ARGS, kCreature_NoMovement);
}


static bool Cmd_GetRider_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (thisObj)
	{
		Creature* horse = dynamic_cast<Creature*>((TESObjectREFR*)(thisObj));
		if (horse && horse->GetRider())
			*refResult = horse->GetRider()->GetFormID();
	}

	return true;
}


static bool Cmd_GetCreatureSoundBase_Execute(COMMAND_ARGS)
{
	TESActorBase* actorBase = 0;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &actorBase))
		return true;

	if (!actorBase)
		if (thisObj)
			actorBase = dynamic_cast<TESActorBase*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));

	TESCreature* crea = dynamic_cast<TESCreature*>((TESActorBase*)(actorBase));
	if (crea)
	{
		TESCreature* base = CreatureGetSoundBase(crea);
		if (base)
			*refResult = base->GetFormID();
	}

	return true;
}

static bool Cmd_HasModel_Execute(COMMAND_ARGS)
{
	char nifPath[512];
	TESActorBase* actorBase = 0;
	result = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &nifPath, &actorBase))
		return true;

	if (!actorBase)
		if (thisObj)
			actorBase = dynamic_cast<TESActorBase*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));

	TESCreature* crea = dynamic_cast<TESCreature*>((TESActorBase*)(actorBase));
	if (crea && ModelListHas(crea, nifPath))
			result = 1;


	return true;
}

class ModelListDumper
{
public:
	bool Accept(char* nifPath)
	{
		Console_Print("%s", nifPath);
		_MESSAGE("%s", nifPath);
		return true;
	}
};

static bool Cmd_ToggleCreatureModel_Execute(COMMAND_ARGS)
{
	TESActorBase* actorBase = NULL;
	UInt32 bEnable = 0;
	char nifPath[512];
	result = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &nifPath, &bEnable, &actorBase))
		return false;

	if (!actorBase)
		if (thisObj)
			actorBase = dynamic_cast<TESActorBase*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));	

	TESCreature* crea = dynamic_cast<TESCreature*>((TESActorBase*)(actorBase));
	if (!crea)
		return true;
	if (bEnable)
	{
		if (ModelListAdd(crea, nifPath))
			result = 1;
	}
	else
	{
		//ModelListVisitor(&(crea->modelList.modelList)).Visit(ModelListDumper());
		if (ModelListRemove(crea, nifPath))
			result = 1;
		//ModelListVisitor(&crea->modelList.modelList).Visit(ModelListDumper());
	}
	return true;
}

static bool Cmd_GetCreatureModelPaths_Execute(COMMAND_ARGS)
{
	UInt32 arrID = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arrID;

	TESActorBase* actorBase = NULL;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &actorBase))
	{
		if (!actorBase && thisObj)
			actorBase = OBLIVION_CAST(((TESForm*)thisObj->GetObjectReference()), TESForm, TESActorBase);

		if (actorBase)
		{
			TESCreature* crea = OBLIVION_CAST(actorBase, TESActorBase, TESCreature);
			if (crea)
			{
				UInt32 idx = 0;
				for (BSSimpleList<const char*>* cur = crea->GetNIFFileList(); cur && cur->m_item; cur = cur->m_pkNext)
				{
					g_ArrayMap.SetElementString(arrID, ArrayKey(idx), cur->m_item);
					idx++;
				}
			}
		}
	}

	return true;
}

static bool Cmd_GetCreatureSound_Execute(COMMAND_ARGS)
{
	TESActorBase* actorBase = 0;
	UInt32 whichSound = 0;
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &whichSound, &actorBase))
		return true;

	if (!actorBase)
		if (thisObj)
			actorBase = dynamic_cast<TESActorBase*>((TESForm*)(((TESForm*)thisObj->GetObjectReference())));

	TESCreature* crea = dynamic_cast<TESCreature*>((TESActorBase*)(actorBase));
	if (crea)
	{
		TESSound* sound = CreatureGetSound(crea, whichSound);
		if (sound)
			*refResult = sound->GetFormID();
	}
	return true;
}

static bool Cmd_SetCreatureSoundBase_Execute(COMMAND_ARGS)
{
	TESActorBase* abCrea = NULL;
	TESActorBase* abBase = NULL;
	result = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &abBase, &abCrea)) {
		if (!abCrea && thisObj)
			abCrea = OBLIVION_CAST(((TESForm*)thisObj->GetObjectReference()), TESForm, TESActorBase);

		TESCreature* crea = OBLIVION_CAST(abCrea, TESActorBase, TESCreature);
		TESCreature* base = OBLIVION_CAST(abBase, TESActorBase, TESCreature);

		if (crea && base)
			result = CreatureSetSoundBase(crea, base) ? 1.0 : 0.0;
	}

	return true;
}

static bool Cmd_SetCreatureSkill_Execute(COMMAND_ARGS)
{
	char skillname[0x200] = { 0 };
	UInt32 skill = 0;
	TESActorBase* actorBase = NULL;

	if (ExtractArgs(PASS_EXTRACT_ARGS, skillname, &skill, &actorBase)) {
		if (!actorBase && thisObj) {
			actorBase = OBLIVION_CAST(((TESForm*)thisObj->GetObjectReference()), TESForm, TESActorBase);
		}

		TESCreature* crea = OBLIVION_CAST(actorBase, TESActorBase, TESCreature);
		if (crea && skill < 0x100) {
			if (!_stricmp(skillname, "combat")) {
				PRIV(crea, TESCreature_Data).iCombat = skill;
			}
			else if (!_stricmp(skillname, "stealth")) {
				PRIV(crea, TESCreature_Data).iStealth = skill;
			}
			else if (!_stricmp(skillname, "magic")) {
				PRIV(crea, TESCreature_Data).iMagic = skill;
			}
		}
	}

	return true;
}

#endif

CommandInfo kCommandInfo_IsCreature =
{
	"IsCreature",
	"",
	0,
	"returns 1 if the passed actor base is a creature",
	0,
	1,
	kParams_OneOptionalActorBase,
	HANDLER(Cmd_IsCreature_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCreatureType =
{
	"GetCreatureType",
	"",
	0,
	"returns the type of the calling creature or passed refID",
	0,
	1,
	kParams_OneOptionalActorBase,
	HANDLER(Cmd_GetCreatureType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCreatureCombatSkill =
{
	"GetCreatureCombatSkill",
	"GetCreatureCombat",
	0,
	"returns the combat skill of the calling creature or passed refID",
	0,
	1,
	kParams_OneOptionalActorBase,
	HANDLER(Cmd_GetCreatureCombatSkill_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCreatureMagicSkill =
{
	"GetCreatureMagicSkill",
	"GetCreatureMagic",
	0,
	"returns the magic skill of the calling creature or passed refID",
	0,
	1,
	kParams_OneOptionalActorBase,
	HANDLER(Cmd_GetCreatureMagicSkill_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCreatureStealthSkill =
{
	"GetCreatureStealthSkill",
	"GetCreatureStealth",
	0,
	"returns the stealth skill of the calling creature or passed refID",
	0,
	1,
	kParams_OneOptionalActorBase,
	HANDLER(Cmd_GetCreatureStealthSkill_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCreatureBaseScale =
{
	"GetCreatureBaseScale",
	"GetCreatureScale",
	0,
	"returns the base scale of the calling creature or passed refID",
	0,
	1,
	kParams_OneOptionalActorBase,
	HANDLER(Cmd_GetCreatureBaseScale_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCreatureReach =
{
	"GetCreatureReach",
	"",
	0,
	"returns the reach of the calling creature or passed refID",
	0,
	1,
	kParams_OneOptionalActorBase,
	HANDLER(Cmd_GetCreatureReach_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCreatureSoulLevel =
{
	"GetCreatureSoulLevel", "GetActorSoulLevel",
	0,
	"returns the soul level of the calling actor or passed refID",
	0, 1, kParams_OneOptionalActorBase,
	HANDLER(Cmd_GetCreatureSoulLevel_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCreatureWalks =
{
	"GetCreatureWalks", "CreatureWalks",
	0,
	"returns 1 if the calling creature or creature refID has the Walk flag",
	0, 1, kParams_OneOptionalActorBase,
	HANDLER(Cmd_GetCreatureWalks_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCreatureFlies =
{
	"GetCreatureFlies", "CreatureFlies",
	0,
	"returns 1 if the calling creature or creature refID has the Flies flag",
	0, 1, kParams_OneOptionalActorBase,
	HANDLER(Cmd_GetCreatureFlies_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCreatureSwims =
{
	"GetCreatureSwims", "CreatureSwims",
	0,
	"returns 1 if the calling creature or creature refID has the Swims flag",
	0, 1, kParams_OneOptionalActorBase,
	HANDLER(Cmd_GetCreatureSwims_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsCreatureBiped =
{
	"IsCreatureBiped", "IsBiped",
	0,
	"returns 1 if the calling creature or creature refID is marked as a biped",
	0, 1, kParams_OneOptionalActorBase,
	HANDLER(Cmd_IsCreatureBiped_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_CreatureHasNoMovement =
{
	"CreatureHasNoMovement", "",
	0,
	"returns 1 if the calling creature or creature refID has the None movement flag",
	0, 1, kParams_OneOptionalActorBase,
	HANDLER(Cmd_CreatureHasNoMovement_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_CreatureHasNoHead =
{
	"CreatureHasNoHead", "",
	0,
	"returns 1 if the calling creature or creature refID has the NoHead flag",
	0, 1, kParams_OneOptionalActorBase,
	HANDLER(Cmd_CreatureHasNoHead_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_CreatureHasNoLeftArm =
{
	"CreatureHasNoLeftArm", "",
	0,
	"returns 1 if the calling creature or creature refID has the NoLeftArm flag",
	0, 1, kParams_OneOptionalActorBase,
	HANDLER(Cmd_CreatureHasNoLeftArm_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_CreatureHasNoRightArm =
{
	"CreatureHasNoRightArm", "",
	0,
	"returns 1 if the calling creature or creature refID has the NoRightArm flag",
	0, 1, kParams_OneOptionalActorBase,
	HANDLER(Cmd_CreatureHasNoRightArm_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_CreatureNoCombatInWater =
{
	"CreatureNoCombatInWater", "",
	0,
	"returns 1 if the calling creature or creature refID has the NoCombatInWater flag",
	0, 1, kParams_OneOptionalActorBase,
	HANDLER(Cmd_CreatureNoCombatInWater_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_CreatureUsesWeaponAndShield =
{
	"CreatureUsesWeaponAndShield", "",
	0,
	"returns 1 if the calling creature or creature refID has the WeaponAndShield flag",
	0, 1, kParams_OneOptionalActorBase,
	HANDLER(Cmd_CreatureUsesWeaponAndShield_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetRider =
{
	"GetRider", "",
	0,
	"returns a reference to the actor currently riding the calling horse",
	1,
	0,
	NULL,
	HANDLER(Cmd_GetRider_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCreatureSoundBase =
{
	"GetCreatureSoundBase", "",
	0,
	"returns the creature from which the specified creature's sounds are derived",
	0,
	1,
	kParams_OneOptionalActorBase,
	HANDLER(Cmd_GetCreatureSoundBase_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_OneStringOneOptionalActorBase[2] =
{
	{	"model path",	kParamType_String,		0	},
	{	"creature",		kParamType_ActorBase,	1	},
};

CommandInfo kCommandInfo_HasModel =
{
	"HasModel",
	"",
	0,
	"returns 1 if the creature has the specified model path",
	0,
	2,
	kParams_OneStringOneOptionalActorBase,
	HANDLER(Cmd_HasModel_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_ToggleCreatureModel[3] =
{
	{	"model path",	kParamType_String,		0	},
	{	"bool",			kParamType_Integer,		0	},
	{	"creature",		kParamType_ActorBase,	1	},
};

CommandInfo kCommandInfo_ToggleCreatureModel =
{
	"ToggleCreatureModel",
	"ToggleModel",
	0,
	"toggles a nifpath on or off in a creature's model list",
	0,
	3,
	kParams_ToggleCreatureModel,
	HANDLER(Cmd_ToggleCreatureModel_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_OneIntOneOptionalActorBase[2] =
{
	{	"int",	kParamType_Integer,		0 },
	{	"actor",kParamType_ActorBase,	1 },
};

CommandInfo kCommandInfo_GetCreatureSound =
{
	"GetCreatureSound",
	"",
	0,
	"returns the sound associated with a creature action",
	0,
	2,
	kParams_OneIntOneOptionalActorBase,
	HANDLER(Cmd_GetCreatureSound_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCreatureModelPaths =
{
	"GetCreatureModelPaths",
	"",
	0,
	"returns an array of model paths",
	0,
	1,
	kParams_OneOptionalActorBase,
	HANDLER(Cmd_GetCreatureModelPaths_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_OneActorBase_OneOptionalActorBase[] =
{
	{	"actor base",	kParamType_ActorBase,	0	},
	{	"actor base",	kParamType_ActorBase,	1	},
};

DEFINE_COMMAND(SetCreatureSoundBase, "sets the creature from which the creature inherits its sounds. The inheriting creature must not itself be a sound base (mustn't define its own sounds), and the creature specified as the sound base must be a sound base (defining its own sounds) or null.",
			   0, 2, kParams_OneActorBase_OneOptionalActorBase);

static ParamInfo kParams_SetCreatureSkill[3] =
{
	{ "skillName",	kParamType_String,		0	},
	{ "skillLevel", kParamType_Integer,		0	},
	{ "creature",	kParamType_ActorBase,	1	},
};

DEFINE_COMMAND(SetCreatureSkill, sets the skill level for a creatures skill, 0, 3, kParams_SetCreatureSkill);

DEFINE_COMMAND(SetCreatureType, sets the type of the creature, 1, 1, kParams_OneInt);