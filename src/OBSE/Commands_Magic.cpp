#include "OBSE/obse_prefix.h"
#include "OBSE/Commands_Magic.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Utilities.h"
#include "OBSE/Script.h"
#include "OBSE/ScriptUtils.h"

#if OBLIVION

#include "OBSE/GameAPI.h"
#include "OBSE/GameForms.h"
#include "OBSE/GameObjects.h"
#include "OBSE/StringVar.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/ExpressionEvaluator.h"
#include "OBSE/GameActorValues.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/TESSpellList.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/BirthSigns.h"
#include "OBSE/Access.h"
#include "TESShared/Magic/MagicExtensions.h"

enum {
	kMagic_ItemType = 0,
	kMagic_EffectCount,
	kMagic_IsAutoCalc,
	kMagic_EffectCode = 50,
	kMagic_EffectMagnitude,
	kMagic_EffectArea,
	kMagic_EffectDuration,
	kMagic_EffectRange,
	kMagic_EffectActorValue,
	kMagic_EffectIsScripted,
	kMagic_EffectScript = 75,
	kMagic_EffectScriptVisualEffect,
	kMagic_EffectScriptSchool,
	kMagic_EffectScriptHostile,
	kMagic_EffectScriptName,
	kMagic_SpellType = 100,
	kMagic_SpellMagickaCost,
	kMagic_SpellMasteryLevel,
	kMagic_SpellSchool,
	kMagic_SpellExplodes,
	kMagic_EnchantmentType = 150,
	kMagic_EnchantmentCharge,
	kMagic_EnchantmentCost,
};

// OBSE's MagicItem::EType
enum {
	kMIType_None = 0,
	kMIType_Spell,
	kMIType_Enchantment,
	kMIType_Alchemy,
	kMIType_Ingredient,
};

// OBSE's SpellItem and EnchantmentItem constants
enum {
	kSpellType_Ability = 4,
	kSpellLevel_Master = 4,
	kEnchantType_Apparel = 3,
	kEffectSchool_Restoration = 5,
};

enum {
	kSpellFlag_PCStart =					0x4,
	kSpellFlag_ImmuneToSilence =			0xA,
	kSpellFlag_AreaEffectIgnoresLOS =		0x10,
	kSpellFlag_ScriptEffectAlwaysApplies =	0x20,
	kSpellFlag_DisallowAbsorbReflect =		0x40,
	kSpellFlag_TouchExplodesWithNoTarget =	0x80,
};

static const UInt32 kEffectCode_SEFF = MACRO_SWAP32('SEFF');

// Effect item helpers (OBSE's EffectItem/EffectItemList methods)

static EffectItemData& EIData(EffectItem* e) { return PRIV(e, EffectItem_data); }
static ScriptEffectItemData* EIScript(EffectItem* e) { return PRIV(e, EffectItem_pScriptEffectData); }

static EffectItemList* EffectListOf(TESForm* form)
{
	return form ? dynamic_cast<EffectItemList*>(form) : NULL;
}

// OBSE Visitor semantics: the walk stops at the first empty node
static UInt32 EffectCount(EffectItemList* list)
{
	UInt32 count = 0;
	for (BSSimpleList<EffectItem*>* node = list; node && node->m_item; node = node->m_pkNext)
		count++;
	return count;
}

static EffectItem* NthEffect(EffectItemList* list, UInt32 n)
{
	UInt32 count = 0;
	BSSimpleList<EffectItem*>* node = list;
	while (node && count < n && node->m_item) {
		++count;
		node = node->m_pkNext;
	}
	return (count == n && node) ? node->m_item : NULL;
}

static UInt32 AddEffect(EffectItemList* list, EffectItem* item)
{
	list->AddItem(item);
	return EffectCount(list) - 1;
}

static bool EIIsScripted(EffectItem* e) { return (UInt32)EIData(e).iEffectID == kEffectCode_SEFF; }
static UInt32 EIScriptRefID(EffectItem* e) { return EIScript(e) ? EIScript(e)->iScriptID : 0; }
static UInt32 EIScriptSchool(EffectItem* e) { return EIScript(e) ? (UInt32)EIScript(e)->iMagicSchool : 0; }
static UInt32 EIScriptVisualEffect(EffectItem* e) { return EIScript(e) ? (UInt32)EIScript(e)->iVisualsEffectID : 0; }
static bool EIScriptHostile(EffectItem* e) { return EIScript(e) ? EIScript(e)->bHostile : false; }

static bool EIHasActorValue(EffectItem* e)
{
	EffectSetting* setting = e->GetEffectSetting();
	return setting && setting->IsFlagSetAny(EffectSetting::USE_ASSOCIATED_ATTR | EffectSetting::USE_ASSOCIATED_SKILL);
}

static UInt32 EIGetActorValue(EffectItem* e)
{
	return EIHasActorValue(e) ? (UInt32)EIData(e).iActorValue : kActorVal_NoActorValue;
}

static void EISetActorValue(EffectItem* e, UInt32 actorValue)
{
	if (!EIHasActorValue(e))
		return;
	EffectSetting* setting = e->GetEffectSetting();
	bool valid = setting->IsFlagSet(EffectSetting::USE_ASSOCIATED_ATTR) ? actorValue <= kActorVal_Luck
		: (actorValue >= kActorVal_Armorer && actorValue <= kActorVal_Speechcraft);
	if (valid)
		EIData(e).iActorValue = (ActorValue::Index)actorValue;
}

static void EISetSchool(ScriptEffectItemData* info, UInt32 school)
{
	// accepts actor value codes as well as school codes
	if (school >= kActorVal_Alteration)
		school -= kActorVal_Alteration;
	if (school <= kEffectSchool_Restoration)
		info->iMagicSchool = (MagicSystem::School)school;
}

// OBSE's cost formula; the skill factor is 1 for every caller here
static float EIMagickaCost(EffectItem* e)
{
	EffectItemData& d = EIData(e);
	return MagicFormulas::GetMagicEffectCost(MagicExtensions::BaseCost(e), d.iArea, d.iDuration, d.iMagnitude, d.iRange == MagicSystem::TARGET);
}

static UInt32 EffectListMagickaCost(EffectItemList* list)
{
	UInt32 cost = 0;
	for (BSSimpleList<EffectItem*>* node = list; node && node->m_item; node = node->m_pkNext)
		cost += EIMagickaCost(node->m_item);
	return cost;
}

// OBSE's default effect items for AddEffectItem (range and actor value per effect code)
struct EffectProxy
{
	UInt32 effectCode;
	MagicSystem::Range range;
	UInt32 actorValue;
};

#define PROXY(code, range, av) { MACRO_SWAP32(code), range, av }

