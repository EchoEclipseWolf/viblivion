// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/ActorValue.cpp).
#include "TESShared/ActorValue.h"
#include "TESShared/Settings/Setting.h"

extern SettingT<GameSettingCollection> sAttributeNameStrength;
extern SettingT<GameSettingCollection> sAttributeNameIntelligence;
extern SettingT<GameSettingCollection> sAttributeNameWillpower;
extern SettingT<GameSettingCollection> sAttributeNameAgility;
extern SettingT<GameSettingCollection> sAttributeNameSpeed;
extern SettingT<GameSettingCollection> sAttributeNameEndurance;
extern SettingT<GameSettingCollection> sAttributeNamePersonality;
extern SettingT<GameSettingCollection> sAttributeNameLuck;
extern SettingT<GameSettingCollection> sDerivedAttributeNameHealth;
extern SettingT<GameSettingCollection> sDerivedAttributeNameMagicka;
extern SettingT<GameSettingCollection> sDerivedAttributeNameFatigue;
extern SettingT<GameSettingCollection> sDerivedAttributeNameEncumbrance;
extern SettingT<GameSettingCollection> sSkillNameArmorer;
extern SettingT<GameSettingCollection> sSkillNameAthletics;
extern SettingT<GameSettingCollection> sSkillNameBlade;
extern SettingT<GameSettingCollection> sSkillNameBlock;
extern SettingT<GameSettingCollection> sSkillNameBlunt;
extern SettingT<GameSettingCollection> sSkillNameHandToHand;
extern SettingT<GameSettingCollection> sSkillNameHeavyArmor;
extern SettingT<GameSettingCollection> sSkillNameAlchemy;
extern SettingT<GameSettingCollection> sSkillNameAlteration;
extern SettingT<GameSettingCollection> sSkillNameConjuration;
extern SettingT<GameSettingCollection> sSkillNameDestruction;
extern SettingT<GameSettingCollection> sSkillNameIllusion;
extern SettingT<GameSettingCollection> sSkillNameMysticism;
extern SettingT<GameSettingCollection> sSkillNameRestoration;
extern SettingT<GameSettingCollection> sSkillNameAcrobatics;
extern SettingT<GameSettingCollection> sSkillNameLightArmor;
extern SettingT<GameSettingCollection> sSkillNameMarksman;
extern SettingT<GameSettingCollection> sSkillNameMercantile;
extern SettingT<GameSettingCollection> sSkillNameSecurity;
extern SettingT<GameSettingCollection> sSkillNameSneak;
extern SettingT<GameSettingCollection> sSkillNameSpeechcraft;
extern SettingT<GameSettingCollection> sTraitNameAggression;
extern SettingT<GameSettingCollection> sTraitNameConfidence;
extern SettingT<GameSettingCollection> sTraitNameEnergy;
extern SettingT<GameSettingCollection> sTraitNameResponsibility;
extern SettingT<GameSettingCollection> sVirtueNameBounty;
extern SettingT<GameSettingCollection> sVirtueNameFame;
extern SettingT<GameSettingCollection> sVirtueNameInfamy;
// GLOBAL PC1.2.1 0x00B12758 XB1.2.1 ? PC1.2 0x00B12758 PC1.1 0x00AD33A0 PC1.0 0x00ABDDB0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection>* ActorValue::pNameGameSettings[0x28] = { &sAttributeNameStrength, &sAttributeNameIntelligence, &sAttributeNameWillpower, &sAttributeNameAgility, &sAttributeNameSpeed, &sAttributeNameEndurance, &sAttributeNamePersonality, &sAttributeNameLuck, &sDerivedAttributeNameHealth, &sDerivedAttributeNameMagicka, &sDerivedAttributeNameFatigue, &sDerivedAttributeNameEncumbrance, &sSkillNameArmorer, &sSkillNameAthletics, &sSkillNameBlade, &sSkillNameBlock, &sSkillNameBlunt, &sSkillNameHandToHand, &sSkillNameHeavyArmor, &sSkillNameAlchemy, &sSkillNameAlteration, &sSkillNameConjuration, &sSkillNameDestruction, &sSkillNameIllusion, &sSkillNameMysticism, &sSkillNameRestoration, &sSkillNameAcrobatics, &sSkillNameLightArmor, &sSkillNameMarksman, &sSkillNameMercantile, &sSkillNameSecurity, &sSkillNameSneak, &sSkillNameSpeechcraft, &sTraitNameAggression, &sTraitNameConfidence, &sTraitNameEnergy, &sTraitNameResponsibility, &sVirtueNameBounty, &sVirtueNameFame, &sVirtueNameInfamy };
extern SettingT<GameSettingCollection> sAttributeIconSmallIntelligence;
extern SettingT<GameSettingCollection> sAttributeIconSmallWillpower;
extern SettingT<GameSettingCollection> sAttributeIconSmallAgility;
extern SettingT<GameSettingCollection> sAttributeIconSmallSpeed;
extern SettingT<GameSettingCollection> sAttributeIconSmallEndurance;
extern SettingT<GameSettingCollection> sAttributeIconSmallPersonality;
extern SettingT<GameSettingCollection> sAttributeIconSmallLuck;