static const EffectProxy kEffectProxies[] =
{
	PROXY('ABAT', MagicSystem::TOUCH, kActorVal_Luck),	// Absorb Attribute
	PROXY('ABFA', MagicSystem::TOUCH, kActorVal_Fatigue),	// Absorb Fatigue
	PROXY('ABHE', MagicSystem::TOUCH, kActorVal_Health),	// Absorb Health
	PROXY('ABSK', MagicSystem::TOUCH, kActorVal_Acrobatics),	// Absorb Skill
	PROXY('ABSP', MagicSystem::TOUCH, kActorVal_Magicka),	// Absorb Spell Points
	PROXY('BA01', MagicSystem::SELF, 0x8),
	PROXY('BA02', MagicSystem::SELF, 0x8),
	PROXY('BA03', MagicSystem::SELF, 0x8),
	PROXY('BA04', MagicSystem::SELF, 0x8),
	PROXY('BA05', MagicSystem::SELF, 0x8),
	PROXY('BA06', MagicSystem::SELF, 0x8),
	PROXY('BA07', MagicSystem::SELF, 0x8),
	PROXY('BA08', MagicSystem::SELF, 0x8),
	PROXY('BA09', MagicSystem::SELF, 0x8),
	PROXY('BA10', MagicSystem::SELF, 0x8),
	PROXY('BABO', MagicSystem::SELF, 0x8),	// Bound Boots
	PROXY('BACU', MagicSystem::SELF, 0x8),	// Bound Cuirass
	PROXY('BAGA', MagicSystem::SELF, 0x8),	// Bound Gauntlets
	PROXY('BAGR', MagicSystem::SELF, 0x8),	// Bound Greaves
	PROXY('BAHE', MagicSystem::SELF, 0x8),	// Bound Helmet
	PROXY('BASH', MagicSystem::SELF, 0x8),	// Bound Shield
	PROXY('BRDN', MagicSystem::TOUCH, kActorVal_Encumbrance),	// Burden
	PROXY('BW01', MagicSystem::SELF, 0x8),
	PROXY('BW02', MagicSystem::SELF, 0x8),
	PROXY('BW03', MagicSystem::SELF, 0x8),
	PROXY('BW04', MagicSystem::SELF, 0x8),
	PROXY('BW05', MagicSystem::SELF, 0x8),
	PROXY('BW06', MagicSystem::SELF, 0x8),
	PROXY('BW07', MagicSystem::SELF, 0x8),
	PROXY('BW08', MagicSystem::SELF, 0x8),
	PROXY('BWAX', MagicSystem::SELF, 0x8),	// Bound Axe
	PROXY('BWBO', MagicSystem::SELF, 0x8),	// Bound Bow
	PROXY('BWDA', MagicSystem::SELF, 0x8),	// Bound Dagger
	PROXY('BWMA', MagicSystem::SELF, 0x8),	// Bound Mace
	PROXY('BWSW', MagicSystem::SELF, 0x8),	// Bound Sword
	PROXY('CALM', MagicSystem::TOUCH, kActorVal_Aggression),	// Calm
	PROXY('CHML', MagicSystem::SELF, kActorVal_Chameleon),	// Chameleon
	PROXY('CHRM', MagicSystem::TOUCH, kActorVal_Personality),	// Charm
	PROXY('COCR', MagicSystem::TOUCH, 0x8),	// Command Creature
	PROXY('COHU', MagicSystem::TOUCH, 0x8),	// Command Humanoid
	PROXY('CUDI', MagicSystem::SELF, 0x8),	// Cure Disease
	PROXY('CUPA', MagicSystem::SELF, 0x8),	// Cure Paralysis
	PROXY('CUPO', MagicSystem::SELF, 0x8),	// Cure Poison
	PROXY('DARK', MagicSystem::SELF, kActorVal_Darkness),	// Darkness - DO NOT USE
	PROXY('DEMO', MagicSystem::TOUCH, kActorVal_Confidence),	// Demoralize
	PROXY('DGAT', MagicSystem::TOUCH, kActorVal_Luck),	// Damage Attribute
	PROXY('DGFA', MagicSystem::TOUCH, kActorVal_Fatigue),	// Damage Fatigue
	PROXY('DGHE', MagicSystem::TOUCH, kActorVal_Health),	// Damage Health
	PROXY('DGSP', MagicSystem::TOUCH, kActorVal_Magicka),	// Damage Spell Points
	PROXY('DIAR', MagicSystem::TOUCH, 0x8),	// Disintegrate Armor
	PROXY('DIWE', MagicSystem::TOUCH, 0x8),	// Disintegrate Weapons
	PROXY('DRAT', MagicSystem::TOUCH, kActorVal_Luck),	// Drain Attribute
	PROXY('DRFA', MagicSystem::TOUCH, kActorVal_Fatigue),	// Drain Fatigue
	PROXY('DRHE', MagicSystem::TOUCH, kActorVal_Health),	// Drain Health
	PROXY('DRSK', MagicSystem::TOUCH, kActorVal_Acrobatics),	// Drain Skill
	PROXY('DRSP', MagicSystem::TOUCH, kActorVal_Magicka),	// Drain Spell Points
	PROXY('DSPL', MagicSystem::TOUCH, 0x8),	// Dispel
	PROXY('DTCT', MagicSystem::SELF, kActorVal_DetectLifeRange),	// Detect Life
	PROXY('DUMY', MagicSystem::SELF, 0x8),	// Mehrunes Dagon Custom Effect
	PROXY('FIDG', MagicSystem::TOUCH, 0x8),	// Fire Damage
	PROXY('FISH', MagicSystem::SELF, kActorVal_ResistFire),	// Fire Shield
	PROXY('FOAT', MagicSystem::SELF, kActorVal_Luck),	// Fortify Attribute
	PROXY('FOFA', MagicSystem::SELF, kActorVal_Fatigue),	// Fortify Fatigue
	PROXY('FOHE', MagicSystem::SELF, kActorVal_Health),	// Fortify Health
	PROXY('FOMM', MagicSystem::SELF, kActorVal_MagickaMultiplier),	// Fortify Magicka Multiplier
	PROXY('FOSK', MagicSystem::SELF, kActorVal_Acrobatics),	// Fortify Skill
	PROXY('FOSP', MagicSystem::SELF, kActorVal_Magicka),	// Fortify Spell Points
	PROXY('FRDG', MagicSystem::TOUCH, 0x8),	// Frost Damage
	PROXY('FRNZ', MagicSystem::TOUCH, kActorVal_Aggression),	// Frenzy
	PROXY('FRSH', MagicSystem::SELF, kActorVal_ResistFrost),	// Frost Shield
	PROXY('FTHR', MagicSystem::SELF, kActorVal_Encumbrance),	// Feather
	PROXY('INVI', MagicSystem::SELF, kActorVal_Invisibility),	// Invisibility
	PROXY('LGHT', MagicSystem::SELF, 0x8),	// Light
	PROXY('LISH', MagicSystem::SELF, kActorVal_ResistShock),	// Lightning Shield
	PROXY('LOCK', MagicSystem::TOUCH, 0x8),	// Lock - DO NOT USE
	PROXY('MYHL', MagicSystem::SELF, 0x8),	// Summon Mythic Dawn Helm
	PROXY('MYTH', MagicSystem::SELF, 0x8),	// Summon Mythic Dawn Armor
	PROXY('NEYE', MagicSystem::SELF, kActorVal_NightEyeBonus),	// Night-Eye
	PROXY('OPEN', MagicSystem::TARGET, 0x8),	// Open
	PROXY('PARA', MagicSystem::TOUCH, kActorVal_Paralysis),	// Paralyze
	PROXY('POSN', MagicSystem::TOUCH, 0x8),	// Poison Info
	PROXY('RALY', MagicSystem::TOUCH, kActorVal_Confidence),	// Rally
	PROXY('REAN', MagicSystem::TOUCH, 0x8),	// Reanimate
	PROXY('REAT', MagicSystem::SELF, kActorVal_Luck),	// Restore Attribute
	PROXY('REDG', MagicSystem::SELF, kActorVal_ReflectDamage),	// Reflect Damage
	PROXY('REFA', MagicSystem::SELF, kActorVal_Fatigue),	// Restore Fatigue
	PROXY('REHE', MagicSystem::SELF, 0x8),	// RestoreHealth
	PROXY('RESP', MagicSystem::SELF, kActorVal_Magicka),	// Restore Spell Points
	PROXY('RFLC', MagicSystem::SELF, kActorVal_SpellReflectChance),	// Reflect
	PROXY('RSDI', MagicSystem::SELF, kActorVal_ResistDisease),	// Resist Disease
	PROXY('RSFI', MagicSystem::SELF, kActorVal_ResistFire),	// Resist Fire
	PROXY('RSFR', MagicSystem::SELF, kActorVal_ResistFrost),	// Resist Frost
	PROXY('RSMA', MagicSystem::SELF, kActorVal_ResistMagic),	// Resist Magic
	PROXY('RSNW', MagicSystem::SELF, kActorVal_ResistNormalWeapons),	// Resist Normal Weapons
	PROXY('RSPA', MagicSystem::SELF, kActorVal_ResistParalysis),	// Resist Paralysis
	PROXY('RSPO', MagicSystem::SELF, kActorVal_ResistPoison),	// Resist Poison
	PROXY('RSSH', MagicSystem::SELF, kActorVal_ResistShock),	// Resist Shock
	PROXY('RSWD', MagicSystem::SELF, 0x8),	// Resist Water Damage
	PROXY('SABS', MagicSystem::SELF, kActorVal_SpellAbsorbChance),	// Spell Absorption
	PROXY('SEFF', MagicSystem::SELF, 0x8),	// Script Effect
	PROXY('SHDG', MagicSystem::TOUCH, 0x8),	// Shock Damage
	PROXY('SHLD', MagicSystem::SELF, kActorVal_DefendBonus),	// Shield
	PROXY('SLNC', MagicSystem::TOUCH, kActorVal_Silence),	// Silence
	PROXY('STMA', MagicSystem::SELF, kActorVal_StuntedMagicka),	// Stunted Magicka
	PROXY('STRP', MagicSystem::TOUCH, 0x8),	// Soul Trap
	PROXY('SUDG', MagicSystem::SELF, 0x8),	// Sun Damage
	PROXY('TELE', MagicSystem::TARGET, 0x8),	// Telekinesis
	PROXY('TURN', MagicSystem::TOUCH, 0x8),	// Turn Undead
	PROXY('VAMP', MagicSystem::SELF, 0x8),	// Vampirism
	PROXY('WABR', MagicSystem::SELF, kActorVal_WaterBreathing),	// Water Breathing
	PROXY('WAWA', MagicSystem::SELF, kActorVal_WaterWalking),	// Water Walking
	PROXY('WKDI', MagicSystem::TOUCH, kActorVal_ResistDisease),	// Weakness to Disease
	PROXY('WKFI', MagicSystem::TOUCH, kActorVal_ResistFire),	// Weakness to Fire
	PROXY('WKFR', MagicSystem::TOUCH, kActorVal_ResistFrost),	// Weakness to Frost
	PROXY('WKMA', MagicSystem::TOUCH, kActorVal_ResistMagic),	// Weakness to Magic
	PROXY('WKNW', MagicSystem::TOUCH, kActorVal_ResistNormalWeapons),	// Weakness to Normal Weapons
	PROXY('WKPO', MagicSystem::TOUCH, kActorVal_ResistPoison),	// Weakness to Poison
	PROXY('WKSH', MagicSystem::SELF, kActorVal_ResistShock),	// Weakness to Shock
	PROXY('Z001', MagicSystem::SELF, 0x8),	// Summon Rufio's Ghost (Extra Summon 01)
	PROXY('Z002', MagicSystem::SELF, 0x8),	// Summon Ancestor Guardian (Extra Summon 02)
	PROXY('Z003', MagicSystem::SELF, 0x8),	// Extra Summon 03
	PROXY('Z004', MagicSystem::SELF, 0x8),	// Extra Summon 04
	PROXY('Z005', MagicSystem::SELF, 0x8),	// Summon Bear (Extra Summon 05)
	PROXY('Z006', MagicSystem::SELF, 0x8),
	PROXY('Z007', MagicSystem::SELF, 0x8),
	PROXY('Z008', MagicSystem::SELF, 0x8),
	PROXY('Z009', MagicSystem::SELF, 0x8),
	PROXY('Z010', MagicSystem::SELF, 0x8),
	PROXY('Z011', MagicSystem::SELF, 0x8),
	PROXY('Z012', MagicSystem::SELF, 0x8),
	PROXY('Z013', MagicSystem::SELF, 0x8),
	PROXY('Z014', MagicSystem::SELF, 0x8),
	PROXY('Z015', MagicSystem::SELF, 0x8),
	PROXY('Z016', MagicSystem::SELF, 0x8),
	PROXY('Z017', MagicSystem::SELF, 0x8),
	PROXY('Z018', MagicSystem::SELF, 0x8),
	PROXY('Z019', MagicSystem::SELF, 0x8),
	PROXY('Z020', MagicSystem::SELF, 0x8),
	PROXY('ZCLA', MagicSystem::SELF, 0x8),	// Summon Clannfear
	PROXY('ZDAE', MagicSystem::SELF, 0x8),	// Summon Daedroth
	PROXY('ZDRE', MagicSystem::SELF, 0x8),	// Summon Dremora
	PROXY('ZDRL', MagicSystem::SELF, 0x8),	// Summon Dremora Lord
	PROXY('ZFIA', MagicSystem::SELF, 0x8),	// Summon Fire Atronach
	PROXY('ZFRA', MagicSystem::SELF, 0x8),	// Summon Frost Atronach
	PROXY('ZGHO', MagicSystem::SELF, 0x8),	// Summon Ghost
	PROXY('ZHDZ', MagicSystem::SELF, 0x8),	// Summon Headless Zombie
	PROXY('ZLIC', MagicSystem::SELF, 0x8),	// Summon Lich
	PROXY('ZSCA', MagicSystem::SELF, 0x8),	// Summon Scamp
	PROXY('ZSKA', MagicSystem::SELF, 0x8),	// Summon Skeleton
	PROXY('ZSKC', MagicSystem::SELF, 0x8),	// Summon Skeleton Archer
	PROXY('ZSKE', MagicSystem::SELF, 0x8),	// Summon Skeleton Champion
	PROXY('ZSKH', MagicSystem::SELF, 0x8),	// Summon Skeleton Hero
	PROXY('ZSPD', MagicSystem::SELF, 0x8),	// Summon Spider Daedra
	PROXY('ZSTA', MagicSystem::SELF, 0x8),	// Summon Storm Atronach
	PROXY('ZWRA', MagicSystem::SELF, 0x8),	// Summon Wraith
	PROXY('ZWRL', MagicSystem::SELF, 0x8),	// Summon Wraith Lord
	PROXY('ZXIV', MagicSystem::SELF, 0x8),	// Summon Xivilai
	PROXY('ZZOM', MagicSystem::SELF, 0x8),	// Summon Zombie
};

#undef PROXY

static const EffectProxy* ProxyFor(UInt32 effectCode)
{
	if (!EffectSettingCollection::GetEffectSetting((MagicSystem::EffectID)effectCode))
		return NULL;
	for (UInt32 i = 0; i < SIZEOF_ARRAY(kEffectProxies, EffectProxy); i++)
		if (kEffectProxies[i].effectCode == effectCode)
			return &kEffectProxies[i];
	return NULL;
}

// OBSE's EffectItem::Create: a game effect item for the code, or NULL for an unknown code
static EffectItem* CreateEffectItem(UInt32 effectCode)
{
	EffectSetting* setting = EffectSettingCollection::GetEffectSetting((MagicSystem::EffectID)effectCode);
	return setting ? new EffectItem(setting) : NULL;
}

// OBSE's proxy->Clone(): a new item copied from the proxy (no magnitude, area or duration)
static EffectItem* CloneProxy(const EffectProxy* proxy)
{
	EffectItem* item = CreateEffectItem(proxy->effectCode);
	if (!item)
		return NULL;
	item->SetRange(proxy->range);
	EIData(item).iActorValue = (ActorValue::Index)proxy->actorValue;
	if (ScriptEffectItemData* info = EIScript(item)) {
		info->iScriptID = 0;
		info->cEffectName.Set("Unknown", 0);
		info->iMagicSchool = (MagicSystem::School)0;
		info->iVisualsEffectID = (MagicSystem::EffectID)0;
		info->bHostile = false;
	}
	PRIV(item, EffectItem_fRawCost) = -1.0f;
	return item;
}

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

static SpellItem* SpellOf(TESForm* form) { return form ? dynamic_cast<SpellItem*>(form) : NULL; }

static bool GetMagicItemType(MagicItem* magicItem, double& result)
{
	if (!magicItem) return true;
	result = MagicItemTypeOf(magicItem);
	return true;
}

static bool GetMagicItemEffectCount(EffectItemList* list, double& result)
{
	if (!list) return true;
	result = EffectCount(list);
	return true;
}

static bool GetEffectItemValue(EffectItem* effect, UInt32 valueType, double& result)
{
	if (!effect) return true;

	switch(valueType) {
		case kMagic_EffectCode:
			result = (SInt32)EIData(effect).iEffectID;
			break;
		case kMagic_EffectMagnitude:
			result = (UInt32)EIData(effect).iMagnitude;
			break;
		case kMagic_EffectArea:
			result = (UInt32)EIData(effect).iArea;
			break;
		case kMagic_EffectDuration:
			result = (UInt32)EIData(effect).iDuration;
			break;
		case kMagic_EffectRange:
			result = (UInt32)EIData(effect).iRange;
			break;
		case kMagic_EffectActorValue:
			result = EIGetActorValue(effect);
			break;
		case kMagic_EffectIsScripted:
			result = EIIsScripted(effect) ? 1 : 0;
			break;
		case kMagic_EffectScript:
			{
				UInt32* refResult = (UInt32*)&result;
				*refResult = EIScriptRefID(effect);
				break;
			}
		case kMagic_EffectScriptVisualEffect:
			result = EIScriptVisualEffect(effect);
			break;
		case kMagic_EffectScriptSchool:
			result = EIScriptSchool(effect);
			break;
		case kMagic_EffectScriptHostile:
			result = EIScriptHostile(effect) ? 1 : 0;
			break;
		default:
			break;
	}
	return true;
}

static bool GetSpellItemValue(SpellItem* spell, UInt32 valueType, double& result, TESForm* form = NULL)
{
	if (!spell) return true;
	SpellItemData& data = PRIV(spell, SpellItem_data);

	switch(valueType) {
		case kMagic_SpellType:
			result = (UInt32)data.iSpellType;
			break;
		case kMagic_SpellMagickaCost:
			if (Actor* caster = dynamic_cast<Actor*>(form))
				result = (UInt32)caster->GetSpellCost(spell);
			else
				result = (UInt32)spell->GetCost(NULL);
			break;
		case kMagic_SpellMasteryLevel:
			result = (UInt32)spell->GetLevel();
			break;
		case kMagic_SpellSchool:
			{
				UInt32 skillAV = (UInt32)spell->GetAssociatedSkill() - kActorVal_Alteration;
				result = (skillAV < 6) ? skillAV : (UInt32)-1;
				break;
			}
		case kMagic_SpellExplodes:
			result = (data.iFlags & kSpellFlag_TouchExplodesWithNoTarget) ? 1 : 0;
			break;
		default:
			break;
	}
	return true;
}

static bool GetEnchantmentItemValue(EnchantmentItem* enchantItem, UInt32 valueType, double& result)
{
	if (!enchantItem) return true;
	EnchantmentItemData& data = PRIV(enchantItem, EnchantmentItem_data);

	switch(valueType)
	{
		case kMagic_EnchantmentType:
			result = (UInt32)data.eCastingType;
			break;
		case kMagic_EnchantmentCharge:
			result = (UInt32)data.iChargeOverride;
			break;
		case kMagic_EnchantmentCost:
			if (!enchantItem->IsAutoCalc())
				result = (UInt32)data.iCostOverride;
			else
				result = EffectListMagickaCost(enchantItem);
			break;
		default:
			break;
	}
	return true;
}

static bool GetNthEffectItemValue(EffectItemList* list, UInt32 valueType, UInt32 whichEffect, double& result)
{
	if (!list) return true;
	return GetEffectItemValue(NthEffect(list, whichEffect), valueType, result);
}

static bool GetMagicItemValue(MagicItem* magicItem, UInt32 valueType, UInt32 whichEffect, double& result)
{
	if (!magicItem) return true;

	switch(valueType) {
		case kMagic_ItemType:
			return GetMagicItemType(magicItem, result);

		case kMagic_EffectCount:
			return GetMagicItemEffectCount(magicItem, result);

		case kMagic_IsAutoCalc:
			if (MagicItemTypeOf(magicItem) != kMIType_None)
				result = magicItem->IsAutoCalc() ? 1 : 0;
			break;

		case kMagic_EffectCode:
		case kMagic_EffectMagnitude:
		case kMagic_EffectArea:
		case kMagic_EffectDuration:
		case kMagic_EffectRange:
			return GetNthEffectItemValue(magicItem, valueType, whichEffect, result);

		case kMagic_SpellType:
		case kMagic_SpellMagickaCost:
		case kMagic_SpellMasteryLevel:
		case kMagic_SpellSchool:
		case kMagic_SpellExplodes:
			if (SpellItem* spell = dynamic_cast<SpellItem*>(magicItem))
				return GetSpellItemValue(spell, valueType, result);
			break;

		case kMagic_EnchantmentType:
		case kMagic_EnchantmentCharge:
		case kMagic_EnchantmentCost:
			if (EnchantmentItem* enchant = dynamic_cast<EnchantmentItem*>(magicItem))
				return GetEnchantmentItemValue(enchant, valueType, result);
			break;
	}
	return true;
}

static bool Cmd_GetMagicItemValue_Execute(COMMAND_ARGS)
{
	result = 0;

	UInt32 valueType = 0;
	MagicItem* magicItem = NULL;
	UInt32 whichEffect = 0;
	ExtractArgs(PASS_EXTRACT_ARGS, &valueType, &magicItem, &whichEffect);

	return GetMagicItemValue(magicItem, valueType, whichEffect, result);
}

class EffectCodeFinder
{
	UInt32 m_effectCode;
	UInt32 m_count;
	UInt32 m_av;
	bool m_bMatchAV;
public:
	EffectCodeFinder(UInt32 effectCode, UInt32 av) : m_effectCode(effectCode), m_count(0), m_av(0), m_bMatchAV(false) {
		if (av != kActorVal_OblivionMax) {
			m_av = av;
			m_bMatchAV = true;
		}
	}

	bool Accept(EffectItem* effectItem) {
		if (effectItem && (UInt32)EIData(effectItem).iEffectID == m_effectCode) {
			if (!m_bMatchAV || (EIHasActorValue(effectItem) && EIGetActorValue(effectItem) == m_av))
				m_count++;
		}
		return true;
	}

	UInt32 Found() { return m_count; }
};

const bool bReturnCountT = true;
const bool bReturnCountF = false;
const bool bUsingCodeT = true;
const bool bUsingCodeF = false;

static bool MagicItemHasEffect_Execute(COMMAND_ARGS, bool bReturnCount, bool bUsingCode)
{
	result = 0;
	UInt32 effectCode = 0;
	TESForm* magic = NULL;
	TESForm* form = NULL;
	UInt32 actorVal = kActorVal_OblivionMax;

	if (bUsingCode) {
		ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &effectCode, &form, &actorVal);
	} else {
		ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &magic, &form, &actorVal);
		if (EffectSetting* setting = magic ? dynamic_cast<EffectSetting*>(magic) : NULL)
			effectCode = setting->GetEffectID();
	}
	if (!form || effectCode == 0) return true;
	EffectItemList* list = EffectListOf(form);
	if (!list) return true;

	EffectCodeFinder finder(effectCode, actorVal);
	for (BSSimpleList<EffectItem*>* node = list; node && node->m_item; node = node->m_pkNext)
		finder.Accept(node->m_item);
	UInt32 count = finder.Found();
	result = bReturnCount ? count : (count != 0);
	return true;
}

static bool Cmd_MagicItemHasEffect_Execute(COMMAND_ARGS)
{
	return MagicItemHasEffect_Execute(PASS_COMMAND_ARGS, bReturnCountF, bUsingCodeF);
}

static bool Cmd_MagicItemHasEffectCount_Execute(COMMAND_ARGS)
{
	return MagicItemHasEffect_Execute(PASS_COMMAND_ARGS, bReturnCountT, bUsingCodeF);
}

static bool Cmd_MagicItemHasEffectCode_Execute(COMMAND_ARGS)
{
	return MagicItemHasEffect_Execute(PASS_COMMAND_ARGS, bReturnCountF, bUsingCodeT);
}

static bool Cmd_MagicItemHasEffectCountCode_Execute(COMMAND_ARGS)
{
	return MagicItemHasEffect_Execute(PASS_COMMAND_ARGS, bReturnCountT, bUsingCodeT);
}

static bool Cmd_MagicItemHasEffectItemScript_Execute(COMMAND_ARGS)
{
	result = 0;
	TESForm* scriptItemVar = NULL;
	TESForm* form = NULL;
	bool bArgsExtracted = ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &scriptItemVar, &form);
	if (!bArgsExtracted || !scriptItemVar || !form) return true;

	EffectItemList* list = EffectListOf(form);
	if (!list) return true;

	// OBSE Visitor::Find: skips empty nodes
	for (BSSimpleList<EffectItem*>* node = list; node; node = node->m_pkNext) {
		if (node->m_item && EIScriptRefID(node->m_item) == scriptItemVar->GetFormID()) {
			result = 1;
			break;
		}
	}
	return true;
}

static bool GetNthEffectItemValue_Execute(COMMAND_ARGS, UInt32 whichValue)
{
	result = 0;
	UInt32 whichEffect = 0;
	TESForm* form = NULL;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form, &whichEffect);
	EffectItemList* list = EffectListOf(form);
	if (!list) return true;
	return GetNthEffectItemValue(list, whichValue, whichEffect, result);
}

static bool GetSpellItemValue_Execute(COMMAND_ARGS, UInt32 whichValue)
{
	result = 0;
	TESForm* spellForm = NULL;
	if(!ExtractArgs(PASS_EXTRACT_ARGS, &spellForm)) return true;

	if (SpellItem* spell = SpellOf(spellForm))
		return GetSpellItemValue(spell, whichValue, result, thisObj);
	return true;
}

static bool GetEnchantmentItemValue_Execute(COMMAND_ARGS, UInt32 whichValue)
{
	result = 0;
	MagicItem* magicItem = NULL;
	if(!ExtractArgs(PASS_EXTRACT_ARGS, &magicItem)) return true;

	if (EnchantmentItem* enchantmentItem = magicItem ? dynamic_cast<EnchantmentItem*>(magicItem) : NULL)
		return GetEnchantmentItemValue(enchantmentItem, whichValue, result);
	return true;
}

static bool Cmd_GetMagicItemType_Execute(COMMAND_ARGS)
{
	result = 0;
	MagicItem* magicItem = NULL;
	if(!ExtractArgs(PASS_EXTRACT_ARGS, &magicItem)) return true;
	return GetMagicItemType(magicItem, result);
}

static bool Cmd_GetMagicItemEffectCount_Execute(COMMAND_ARGS)
{
	result = 0;
	TESForm* form = NULL;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form);
	return GetMagicItemEffectCount(EffectListOf(form), result);
}

static bool Cmd_GetNthEffectItemCode_Execute(COMMAND_ARGS)
{
	return GetNthEffectItemValue_Execute(PASS_COMMAND_ARGS, kMagic_EffectCode);
}

static bool Cmd_GetNthEffectItemMagnitude_Execute(COMMAND_ARGS)
{
	return GetNthEffectItemValue_Execute(PASS_COMMAND_ARGS, kMagic_EffectMagnitude);
}

static bool Cmd_GetNthEffectItemArea_Execute(COMMAND_ARGS)
{
	return GetNthEffectItemValue_Execute(PASS_COMMAND_ARGS, kMagic_EffectArea);
}

static bool Cmd_GetNthEffectItemDuration_Execute(COMMAND_ARGS)
{
	return GetNthEffectItemValue_Execute(PASS_COMMAND_ARGS, kMagic_EffectDuration);
}

static bool Cmd_GetNthEffectItemRange_Execute(COMMAND_ARGS)
{
	return GetNthEffectItemValue_Execute(PASS_COMMAND_ARGS, kMagic_EffectRange);
}

static bool Cmd_GetNthEffectItemActorValue_Execute(COMMAND_ARGS)
{
	return GetNthEffectItemValue_Execute(PASS_COMMAND_ARGS, kMagic_EffectActorValue);
}

static bool Cmd_GetSpellType_Execute(COMMAND_ARGS)
{
	return GetSpellItemValue_Execute(PASS_COMMAND_ARGS, kMagic_SpellType);
}

static bool Cmd_GetSpellMagickaCost_Execute(COMMAND_ARGS)
{
	return GetSpellItemValue_Execute(PASS_COMMAND_ARGS, kMagic_SpellMagickaCost);
}

static bool Cmd_GetSpellMasteryLevel_Execute(COMMAND_ARGS)
{
	return GetSpellItemValue_Execute(PASS_COMMAND_ARGS, kMagic_SpellMasteryLevel);
}

static bool Cmd_GetSpellSchool_Execute(COMMAND_ARGS)
{
	return GetSpellItemValue_Execute(PASS_COMMAND_ARGS, kMagic_SpellSchool);
}

static bool Cmd_GetSpellExplodes_Execute(COMMAND_ARGS)
{
	return GetSpellItemValue_Execute(PASS_COMMAND_ARGS, kMagic_SpellExplodes);
}

static bool Cmd_GetEnchantmentType_Execute(COMMAND_ARGS)
{
	return GetEnchantmentItemValue_Execute(PASS_COMMAND_ARGS, kMagic_EnchantmentType);
}