// Per-actor-value string tables, indexed up to the last skill. Names unknown.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00565BE0 XB1.2.1 ? PC1.2 0x00565B40 PC1.1 0x00559640 PC1.0 0x00559C90 XB1.0 ?.
ActorValue::Index ActorValue::ToActorValue(ActorValue::Section aiSection, char aiIndex)
{
    switch (aiSection)
    {
    case ActorValue::ATTRIBUTE:
        return (ActorValue::Index)(aiIndex + ActorValue::ATTRIBUTE_START);
    case ActorValue::DERIVED_ATTRIBUTE:
        return (ActorValue::Index)(aiIndex + ActorValue::DERIVED_ATTRIBUTE_START);
    case ActorValue::SKILL:
        return (ActorValue::Index)(aiIndex + ActorValue::SKILL_START);
    case ActorValue::TRAIT:
        return (ActorValue::Index)(aiIndex + ActorValue::TRAIT_START);
    case ActorValue::VIRTUE:
        return (ActorValue::Index)(aiIndex + ActorValue::VIRTUE_START);
    case ActorValue::FLOAT_VALUE:
        return (ActorValue::Index)(aiIndex + ActorValue::FLOAT_START);
    case ActorValue::INT_VALUE:
        return (ActorValue::Index)(aiIndex + ActorValue::INT_START);
    }
    return ActorValue::STRENGTH;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00565C50 XB1.2.1 0x822BE250 PC1.2 0x00565BB0 PC1.1 0x005596B0 PC1.0 0x00559D00 XB1.0 ?.
char ActorValue::ToArrayIndex(ActorValue::Section aiSection, ActorValue::Index aiIndex)
{
    switch (aiSection)
    {
    case ActorValue::ATTRIBUTE:
        return aiIndex - ActorValue::ATTRIBUTE_START;
    case ActorValue::DERIVED_ATTRIBUTE:
        return aiIndex - ActorValue::DERIVED_ATTRIBUTE_START;
    case ActorValue::SKILL:
        return aiIndex - ActorValue::SKILL_START;
    case ActorValue::TRAIT:
        return aiIndex - ActorValue::TRAIT_START;
    case ActorValue::VIRTUE:
        return aiIndex - ActorValue::VIRTUE_START;
    case ActorValue::FLOAT_VALUE:
        return aiIndex - ActorValue::FLOAT_START;
    case ActorValue::INT_VALUE:
        return aiIndex - ActorValue::INT_START;
    }
    return 0;
}

// GLOBAL PC1.2.1 0x00B12908 XB1.2.1 ? PC1.2 0x00B12908 PC1.1 0x00AD3550 PC1.0 0x00ABDF60 XB1.0 ?. Name src: inferred
const char* g_actorValueNames[0x20] = { "Magicka Multiplier", "Night Eye Bonus", "Attack Bonus", "Defend Bonus", "Casting Penalty", "Blindness", "Chameleon", "Invisibility", "Paralysis", "Silence", "Confusion", "Detect Item Range", "Spell Absorb Chance", "Spell Reflect Chance", "Swim Speed Multiplier", "Water Breathing", "Water Walking", "Stunted Magicka", "Detect Life Range", "Reflect Damage", "Telekinesis", "Resist Fire", "Resist Frost", "Resist Disease", "Resist Magic", "Resist Normal Weapons", "Resist Paralysis", "Resist Poison", "Resist Shock", "Vampirism", "Darkness", "Resist Water Damage" };

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00565CC0 XB1.2.1 ? PC1.2 0x00565C20 PC1.1 0x00559560 PC1.0 0x00559BB0 XB1.0 ?.
const char* ActorValue::GetActorValueName(ActorValue::Index aiIndex)
{
    if (aiIndex >= ActorValue::ACTOR_VALUE_START && aiIndex < ActorValue::VIRTUE_END)
    {
        Setting* setting = ActorValue::pNameGameSettings[aiIndex];
        if (setting)
            return setting->String();
    }
    else if (aiIndex < ActorValue::ACTOR_VALUE_COUNT)
        return g_actorValueNames[aiIndex - ActorValue::VIRTUE_END];
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00565CF0 XB1.2.1 ? PC1.2 0x00565C50 PC1.1 0x00559590 PC1.0 0x00559BE0 XB1.0 ?.
const char* ActorValue::GetActorValueDesc(ActorValue::Index aiIndex)
{
    if (aiIndex >= ActorValue::ACTOR_VALUE_START && aiIndex <= ActorValue::SKILL_END - 1 && ActorValue::pDescGameSettings[aiIndex])
        return ActorValue::pDescGameSettings[aiIndex]->uValue.str;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00565D10 XB1.2.1 ? PC1.2 0x00565C70 PC1.1 0x005595B0 PC1.0 0x00559C00 XB1.0 ?.
const char* ActorValue::GetActorValueIcon(ActorValue::Index aiIndex)
{
    if (aiIndex >= ActorValue::ACTOR_VALUE_START && aiIndex <= ActorValue::SKILL_END - 1 && ActorValue::pIconGameSettings[aiIndex])
        return ActorValue::pIconGameSettings[aiIndex]->uValue.str;
    return 0;
}

extern SettingT<GameSettingCollection> sAttributeIconSmallStrength;

// Small attribute icon of an actor value, or null for the other actor values.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00565D30 XB1.2.1 ? PC1.2 0x00565C90 PC1.1 0x005595D0 PC1.0 0x00559C20 XB1.0 ?.
const char* ActorValue::GetActorValueIconSmall(ActorValue::Index aiIndex)
{
    if (aiIndex < ActorValue::ACTOR_VALUE_START || aiIndex > ActorValue::SPEECHCRAFT)
        return 0;

    switch (aiIndex)
    {
    case ActorValue::STRENGTH:
        return sAttributeIconSmallStrength.uValue.str;
    case ActorValue::INTELLIGENCE:
        return sAttributeIconSmallIntelligence.uValue.str;
    case ActorValue::WILLPOWER:
        return sAttributeIconSmallWillpower.uValue.str;
    case ActorValue::AGILITY:
        return sAttributeIconSmallAgility.uValue.str;
    case ActorValue::SPEED:
        return sAttributeIconSmallSpeed.uValue.str;
    case ActorValue::ENDURANCE:
        return sAttributeIconSmallEndurance.uValue.str;
    case ActorValue::PERSONALITY:
        return sAttributeIconSmallPersonality.uValue.str;
    case ActorValue::LUCK:
        return sAttributeIconSmallLuck.uValue.str;
    }
    return 0;
}

// Game settings defined in this file.
// INIT PC1.2.1 0x009F9660 XB1.2.1 0x82A04E08 PC1.2 0x009F9380 PC1.1 0x009C5D00 PC1.0 0x009B7290 XB1.0 ?.
// DEST PC1.2.1 0x00A238A0 XB1.2.1 0x82A201A8 PC1.2 0x00A235C0 PC1.1 0x009F8BB0 PC1.0 0x009E7530 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A034 XB1.2.1 ? PC1.2 0x00B3A034 PC1.1 0x00AF9E68 PC1.0 0x00AE0CBC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeNameStrength("sAttributeNameStrength", "Strength");
// INIT PC1.2.1 0x009F9680 XB1.2.1 0x82A04E48 PC1.2 0x009F93A0 PC1.1 0x009C5D20 PC1.0 0x009B72B0 XB1.0 ?.
// DEST PC1.2.1 0x00A238B0 XB1.2.1 0x82A201B8 PC1.2 0x00A235D0 PC1.1 0x009F8BC0 PC1.0 0x009E7540 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A03C XB1.2.1 ? PC1.2 0x00B3A03C PC1.1 0x00AF9DC0 PC1.0 0x00AE0B94 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeNameIntelligence("sAttributeNameIntelligence", "Intelligence");
// INIT PC1.2.1 0x009F96A0 XB1.2.1 0x82A04E88 PC1.2 0x009F93C0 PC1.1 0x009C5D40 PC1.0 0x009B72D0 XB1.0 ?.
// DEST PC1.2.1 0x00A238C0 XB1.2.1 0x82A201C8 PC1.2 0x00A235E0 PC1.1 0x009F8BD0 PC1.0 0x009E7550 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A044 XB1.2.1 ? PC1.2 0x00B3A044 PC1.1 0x00AF9DB8 PC1.0 0x00AE0D1C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeNameWillpower("sAttributeNameWillpower", "Willpower");
// INIT PC1.2.1 0x009F96C0 XB1.2.1 0x82A04EC8 PC1.2 0x009F93E0 PC1.1 0x009C5D60 PC1.0 0x009B72F0 XB1.0 ?.
// DEST PC1.2.1 0x00A238D0 XB1.2.1 0x82A201D8 PC1.2 0x00A235F0 PC1.1 0x009F8BE0 PC1.0 0x009E7560 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A04C XB1.2.1 ? PC1.2 0x00B3A04C PC1.1 0x00AF9FEC PC1.0 0x00AE0E5C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeNameAgility("sAttributeNameAgility", "Agility");
// INIT PC1.2.1 0x009F96E0 XB1.2.1 0x82A04F08 PC1.2 0x009F9400 PC1.1 0x009C5D80 PC1.0 0x009B7310 XB1.0 ?.
// DEST PC1.2.1 0x00A238E0 XB1.2.1 0x82A201E8 PC1.2 0x00A23600 PC1.1 0x009F8BF0 PC1.0 0x009E7570 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A054 XB1.2.1 ? PC1.2 0x00B3A054 PC1.1 0x00AF9C38 PC1.0 0x00AE0D44 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeNameSpeed("sAttributeNameSpeed", "Speed");
// INIT PC1.2.1 0x009F9700 XB1.2.1 0x82A04F48 PC1.2 0x009F9420 PC1.1 0x009C5DA0 PC1.0 0x009B7330 XB1.0 ?.
// DEST PC1.2.1 0x00A238F0 XB1.2.1 0x82A201F8 PC1.2 0x00A23610 PC1.1 0x009F8C00 PC1.0 0x009E7580 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A05C XB1.2.1 ? PC1.2 0x00B3A05C PC1.1 0x00AF9DC8 PC1.0 0x00AE0C1C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeNameEndurance("sAttributeNameEndurance", "Endurance");
// INIT PC1.2.1 0x009F9720 XB1.2.1 0x82A04F88 PC1.2 0x009F9440 PC1.1 0x009C5DC0 PC1.0 0x009B7350 XB1.0 ?.
// DEST PC1.2.1 0x00A23900 XB1.2.1 0x82A20208 PC1.2 0x00A23620 PC1.1 0x009F8C10 PC1.0 0x009E7590 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A064 XB1.2.1 ? PC1.2 0x00B3A064 PC1.1 0x00AF9CDC PC1.0 0x00AE0DB4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeNamePersonality("sAttributeNamePersonality", "Personality");
// INIT PC1.2.1 0x009F9740 XB1.2.1 0x82A04FC8 PC1.2 0x009F9460 PC1.1 0x009C5DE0 PC1.0 0x009B7370 XB1.0 ?.
// DEST PC1.2.1 0x00A23910 XB1.2.1 0x82A20218 PC1.2 0x00A23630 PC1.1 0x009F8C20 PC1.0 0x009E75A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A06C XB1.2.1 ? PC1.2 0x00B3A06C PC1.1 0x00AF9E38 PC1.0 0x00AE0B14 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeNameLuck("sAttributeNameLuck", "Luck");
// INIT PC1.2.1 0x009F9760 XB1.2.1 0x82A05008 PC1.2 0x009F9480 PC1.1 0x009C5E00 PC1.0 0x009B7390 XB1.0 ?.
// DEST PC1.2.1 0x00A23920 XB1.2.1 0x82A20228 PC1.2 0x00A23640 PC1.1 0x009F8C30 PC1.0 0x009E75B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A074 XB1.2.1 ? PC1.2 0x00B3A074 PC1.1 0x00AF9F9C PC1.0 0x00AE0E34 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sDerivedAttributeNameHealth("sDerivedAttributeNameHealth", "Health");
// INIT PC1.2.1 0x009F9780 XB1.2.1 0x82A05048 PC1.2 0x009F94A0 PC1.1 0x009C5E20 PC1.0 0x009B73B0 XB1.0 ?.
// DEST PC1.2.1 0x00A23930 XB1.2.1 0x82A20238 PC1.2 0x00A23650 PC1.1 0x009F8C40 PC1.0 0x009E75C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A07C XB1.2.1 ? PC1.2 0x00B3A07C PC1.1 0x00AF9D84 PC1.0 0x00AE0BD4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sDerivedAttributeNameMagicka("sDerivedAttributeNameMagicka", "Magicka");
// INIT PC1.2.1 0x009F97A0 XB1.2.1 0x82A05088 PC1.2 0x009F94C0 PC1.1 0x009C5E40 PC1.0 0x009B73D0 XB1.0 ?.
// DEST PC1.2.1 0x00A23940 XB1.2.1 0x82A20248 PC1.2 0x00A23660 PC1.1 0x009F8C50 PC1.0 0x009E75D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A084 XB1.2.1 ? PC1.2 0x00B3A084 PC1.1 0x00AF9D64 PC1.0 0x00AE0C3C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sDerivedAttributeNameFatigue("sDerivedAttributeNameFatigue", "Fatigue");
// INIT PC1.2.1 0x009F97C0 XB1.2.1 0x82A050C8 PC1.2 0x009F94E0 PC1.1 0x009C5E60 PC1.0 0x009B73F0 XB1.0 ?.
// DEST PC1.2.1 0x00A23950 XB1.2.1 0x82A20258 PC1.2 0x00A23670 PC1.1 0x009F8C60 PC1.0 0x009E75E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A08C XB1.2.1 ? PC1.2 0x00B3A08C PC1.1 0x00AF9F50 PC1.0 0x00AE0E04 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sDerivedAttributeNameEncumbrance("sDerivedAttributeNameEncumbrance", "Encumbrance");
// INIT PC1.2.1 0x009F97E0 XB1.2.1 0x82A05108 PC1.2 0x009F9500 PC1.1 0x009C5E80 PC1.0 0x009B7410 XB1.0 ?.
// DEST PC1.2.1 0x00A23960 XB1.2.1 0x82A20268 PC1.2 0x00A23680 PC1.1 0x009F8C70 PC1.0 0x009E75F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A094 XB1.2.1 ? PC1.2 0x00B3A094 PC1.1 0x00AF9F18 PC1.0 0x00AE0DC4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameArmorer("sSkillNameArmorer", "Armorer");
// INIT PC1.2.1 0x009F9800 XB1.2.1 0x82A05148 PC1.2 0x009F9520 PC1.1 0x009C5EA0 PC1.0 0x009B7430 XB1.0 ?.
// DEST PC1.2.1 0x00A23970 XB1.2.1 0x82A20278 PC1.2 0x00A23690 PC1.1 0x009F8C80 PC1.0 0x009E7600 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A09C XB1.2.1 ? PC1.2 0x00B3A09C PC1.1 0x00AF9DB0 PC1.0 0x00AE0DDC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameAthletics("sSkillNameAthletics", "Athletics");
// INIT PC1.2.1 0x009F9820 XB1.2.1 0x82A05188 PC1.2 0x009F9540 PC1.1 0x009C5EC0 PC1.0 0x009B7450 XB1.0 ?.
// DEST PC1.2.1 0x00A23980 XB1.2.1 0x82A20288 PC1.2 0x00A236A0 PC1.1 0x009F8C90 PC1.0 0x009E7610 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A0A4 XB1.2.1 ? PC1.2 0x00B3A0A4 PC1.1 0x00AF9D48 PC1.0 0x00AE0DD4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameBlade("sSkillNameBlade", "Blade");
// INIT PC1.2.1 0x009F9840 XB1.2.1 0x82A051C8 PC1.2 0x009F9560 PC1.1 0x009C5EE0 PC1.0 0x009B7470 XB1.0 ?.
// DEST PC1.2.1 0x00A23990 XB1.2.1 0x82A20298 PC1.2 0x00A236B0 PC1.1 0x009F8CA0 PC1.0 0x009E7620 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A0AC XB1.2.1 ? PC1.2 0x00B3A0AC PC1.1 0x00AF9F38 PC1.0 0x00AE0E24 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameBlock("sSkillNameBlock", "Block");
// INIT PC1.2.1 0x009F9860 XB1.2.1 0x82A05208 PC1.2 0x009F9580 PC1.1 0x009C5F00 PC1.0 0x009B7490 XB1.0 ?.
// DEST PC1.2.1 0x00A239A0 XB1.2.1 0x82A202A8 PC1.2 0x00A236C0 PC1.1 0x009F8CB0 PC1.0 0x009E7630 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A0B4 XB1.2.1 ? PC1.2 0x00B3A0B4 PC1.1 0x00AF9F10 PC1.0 0x00AE0DBC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameBlunt("sSkillNameBlunt", "Blunt");
// INIT PC1.2.1 0x009F9880 XB1.2.1 0x82A05248 PC1.2 0x009F95A0 PC1.1 0x009C5F20 PC1.0 0x009B74B0 XB1.0 ?.
// DEST PC1.2.1 0x00A239B0 XB1.2.1 0x82A202B8 PC1.2 0x00A236D0 PC1.1 0x009F8CC0 PC1.0 0x009E7640 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A0BC XB1.2.1 ? PC1.2 0x00B3A0BC PC1.1 0x00AF9E2C PC1.0 0x00AE0D84 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameHandToHand("sSkillNameHandToHand", "Hand To Hand");
// INIT PC1.2.1 0x009F98A0 XB1.2.1 0x82A05288 PC1.2 0x009F95C0 PC1.1 0x009C5F40 PC1.0 0x009B74D0 XB1.0 ?.
// DEST PC1.2.1 0x00A239C0 XB1.2.1 0x82A202C8 PC1.2 0x00A236E0 PC1.1 0x009F8CD0 PC1.0 0x009E7650 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A0C4 XB1.2.1 ? PC1.2 0x00B3A0C4 PC1.1 0x00AF9F80 PC1.0 0x00AE0DA4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameHeavyArmor("sSkillNameHeavyArmor", "Heavy Armor");
// INIT PC1.2.1 0x009F98C0 XB1.2.1 0x82A052C8 PC1.2 0x009F95E0 PC1.1 0x009C5F60 PC1.0 0x009B74F0 XB1.0 ?.
// DEST PC1.2.1 0x00A239D0 XB1.2.1 0x82A202D8 PC1.2 0x00A236F0 PC1.1 0x009F8CE0 PC1.0 0x009E7660 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A0CC XB1.2.1 ? PC1.2 0x00B3A0CC PC1.1 0x00AF9E08 PC1.0 0x00AE0DE4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameAlchemy("sSkillNameAlchemy", "Alchemy");
// INIT PC1.2.1 0x009F98E0 XB1.2.1 0x82A05308 PC1.2 0x009F9600 PC1.1 0x009C5F80 PC1.0 0x009B7510 XB1.0 ?.
// DEST PC1.2.1 0x00A239E0 XB1.2.1 0x82A202E8 PC1.2 0x00A23700 PC1.1 0x009F8CF0 PC1.0 0x009E7670 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A0D4 XB1.2.1 ? PC1.2 0x00B3A0D4 PC1.1 0x00AF9D28 PC1.0 0x00AE0C7C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameAlteration("sSkillNameAlteration", "Alteration");
// INIT PC1.2.1 0x009F9900 XB1.2.1 0x82A05348 PC1.2 0x009F9620 PC1.1 0x009C5FA0 PC1.0 0x009B7530 XB1.0 ?.
// DEST PC1.2.1 0x00A239F0 XB1.2.1 0x82A202F8 PC1.2 0x00A23710 PC1.1 0x009F8D00 PC1.0 0x009E7680 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A0DC XB1.2.1 ? PC1.2 0x00B3A0DC PC1.1 0x00AF9E10 PC1.0 0x00AE0CB4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameConjuration("sSkillNameConjuration", "Conjuration");
// INIT PC1.2.1 0x009F9920 XB1.2.1 0x82A05388 PC1.2 0x009F9640 PC1.1 0x009C5FC0 PC1.0 0x009B7550 XB1.0 ?.
// DEST PC1.2.1 0x00A23A00 XB1.2.1 0x82A20308 PC1.2 0x00A23720 PC1.1 0x009F8D10 PC1.0 0x009E7690 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A0E4 XB1.2.1 ? PC1.2 0x00B3A0E4 PC1.1 0x00AFA004 PC1.0 0x00AE0E7C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameDestruction("sSkillNameDestruction", "Destruction");
// INIT PC1.2.1 0x009F9940 XB1.2.1 0x82A053C8 PC1.2 0x009F9660 PC1.1 0x009C5FE0 PC1.0 0x009B7570 XB1.0 ?.
// DEST PC1.2.1 0x00A23A10 XB1.2.1 0x82A20318 PC1.2 0x00A23730 PC1.1 0x009F8D20 PC1.0 0x009E76A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A0EC XB1.2.1 ? PC1.2 0x00B3A0EC PC1.1 0x00AF9CA0 PC1.0 0x00AE0B44 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameIllusion("sSkillNameIllusion", "Illusion");
// INIT PC1.2.1 0x009F9960 XB1.2.1 0x82A05408 PC1.2 0x009F9680 PC1.1 0x009C6000 PC1.0 0x009B7590 XB1.0 ?.
// DEST PC1.2.1 0x00A23A20 XB1.2.1 0x82A20328 PC1.2 0x00A23740 PC1.1 0x009F8D30 PC1.0 0x009E76B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A0F4 XB1.2.1 ? PC1.2 0x00B3A0F4 PC1.1 0x00AFA00C PC1.0 0x00AE0E8C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameMysticism("sSkillNameMysticism", "Mysticism");
// INIT PC1.2.1 0x009F9980 XB1.2.1 0x82A05448 PC1.2 0x009F96A0 PC1.1 0x009C6020 PC1.0 0x009B75B0 XB1.0 ?.
// DEST PC1.2.1 0x00A23A30 XB1.2.1 0x82A20338 PC1.2 0x00A23750 PC1.1 0x009F8D40 PC1.0 0x009E76C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A0FC XB1.2.1 ? PC1.2 0x00B3A0FC PC1.1 0x00AF9C58 PC1.0 0x00AE0D3C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameRestoration("sSkillNameRestoration", "Restoration");
// INIT PC1.2.1 0x009F99A0 XB1.2.1 0x82A05488 PC1.2 0x009F96C0 PC1.1 0x009C6040 PC1.0 0x009B75D0 XB1.0 ?.
// DEST PC1.2.1 0x00A23A40 XB1.2.1 0x82A20348 PC1.2 0x00A23760 PC1.1 0x009F8D50 PC1.0 0x009E76D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A104 XB1.2.1 ? PC1.2 0x00B3A104 PC1.1 0x00AF9E98 PC1.0 0x00AE0C8C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameAcrobatics("sSkillNameAcrobatics", "Acrobatics");
// INIT PC1.2.1 0x009F99C0 XB1.2.1 0x82A054C8 PC1.2 0x009F96E0 PC1.1 0x009C6060 PC1.0 0x009B75F0 XB1.0 ?.
// DEST PC1.2.1 0x00A23A50 XB1.2.1 0x82A20358 PC1.2 0x00A23770 PC1.1 0x009F8D60 PC1.0 0x009E76E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A10C XB1.2.1 ? PC1.2 0x00B3A10C PC1.1 0x00AF9FB4 PC1.0 0x00AE0E44 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameLightArmor("sSkillNameLightArmor", "Light Armor");
// INIT PC1.2.1 0x009F99E0 XB1.2.1 0x82A05508 PC1.2 0x009F9700 PC1.1 0x009C6080 PC1.0 0x009B7610 XB1.0 ?.
// DEST PC1.2.1 0x00A23A60 XB1.2.1 0x82A20368 PC1.2 0x00A23780 PC1.1 0x009F8D70 PC1.0 0x009E76F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A114 XB1.2.1 ? PC1.2 0x00B3A114 PC1.1 0x00AF9FAC PC1.0 0x00AE0B4C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameMarksman("sSkillNameMarksman", "Marksman");
// INIT PC1.2.1 0x009F9A00 XB1.2.1 0x82A05548 PC1.2 0x009F9720 PC1.1 0x009C60A0 PC1.0 0x009B7630 XB1.0 ?.
// DEST PC1.2.1 0x00A23A70 XB1.2.1 0x82A20378 PC1.2 0x00A23790 PC1.1 0x009F8D80 PC1.0 0x009E7700 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A11C XB1.2.1 ? PC1.2 0x00B3A11C PC1.1 0x00AF9D94 PC1.0 0x00AE0C14 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameMercantile("sSkillNameMercantile", "Mercantile");
// INIT PC1.2.1 0x009F9A20 XB1.2.1 0x82A05588 PC1.2 0x009F9740 PC1.1 0x009C60C0 PC1.0 0x009B7650 XB1.0 ?.
// DEST PC1.2.1 0x00A23A80 XB1.2.1 0x82A20388 PC1.2 0x00A237A0 PC1.1 0x009F8D90 PC1.0 0x009E7710 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A124 XB1.2.1 ? PC1.2 0x00B3A124 PC1.1 0x00AF9CB8 PC1.0 0x00AE0CFC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameSecurity("sSkillNameSecurity", "Security");
// INIT PC1.2.1 0x009F9A40 XB1.2.1 0x82A055C8 PC1.2 0x009F9760 PC1.1 0x009C60E0 PC1.0 0x009B7670 XB1.0 ?.
// DEST PC1.2.1 0x00A23A90 XB1.2.1 0x82A20398 PC1.2 0x00A237B0 PC1.1 0x009F8DA0 PC1.0 0x009E7720 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A12C XB1.2.1 ? PC1.2 0x00B3A12C PC1.1 0x00AF9EC0 PC1.0 0x00AE0D74 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameSneak("sSkillNameSneak", "Sneak");
// INIT PC1.2.1 0x009F9A60 XB1.2.1 0x82A05608 PC1.2 0x009F9780 PC1.1 0x009C6100 PC1.0 0x009B7690 XB1.0 ?.
// DEST PC1.2.1 0x00A23AA0 XB1.2.1 0x82A203A8 PC1.2 0x00A237C0 PC1.1 0x009F8DB0 PC1.0 0x009E7730 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A134 XB1.2.1 ? PC1.2 0x00B3A134 PC1.1 0x00AF9D7C PC1.0 0x00AE0B24 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillNameSpeechcraft("sSkillNameSpeechcraft", "Speechcraft");
// INIT PC1.2.1 0x009F9A80 XB1.2.1 0x82A05648 PC1.2 0x009F97A0 PC1.1 0x009C6120 PC1.0 0x009B76B0 XB1.0 ?.
// DEST PC1.2.1 0x00A23AB0 XB1.2.1 0x82A203B8 PC1.2 0x00A237D0 PC1.1 0x009F8DC0 PC1.0 0x009E7740 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A13C XB1.2.1 ? PC1.2 0x00B3A13C PC1.1 0x00AF9EF8 PC1.0 0x00AE0D24 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sTraitNameAggression("sTraitNameAggression", "Aggression");
// INIT PC1.2.1 0x009F9AA0 XB1.2.1 0x82A05688 PC1.2 0x009F97C0 PC1.1 0x009C6140 PC1.0 0x009B76D0 XB1.0 ?.
// DEST PC1.2.1 0x00A23AC0 XB1.2.1 0x82A203C8 PC1.2 0x00A237E0 PC1.1 0x009F8DD0 PC1.0 0x009E7750 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A144 XB1.2.1 ? PC1.2 0x00B3A144 PC1.1 0x00AF9C90 PC1.0 0x00AE0B3C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sTraitNameConfidence("sTraitNameConfidence", "Confidence");
// INIT PC1.2.1 0x009F9AC0 XB1.2.1 0x82A056C8 PC1.2 0x009F97E0 PC1.1 0x009C6160 PC1.0 0x009B76F0 XB1.0 ?.
// DEST PC1.2.1 0x00A23AD0 XB1.2.1 0x82A203D8 PC1.2 0x00A237F0 PC1.1 0x009F8DE0 PC1.0 0x009E7760 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A14C XB1.2.1 ? PC1.2 0x00B3A14C PC1.1 0x00AF9E00 PC1.0 0x00AE0CE4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sTraitNameEnergy("sTraitNameEnergy", "Energy");
// INIT PC1.2.1 0x009F9AE0 XB1.2.1 0x82A05708 PC1.2 0x009F9800 PC1.1 0x009C6180 PC1.0 0x009B7710 XB1.0 ?.
// DEST PC1.2.1 0x00A23AE0 XB1.2.1 0x82A203E8 PC1.2 0x00A23800 PC1.1 0x009F8DF0 PC1.0 0x009E7770 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A154 XB1.2.1 ? PC1.2 0x00B3A154 PC1.1 0x00AF9ED8 PC1.0 0x00AE0C2C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sTraitNameResponsibility("sTraitNameResponsibility", "Responsibility");
// INIT PC1.2.1 0x009F9B00 XB1.2.1 0x82A05748 PC1.2 0x009F9820 PC1.1 0x009C61A0 PC1.0 0x009B7730 XB1.0 ?.
// DEST PC1.2.1 0x00A23AF0 XB1.2.1 0x82A203F8 PC1.2 0x00A23810 PC1.1 0x009F8E00 PC1.0 0x009E7780 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A15C XB1.2.1 ? PC1.2 0x00B3A15C PC1.1 0x00AF9CC0 PC1.0 0x00AE0B6C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sVirtueNameBounty("sVirtueNameBounty", "Bounty");
// INIT PC1.2.1 0x009F9B20 XB1.2.1 0x82A05788 PC1.2 0x009F9840 PC1.1 0x009C61C0 PC1.0 0x009B7750 XB1.0 ?.
// DEST PC1.2.1 0x00A23B00 XB1.2.1 0x82A20408 PC1.2 0x00A23820 PC1.1 0x009F8E10 PC1.0 0x009E7790 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A164 XB1.2.1 ? PC1.2 0x00B3A164 PC1.1 0x00AF9FBC PC1.0 0x00AE0E4C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sVirtueNameFame("sVirtueNameFame", "Fame");
// INIT PC1.2.1 0x009F9B40 XB1.2.1 0x82A057C8 PC1.2 0x009F9860 PC1.1 0x009C61E0 PC1.0 0x009B7770 XB1.0 ?.
// DEST PC1.2.1 0x00A23B10 XB1.2.1 0x82A20418 PC1.2 0x00A23830 PC1.1 0x009F8E20 PC1.0 0x009E77A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A16C XB1.2.1 ? PC1.2 0x00B3A16C PC1.1 0x00AF9F6C PC1.0 0x00AE0DEC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sVirtueNameInfamy("sVirtueNameInfamy", "Infamy");
// INIT PC1.2.1 0x009F9B60 XB1.2.1 0x82A05808 PC1.2 0x009F9880 PC1.1 0x009C6200 PC1.0 0x009B7790 XB1.0 ?.
// DEST PC1.2.1 0x00A23B20 XB1.2.1 0x82A20428 PC1.2 0x00A23840 PC1.1 0x009F8E30 PC1.0 0x009E77B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A174 XB1.2.1 ? PC1.2 0x00B3A174 PC1.1 0x00AF9D6C PC1.0 0x00AE0C44 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeDescStrength("sAttributeDescStrength", "Strength Description");
// INIT PC1.2.1 0x009F9B80 XB1.2.1 0x82A05848 PC1.2 0x009F98A0 PC1.1 0x009C6220 PC1.0 0x009B77B0 XB1.0 ?.
// DEST PC1.2.1 0x00A23B30 XB1.2.1 0x82A20438 PC1.2 0x00A23850 PC1.1 0x009F8E40 PC1.0 0x009E77C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A17C XB1.2.1 ? PC1.2 0x00B3A17C PC1.1 0x00AF9DD8 PC1.0 0x00AE0BAC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeDescIntelligence("sAttributeDescIntelligence", "Intelligence Description");
// INIT PC1.2.1 0x009F9BA0 XB1.2.1 0x82A05888 PC1.2 0x009F98C0 PC1.1 0x009C6240 PC1.0 0x009B77D0 XB1.0 ?.
// DEST PC1.2.1 0x00A23B40 XB1.2.1 0x82A20448 PC1.2 0x00A23860 PC1.1 0x009F8E50 PC1.0 0x009E77D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A184 XB1.2.1 ? PC1.2 0x00B3A184 PC1.1 0x00AF9FF4 PC1.0 0x00AE0E64 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeDescWillpower("sAttributeDescWillpower", "Willpower Description");
// INIT PC1.2.1 0x009F9BC0 XB1.2.1 0x82A058C8 PC1.2 0x009F98E0 PC1.1 0x009C6260 PC1.0 0x009B77F0 XB1.0 ?.
// DEST PC1.2.1 0x00A23B50 XB1.2.1 0x82A20458 PC1.2 0x00A23870 PC1.1 0x009F8E60 PC1.0 0x009E77E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A18C XB1.2.1 ? PC1.2 0x00B3A18C PC1.1 0x00AF9E40 PC1.0 0x00AE0D7C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeDescAgility("sAttributeDescAgility", "Agility Description");
// INIT PC1.2.1 0x009F9BE0 XB1.2.1 0x82A05908 PC1.2 0x009F9900 PC1.1 0x009C6280 PC1.0 0x009B7810 XB1.0 ?.
// DEST PC1.2.1 0x00A23B60 XB1.2.1 0x82A20468 PC1.2 0x00A23880 PC1.1 0x009F8E70 PC1.0 0x009E77F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A194 XB1.2.1 ? PC1.2 0x00B3A194 PC1.1 0x00AF9CA8 PC1.0 0x00AE0B84 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeDescSpeed("sAttributeDescSpeed", "Speed Description");
// INIT PC1.2.1 0x009F9C00 XB1.2.1 0x82A05948 PC1.2 0x009F9920 PC1.1 0x009C62A0 PC1.0 0x009B7830 XB1.0 ?.
// DEST PC1.2.1 0x00A23B70 XB1.2.1 0x82A20478 PC1.2 0x00A23890 PC1.1 0x009F8E80 PC1.0 0x009E7800 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A19C XB1.2.1 ? PC1.2 0x00B3A19C PC1.1 0x00AF9F00 PC1.0 0x00AE0C94 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeDescEndurance("sAttributeDescEndurance", "Endurance Description");
// INIT PC1.2.1 0x009F9C20 XB1.2.1 0x82A05988 PC1.2 0x009F9940 PC1.1 0x009C62C0 PC1.0 0x009B7850 XB1.0 ?.
// DEST PC1.2.1 0x00A23B80 XB1.2.1 0x82A20488 PC1.2 0x00A238A0 PC1.1 0x009F8E90 PC1.0 0x009E7810 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A1A4 XB1.2.1 ? PC1.2 0x00B3A1A4 PC1.1 0x00AF9C80 PC1.0 0x00AE0B54 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeDescPersonality("sAttributeDescPersonality", "Personality Description");
// INIT PC1.2.1 0x009F9C40 XB1.2.1 0x82A059C8 PC1.2 0x009F9960 PC1.1 0x009C62E0 PC1.0 0x009B7870 XB1.0 ?.
// DEST PC1.2.1 0x00A23B90 XB1.2.1 0x82A20498 PC1.2 0x00A238B0 PC1.1 0x009F8EA0 PC1.0 0x009E7820 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A1AC XB1.2.1 ? PC1.2 0x00B3A1AC PC1.1 0x00AF9DE8 PC1.0 0x00AE0E14 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeDescLuck("sAttributeDescLuck", "Luck Description");
// INIT PC1.2.1 0x009F9C60 XB1.2.1 0x82A05A08 PC1.2 0x009F9980 PC1.1 0x009C6300 PC1.0 0x009B7890 XB1.0 ?.
// DEST PC1.2.1 0x00A23BA0 XB1.2.1 0x82A204A8 PC1.2 0x00A238C0 PC1.1 0x009F8EB0 PC1.0 0x009E7830 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A1B4 XB1.2.1 ? PC1.2 0x00B3A1B4 PC1.1 0x00AF9F30 PC1.0 0x00AE0BFC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sDerivedAttributeDescHealth("sDerivedAttributeDescHealth", "Health Description");
// INIT PC1.2.1 0x009F9C80 XB1.2.1 0x82A05A48 PC1.2 0x009F99A0 PC1.1 0x009C6320 PC1.0 0x009B78B0 XB1.0 ?.
// DEST PC1.2.1 0x00A23BB0 XB1.2.1 0x82A204B8 PC1.2 0x00A238D0 PC1.1 0x009F8EC0 PC1.0 0x009E7840 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A1BC XB1.2.1 ? PC1.2 0x00B3A1BC PC1.1 0x00AF9E4C PC1.0 0x00AE0D04 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sDerivedAttributeDescMagicka("sDerivedAttributeDescMagicka", "Magicka Description");
// INIT PC1.2.1 0x009F9CA0 XB1.2.1 0x82A05A88 PC1.2 0x009F99C0 PC1.1 0x009C6340 PC1.0 0x009B78D0 XB1.0 ?.
// DEST PC1.2.1 0x00A23BC0 XB1.2.1 0x82A204C8 PC1.2 0x00A238E0 PC1.1 0x009F8ED0 PC1.0 0x009E7850 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A1C4 XB1.2.1 ? PC1.2 0x00B3A1C4 PC1.1 0x00AF9EB8 PC1.0 0x00AE0CD4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sDerivedAttributeDescFatigue("sDerivedAttributeDescFatigue", "Fatigue Description");
// INIT PC1.2.1 0x009F9CC0 XB1.2.1 0x82A05AC8 PC1.2 0x009F99E0 PC1.1 0x009C6360 PC1.0 0x009B78F0 XB1.0 ?.
// DEST PC1.2.1 0x00A23BD0 XB1.2.1 0x82A204D8 PC1.2 0x00A238F0 PC1.1 0x009F8EE0 PC1.0 0x009E7860 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A1CC XB1.2.1 ? PC1.2 0x00B3A1CC PC1.1 0x00AF9E1C PC1.0 0x00AE0BCC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sDerivedAttributeDescEncumbrance("sDerivedAttributeDescEncumbrance", "Encumbrance Description");
// INIT PC1.2.1 0x009F9CE0 XB1.2.1 0x82A05B08 PC1.2 0x009F9A00 PC1.1 0x009C6380 PC1.0 0x009B7910 XB1.0 ?.
// DEST PC1.2.1 0x00A23BE0 XB1.2.1 0x82A204E8 PC1.2 0x00A23900 PC1.1 0x009F8EF0 PC1.0 0x009E7870 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A1D4 XB1.2.1 ? PC1.2 0x00B3A1D4 PC1.1 0x00AF9E60 PC1.0 0x00AE0C74 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescArmorer("sSkillDescArmorer", "Armorer Description");
// INIT PC1.2.1 0x009F9D00 XB1.2.1 0x82A05B48 PC1.2 0x009F9A20 PC1.1 0x009C63A0 PC1.0 0x009B7930 XB1.0 ?.
// DEST PC1.2.1 0x00A23BF0 XB1.2.1 0x82A204F8 PC1.2 0x00A23910 PC1.1 0x009F8F00 PC1.0 0x009E7880 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A1DC XB1.2.1 ? PC1.2 0x00B3A1DC PC1.1 0x00AF9FD4 PC1.0 0x00AE0CA4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescAthletics("sSkillDescAthletics", "Athletics Description");
// INIT PC1.2.1 0x009F9D20 XB1.2.1 0x82A05B88 PC1.2 0x009F9A40 PC1.1 0x009C63C0 PC1.0 0x009B7950 XB1.0 ?.
// DEST PC1.2.1 0x00A23C00 XB1.2.1 0x82A20508 PC1.2 0x00A23920 PC1.1 0x009F8F10 PC1.0 0x009E7890 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A1E4 XB1.2.1 ? PC1.2 0x00B3A1E4 PC1.1 0x00AF9D8C PC1.0 0x00AE0BB4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescBlade("sSkillDescBlade", "Blade Description");
// INIT PC1.2.1 0x009F9D40 XB1.2.1 0x82A05BC8 PC1.2 0x009F9A60 PC1.1 0x009C63E0 PC1.0 0x009B7970 XB1.0 ?.
// DEST PC1.2.1 0x00A23C10 XB1.2.1 0x82A20518 PC1.2 0x00A23930 PC1.1 0x009F8F20 PC1.0 0x009E78A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A1EC XB1.2.1 ? PC1.2 0x00B3A1EC PC1.1 0x00AF9F58 PC1.0 0x00AE0D64 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescBlock("sSkillDescBlock", "Block Description");
// INIT PC1.2.1 0x009F9D60 XB1.2.1 0x82A05C08 PC1.2 0x009F9A80 PC1.1 0x009C6400 PC1.0 0x009B7990 XB1.0 ?.
// DEST PC1.2.1 0x00A23C20 XB1.2.1 0x82A20528 PC1.2 0x00A23940 PC1.1 0x009F8F30 PC1.0 0x009E78B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A1F4 XB1.2.1 ? PC1.2 0x00B3A1F4 PC1.1 0x00AF9DF0 PC1.0 0x00AE0CC4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescBlunt("sSkillDescBlunt", "Blunt Description");
// INIT PC1.2.1 0x009F9D80 XB1.2.1 0x82A05C48 PC1.2 0x009F9AA0 PC1.1 0x009C6420 PC1.0 0x009B79B0 XB1.0 ?.
// DEST PC1.2.1 0x00A23C30 XB1.2.1 0x82A20538 PC1.2 0x00A23950 PC1.1 0x009F8F40 PC1.0 0x009E78C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A1FC XB1.2.1 ? PC1.2 0x00B3A1FC PC1.1 0x00AF9D74 PC1.0 0x00AE0C5C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescHandToHand("sSkillDescHandToHand", "Hand To Hand Description");
// INIT PC1.2.1 0x009F9DA0 XB1.2.1 0x82A05C88 PC1.2 0x009F9AC0 PC1.1 0x009C6440 PC1.0 0x009B79D0 XB1.0 ?.
// DEST PC1.2.1 0x00A23C40 XB1.2.1 0x82A20548 PC1.2 0x00A23960 PC1.1 0x009F8F50 PC1.0 0x009E78D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A204 XB1.2.1 ? PC1.2 0x00B3A204 PC1.1 0x00AF9D14 PC1.0 0x00AE0BDC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescHeavyArmor("sSkillDescHeavyArmor", "Heavy Armor Description");
// INIT PC1.2.1 0x009F9DC0 XB1.2.1 0x82A05CC8 PC1.2 0x009F9AE0 PC1.1 0x009C6460 PC1.0 0x009B79F0 XB1.0 ?.
// DEST PC1.2.1 0x00A23C50 XB1.2.1 0x82A20558 PC1.2 0x00A23970 PC1.1 0x009F8F60 PC1.0 0x009E78E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A20C XB1.2.1 ? PC1.2 0x00B3A20C PC1.1 0x00AF9F88 PC1.0 0x00AE0BE4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescAlchemy("sSkillDescAlchemy", "Alchemy Description");
// INIT PC1.2.1 0x009F9DE0 XB1.2.1 0x82A05D08 PC1.2 0x009F9B00 PC1.1 0x009C6480 PC1.0 0x009B7A10 XB1.0 ?.
// DEST PC1.2.1 0x00A23C60 XB1.2.1 0x82A20568 PC1.2 0x00A23980 PC1.1 0x009F8F70 PC1.0 0x009E78F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A214 XB1.2.1 ? PC1.2 0x00B3A214 PC1.1 0x00AF9C40 PC1.0 0x00AE0DF4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescAlteration("sSkillDescAlteration", "Alteration Description");
// INIT PC1.2.1 0x009F9E00 XB1.2.1 0x82A05D48 PC1.2 0x009F9B20 PC1.1 0x009C64A0 PC1.0 0x009B7A30 XB1.0 ?.
// DEST PC1.2.1 0x00A23C70 XB1.2.1 0x82A20578 PC1.2 0x00A23990 PC1.1 0x009F8F80 PC1.0 0x009E7900 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A21C XB1.2.1 ? PC1.2 0x00B3A21C PC1.1 0x00AF9E78 PC1.0 0x00AE0C24 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescConjuration("sSkillDescConjuration", "Conjuration Description");
// INIT PC1.2.1 0x009F9E20 XB1.2.1 0x82A05D88 PC1.2 0x009F9B40 PC1.1 0x009C64C0 PC1.0 0x009B7A50 XB1.0 ?.
// DEST PC1.2.1 0x00A23C80 XB1.2.1 0x82A20588 PC1.2 0x00A239A0 PC1.1 0x009F8F90 PC1.0 0x009E7910 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A224 XB1.2.1 ? PC1.2 0x00B3A224 PC1.1 0x00AF9FDC PC1.0 0x00AE0D14 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescDestruction("sSkillDescDestruction", "Destruction Description");
// INIT PC1.2.1 0x009F9E40 XB1.2.1 0x82A05DC8 PC1.2 0x009F9B60 PC1.1 0x009C64E0 PC1.0 0x009B7A70 XB1.0 ?.
// DEST PC1.2.1 0x00A23C90 XB1.2.1 0x82A20598 PC1.2 0x00A239B0 PC1.1 0x009F8FA0 PC1.0 0x009E7920 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A22C XB1.2.1 ? PC1.2 0x00B3A22C PC1.1 0x00AF9C50 PC1.0 0x00AE0C4C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescIllusion("sSkillDescIllusion", "Illusion Description");
// INIT PC1.2.1 0x009F9E60 XB1.2.1 0x82A05E08 PC1.2 0x009F9B80 PC1.1 0x009C6500 PC1.0 0x009B7A90 XB1.0 ?.
// DEST PC1.2.1 0x00A23CA0 XB1.2.1 0x82A205A8 PC1.2 0x00A239C0 PC1.1 0x009F8FB0 PC1.0 0x009E7930 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A234 XB1.2.1 ? PC1.2 0x00B3A234 PC1.1 0x00AF9EC8 PC1.0 0x00AE0D9C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescMysticism("sSkillDescMysticism", "Mysticism Description");
// INIT PC1.2.1 0x009F9E80 XB1.2.1 0x82A05E48 PC1.2 0x009F9BA0 PC1.1 0x009C6520 PC1.0 0x009B7AB0 XB1.0 ?.
// DEST PC1.2.1 0x00A23CB0 XB1.2.1 0x82A205B8 PC1.2 0x00A239D0 PC1.1 0x009F8FC0 PC1.0 0x009E7940 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A23C XB1.2.1 ? PC1.2 0x00B3A23C PC1.1 0x00AF9F28 PC1.0 0x00AE0C0C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescRestoration("sSkillDescRestoration", "Restoration Description");
// INIT PC1.2.1 0x009F9EA0 XB1.2.1 0x82A05E88 PC1.2 0x009F9BC0 PC1.1 0x009C6540 PC1.0 0x009B7AD0 XB1.0 ?.
// DEST PC1.2.1 0x00A23CC0 XB1.2.1 0x82A205C8 PC1.2 0x00A239E0 PC1.1 0x009F8FD0 PC1.0 0x009E7950 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A244 XB1.2.1 ? PC1.2 0x00B3A244 PC1.1 0x00AF9E88 PC1.0 0x00AE0D34 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescAcrobatics("sSkillDescAcrobatics", "Acrobatics Description");
// INIT PC1.2.1 0x009F9EC0 XB1.2.1 0x82A05EC8 PC1.2 0x009F9BE0 PC1.1 0x009C6560 PC1.0 0x009B7AF0 XB1.0 ?.
// DEST PC1.2.1 0x00A23CD0 XB1.2.1 0x82A205D8 PC1.2 0x00A239F0 PC1.1 0x009F8FE0 PC1.0 0x009E7960 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A24C XB1.2.1 ? PC1.2 0x00B3A24C PC1.1 0x00AF9C78 PC1.0 0x00AE0B74 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescLightArmor("sSkillDescLightArmor", "Light Armor Description");
// INIT PC1.2.1 0x009F9EE0 XB1.2.1 0x82A05F08 PC1.2 0x009F9C00 PC1.1 0x009C6580 PC1.0 0x009B7B10 XB1.0 ?.
// DEST PC1.2.1 0x00A23CE0 XB1.2.1 0x82A205E8 PC1.2 0x00A23A00 PC1.1 0x009F8FF0 PC1.0 0x009E7970 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A254 XB1.2.1 ? PC1.2 0x00B3A254 PC1.1 0x00AF9D30 PC1.0 0x00AE0D5C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescMarksman("sSkillDescMarksman", "Marksman Description");
// INIT PC1.2.1 0x009F9F00 XB1.2.1 0x82A05F48 PC1.2 0x009F9C20 PC1.1 0x009C65A0 PC1.0 0x009B7B30 XB1.0 ?.
// DEST PC1.2.1 0x00A23CF0 XB1.2.1 0x82A205F8 PC1.2 0x00A23A10 PC1.1 0x009F9000 PC1.0 0x009E7980 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A25C XB1.2.1 ? PC1.2 0x00B3A25C PC1.1 0x00AF9CF4 PC1.0 0x00AE0C04 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescMercantile("sSkillDescMercantile", "Mercantile Description");
// INIT PC1.2.1 0x009F9F20 XB1.2.1 0x82A05F88 PC1.2 0x009F9C40 PC1.1 0x009C65C0 PC1.0 0x009B7B50 XB1.0 ?.
// DEST PC1.2.1 0x00A23D00 XB1.2.1 0x82A20608 PC1.2 0x00A23A20 PC1.1 0x009F9010 PC1.0 0x009E7990 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A264 XB1.2.1 ? PC1.2 0x00B3A264 PC1.1 0x00AF9E90 PC1.0 0x00AE0CCC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescSecurity("sSkillDescSecurity", "Security Description");
// INIT PC1.2.1 0x009F9F40 XB1.2.1 0x82A05FC8 PC1.2 0x009F9C60 PC1.1 0x009C65E0 PC1.0 0x009B7B70 XB1.0 ?.
// DEST PC1.2.1 0x00A23D10 XB1.2.1 0x82A20618 PC1.2 0x00A23A30 PC1.1 0x009F9020 PC1.0 0x009E79A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A26C XB1.2.1 ? PC1.2 0x00B3A26C PC1.1 0x00AF9D9C PC1.0 0x00AE0B0C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescSneak("sSkillDescSneak", "Sneak Description");
// INIT PC1.2.1 0x009F9F60 XB1.2.1 0x82A06008 PC1.2 0x009F9C80 PC1.1 0x009C6600 PC1.0 0x009B7B90 XB1.0 ?.
// DEST PC1.2.1 0x00A23D20 XB1.2.1 0x82A20628 PC1.2 0x00A23A40 PC1.1 0x009F9030 PC1.0 0x009E79B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A274 XB1.2.1 ? PC1.2 0x00B3A274 PC1.1 0x00AF9F64 PC1.0 0x00AE0B8C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillDescSpeechcraft("sSkillDescSpeechcraft", "Speechcraft Description");
// INIT PC1.2.1 0x009F9F80 XB1.2.1 0x82A06048 PC1.2 0x009F9CA0 PC1.1 0x009C6620 PC1.0 0x009B7BB0 XB1.0 ?.
// DEST PC1.2.1 0x00A23D30 XB1.2.1 0x82A20638 PC1.2 0x00A23A50 PC1.1 0x009F9040 PC1.0 0x009E79C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A27C XB1.2.1 ? PC1.2 0x00B3A27C PC1.1 0x00AF9F90 PC1.0 0x00AE0E2C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeIconStrength("sAttributeIconStrength", "Menus\\Stats\\stat_pop_icon_strength.dds");
// INIT PC1.2.1 0x009F9FA0 XB1.2.1 0x82A06088 PC1.2 0x009F9CC0 PC1.1 0x009C6640 PC1.0 0x009B7BD0 XB1.0 ?.
// DEST PC1.2.1 0x00A23D40 XB1.2.1 0x82A20648 PC1.2 0x00A23A60 PC1.1 0x009F9050 PC1.0 0x009E79D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A284 XB1.2.1 ? PC1.2 0x00B3A284 PC1.1 0x00AF9EF0 PC1.0 0x00AE0E54 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeIconIntelligence("sAttributeIconIntelligence", "Menus\\Stats\\stat_pop_icon_intelligence.dds");
// INIT PC1.2.1 0x009F9FC0 XB1.2.1 0x82A060C8 PC1.2 0x009F9CE0 PC1.1 0x009C6660 PC1.0 0x009B7BF0 XB1.0 ?.
// DEST PC1.2.1 0x00A23D50 XB1.2.1 0x82A20658 PC1.2 0x00A23A70 PC1.1 0x009F9060 PC1.0 0x009E79E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A28C XB1.2.1 ? PC1.2 0x00B3A28C PC1.1 0x00AF9E70 PC1.0 0x00AE0CEC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeIconWillpower("sAttributeIconWillpower", "Menus\\Stats\\stat_pop_icon_willpower.dds");
// INIT PC1.2.1 0x009F9FE0 XB1.2.1 0x82A06108 PC1.2 0x009F9D00 PC1.1 0x009C6680 PC1.0 0x009B7C10 XB1.0 ?.
// DEST PC1.2.1 0x00A23D60 XB1.2.1 0x82A20668 PC1.2 0x00A23A80 PC1.1 0x009F9070 PC1.0 0x009E79F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A294 XB1.2.1 ? PC1.2 0x00B3A294 PC1.1 0x00AF9E54 PC1.0 0x00AE0D0C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeIconAgility("sAttributeIconAgility", "Menus\\Stats\\stat_pop_icon_agility.dds");
// INIT PC1.2.1 0x009FA000 XB1.2.1 0x82A06148 PC1.2 0x009F9D20 PC1.1 0x009C66A0 PC1.0 0x009B7C30 XB1.0 ?.
// DEST PC1.2.1 0x00A23D70 XB1.2.1 0x82A20678 PC1.2 0x00A23A90 PC1.1 0x009F9080 PC1.0 0x009E7A00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A29C XB1.2.1 ? PC1.2 0x00B3A29C PC1.1 0x00AF9D50 PC1.0 0x00AE0C64 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeIconSpeed("sAttributeIconSpeed", "Menus\\Stats\\stat_pop_icon_speed.dds");
// INIT PC1.2.1 0x009FA020 XB1.2.1 0x82A06188 PC1.2 0x009F9D40 PC1.1 0x009C66C0 PC1.0 0x009B7C50 XB1.0 ?.
// DEST PC1.2.1 0x00A23D80 XB1.2.1 0x82A20688 PC1.2 0x00A23AA0 PC1.1 0x009F9090 PC1.0 0x009E7A10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A2A4 XB1.2.1 ? PC1.2 0x00B3A2A4 PC1.1 0x00AF9EB0 PC1.0 0x00AE0D54 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeIconEndurance("sAttributeIconEndurance", "Menus\\Stats\\stat_pop_icon_endurance.dds");
// INIT PC1.2.1 0x009FA040 XB1.2.1 0x82A061C8 PC1.2 0x009F9D60 PC1.1 0x009C66E0 PC1.0 0x009B7C70 XB1.0 ?.
// DEST PC1.2.1 0x00A23D90 XB1.2.1 0x82A20698 PC1.2 0x00A23AB0 PC1.1 0x009F90A0 PC1.0 0x009E7A20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A2AC XB1.2.1 ? PC1.2 0x00B3A2AC PC1.1 0x00AF9CB0 PC1.0 0x00AE0BA4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeIconPersonality("sAttributeIconPersonality", "Menus\\Stats\\stat_pop_icon_personality.dds");
// INIT PC1.2.1 0x009FA060 XB1.2.1 0x82A06208 PC1.2 0x009F9D80 PC1.1 0x009C6700 PC1.0 0x009B7C90 XB1.0 ?.
// DEST PC1.2.1 0x00A23DA0 XB1.2.1 0x82A206A8 PC1.2 0x00A23AC0 PC1.1 0x009F90B0 PC1.0 0x009E7A30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A2B4 XB1.2.1 ? PC1.2 0x00B3A2B4 PC1.1 0x00AF9FE4 PC1.0 0x00AE0E0C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeIconLuck("sAttributeIconLuck", "Menus\\Stats\\stat_pop_icon_luck.dds");
// INIT PC1.2.1 0x009FA080 XB1.2.1 0x82A06248 PC1.2 0x009F9DA0 PC1.1 0x009C6720 PC1.0 0x009B7CB0 XB1.0 ?.
// DEST PC1.2.1 0x00A23DB0 XB1.2.1 0x82A206B8 PC1.2 0x00A23AD0 PC1.1 0x009F90C0 PC1.0 0x009E7A40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A2BC XB1.2.1 ? PC1.2 0x00B3A2BC PC1.1 0x00AF9DF8 PC1.0 0x00AE0CDC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeIconSmallStrength("sAttributeIconSmallStrength", "Menus\\Level_up\\attributes_icons\\attributes_icon_strength.dds");
// INIT PC1.2.1 0x009FA0A0 XB1.2.1 0x82A06288 PC1.2 0x009F9DC0 PC1.1 0x009C6740 PC1.0 0x009B7CD0 XB1.0 ?.
// DEST PC1.2.1 0x00A23DC0 XB1.2.1 0x82A206C8 PC1.2 0x00A23AE0 PC1.1 0x009F90D0 PC1.0 0x009E7A50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A2C4 XB1.2.1 ? PC1.2 0x00B3A2C4 PC1.1 0x00AF9ED0 PC1.0 0x00AE0BBC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeIconSmallIntelligence("sAttributeIconSmallIntelligence", "Menus\\Level_up\\attributes_icons\\attributes_icon_intelligence.dds");
// INIT PC1.2.1 0x009FA0C0 XB1.2.1 0x82A062C8 PC1.2 0x009F9DE0 PC1.1 0x009C6760 PC1.0 0x009B7CF0 XB1.0 ?.
// DEST PC1.2.1 0x00A23DD0 XB1.2.1 0x82A206D8 PC1.2 0x00A23AF0 PC1.1 0x009F90E0 PC1.0 0x009E7A60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A2CC XB1.2.1 ? PC1.2 0x00B3A2CC PC1.1 0x00AF9C60 PC1.0 0x00AE0E94 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeIconSmallWillpower("sAttributeIconSmallWillpower", "Menus\\Level_up\\attributes_icons\\attributes_icon_willpower.dds");
// INIT PC1.2.1 0x009FA0E0 XB1.2.1 0x82A06308 PC1.2 0x009F9E00 PC1.1 0x009C6780 PC1.0 0x009B7D10 XB1.0 ?.
// DEST PC1.2.1 0x00A23DE0 XB1.2.1 0x82A206E8 PC1.2 0x00A23B00 PC1.1 0x009F90F0 PC1.0 0x009E7A70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A2D4 XB1.2.1 ? PC1.2 0x00B3A2D4 PC1.1 0x00AF9F40 PC1.0 0x00AE0DFC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeIconSmallAgility("sAttributeIconSmallAgility", "Menus\\Level_up\\attributes_icons\\attributes_icon_agility.dds");
// INIT PC1.2.1 0x009FA100 XB1.2.1 0x82A06348 PC1.2 0x009F9E20 PC1.1 0x009C67A0 PC1.0 0x009B7D30 XB1.0 ?.
// DEST PC1.2.1 0x00A23DF0 XB1.2.1 0x82A206F8 PC1.2 0x00A23B10 PC1.1 0x009F9100 PC1.0 0x009E7A80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A2DC XB1.2.1 ? PC1.2 0x00B3A2DC PC1.1 0x00AF9F08 PC1.0 0x00AE0D6C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeIconSmallSpeed("sAttributeIconSmallSpeed", "Menus\\Level_up\\attributes_icons\\attributes_icon_speed.dds");
// INIT PC1.2.1 0x009FA120 XB1.2.1 0x82A06388 PC1.2 0x009F9E40 PC1.1 0x009C67C0 PC1.0 0x009B7D50 XB1.0 ?.
// DEST PC1.2.1 0x00A23E00 XB1.2.1 0x82A20708 PC1.2 0x00A23B20 PC1.1 0x009F9110 PC1.0 0x009E7A90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A2E4 XB1.2.1 ? PC1.2 0x00B3A2E4 PC1.1 0x00AF9FA4 PC1.0 0x00AE0E3C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeIconSmallEndurance("sAttributeIconSmallEndurance", "Menus\\Level_up\\attributes_icons\\attributes_icon_endurance.dds");
// INIT PC1.2.1 0x009FA140 XB1.2.1 0x82A063C8 PC1.2 0x009F9E60 PC1.1 0x009C67E0 PC1.0 0x009B7D70 XB1.0 ?.
// DEST PC1.2.1 0x00A23E10 XB1.2.1 0x82A20718 PC1.2 0x00A23B30 PC1.1 0x009F9120 PC1.0 0x009E7AA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A2EC XB1.2.1 ? PC1.2 0x00B3A2EC PC1.1 0x00AF9E24 PC1.0 0x00AE0CF4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeIconSmallPersonality("sAttributeIconSmallPersonality", "Menus\\Level_up\\attributes_icons\\attributes_icon_personality.dds");
// INIT PC1.2.1 0x009FA160 XB1.2.1 0x82A06408 PC1.2 0x009F9E80 PC1.1 0x009C6800 PC1.0 0x009B7D90 XB1.0 ?.
// DEST PC1.2.1 0x00A23E20 XB1.2.1 0x82A20728 PC1.2 0x00A23B40 PC1.1 0x009F9130 PC1.0 0x009E7AB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A2F4 XB1.2.1 ? PC1.2 0x00B3A2F4 PC1.1 0x00AF9CD0 PC1.0 0x00AE0C34 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAttributeIconSmallLuck("sAttributeIconSmallLuck", "Menus\\Level_up\\attributes_icons\\attributes_icon_luck.dds");
// INIT PC1.2.1 0x009FA180 XB1.2.1 0x82A06448 PC1.2 0x009F9EA0 PC1.1 0x009C6820 PC1.0 0x009B7DB0 XB1.0 ?.
// DEST PC1.2.1 0x00A23E30 XB1.2.1 0x82A20738 PC1.2 0x00A23B50 PC1.1 0x009F9140 PC1.0 0x009E7AC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A2FC XB1.2.1 ? PC1.2 0x00B3A2FC PC1.1 0x00AF9FC4 PC1.0 0x00AE0B5C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sDerivedAttributeIconHealth("sDerivedAttributeIconHealth", "Menus\\Stats\\stat_pop_icon_health.dds");
// INIT PC1.2.1 0x009FA1A0 XB1.2.1 0x82A06488 PC1.2 0x009F9EC0 PC1.1 0x009C6840 PC1.0 0x009B7DD0 XB1.0 ?.
// DEST PC1.2.1 0x00A23E40 XB1.2.1 0x82A20748 PC1.2 0x00A23B60 PC1.1 0x009F9150 PC1.0 0x009E7AD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A304 XB1.2.1 ? PC1.2 0x00B3A304 PC1.1 0x00AF9C98 PC1.0 0x00AE0B2C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sDerivedAttributeIconMagicka("sDerivedAttributeIconMagicka", "Menus\\Stats\\stat_pop_icon_magica.dds");
// INIT PC1.2.1 0x009FA1C0 XB1.2.1 0x82A064C8 PC1.2 0x009F9EE0 PC1.1 0x009C6860 PC1.0 0x009B7DF0 XB1.0 ?.
// DEST PC1.2.1 0x00A23E50 XB1.2.1 0x82A20758 PC1.2 0x00A23B70 PC1.1 0x009F9160 PC1.0 0x009E7AE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A30C XB1.2.1 ? PC1.2 0x00B3A30C PC1.1 0x00AF9D38 PC1.0 0x00AE0B64 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sDerivedAttributeIconFatigue("sDerivedAttributeIconFatigue", "Menus\\Stats\\stat_pop_icon_fatigue.dds");
// INIT PC1.2.1 0x009FA1E0 XB1.2.1 0x82A06508 PC1.2 0x009F9F00 PC1.1 0x009C6880 PC1.0 0x009B7E10 XB1.0 ?.
// DEST PC1.2.1 0x00A23E60 XB1.2.1 0x82A20768 PC1.2 0x00A23B80 PC1.1 0x009F9170 PC1.0 0x009E7AF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A314 XB1.2.1 ? PC1.2 0x00B3A314 PC1.1 0x00AF9D40 PC1.0 0x00AE0E84 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sDerivedAttributeIconEncumbrance("sDerivedAttributeIconEncumbrance", "Menus\\Stats\\stat_pop_icon_encumbrance.dds");
// INIT PC1.2.1 0x009FA200 XB1.2.1 0x82A06548 PC1.2 0x009F9F20 PC1.1 0x009C68A0 PC1.0 0x009B7E30 XB1.0 ?.
// DEST PC1.2.1 0x00A23E70 XB1.2.1 0x82A20778 PC1.2 0x00A23B90 PC1.1 0x009F9180 PC1.0 0x009E7B00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A31C XB1.2.1 ? PC1.2 0x00B3A31C PC1.1 0x00AF9C30 PC1.0 0x00AE0E1C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconArmorer("sSkillIconArmorer", "Menus\\Stats\\stat_pop_icon_armorer.dds");
// INIT PC1.2.1 0x009FA220 XB1.2.1 0x82A06588 PC1.2 0x009F9F40 PC1.1 0x009C68C0 PC1.0 0x009B7E50 XB1.0 ?.
// DEST PC1.2.1 0x00A23E80 XB1.2.1 0x82A20788 PC1.2 0x00A23BA0 PC1.1 0x009F9190 PC1.0 0x009E7B10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A324 XB1.2.1 ? PC1.2 0x00B3A324 PC1.1 0x00AF9D1C PC1.0 0x00AE0BEC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconAthletics("sSkillIconAthletics", "Menus\\Stats\\stat_pop_icon_athletics.dds");
// INIT PC1.2.1 0x009FA240 XB1.2.1 0x82A065C8 PC1.2 0x009F9F60 PC1.1 0x009C68E0 PC1.0 0x009B7E70 XB1.0 ?.
// DEST PC1.2.1 0x00A23E90 XB1.2.1 0x82A20798 PC1.2 0x00A23BB0 PC1.1 0x009F91A0 PC1.0 0x009E7B20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A32C XB1.2.1 ? PC1.2 0x00B3A32C PC1.1 0x00AF9CEC PC1.0 0x00AE0B1C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconBlade("sSkillIconBlade", "Menus\\Stats\\stat_pop_icon_blade.dds");
// INIT PC1.2.1 0x009FA260 XB1.2.1 0x82A06608 PC1.2 0x009F9F80 PC1.1 0x009C6900 PC1.0 0x009B7E90 XB1.0 ?.
// DEST PC1.2.1 0x00A23EA0 XB1.2.1 0x82A207A8 PC1.2 0x00A23BC0 PC1.1 0x009F91B0 PC1.0 0x009E7B30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A334 XB1.2.1 ? PC1.2 0x00B3A334 PC1.1 0x00AF9C70 PC1.0 0x00AE0BC4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconBlock("sSkillIconBlock", "Menus\\Stats\\stat_pop_icon_block.dds");
// INIT PC1.2.1 0x009FA280 XB1.2.1 0x82A06648 PC1.2 0x009F9FA0 PC1.1 0x009C6920 PC1.0 0x009B7EB0 XB1.0 ?.
// DEST PC1.2.1 0x00A23EB0 XB1.2.1 0x82A207B8 PC1.2 0x00A23BD0 PC1.1 0x009F91C0 PC1.0 0x009E7B40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A33C XB1.2.1 ? PC1.2 0x00B3A33C PC1.1 0x00AF9DE0 PC1.0 0x00AE0CAC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconBlunt("sSkillIconBlunt", "Menus\\Stats\\stat_pop_icon_blunt.dds");
// INIT PC1.2.1 0x009FA2A0 XB1.2.1 0x82A06688 PC1.2 0x009F9FC0 PC1.1 0x009C6940 PC1.0 0x009B7ED0 XB1.0 ?.
// DEST PC1.2.1 0x00A23EC0 XB1.2.1 0x82A207C8 PC1.2 0x00A23BE0 PC1.1 0x009F91D0 PC1.0 0x009E7B50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A344 XB1.2.1 ? PC1.2 0x00B3A344 PC1.1 0x00AF9F20 PC1.0 0x00AE0DCC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconHandToHand("sSkillIconHandToHand", "Menus\\Stats\\stat_pop_icon_hand To Hand.dds");
// INIT PC1.2.1 0x009FA2C0 XB1.2.1 0x82A066C8 PC1.2 0x009F9FE0 PC1.1 0x009C6960 PC1.0 0x009B7EF0 XB1.0 ?.
// DEST PC1.2.1 0x00A23ED0 XB1.2.1 0x82A207D8 PC1.2 0x00A23BF0 PC1.1 0x009F91E0 PC1.0 0x009E7B60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A34C XB1.2.1 ? PC1.2 0x00B3A34C PC1.1 0x00AF9E80 PC1.0 0x00AE0D2C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconHeavyArmor("sSkillIconHeavyArmor", "Menus\\Stats\\stat_pop_icon_heavy Armor.dds");
// INIT PC1.2.1 0x009FA2E0 XB1.2.1 0x82A06708 PC1.2 0x009FA000 PC1.1 0x009C6980 PC1.0 0x009B7F10 XB1.0 ?.
// DEST PC1.2.1 0x00A23EE0 XB1.2.1 0x82A207E8 PC1.2 0x00A23C00 PC1.1 0x009F91F0 PC1.0 0x009E7B70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A354 XB1.2.1 ? PC1.2 0x00B3A354 PC1.1 0x00AF9EA8 PC1.0 0x00AE0B9C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconAlchemy("sSkillIconAlchemy", "Menus\\Stats\\stat_pop_icon_alchemy.dds");
// INIT PC1.2.1 0x009FA300 XB1.2.1 0x82A06748 PC1.2 0x009FA020 PC1.1 0x009C69A0 PC1.0 0x009B7F30 XB1.0 ?.
// DEST PC1.2.1 0x00A23EF0 XB1.2.1 0x82A207F8 PC1.2 0x00A23C10 PC1.1 0x009F9200 PC1.0 0x009E7B80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A35C XB1.2.1 ? PC1.2 0x00B3A35C PC1.1 0x00AF9C68 PC1.0 0x00AE0E74 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconAlteration("sSkillIconAlteration", "Menus\\Stats\\stat_pop_icon_alteration.dds");
// INIT PC1.2.1 0x009FA320 XB1.2.1 0x82A06788 PC1.2 0x009FA040 PC1.1 0x009C69C0 PC1.0 0x009B7F50 XB1.0 ?.
// DEST PC1.2.1 0x00A23F00 XB1.2.1 0x82A20808 PC1.2 0x00A23C20 PC1.1 0x009F9210 PC1.0 0x009E7B90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A364 XB1.2.1 ? PC1.2 0x00B3A364 PC1.1 0x00AF9D5C PC1.0 0x00AE0E6C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconConjuration("sSkillIconConjuration", "Menus\\Stats\\stat_pop_icon_conjuration.dds");
// INIT PC1.2.1 0x009FA340 XB1.2.1 0x82A067C8 PC1.2 0x009FA060 PC1.1 0x009C69E0 PC1.0 0x009B7F70 XB1.0 ?.
// DEST PC1.2.1 0x00A23F10 XB1.2.1 0x82A20818 PC1.2 0x00A23C30 PC1.1 0x009F9220 PC1.0 0x009E7BA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A36C XB1.2.1 ? PC1.2 0x00B3A36C PC1.1 0x00AF9EE8 PC1.0 0x00AE0C54 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconDestruction("sSkillIconDestruction", "Menus\\Stats\\stat_pop_icon_destruction.dds");
// INIT PC1.2.1 0x009FA360 XB1.2.1 0x82A06808 PC1.2 0x009FA080 PC1.1 0x009C6A00 PC1.0 0x009B7F90 XB1.0 ?.
// DEST PC1.2.1 0x00A23F20 XB1.2.1 0x82A20828 PC1.2 0x00A23C40 PC1.1 0x009F9230 PC1.0 0x009E7BB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A374 XB1.2.1 ? PC1.2 0x00B3A374 PC1.1 0x00AF9D0C PC1.0 0x00AE0D94 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconIllusion("sSkillIconIllusion", "Menus\\Stats\\stat_pop_icon_illusion.dds");
// INIT PC1.2.1 0x009FA380 XB1.2.1 0x82A06848 PC1.2 0x009FA0A0 PC1.1 0x009C6A20 PC1.0 0x009B7FB0 XB1.0 ?.
// DEST PC1.2.1 0x00A23F30 XB1.2.1 0x82A20838 PC1.2 0x00A23C50 PC1.1 0x009F9240 PC1.0 0x009E7BC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A37C XB1.2.1 ? PC1.2 0x00B3A37C PC1.1 0x00AF9C48 PC1.0 0x00AE0B34 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconMysticism("sSkillIconMysticism", "Menus\\Stats\\stat_pop_icon_mysticism.dds");
// INIT PC1.2.1 0x009FA3A0 XB1.2.1 0x82A06888 PC1.2 0x009FA0C0 PC1.1 0x009C6A40 PC1.0 0x009B7FD0 XB1.0 ?.
// DEST PC1.2.1 0x00A23F40 XB1.2.1 0x82A20848 PC1.2 0x00A23C60 PC1.1 0x009F9250 PC1.0 0x009E7BD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A384 XB1.2.1 ? PC1.2 0x00B3A384 PC1.1 0x00AF9DD0 PC1.0 0x00AE0C9C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconRestoration("sSkillIconRestoration", "Menus\\Stats\\stat_pop_icon_restoration.dds");
// INIT PC1.2.1 0x009FA3C0 XB1.2.1 0x82A068C8 PC1.2 0x009FA0E0 PC1.1 0x009C6A60 PC1.0 0x009B7FF0 XB1.0 ?.
// DEST PC1.2.1 0x00A23F50 XB1.2.1 0x82A20858 PC1.2 0x00A23C70 PC1.1 0x009F9260 PC1.0 0x009E7BE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A38C XB1.2.1 ? PC1.2 0x00B3A38C PC1.1 0x00AF9EE0 PC1.0 0x00AE0C6C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconAcrobatics("sSkillIconAcrobatics", "Menus\\Stats\\stat_pop_icon_acrobatics.dds");
// INIT PC1.2.1 0x009FA3E0 XB1.2.1 0x82A06908 PC1.2 0x009FA100 PC1.1 0x009C6A80 PC1.0 0x009B8010 XB1.0 ?.
// DEST PC1.2.1 0x00A23F60 XB1.2.1 0x82A20868 PC1.2 0x00A23C80 PC1.1 0x009F9270 PC1.0 0x009E7BF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A394 XB1.2.1 ? PC1.2 0x00B3A394 PC1.1 0x00AF9EA0 PC1.0 0x00AE0B7C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconLightArmor("sSkillIconLightArmor", "Menus\\Stats\\stat_pop_icon_light Armor.dds");
// INIT PC1.2.1 0x009FA400 XB1.2.1 0x82A06948 PC1.2 0x009FA120 PC1.1 0x009C6AA0 PC1.0 0x009B8030 XB1.0 ?.
// DEST PC1.2.1 0x00A23F70 XB1.2.1 0x82A20878 PC1.2 0x00A23C90 PC1.1 0x009F9280 PC1.0 0x009E7C00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A39C XB1.2.1 ? PC1.2 0x00B3A39C PC1.1 0x00AF9CC8 PC1.0 0x00AE0D8C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconMarksman("sSkillIconMarksman", "Menus\\Stats\\stat_pop_icon_marksman.dds");
// INIT PC1.2.1 0x009FA420 XB1.2.1 0x82A06988 PC1.2 0x009FA140 PC1.1 0x009C6AC0 PC1.0 0x009B8050 XB1.0 ?.
// DEST PC1.2.1 0x00A23F80 XB1.2.1 0x82A20888 PC1.2 0x00A23CA0 PC1.1 0x009F9290 PC1.0 0x009E7C10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A3A4 XB1.2.1 ? PC1.2 0x00B3A3A4 PC1.1 0x00AF9FCC PC1.0 0x00AE0BF4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconMercantile("sSkillIconMercantile", "Menus\\Stats\\stat_pop_icon_mercantile.dds");
// INIT PC1.2.1 0x009FA440 XB1.2.1 0x82A069C8 PC1.2 0x009FA160 PC1.1 0x009C6AE0 PC1.0 0x009B8070 XB1.0 ?.
// DEST PC1.2.1 0x00A23F90 XB1.2.1 0x82A20898 PC1.2 0x00A23CB0 PC1.1 0x009F92A0 PC1.0 0x009E7C20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A3AC XB1.2.1 ? PC1.2 0x00B3A3AC PC1.1 0x00AF9C88 PC1.0 0x00AE0D4C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconSecurity("sSkillIconSecurity", "Menus\\Stats\\stat_pop_icon_security.dds");
// INIT PC1.2.1 0x009FA460 XB1.2.1 0x82A06A08 PC1.2 0x009FA180 PC1.1 0x009C6B00 PC1.0 0x009B8090 XB1.0 ?.
// DEST PC1.2.1 0x00A23FA0 XB1.2.1 0x82A208A8 PC1.2 0x00A23CC0 PC1.1 0x009F92B0 PC1.0 0x009E7C30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A3B4 XB1.2.1 ? PC1.2 0x00B3A3B4 PC1.1 0x00AF9DA8 PC1.0 0x00AE0C84 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconSneak("sSkillIconSneak", "Menus\\Stats\\stat_pop_icon_sneak.dds");
// INIT PC1.2.1 0x009FA480 XB1.2.1 0x82A06A48 PC1.2 0x009FA1A0 PC1.1 0x009C6B20 PC1.0 0x009B80B0 XB1.0 ?.
// DEST PC1.2.1 0x00A23FB0 XB1.2.1 0x82A208B8 PC1.2 0x00A23CD0 PC1.1 0x009F92C0 PC1.0 0x009E7C40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A3BC XB1.2.1 ? PC1.2 0x00B3A3BC PC1.1 0x00AF9F74 PC1.0 0x00AE0DAC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillIconSpeechcraft("sSkillIconSpeechcraft", "Menus\\Stats\\stat_pop_icon_speechcraft.dds");

// GLOBAL PC1.2.1 0x00B12880 XB1.2.1 ? PC1.2 0x00B12880 PC1.1 0x00AD34C8 PC1.0 0x00ABDED8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection>* ActorValue::pIconGameSettings[0x21] = { &sAttributeIconStrength, &sAttributeIconIntelligence, &sAttributeIconWillpower, &sAttributeIconAgility, &sAttributeIconSpeed, &sAttributeIconEndurance, &sAttributeIconPersonality, &sAttributeIconLuck, &sDerivedAttributeIconHealth, &sDerivedAttributeIconMagicka, &sDerivedAttributeIconFatigue, &sDerivedAttributeIconEncumbrance, &sSkillIconArmorer, &sSkillIconAthletics, &sSkillIconBlade, &sSkillIconBlock, &sSkillIconBlunt, &sSkillIconHandToHand, &sSkillIconHeavyArmor, &sSkillIconAlchemy, &sSkillIconAlteration, &sSkillIconConjuration, &sSkillIconDestruction, &sSkillIconIllusion, &sSkillIconMysticism, &sSkillIconRestoration, &sSkillIconAcrobatics, &sSkillIconLightArmor, &sSkillIconMarksman, &sSkillIconMercantile, &sSkillIconSecurity, &sSkillIconSneak, &sSkillIconSpeechcraft };

// GLOBAL PC1.2.1 0x00B127F8 XB1.2.1 ? PC1.2 0x00B127F8 PC1.1 0x00AD3440 PC1.0 0x00ABDE50 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection>* ActorValue::pDescGameSettings[0x21] = { &sAttributeDescStrength, &sAttributeDescIntelligence, &sAttributeDescWillpower, &sAttributeDescAgility, &sAttributeDescSpeed, &sAttributeDescEndurance, &sAttributeDescPersonality, &sAttributeDescLuck, &sDerivedAttributeDescHealth, &sDerivedAttributeDescMagicka, &sDerivedAttributeDescFatigue, &sDerivedAttributeDescEncumbrance, &sSkillDescArmorer, &sSkillDescAthletics, &sSkillDescBlade, &sSkillDescBlock, &sSkillDescBlunt, &sSkillDescHandToHand, &sSkillDescHeavyArmor, &sSkillDescAlchemy, &sSkillDescAlteration, &sSkillDescConjuration, &sSkillDescDestruction, &sSkillDescIllusion, &sSkillDescMysticism, &sSkillDescRestoration, &sSkillDescAcrobatics, &sSkillDescLightArmor, &sSkillDescMarksman, &sSkillDescMercantile, &sSkillDescSecurity, &sSkillDescSneak, &sSkillDescSpeechcraft };