static bool Cmd_GetEnchantmentCharge_Execute(COMMAND_ARGS)
{
	return GetEnchantmentItemValue_Execute(PASS_COMMAND_ARGS, kMagic_EnchantmentCharge);
}

static bool Cmd_GetEnchantmentCost_Execute(COMMAND_ARGS)
{
	return GetEnchantmentItemValue_Execute(PASS_COMMAND_ARGS, kMagic_EnchantmentCost);
}

const bool bForModT = true;
const bool bForModF = false;

class ChangeMagicValue
{
public:
	ChangeMagicValue(UInt32 whichValue, bool bForMod, Script* scriptObj)
		: m_form(NULL), m_whichValue(whichValue), m_floatVal(0), m_integerVal(0), m_bForMod(bForMod), m_script(scriptObj) { m_stringVal[0] = 0; }

	UInt32 WhichValue() const { return m_whichValue; }
	float FloatVal() const { return m_floatVal; }
	UInt32 IntegerVal() const { return m_integerVal; }
	TESForm* FormVal() const { return m_form; }
	const char* StringVal() const { return m_stringVal; }
	float* FloatPtr() { return &m_floatVal; }
	UInt32* IntegerPtr() { return &m_integerVal; }
	TESForm** FormPtr() { return &m_form; }
	char* StringPtr() { return m_stringVal; }
	bool ForMod() const { return m_bForMod; }
	Script* GetScript() { return m_script; }

private:
	char m_stringVal[256];
	TESForm* m_form = NULL;
	UInt32 m_whichValue;
	float m_floatVal;
	UInt32 m_integerVal;
	bool m_bForMod;
	Script* m_script = NULL;
};

// OBSE's BSStringT::Replace: first case-insensitive match
static void ReplaceInString(BSStringT<char>& str, const char* toReplace, const char* replaceWith)
{
	if (!str.m_data || !toReplace)
		return;
	std::string curr(str.m_data);
	std::string what(toReplace);
	std::string::iterator it = std::search(curr.begin(), curr.end(), what.begin(), what.end(), ci_equal);
	if (it != curr.end()) {
		curr.replace(it - curr.begin(), what.size(), replaceWith);
		str.Set(curr.c_str(), 0);
	}
}

static bool ChangeEffectItemValue(EffectItem* effect, ChangeMagicValue& cmv)
{
	if (!effect) return true;
	EffectItemData& data = EIData(effect);
	ScriptEffectItemData* info = EIScript(effect);
	bool bScripted = EIIsScripted(effect) && info;
	switch(cmv.WhichValue()) {
		case kMagic_EffectMagnitude:
			data.iMagnitude = cmv.ForMod() ? SafeModUInt32(data.iMagnitude, cmv.FloatVal()) : cmv.IntegerVal();
			break;
		case kMagic_EffectArea:
			data.iArea = cmv.ForMod() ? SafeModUInt32(data.iArea, cmv.FloatVal()) : cmv.IntegerVal();
			break;
		case kMagic_EffectDuration:
			data.iDuration = cmv.ForMod() ? SafeModUInt32(data.iDuration, cmv.FloatVal()) : cmv.IntegerVal();
			break;
		case kMagic_EffectRange:
			if (cmv.IntegerVal() <= MagicSystem::TARGET)
				data.iRange = (MagicSystem::Range)cmv.IntegerVal();
			break;
		case kMagic_EffectActorValue:
			EISetActorValue(effect, cmv.IntegerVal());
			break;
		case kMagic_EffectScript:
			if (bScripted) {
				Script* script = cmv.FormVal() ? dynamic_cast<Script*>(cmv.FormVal()) : NULL;
				if (script && script->IsMagicScript())
					info->iScriptID = script->GetFormID();
			}
			break;
		case kMagic_EffectScriptSchool:
			if (bScripted)
				EISetSchool(info, cmv.IntegerVal());
			break;
		case kMagic_EffectScriptHostile:
			if (bScripted)
				info->bHostile = (cmv.IntegerVal() == 1);
			break;
		case kMagic_EffectScriptName:
			if (bScripted) {
				BSStringT<char>& effectName = info->cEffectName;
				if (cmv.ForMod()) {
					std::string strTextArg(cmv.StringVal());
					std::string::size_type pipePos = strTextArg.find(GetSeparatorChar(cmv.GetScript()));
					if (pipePos != std::string::npos) {
						std::string toReplace(strTextArg.substr(0, pipePos));
						ReplaceInString(effectName, toReplace.c_str(), &strTextArg[pipePos+1]);
					}
				} else {
					effectName.Set(cmv.StringVal(), 0);
				}
			}
			break;
		default:
			break;
	}
	// the game caches the cost
	PRIV(effect, EffectItem_fRawCost) = -1.0f;
	return true;
}

static bool ChangeNthEffectItem_Execute(COMMAND_ARGS, UInt32 whichValue, bool bForMod)
{
	TESForm* form = NULL;
	UInt32 whichEffect = 0;
	ChangeMagicValue cmv(whichValue, bForMod, scriptObj);
	bool bArgsExtracted = false;
	bool bChangeScript = (whichValue == kMagic_EffectScript);
	if (whichValue == kMagic_EffectScriptName) {
		bArgsExtracted = ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, cmv.StringPtr(), &form, &whichEffect);
	} else if (bChangeScript) {
		bArgsExtracted = ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, cmv.FormPtr(), &form, &whichEffect);
	} else if (bForMod) {
		bArgsExtracted = ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, cmv.FloatPtr(), &form, &whichEffect);
	} else {
		bArgsExtracted = ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, cmv.IntegerPtr(), &form, &whichEffect);
	}
	if (!bArgsExtracted && !bChangeScript) return true;
	EffectItemList* list = EffectListOf(form);
	if (!list) return true;
	return ChangeEffectItemValue(NthEffect(list, whichEffect), cmv);
}

static bool Cmd_SetNthEffectItemMagnitude_Execute(COMMAND_ARGS)
{
	return ChangeNthEffectItem_Execute(PASS_COMMAND_ARGS, kMagic_EffectMagnitude, bForModF);
}

static bool Cmd_ModNthEffectItemMagnitude_Execute(COMMAND_ARGS)
{
	return ChangeNthEffectItem_Execute(PASS_COMMAND_ARGS, kMagic_EffectMagnitude, bForModT);
}

static bool Cmd_SetNthEffectItemArea_Execute(COMMAND_ARGS)
{
	return ChangeNthEffectItem_Execute(PASS_COMMAND_ARGS, kMagic_EffectArea, bForModF);
}

static bool Cmd_ModNthEffectItemArea_Execute(COMMAND_ARGS)
{
	return ChangeNthEffectItem_Execute(PASS_COMMAND_ARGS, kMagic_EffectArea, bForModT);
}

static bool Cmd_SetNthEffectItemDuration_Execute(COMMAND_ARGS)
{
	return ChangeNthEffectItem_Execute(PASS_COMMAND_ARGS, kMagic_EffectDuration, bForModF);
}

static bool Cmd_ModNthEffectItemDuration_Execute(COMMAND_ARGS)
{
	return ChangeNthEffectItem_Execute(PASS_COMMAND_ARGS, kMagic_EffectDuration, bForModT);
}

static bool Cmd_SetNthEffectItemRange_Execute(COMMAND_ARGS)
{
	return ChangeNthEffectItem_Execute(PASS_COMMAND_ARGS, kMagic_EffectRange, bForModF);
}

static bool Cmd_SetNthEffectItemActorValue_Execute(COMMAND_ARGS)
{
	return ChangeNthEffectItem_Execute(PASS_COMMAND_ARGS, kMagic_EffectActorValue, bForModF);
}

static bool Cmd_IsNthEffectItemScripted_Execute(COMMAND_ARGS)
{
	return GetNthEffectItemValue_Execute(PASS_COMMAND_ARGS, kMagic_EffectIsScripted);
}

static bool Cmd_GetNthEffectItemScript_Execute(COMMAND_ARGS)
{
	return GetNthEffectItemValue_Execute(PASS_COMMAND_ARGS, kMagic_EffectScript);
}

static bool Cmd_GetNthEffectItemScriptVisualEffect_Execute(COMMAND_ARGS)
{
	return GetNthEffectItemValue_Execute(PASS_COMMAND_ARGS, kMagic_EffectScriptVisualEffect);
}

static bool Cmd_GetNthEffectItemScriptSchool_Execute(COMMAND_ARGS)
{
	return GetNthEffectItemValue_Execute(PASS_COMMAND_ARGS, kMagic_EffectScriptSchool);
}

static bool Cmd_IsNthEffectItemScriptHostile_Execute(COMMAND_ARGS)
{
	return GetNthEffectItemValue_Execute(PASS_COMMAND_ARGS, kMagic_EffectScriptHostile);
}

static bool Cmd_SetNthEffectItemScript_Execute(COMMAND_ARGS)
{
	return ChangeNthEffectItem_Execute(PASS_COMMAND_ARGS, kMagic_EffectScript, bForModF);
}

static bool Cmd_SetNthEffectItemScriptName_Execute(COMMAND_ARGS)
{
	return ChangeNthEffectItem_Execute(PASS_COMMAND_ARGS, kMagic_EffectScriptName, bForModF);
}

static bool Cmd_ModNthEffectItemScriptName_Execute(COMMAND_ARGS)
{
	return ChangeNthEffectItem_Execute(PASS_COMMAND_ARGS, kMagic_EffectScriptName, bForModT);
}

static bool SetNthEffectItemVisualEffect_Execute(COMMAND_ARGS, bool bUseCode)
{
	result = 0;
	TESForm* magic = NULL;
	UInt32 effectCode = 0;
	TESForm* form = NULL;
	UInt32 whichEffect = 0;

	if (bUseCode) {
		ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &effectCode, &form, &whichEffect);
	} else {
		ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &magic, &form, &whichEffect);
		if (EffectSetting* setting = magic ? dynamic_cast<EffectSetting*>(magic) : NULL)
			effectCode = setting->GetEffectID();
	}
	if (!form || effectCode == 0) return true;

	EffectItemList* list = EffectListOf(form);
	if (!list) return true;
	EffectItem* pEffectItem = NthEffect(list, whichEffect);
	if (pEffectItem && EIIsScripted(pEffectItem) && EIScript(pEffectItem))
		EIScript(pEffectItem)->iVisualsEffectID = (MagicSystem::EffectID)effectCode;
	return true;
}

static bool Cmd_GetNthEffectItemName_Execute(COMMAND_ARGS)
{
	char effName[kMaxMessageLength] = "";
	TESForm* form = NULL;
	UInt32 idx = -1;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form, &idx) && form && idx != -1)
	{
		EffectItemList* list = EffectListOf(form);
		if (list)
		{
			EffectItem* item = NthEffect(list, idx);
			if (item)
				item->GetEffectName(effName, sizeof(effName));
		}
	}

	AssignToStringVar(PASS_COMMAND_ARGS, effName);
	return true;
}

static bool Cmd_SetNthEffectItemScriptVisualEffect_Execute(COMMAND_ARGS)
{
	return SetNthEffectItemVisualEffect_Execute(PASS_COMMAND_ARGS, bUsingCodeF);
}

static bool Cmd_SetNthEffectItemScriptVisualEffectC_Execute(COMMAND_ARGS)
{
	return SetNthEffectItemVisualEffect_Execute(PASS_COMMAND_ARGS, bUsingCodeT);
}

static bool Cmd_SetNthEffectItemScriptSchool_Execute(COMMAND_ARGS)
{
	return ChangeNthEffectItem_Execute(PASS_COMMAND_ARGS, kMagic_EffectScriptSchool, bForModF);
}

static bool Cmd_SetNthEffectItemScriptHostile_Execute(COMMAND_ARGS)
{
	return ChangeNthEffectItem_Execute(PASS_COMMAND_ARGS, kMagic_EffectScriptHostile, bForModF);
}

static bool Cmd_RemoveNthEffectItem_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32 whichEffect = 0;
	TESForm* form = NULL;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form, &whichEffect);
	if (!form) return false;	// as in OBSE

	EffectItemList* list = EffectListOf(form);
	if (!list) return true;
	// unlinked, not freed: active effects may still point at it
	if (EffectItem* toRemove = NthEffect(list, whichEffect))
		list->RemoveEffect(toRemove);

	return true;
}

static bool ChangeMagicItem(MagicItem* magicItem, ChangeMagicValue& cmv)
{
	if (!magicItem) return true;
	switch (cmv.WhichValue()) {
		case kMagic_IsAutoCalc:
			if (MagicItemTypeOf(magicItem) != kMIType_None)
				magicItem->SetAutoCalc(cmv.IntegerVal() != 0);
			break;
		default:
			break;
	}
	return true;
}

static bool ChangeSpellItem(SpellItem* spell, ChangeMagicValue& cmv)
{
	if (!spell) return true;
	SpellItemData& data = PRIV(spell, SpellItem_data);
	switch(cmv.WhichValue()) {
		case kMagic_SpellType:
			{
				UInt32 nuType = cmv.IntegerVal();
				if (nuType <= kSpellType_Ability)
					data.iSpellType = (MagicSystem::SpellType)nuType;
				return true;
			}
		case kMagic_SpellMagickaCost:
			data.iCostOverride = cmv.ForMod() ? SafeModUInt32(data.iCostOverride, cmv.FloatVal()) : cmv.IntegerVal();
			return true;
		case kMagic_SpellMasteryLevel:
			{
				UInt32 nuLevel = cmv.IntegerVal();
				if (nuLevel <= kSpellLevel_Master)
					data.eLevelOverride = (SkillLevel::Value)nuLevel;
				return true;
			}
		case kMagic_SpellExplodes:
			if (cmv.IntegerVal())
				data.iFlags |= kSpellFlag_TouchExplodesWithNoTarget;
			else
				data.iFlags &= ~kSpellFlag_TouchExplodesWithNoTarget;
			return true;
		default:
			break;
	}
	return true;
}

static bool ChangeMagicItem_Execute(COMMAND_ARGS, UInt32 whichValue, bool bForMod)
{
	result = 0;
	MagicItem* magicItem = NULL;
	ChangeMagicValue cmv(whichValue, bForMod, scriptObj);
	bool bArgsExtracted = false;
	if (bForMod) {
		bArgsExtracted = ExtractArgs(PASS_EXTRACT_ARGS, cmv.FloatPtr(), &magicItem);
	} else {
		bArgsExtracted = ExtractArgs(PASS_EXTRACT_ARGS, cmv.IntegerPtr(), &magicItem);
	}
	if (!bArgsExtracted) return true;
	return ChangeMagicItem(magicItem, cmv);
}

static bool ChangeSpellItem_Execute(COMMAND_ARGS, UInt32 whichValue, bool bForMod)
{
	result = 0;
	TESForm* spellForm = NULL;
	ChangeMagicValue cmv(whichValue, bForMod, scriptObj);
	bool bArgsExtracted = false;
	if (bForMod) {
		bArgsExtracted = ExtractArgs(PASS_EXTRACT_ARGS, cmv.FloatPtr(), &spellForm);
	} else {
		bArgsExtracted = ExtractArgs(PASS_EXTRACT_ARGS, cmv.IntegerPtr(), &spellForm);
	}
	if (!bArgsExtracted) return true;
	return ChangeSpellItem(SpellOf(spellForm), cmv);
}

static bool ChangeEnchantmentItem(EnchantmentItem* enchantItem, ChangeMagicValue& cmv)
{
	if (!enchantItem) return true;
	EnchantmentItemData& data = PRIV(enchantItem, EnchantmentItem_data);
	switch(cmv.WhichValue()) {
		case kMagic_EnchantmentType:
			{
				UInt32 nuType = cmv.IntegerVal();
				if (nuType <= kEnchantType_Apparel)
					data.eCastingType = (MagicSystem::CastingType)nuType;
			}
			// falls through to the charge, as in OBSE
		case kMagic_EnchantmentCharge:
			data.iChargeOverride = cmv.ForMod() ? SafeModUInt32(data.iChargeOverride, cmv.FloatVal()) : cmv.IntegerVal();
			return true;
		case kMagic_EnchantmentCost:
			data.iCostOverride = cmv.ForMod() ? SafeModUInt32(data.iCostOverride, cmv.FloatVal()) : cmv.IntegerVal();
			return true;
		default:
			break;
	}
	return true;
}

static bool ChangeEnchantmentItem_Execute(COMMAND_ARGS, UInt32 whichValue, bool bForMod)
{
	result = 0;
	MagicItem* magicItem = NULL;
	ChangeMagicValue cmv(whichValue, bForMod, scriptObj);
	bool bArgsExtracted = false;
	if (bForMod) {
		bArgsExtracted = ExtractArgs(PASS_EXTRACT_ARGS, cmv.FloatPtr(), &magicItem);
	} else {
		bArgsExtracted = ExtractArgs(PASS_EXTRACT_ARGS, cmv.IntegerPtr(), &magicItem);
	}
	if (!bArgsExtracted) return true;
	if (EnchantmentItem* enchantmentItem = magicItem ? dynamic_cast<EnchantmentItem*>(magicItem) : NULL)
		return ChangeEnchantmentItem(enchantmentItem, cmv);
	return true;
}

static bool Cmd_SetSpellType_Execute(COMMAND_ARGS)
{
	return ChangeSpellItem_Execute(PASS_COMMAND_ARGS, kMagic_SpellType, bForModF);
}

static bool Cmd_SetSpellMagickaCost_Execute(COMMAND_ARGS)
{
	return ChangeSpellItem_Execute(PASS_COMMAND_ARGS, kMagic_SpellMagickaCost, bForModF);
}

static bool Cmd_ModSpellMagickaCost_Execute(COMMAND_ARGS)
{
	return ChangeSpellItem_Execute(PASS_COMMAND_ARGS, kMagic_SpellMagickaCost, bForModT);
}

static bool Cmd_SetSpellMasteryLevel_Execute(COMMAND_ARGS)
{
	return ChangeSpellItem_Execute(PASS_COMMAND_ARGS, kMagic_SpellMasteryLevel, bForModF);
}

static bool Cmd_SetSpellExplodes_Execute(COMMAND_ARGS)
{
	return ChangeSpellItem_Execute(PASS_COMMAND_ARGS, kMagic_SpellExplodes, bForModF);
}

static bool Cmd_SetEnchantmentType_Execute(COMMAND_ARGS)
{
	return ChangeEnchantmentItem_Execute(PASS_COMMAND_ARGS, kMagic_EnchantmentType, bForModF);
}

static bool Cmd_SetEnchantmentCharge_Execute(COMMAND_ARGS)
{
	return ChangeEnchantmentItem_Execute(PASS_COMMAND_ARGS, kMagic_EnchantmentCharge, bForModF);
}

static bool Cmd_ModEnchantmentCharge_Execute(COMMAND_ARGS)
{
	return ChangeEnchantmentItem_Execute(PASS_COMMAND_ARGS, kMagic_EnchantmentCharge, bForModT);
}

static bool Cmd_SetEnchantmentCost_Execute(COMMAND_ARGS)
{
	return ChangeEnchantmentItem_Execute(PASS_COMMAND_ARGS, kMagic_EnchantmentCost, bForModF);
}

static bool Cmd_ModEnchantmentCost_Execute(COMMAND_ARGS)
{
	return ChangeEnchantmentItem_Execute(PASS_COMMAND_ARGS, kMagic_EnchantmentCost, bForModT);
}

// OBSE's EffectItemList::CopyItemFrom: index of the copy, or -1
static UInt32 CopyEffectItem(EffectItemList* toList, EffectItemList* fromList, UInt32 whichEffect)
{
	EffectItem* effectItem = NthEffect(fromList, whichEffect);
	if (!effectItem || !effectItem->GetEffectSetting())
		return (UInt32)-1;
	return AddEffect(toList, new EffectItem(effectItem));
}

static bool Cmd_CopyNthEffectItem_Execute(COMMAND_ARGS)
{
	result = 0;
	TESForm* from = NULL;
	TESForm* to = NULL;
	UInt32 whichEffect = 0;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &from, &to, &whichEffect);
	EffectItemList* fromList = EffectListOf(from);
	EffectItemList* toList = EffectListOf(to);
	if (!fromList || !toList) return true;

	result = CopyEffectItem(toList, fromList, whichEffect);
	return true;
}

static bool Cmd_CopyAllEffectItems_Execute(COMMAND_ARGS)
{
	result = 0;
	TESForm* from = NULL;
	TESForm* to = NULL;
	UInt32 whichEffect = 0;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &from, &to, &whichEffect);
	EffectItemList* fromList = EffectListOf(from);
	EffectItemList* toList = EffectListOf(to);
	if (!fromList || !toList) return true;

	UInt32 count = EffectCount(fromList);
	for (UInt32 n = 0; n < count; n++)
		CopyEffectItem(toList, fromList, n);

	return true;
}

static bool Cmd_RemoveAllEffectItems_Execute(COMMAND_ARGS)
{
	result = 0;
	TESForm* from = NULL;
	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &from);

	if (EffectItemList* list = EffectListOf(from))
		list->RemoveAllEffects();

	return true;
}

static void AddEffectItem(EffectItemList* list, UInt32 magicEffectCode, double& result)
{
	const EffectProxy* proxy = ProxyFor(magicEffectCode);
	// Construct a default for an unknown effect code.
	EffectItem* effectItem = proxy ? CloneProxy(proxy) : CreateEffectItem(magicEffectCode);
	if (effectItem)
		result = AddEffect(list, effectItem);
}

static bool AddEffectItem_Execute(COMMAND_ARGS, bool bUsingCode)
{
	result = -1;
	TESForm* magicEffect = NULL;
	UInt32 effectCode = 0;
	TESForm* form = NULL;
	if (bUsingCode) {
		ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &effectCode, &form);
	} else {
		ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &magicEffect, &form);
		if (EffectSetting* setting = magicEffect ? dynamic_cast<EffectSetting*>(magicEffect) : NULL)
			effectCode = setting->GetEffectID();
	}
	if (!form || effectCode == 0) return true;

	EffectItemList* list = EffectListOf(form);
	if (!list) return true;
	AddEffectItem(list, effectCode, result);

	return true;
}

static bool Cmd_AddEffectItem_Execute(COMMAND_ARGS)
{
	return AddEffectItem_Execute(PASS_COMMAND_ARGS, bUsingCodeF);
}

static bool Cmd_AddEffectItemC_Execute(COMMAND_ARGS)
{
	return AddEffectItem_Execute(PASS_COMMAND_ARGS, bUsingCodeT);
}

static bool AddFullEffectItem_Execute(COMMAND_ARGS, bool bUsingCode)
{
	result = -1;
	TESForm* magicEffect = NULL;
	UInt32 effectCode = 0;
	UInt32 magnitude = 0;
	UInt32 area = 0;
	UInt32 duration = 0;
	UInt32 range = 0;
	TESForm* to = NULL;
	if (bUsingCode) {
		ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &effectCode, &magnitude, &area, &duration, &range, &to);
	} else {
		ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &magicEffect, &magnitude, &area, &duration, &range, &to);
		if (EffectSetting* setting = magicEffect ? dynamic_cast<EffectSetting*>(magicEffect) : NULL)
			effectCode = setting->GetEffectID();
	}
	if (!to || effectCode == 0) return true;
	EffectItemList* list = EffectListOf(to);
	if (!list) return true;

	const EffectProxy* proxy = ProxyFor(effectCode);
    EffectItem* item = proxy ? CloneProxy(proxy) : CreateEffectItem(effectCode);
    if (item) {
        EffectItemData& data = EIData(item);
        data.iMagnitude = magnitude;
        data.iArea = area;
        data.iDuration = duration;
        if (range <= MagicSystem::TARGET)
            data.iRange = static_cast<MagicSystem::Range>(range);
        result = AddEffect(list, item);
    }

	return true;
}

static bool Cmd_AddFullEffectItem_Execute(COMMAND_ARGS)
{
	return AddFullEffectItem_Execute(PASS_COMMAND_ARGS, bUsingCodeF);
}

static bool Cmd_AddFullEffectItemC_Execute(COMMAND_ARGS)
{
	return AddFullEffectItem_Execute(PASS_COMMAND_ARGS, bUsingCodeT);
}

// this function is not exposed and is a work in progress
static bool Cmd_AddScriptedEffectItem_Execute(COMMAND_ARGS)
{
	result = -1;
	TESForm* scriptArg = NULL;
	char name[256] = "";
	TESForm* to = NULL;

	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &scriptArg, name, &to);
	if (!scriptArg || !to) return true;

	Script* script = dynamic_cast<Script*>(scriptArg);
	if (!script) return true;
	EffectItemList* list = EffectListOf(to);
	if (!list) return true;

	const EffectProxy* proxy = ProxyFor(kEffectCode_SEFF);
	if (proxy) {
		EffectItem* scriptedEffect = CloneProxy(proxy);
		if (scriptedEffect) {
			ScriptEffectItemData* scriptInfo = EIScript(scriptedEffect);
			if (scriptInfo) {
				scriptInfo->iScriptID = script->GetFormID();
				scriptInfo->cEffectName.Set(name, 0);
				result = AddEffect(list, scriptedEffect);
			} else {
				delete scriptedEffect;
			}
		}
	}
	return true;
}

static bool Cmd_IsMagicItemAutoCalc_Execute(COMMAND_ARGS)
{
	result = 0;
	MagicItem* magicItem = NULL;
	if(!ExtractArgs(PASS_EXTRACT_ARGS, &magicItem)) return true;
	return GetMagicItemValue(magicItem, kMagic_IsAutoCalc, 0, result);
}

static bool Cmd_SetMagicItemAutoCalc_Execute(COMMAND_ARGS)
{
	return ChangeMagicItem_Execute(PASS_COMMAND_ARGS, kMagic_IsAutoCalc, bForModF);
}

static bool Cmd_IsSpellHostile_Execute(COMMAND_ARGS)
{
	result = 0;
	TESForm* spellForm = NULL;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &spellForm))
		return true;

	if (SpellItem* spell = SpellOf(spellForm))
		result = spell->IsHostile() ? 1 : 0;

	return true;
}

static bool Cmd_SetSpellHostile_Execute(COMMAND_ARGS)
{
	result = 0;
	TESForm* spellForm = NULL;
	UInt32 bHostile = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &spellForm, &bHostile))
		return true;

	if (SpellItem* spell = SpellOf(spellForm))
		PRIV(static_cast<EffectItemList*>(spell), EffectItemList_iHostileCount) = bHostile ? 1 : 0;
	return true;
}

static TESForm* FormOrBaseOf(TESForm* form, TESObjectREFR* thisObj)
{
	if (!form && thisObj)
		form = thisObj->GetObjectReference();
	return form;
}

static bool Cmd_GetSpells_Execute(COMMAND_ARGS)
{
	result = 0;
	if (!ExpressionEvaluator::Active())
	{
		ShowRuntimeError(scriptObj, "GetSpells must be called within an OBSE expression.");
		return true;
	}

	ArrayID arr = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arr;

	TESForm* form = NULL;
	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form))
		form = FormOrBaseOf(form, thisObj);

	TESSpellList* list = form ? dynamic_cast<TESSpellList*>(form) : NULL;
	if (list)
	{
		UInt32 idx = 0;
		for (BSSimpleList<SpellItem*>* entry = list->GetSpellList(); entry && entry->m_item; entry = entry->m_pkNext)
		{
			g_ArrayMap.SetElementFormID(arr, idx, entry->m_item->GetFormID());
			idx++;
		}
	}

	return true;
}

static bool Cmd_GetLeveledSpells_Execute(COMMAND_ARGS)
{
	ArrayID arrID = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	result = arrID;

	TESForm* form = NULL;
	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form))
		form = FormOrBaseOf(form, thisObj);

	TESSpellList* list = form ? dynamic_cast<TESSpellList*>(form) : NULL;
	if (list)
	{
		double idx = 0;
		for (BSSimpleList<TESLevSpell*>* cur = list->GetLeveledSpellList(); cur && cur->m_item; cur = cur->m_pkNext)
		{
			g_ArrayMap.SetElementFormID(arrID, idx, cur->m_item->GetFormID());
			idx += 1.0;
		}
	}

	return true;
}

static bool Cmd_GetBirthsignSpells_Execute(COMMAND_ARGS)
{
	ArrayID arrID = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
	TESForm* signForm = NULL;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &signForm) && signForm)
	{
		if (BirthSign* sign = dynamic_cast<BirthSign*>(signForm))
		{
			UInt32 idx = 0;
			for (BSSimpleList<SpellItem*>* cur = sign->GetSpellList(); cur && cur->m_item; cur = cur->m_pkNext)
			{
				g_ArrayMap.SetElementFormID(arrID, ArrayKey(idx), cur->m_item->GetFormID());
				idx++;
			}
		}
	}

	result = arrID;
	return true;
}

static bool Cmd_RemoveBaseSpell_Execute(COMMAND_ARGS)
{
	result = 0;

	TESForm* spellForm = NULL;
	TESForm* baseForm = NULL;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &spellForm, &baseForm))
	{
		SpellItem* spellItem = SpellOf(spellForm);
		TESSpellList* spellList = baseForm ? dynamic_cast<TESSpellList*>(baseForm) : NULL;
		if (spellItem && spellList && spellList->HasSpell(spellItem))
		{
			spellList->RemoveSpell(spellItem);
			result = 1;
		}
	}

	if (IsConsoleMode())
		Console_Print("RemoveBaseSpell >> %.0f", result);

	return true;
}

#define MAKE_SPELL_FLAG_FUNC(FLAG) \
	static bool Cmd_GetSpell ## FLAG ## _Execute(COMMAND_ARGS) { \
		UInt32 flag = kSpellFlag_ ## FLAG; \
		result = 0;	\
		TESForm* spellForm = NULL; \
		if (ExtractArgs(PASS_EXTRACT_ARGS, &spellForm)) { \
			SpellItem* spell = SpellOf(spellForm); \
			if (spell && (PRIV(spell, SpellItem_data).iFlags & flag) == flag) { \
				result = 1; \
			} \
		} \
		return true; \
	} \
	static bool Cmd_SetSpell ## FLAG ## _Execute(COMMAND_ARGS) { \
		UInt32 flag = kSpellFlag_ ## FLAG; \
		result = 0;	\
		TESForm* spellForm = NULL; \
		UInt32 bSet = 0; \
		if (ExtractArgs(PASS_EXTRACT_ARGS, &bSet, &spellForm)) { \
			if (SpellItem* spell = SpellOf(spellForm)) { \
				if (bSet) { \
					PRIV(spell, SpellItem_data).iFlags |= flag; \
				} \
				else { \
					PRIV(spell, SpellItem_data).iFlags &= ~flag; \
				} \
			} \
		} \
		return true; \
	}

MAKE_SPELL_FLAG_FUNC(AreaEffectIgnoresLOS);
MAKE_SPELL_FLAG_FUNC(DisallowAbsorbReflect);
MAKE_SPELL_FLAG_FUNC(PCStart);
MAKE_SPELL_FLAG_FUNC(ScriptEffectAlwaysApplies);
MAKE_SPELL_FLAG_FUNC(ImmuneToSilence);

static bool Cmd_GetNthEffectItem_Execute(COMMAND_ARGS)
{
	TESForm* magicForm = NULL;
	UInt32 idx = -1;
	result = 0.0;

	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &magicForm, &idx) && magicForm) {
		EffectItemList* list = EffectListOf(magicForm);
		if (list && idx != -1) {
			EffectItem* item = NthEffect(list, idx);
			if (item) {
				EffectItemData& data = EIData(item);
				ArrayID arr = g_ArrayMap.Create(kDataType_String, false, scriptObj->GetModIndex());
				result = arr;
				g_ArrayMap.SetElementNumber(arr, "effectcode", (SInt32)data.iEffectID);
				g_ArrayMap.SetElementNumber(arr, "magnitude", (UInt32)data.iMagnitude);
				g_ArrayMap.SetElementNumber(arr, "area", (UInt32)data.iArea);
				g_ArrayMap.SetElementNumber(arr, "duration", (UInt32)data.iDuration);
				g_ArrayMap.SetElementNumber(arr, "range", (UInt32)data.iRange);
				g_ArrayMap.SetElementNumber(arr, "cost", PRIV(item, EffectItem_fRawCost));

				UInt32 actorVal = EIGetActorValue(item);
				if (actorVal != kActorVal_NoActorValue) {
					g_ArrayMap.SetElementNumber(arr, "actorvalue", actorVal);
				}

				char buf[0x100] = { 0 };
				item->GetEffectName(buf, sizeof(buf));
				g_ArrayMap.SetElementString(arr, "name", buf);

				ScriptEffectItemData* seff = EIScript(item);
				if (seff) {
					ArrayID seffArr = g_ArrayMap.Create(kDataType_String, false, scriptObj->GetModIndex());
					g_ArrayMap.SetElementArray(arr, "SEFF", seffArr);

					g_ArrayMap.SetElementFormID(seffArr, "script", seff->iScriptID);
					g_ArrayMap.SetElementNumber(seffArr, "school", EIScriptSchool(item));
					g_ArrayMap.SetElementNumber(seffArr, "visualEffectCode", (SInt32)seff->iVisualsEffectID);
					g_ArrayMap.SetElementNumber(seffArr, "hostile", seff->bHostile);
				}
			}
		}
	}

	return true;
}

#include "OBSE/sdk/MagicRecordStorage.inl"
#include "OBSE/sdk/EspRecordScope.inl"
#include "OBSE/sdk/ScriptMagicRecord.inl"
#endif // OBLIVION

static ParamInfo kParams_GetMagicItemValue[3] =
{
	{	"value", kParamType_Integer, 0 },
	{	"magic item", kParamType_MagicItem, 0 },
	{	"which effect", kParamType_Integer, 1 },
};

CommandInfo kCommandInfo_GetMagicItemValue =
{
	"GetMagicItemValue", "GetMIV",
	0,
	"gets the specified value from the given magic item",
	0, 3, kParams_GetMagicItemValue,
	HANDLER(Cmd_GetMagicItemValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_MagicItemHasEffect[3] =
{
	{	"effect code", kParamType_MagicEffect, 0 },
	{	"magic item", kParamType_MagicItem, 0 },
	{	"actor value", kParamType_ActorValue, 1},
};

CommandInfo kCommandInfo_MagicItemHasEffect =
{
	"MagicItemHasEffect", "MagicHasEffect",
	0,
	"returns true if the magic item has the specified effect",
	0, 3, kParams_MagicItemHasEffect,
	HANDLER(Cmd_MagicItemHasEffect_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_MagicItemHasEffectCount =
{
	"MagicItemHasEffectCount", "MagicHasEffectCount",
	0,
	"returns the number of effect items of the magic item with the specified effect",
	0, 3, kParams_MagicItemHasEffect,
	HANDLER(Cmd_MagicItemHasEffectCount_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_MagicItemHasEffectCode[3] =
{
	{	"effect code", kParamType_Integer, 0 },
	{	"magic item", kParamType_MagicItem, 0 },
	{	"actor value", kParamType_Integer, 1},
};

CommandInfo kCommandInfo_MagicItemHasEffectCode =
{
	"MagicItemHasEffectCode","MagicHasEffectC",
	0,
	"returns true if the magic item has the specified effect code",
	0, 3, kParams_MagicItemHasEffectCode,
	HANDLER(Cmd_MagicItemHasEffectCode_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_MagicItemHasEffectCountCode =
{
	"MagicItemHasEffectCountCode", "MagicHasEffectCountC",
	0,
	"returns the number of effect items of the magic item with the specified effect code",
	0, 3, kParams_MagicItemHasEffectCode,
	HANDLER(Cmd_MagicItemHasEffectCountCode_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_MagicItemHasEffectItemScript[2] =
{
	{	"script", kParamType_MagicItem, 0 },
	{	"magic item", kParamType_MagicItem, 0 },
};

CommandInfo kCommandInfo_MagicItemHasEffectItemScript =
{
	"MagicItemHasEffectItemScript", "MagicHasEffectItemScript",
	0,
	"returns 1 id the magic effect has a scripted item with the given script",
	0, 2, kParams_MagicItemHasEffectItemScript,
	HANDLER(Cmd_MagicItemHasEffectItemScript_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetMagicItemType =
{
	"GetMagicItemType",
	"GetMIType",
	0,
	"returns the type of the magic item",
	0,
	1,
	kParams_OneMagicItem,
	HANDLER(Cmd_GetMagicItemType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetMagicItemEffectCount =
{
	"GetMagicItemEffectCount",
	"GetMIEffectCount",
	0,
	"returns the effect item count of the magic item",
	0,
	1,
	kParams_OneMagicItem,
	HANDLER(Cmd_GetMagicItemEffectCount_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_GetNthEffectItem[2] =
{
	{	"magic item", kParamType_MagicItem, 0 },
	{	"which effect", kParamType_Integer, 1 },
};

CommandInfo kCommandInfo_GetNthEffectItemCode =
{
	"GetNthEffectItemCode",
	"GetNthEICode",
	0,
	"returns the effect code of the nth effect item of the specified magic item",
	0,
	2,
	kParams_GetNthEffectItem,
	HANDLER(Cmd_GetNthEffectItemCode_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthEffectItemMagnitude =
{
	"GetNthEffectItemMagnitude",
	"GetNthEIMagnitude",
	0,
	"returns the magnitude of the nth effect item of the specified magic item",
	0,
	2,
	kParams_GetNthEffectItem,
	HANDLER(Cmd_GetNthEffectItemMagnitude_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthEffectItemArea =
{
	"GetNthEffectItemArea",
	"GetNthEIArea",
	0,
	"returns the area of the nth effect item of the specified magic item",
	0,
	2,
	kParams_GetNthEffectItem,
	HANDLER(Cmd_GetNthEffectItemArea_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthEffectItemDuration =
{
	"GetNthEffectItemDuration",
	"GetNthEIDuration",
	0,
	"returns the duration of the nth effect item of the specified magic item",
	0,
	2,
	kParams_GetNthEffectItem,
	HANDLER(Cmd_GetNthEffectItemDuration_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthEffectItemRange =
{
	"GetNthEffectItemRange",
	"GetNthEIRange",
	0,
	"returns the range of the nth effect item of the specified magic item",
	0,
	2,
	kParams_GetNthEffectItem,
	HANDLER(Cmd_GetNthEffectItemRange_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthEffectItemActorValue =
{
	"GetNthEffectItemActorValue",
	"GetNthEIAV",
	0,
	"returns the actor value of the nth effect item of the specified magic item",
	0,
	2,
	kParams_GetNthEffectItem,
	HANDLER(Cmd_GetNthEffectItemActorValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetSpellType =
{
	"GetSpellType",
	"",
	0,
	"returns the type of the specified spell",
	0,
	1,
	kParams_OneSpellItem,
	HANDLER(Cmd_GetSpellType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetSpellMagickaCost =
{
	"GetSpellMagickaCost",
	"GetSpellCost",
	0,
	"returns the magicka cost of the specified spell",
	0,
	1,
	kParams_OneSpellItem,
	HANDLER(Cmd_GetSpellMagickaCost_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetSpellMasteryLevel =
{
	"GetSpellMasteryLevel",
	"GetSpellLevel",
	0,
	"returns the mastery level of the specified spell",
	0,
	1,
	kParams_OneSpellItem,
	HANDLER(Cmd_GetSpellMasteryLevel_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetSpellSchool =
{
	"GetSpellSchool",
	"",
	0,
	"returns the school of the specified spell",
	0,
	1,
	kParams_OneSpellItem,
	HANDLER(Cmd_GetSpellSchool_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetSpellExplodesWithNoTarget =
{
	"GetSpellExplodesWithNoTarget",
	"GetSpellExplodes",
	0,
	"returns whether the spell explodes on touch with no target",
	0,
	1,
	kParams_OneSpellItem,
	HANDLER(Cmd_GetSpellExplodes_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetEnchantmentType =
{
	"GetEnchantmentType",
	"GetEnchType",
	0,
	"returns the type of the specified enchantment",
	0,
	1,
	kParams_OneMagicItem,
	HANDLER(Cmd_GetEnchantmentType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetEnchantmentCharge =
{
	"GetEnchantmentCharge",
	"GetEnchCharge",
	0,
	"returns the charge of the specified enchantment",
	0,
	1,
	kParams_OneMagicItem,
	HANDLER(Cmd_GetEnchantmentCharge_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetEnchantmentCost =
{
	"GetEnchantmentCost",
	"GetEnchCost",
	0,
	"returns the cost of the specified enchantment",
	0,
	1,
	kParams_OneMagicItem,
	HANDLER(Cmd_GetEnchantmentCost_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_AddFullEffectItem[6] =
{
	{	"effect", kParamType_MagicEffect, 0 },
	{	"magnitude", kParamType_Integer, 0 },
	{	"area", kParamType_Integer, 0 },
	{	"duration", kParamType_Integer, 0 },
	{	"range", kParamType_Integer, 0 },
	{	"toMagicItem", kParamType_MagicItem, 0 },
};

CommandInfo kCommandInfo_AddFullEffectItem =
{
	"AddFullEffectItem",
	"AddFullEI",
	0,
	"adds a new effect item to the magic item and initializes the common settings",
	0,
	6,
	kParams_AddFullEffectItem,
	HANDLER(Cmd_AddFullEffectItem_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_AddFullEffectItemC[6] =
{
	{	"effect code", kParamType_Integer, 0 },
	{	"magnitude", kParamType_Integer, 0 },
	{	"area", kParamType_Integer, 0 },
	{	"duration", kParamType_Integer, 0 },
	{	"range", kParamType_Integer, 0 },
	{	"toMagicItem", kParamType_MagicItem, 0 },
};

CommandInfo kCommandInfo_AddFullEffectItemC =
{
	"AddFullEffectItemC",
	"AddFullEIC",
	0,
	"adds a new effect item to the magic item and initializes the common settings",
	0,
	6,
	kParams_AddFullEffectItemC,
	HANDLER(Cmd_AddFullEffectItemC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_AddScriptedEffectItem[3] =
{
	{	"script", kParamType_MagicItem, 0 },
	{	"name", kParamType_String, 0 },
	{	"toMagicItem", kParamType_MagicItem, 0 },
};

CommandInfo kCommandInfo_AddScriptedEffectItem =
{
	"AddScriptedEffectItem",
	"AddScriptedEI",
	0,
	"adds a new scripted effect item to the magic item and initializes the common settings",
	0,
	3,
	kParams_AddScriptedEffectItem,
	HANDLER(Cmd_AddScriptedEffectItem_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};
static ParamInfo kParams_SetNthEffectItemValue[3] =
{
	{	"value", kParamType_Integer, 0 },
	{	"magic item", kParamType_MagicItem, 0 },
	{	"which effect", kParamType_Integer, 1 },
};

static ParamInfo kParams_ModNthEffectItemValue[3] =
{
	{	"value", kParamType_Float, 0 },
	{	"magic item", kParamType_MagicItem, 0 },
	{	"which effect", kParamType_Integer, 1 },
};

CommandInfo kCommandInfo_SetNthEffectItemMagnitude =
{
	"SetNthEffectItemMagnitude",
	"SetNthEIMagnitude",
	0,
	"sets the magnitude of the nth effect item of the specified magic item",
	0,
	3,
	kParams_SetNthEffectItemValue,
	HANDLER(Cmd_SetNthEffectItemMagnitude_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModNthEffectItemMagnitude =
{
	"ModNthEffectItemMagnitude",
	"ModNthEIMagnitude",
	0,
	"modifies the magnitude of the nth effect item of the specified magic item",
	0,
	3,
	kParams_ModNthEffectItemValue,
	HANDLER(Cmd_ModNthEffectItemMagnitude_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetNthEffectItemArea =
{
	"SetNthEffectItemArea",
	"SetNthEIArea",
	0,
	"sets the area of the nth effect item of the specified magic item",
	0,
	3,
	kParams_SetNthEffectItemValue,
	HANDLER(Cmd_SetNthEffectItemArea_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModNthEffectItemArea =
{
	"ModNthEffectItemArea",
	"ModNthEIArea",
	0,
	"modifies the area of the nth effect item of the specified magic item",
	0,
	3,
	kParams_ModNthEffectItemValue,
	HANDLER(Cmd_ModNthEffectItemArea_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetNthEffectItemDuration =
{
	"SetNthEffectItemDuration",
	"SetNthEIDuration",
	0,
	"sets the duration of the nth effect item of the specified magic item",
	0,
	3,
	kParams_SetNthEffectItemValue,
	HANDLER(Cmd_SetNthEffectItemDuration_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModNthEffectItemDuration =
{
	"ModNthEffectItemDuration",
	"ModNthEIDuration",
	0,
	"modifies the duration of the nth effect item of the specified magic item",
	0,
	3,
	kParams_ModNthEffectItemValue,
	HANDLER(Cmd_ModNthEffectItemDuration_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetNthEffectItemRange =
{
	"SetNthEffectItemRange",
	"SetNthEIRange",
	0,
	"sets the range of the nth effect item of the specified magic item",
	0,
	3,
	kParams_SetNthEffectItemValue,
	HANDLER(Cmd_SetNthEffectItemRange_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetNthEffectActorValue[3] =
{
	{	"value", kParamType_ActorValue, 0 },
	{	"magic item", kParamType_MagicItem, 0 },
	{	"which effect", kParamType_Integer, 1 },
};

static ParamInfo kParams_SetNthEffectActorValueC[3] =
{
	{	"actor value code", kParamType_Integer, 0 },
	{	"magic item", kParamType_MagicItem, 0 },
	{	"which effect", kParamType_Integer, 1 },
};

CommandInfo kCommandInfo_SetNthEffectItemActorValue =
{
	"SetNthEffectItemActorValue",
	"SetNthEIAV",
	0,
	"sets the actor value of the nth effect item of the specified magic item",
	0,
	3,
	kParams_SetNthEffectActorValue,
	HANDLER(Cmd_SetNthEffectItemActorValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetNthEffectItemActorValueC =
{
	"SetNthEffectItemActorValueC",
	"SetNthEIAVC",
	0,
	"sets the actor value of the nth effect item of the specified magic item",
	0,
	3,
	kParams_SetNthEffectActorValueC,
	HANDLER(Cmd_SetNthEffectItemActorValue_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsNthEffectItemScripted =
{
	"IsNthEffectItemScripted",
	"IsNthEIScripted",
	0,
	"returns 1 if the nth effect item of the specified magic item is scripted",
	0,
	2,
	kParams_GetNthEffectItem,
	HANDLER(Cmd_IsNthEffectItemScripted_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthEffectItemScript =
{
	"GetNthEffectItemScript",
	"GetNthEIScript",
	0,
	"returns the object id of nth effect item's script of the specified magic item",
	0,
	2,
	kParams_GetNthEffectItem,
	HANDLER(Cmd_GetNthEffectItemScript_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthEffectItemScriptVisualEffect =
{
	"GetNthEffectItemScriptVisualEffect",
	"GetNthEISVisualEffect",
	0,
	"returns the magic effect code of nth effect item's scripted visual effect of the specified magic item",
	0,
	2,
	kParams_GetNthEffectItem,
	HANDLER(Cmd_GetNthEffectItemScriptVisualEffect_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNthEffectItemScriptSchool =
{
	"GetNthEffectItemScriptSchool",
	"GetNthEISSchool",
	0,
	"returns the magic effect code of nth effect item's scripted visual effect of the specified magic item",
	0,
	2,
	kParams_GetNthEffectItem,
	HANDLER(Cmd_GetNthEffectItemScriptSchool_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsNthEffectItemScriptHostile =
{
	"IsNthEffectItemScriptHostile",
	"IsNthEISHostile",
	0,
	"returns 1 if the nth effect item of the specified magic item is hostile",
	0,
	2,
	kParams_GetNthEffectItem,
	HANDLER(Cmd_IsNthEffectItemScriptHostile_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetNthEffectItemScript[3] =
{
	{	"script", kParamType_MagicItem, 0 },
	{	"magic item", kParamType_MagicItem, 0 },
	{	"which effect", kParamType_Integer, 1 },
};

CommandInfo kCommandInfo_SetNthEffectItemScript =
{
	"SetNthEffectItemScript",
	"SetNthEIScript",
	0,
	"sets the script for the nth effect item",
	0,
	3,
	kParams_SetNthEffectItemScript,
	HANDLER(Cmd_SetNthEffectItemScript_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetNthEffectItemEffect[3] =
{
	{	"effect", kParamType_MagicEffect, 0 },
	{	"magic item", kParamType_MagicItem, 0 },
	{	"which effect", kParamType_Integer, 1 },
};

CommandInfo kCommandInfo_SetNthEffectItemScriptVisualEffect =
{
	"SetNthEffectItemScriptVisualEffect",
	"SetNthEISVisualEffect",
	0,
	"sets the magic effect code of nth effect item's scripted visual effect of the specified magic item",
	0,
	3,
	kParams_SetNthEffectItemEffect,
	HANDLER(Cmd_SetNthEffectItemScriptVisualEffect_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetNthEffectItemScriptVisualEffectC =
{
	"SetNthEffectItemScriptVisualEffectC",
	"SetNthEISVisualEffectC",
	0,
	"sets the magic effect code of nth effect item's scripted visual effect of the specified magic item",
	0,
	3,
	kParams_SetNthEffectItemValue,
	HANDLER(Cmd_SetNthEffectItemScriptVisualEffectC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetNthEffectItemScriptSchool =
{
	"SetNthEffectItemScriptSchool",
	"SetNthEISSchool",
	0,
	"sets the school of nth effect of the specified magic item",
	0,
	3,
	kParams_SetNthEffectItemValue,
	HANDLER(Cmd_SetNthEffectItemScriptSchool_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetNthEffectItemScriptHostile =
{
	"SetNthEffectItemScriptHostile",
	"SetNthEISHostile",
	0,
	"sets whether the nth item effect is hostile",
	0,
	3,
	kParams_SetNthEffectItemValue,
	HANDLER(Cmd_SetNthEffectItemScriptHostile_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetNthEffectItemScriptName[3] =
{
	{	"name", kParamType_String, 0 },
	{	"magic item", kParamType_MagicItem, 0 },
	{	"which effect", kParamType_Integer, 1 },
};

CommandInfo kCommandInfo_SetNthEffectItemScriptName =
{
	"SetNthEffectItemScriptName", "SetNthEISName",
	0,
	"sets the name of the scripted effect item",
	0, 3, kParams_SetNthEffectItemScriptName,
	HANDLER(Cmd_SetNthEffectItemScriptName_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModNthEffectItemScriptName =
{
	"ModNthEffectItemScriptName", "ModNthEISName",
	0,
	"modifies the name of the scripted effect item",
	0, 3, kParams_SetNthEffectItemScriptName,
	HANDLER(Cmd_ModNthEffectItemScriptName_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_RemoveNthEffectItem =
{
	"RemoveNthEffectItem",
	"RemNthEffect",
	0,
	"removes the nth effect item of the specified magic item",
	0,
	2,
	kParams_GetNthEffectItem,
	HANDLER(Cmd_RemoveNthEffectItem_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_RemoveAllEffectItems =
{
	"RemoveAllEffectItems",
	"RemAllEffects",
	0,
	"removes all effect items from the specified magic item",
	0,
	1,
	kParams_OneMagicItem,
	HANDLER(Cmd_RemoveAllEffectItems_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetSpellItemVal[2] =
{
	{	"value", kParamType_Integer, 0 },
	{	"spell", kParamType_SpellItem, 0 },
};

static ParamInfo kParams_ModSpellItemVal[2] =
{
	{	"value", kParamType_Float, 0 },
	{	"spell", kParamType_SpellItem, 0 },
};

CommandInfo kCommandInfo_SetSpellType =
{
	"SetSpellType",
	"",
	0,
	"sets the spell to the specified type",
	0,
	2,
	kParams_SetSpellItemVal,
	HANDLER(Cmd_SetSpellType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetSpellMagickaCost =
{
	"SetSpellMagickaCost",
	"",
	0,
	"sets the magicka cost of the spell",
	0,
	2,
	kParams_SetSpellItemVal,
	HANDLER(Cmd_SetSpellMagickaCost_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModSpellMagickaCost =
{
	"ModSpellMagickaCost",
	"",
	0,
	"modifies the magicka cost of the spell",
	0,
	2,
	kParams_ModSpellItemVal,
	HANDLER(Cmd_ModSpellMagickaCost_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetSpellMasteryLevel =
{
	"SetSpellMasteryLevel",
	"",
	0,
	"sets the mastery level of the spell",
	0,
	2,
	kParams_SetSpellItemVal,
	HANDLER(Cmd_SetSpellMasteryLevel_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetSpellExplodesWithNoTarget =
{
	"SetSpellExplodesWithNoTarget",
	"SetSpellExplodes",
	0,
	"sets the spell to the specified type",
	0,
	2,
	kParams_SetSpellItemVal,
	HANDLER(Cmd_SetSpellExplodes_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_SetMagicItemVal[2] =
{
	{	"value", kParamType_Integer, 0 },
	{	"magic item", kParamType_MagicItem, 0 },
};

static ParamInfo kParams_ModMagicItemVal[2] =
{
	{	"value", kParamType_Float, 0 },
	{	"magic item", kParamType_MagicItem, 0 },
};

CommandInfo kCommandInfo_SetEnchantmentType =
{
	"SetEnchantmentType",
	"",
	0,
	"sets the type of the enchantment",
	0,
	2,
	kParams_SetMagicItemVal,
	HANDLER(Cmd_SetEnchantmentType_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetEnchantmentCharge =
{
	"SetEnchantmentCharge",
	"",
	0,
	"sets the charge of the enchantment",
	0,
	2,
	kParams_SetMagicItemVal,
	HANDLER(Cmd_SetEnchantmentCharge_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModEnchantmentCharge =
{
	"ModEnchantmentCharge",
	"",
	0,
	"modifies the charge of the enchantment",
	0,
	2,
	kParams_ModMagicItemVal,
	HANDLER(Cmd_ModEnchantmentCharge_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetEnchantmentCost =
{
	"SetEnchantmentCost",
	"",
	0,
	"sets the cost of the enchantment",
	0,
	2,
	kParams_SetMagicItemVal,
	HANDLER(Cmd_SetEnchantmentCost_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_ModEnchantmentCost =
{
	"ModEnchantmentCost",
	"",
	0,
	"modifies the cost of the enchantment",
	0,
	2,
	kParams_ModMagicItemVal,
	HANDLER(Cmd_ModEnchantmentCost_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_CopyNthEffectItem[3] =
{
	{	"from Magic Item", kParamType_MagicItem, 0 },
	{	"toMagicItem", kParamType_MagicItem, 0 },
	{	"which effect", kParamType_Integer, 1 },
};

CommandInfo kCommandInfo_CopyNthEffectItem =
{
	"CopyNthEffectItem",
	"CopyNthEI",
	0,
	"copies the specified effect item from the source to the destination and returns the index in the new magic item",
	0,
	3,
	kParams_CopyNthEffectItem,
	HANDLER(Cmd_CopyNthEffectItem_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_CopyAllEffectItems[2] =
{
	{	"from Magic Item", kParamType_MagicItem, 0 },
	{	"toMagicItem", kParamType_MagicItem, 0 },
};

CommandInfo kCommandInfo_CopyAllEffectItems =
{
	"CopyAllEffectItems",
	"CopyAllEI",
	0,
	"copies all effect items from the source to the destination magic item",
	0,
	2,
	kParams_CopyAllEffectItems,
	HANDLER(Cmd_CopyAllEffectItems_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_AddEffectItem[2] =
{
	{	"effect", kParamType_MagicEffect, 0 },
	{	"toMagicItem", kParamType_MagicItem, 0 },
};

static ParamInfo kParams_AddEffectItemC[2] =
{
	{	"effect code", kParamType_Integer, 0 },
	{	"toMagicItem", kParamType_MagicItem, 0 },
};

CommandInfo kCommandInfo_AddEffectItem =
{
	"AddEffectItem",
	"AddEI",
	0,
	"adds the default effect item for the specified effect to the magic item",
	0,
	2,
	kParams_AddEffectItem,
	HANDLER(Cmd_AddEffectItem_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_AddEffectItemC =
{
	"AddEffectItemC",
	"AddEIC",
	0,
	"adds the default effect item for the specified effect to the magic item",
	0,
	2,
	kParams_AddEffectItemC,
	HANDLER(Cmd_AddEffectItemC_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsMagicItemAutoCalc =
{
	"IsMagicItemAutoCalc",
	"IsMIAutoCalc",
	0,
	"returns whether the given magic item is autocalculated",
	0,
	1,
	kParams_OneMagicItem,
	HANDLER(Cmd_IsMagicItemAutoCalc_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetMagicItemAutoCalc =
{
	"SetMagicItemAutoCalc",
	"SetMIAutoCalc",
	0,
	"specifies whether the given magic item is autocalculated",
	0,
	2,
	kParams_SetMagicItemVal,
	HANDLER(Cmd_SetMagicItemAutoCalc_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_COMMAND(IsSpellHostile,
			   returns 1 if the spell is flagged as hostile,
			   0,
			   1,
			   kParams_OneSpellItem);

static ParamInfo kParams_SetSpellHostile[2] =
{
	{	"spell",	kParamType_SpellItem,	0	},
	{	"bool",		kParamType_Integer,		0	},
};

DEFINE_COMMAND(SetSpellHostile,
			   changes the hostile flag on the spell,
			   0,
			   2,
			   kParams_SetSpellHostile);

CommandInfo kCommandInfo_GetNthEffectItemName =
{
	"GetNthEffectItemName",
	"GetNthEIName",
	0,
	"returns the name of the nth effect item",
	0,
	2,
	kParams_GetNthEffectItem,
	HANDLER(Cmd_GetNthEffectItemName_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_COMMAND(GetSpells, returns an array containing an actors spell list, 0, 1, kParams_OneOptionalActorBase);
DEFINE_COMMAND(GetLeveledSpells, returns an array containing actors leveled spells, 0, 1, kParams_OneOptionalActorBase);

static ParamInfo kParams_OneBirthSign[1] =
{
	{	"birthsign",	kParamType_Birthsign,	0	},
};

DEFINE_COMMAND(GetBirthsignSpells, returns the spells associated with a birthsign as an array, 0, 1, kParams_OneBirthSign);

static ParamInfo kParams_RemoveBaseSpell[2] =
{
	{	"spell",		kParamType_SpellItem,	0	},
	{	"base object",	kParamType_ActorBase,	0	},
};

DEFINE_COMMAND(RemoveBaseSpell, removes a spell from a base object, 0, 2, kParams_RemoveBaseSpell);

DEFINE_COMMAND(GetSpellPCStart, returns true if the PC Start flag is set for the specified spell, 0, 1, kParams_OneSpellItem);
DEFINE_COMMAND(GetSpellImmuneToSilence, returns true if the Immune to Silence flag is set for the specified spell, 0, 1, kParams_OneSpellItem);
DEFINE_COMMAND(GetSpellAreaEffectIgnoresLOS, returns true if the AE Ignores LOS flag is set for the specified spell, 0, 1, kParams_OneSpellItem);
DEFINE_COMMAND(GetSpellScriptEffectAlwaysApplies, returns true if the SEFF Always Applies flag is set for the specified spell, 0, 1, kParams_OneSpellItem);
DEFINE_COMMAND(GetSpellDisallowAbsorbReflect, returns true if the Disallow Absorb Reflect flag is set for the specified spell, 0, 1, kParams_OneSpellItem);

DEFINE_COMMAND(SetSpellPCStart, sets the PC Start flag for the specified spell, 0, 2, kParams_SetSpellItemVal);
DEFINE_COMMAND(SetSpellImmuneToSilence, sets the Immune to Silence flag for the specified spell, 0, 2, kParams_SetSpellItemVal);
DEFINE_COMMAND(SetSpellAreaEffectIgnoresLOS, sets the AE Ignores LOS flag for the specified spell, 0, 2, kParams_SetSpellItemVal);
DEFINE_COMMAND(SetSpellScriptEffectAlwaysApplies, sets the SEFF Always Applies flag for the specified spell, 0, 2, kParams_SetSpellItemVal);
DEFINE_COMMAND(SetSpellDisallowAbsorbReflect, sets the Disallow Absorb Reflect flag for the specified spell, 0, 2, kParams_SetSpellItemVal);

DEFINE_CMD_ALT(GetNthEffectItem, GetNthEI, returns an array of properties for the effect item, 0, kParams_GetNthEffectItem);
