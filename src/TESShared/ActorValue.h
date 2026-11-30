// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/ActorValue.h).
#ifndef ACTORVALUE_H_GUARD
#define ACTORVALUE_H_GUARD

#include "Types.h"

class Setting;
template <class T> class SettingT;
class GameSettingCollection;

// Type location src: OR PDB.
// CLASS ActorValue. Name src: OR PDB
class ActorValue
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum Section
    {
        ATTRIBUTE = 0,
        DERIVED_ATTRIBUTE = 1,
        SKILL = 2,
        TRAIT = 3,
        VIRTUE = 4,
        FLOAT_VALUE = 5,
        INT_VALUE = 6,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum Index
    {
        STRENGTH = 0,
        INTELLIGENCE = 1,
        WILLPOWER = 2,
        AGILITY = 3,
        SPEED = 4,
        ENDURANCE = 5,
        PERSONALITY = 6,
        LUCK = 7,
        HEALTH = 8,
        MAGICKA = 9,
        FATIGUE = 10,
        ENCUMBRANCE = 11,
        ARMORER = 12,
        ATHLETICS = 13,
        BLADE = 14,
        BLOCK = 15,
        BLUNT = 16,
        HANDTOHAND = 17,
        HEAVYARMOR = 18,
        ALCHEMY = 19,
        ALTERATION = 20,
        CONJURATION = 21,
        DESTRUCTION = 22,
        ILLUSION = 23,
        MYSTICISM = 24,
        RESTORATION = 25,
        ACROBATICS = 26,
        LIGHTARMOR = 27,
        MARKSMAN = 28,
        MERCANTILE = 29,
        SECURITY = 30,
        SNEAK = 31,
        SPEECHCRAFT = 32,
        DESC_COUNT = 32,
        AGGRESSION = 33,
        CONFIDENCE = 34,
        ENERGY = 35,
        RESPONSIBILITY = 36,
        BOUNTY = 37,
        FAME = 38,
        INFAMY = 39,
        MAGICKA_MULTIPLIER = 40,
        NIGHT_EYE_BONUS = 41,
        ATTACK_BONUS = 42,
        DEFEND_BONUS = 43,
        CASTING_PENALTY = 44,
        BLINDNESS = 45,
        CHAMELEON = 46,
        INVISIBILITY = 47,
        PARALYSIS = 48,
        SILENCE = 49,
        CONFUSION = 50,
        DETECT_RANGE = 51,
        ABSORB_CHANCE = 52,
        REFLECT_CHANCE = 53,
        SWIM_SPEED_MULT = 54,
        WATER_BREATHING = 55,
        WATER_WALKING = 56,
        STUNTED_MAGICKA = 57,
        DETECT_LIFE_RANGE = 58,
        REFLECT_DAMAGE = 59,
        TELEKINESIS = 60,
        RESIST_FIRE = 61,
        RESIST_FROST = 62,
        RESIST_DISEASE = 63,
        RESIST_MAGIC = 64,
        RESIST_NORMAL_WEAPONS = 65,
        RESIST_PARALYSIS = 66,
        RESIST_POISON = 67,
        RESIST_SHOCK = 68,
        VAMPIRISM = 69,
        DARKNESS = 70,
        RESIST_WATER_DAMAGE = 71,
        ACTOR_VALUE_COUNT = 72,
        ATTRIBUTE_START = 0,
        ACTOR_VALUE_START = 0,
        DERIVED_ATTRIBUTE_START = 8,
        SKILL_COMBAT_START = 12,
        SKILL_MAGIC_START = 19,
        SKILL_STEALTH_START = 26,
        SKILL_START = 12,
        TRAIT_START = 33,
        VIRTUE_START = 37,
        FLOAT_START = 40,
        INT_START = 42,
        RESIST_START = 61,
        NEW_INT_AV_START = 69,
        ATTRIBUTE_END = 8,
        DERIVED_ATTRIBUTE_END = 12,
        SKILL_END = 33,
        SKILL_COMBAT_END = 19,
        SKILL_MAGIC_END = 26,
        SKILL_STEALTH_END = 33,
        TRAIT_END = 37,
        VIRTUE_END = 40,
        FLOAT_END = 42,
        RESIST_END = 69,
        INT_END = 72,
        ATTRIBUTE_COUNT = 8,
        DERIVED_ATTRIBUTE_COUNT = 4,
        SKILL_COUNT = 21,
        TRAIT_COUNT = 4,
        VIRTUE_COUNT = 3,
        FLOAT_COUNT = 2,
        INT_COUNT = 30,
        RESIST_COUNT = 8,
        GAMESETTING_COUNT = 40,
        NONGAMESETTING_COUNT = 32,
        VALUE_NONE = -1,
        SKILL_NONE = -1,
        ATTRIBUTE_NONE = -1,
        RESIST_NONE = -1,
    };
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00565BE0 XB1.2.1 ? PC1.2 0x00565B40 PC1.1 0x00559640 PC1.0 0x00559C90 XB1.0 ?.
    static ActorValue::Index ToActorValue(ActorValue::Section aiSection, char aiIndex);
    // Index of an actor value within its section (attribute, skill, ...).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00565C50 XB1.2.1 0x822BE250 PC1.2 0x00565BB0 PC1.1 0x005596B0 PC1.0 0x00559D00 XB1.0 ?.
    static char ToArrayIndex(ActorValue::Section aiSection, ActorValue::Index aiIndex);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00565CC0 XB1.2.1 ? PC1.2 0x00565C20 PC1.1 0x00559560 PC1.0 0x00559BB0 XB1.0 ?.
    static const char* GetActorValueName(ActorValue::Index aiIndex);
private:
    // GLOBAL PC1.2.1 0x00B12758 XB1.2.1 ? PC1.2 0x00B12758 PC1.1 0x00AD33A0 PC1.0 0x00ABDDB0 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection>* pNameGameSettings[0x28];
    // GLOBAL PC1.2.1 0x00B12880 XB1.2.1 ? PC1.2 0x00B12880 PC1.1 0x00AD34C8 PC1.0 0x00ABDED8 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection>* pIconGameSettings[0x21];
    // GLOBAL PC1.2.1 0x00B127F8 XB1.2.1 ? PC1.2 0x00B127F8 PC1.1 0x00AD3440 PC1.0 0x00ABDE50 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection>* pDescGameSettings[0x21];

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool IsAttribute(ActorValue::Index auiIndex) { return auiIndex >= ATTRIBUTE_START && auiIndex < ATTRIBUTE_END; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool IsDerivedAttribute(ActorValue::Index auiIndex) { return auiIndex >= DERIVED_ATTRIBUTE_START && auiIndex < DERIVED_ATTRIBUTE_END; }
    // Signed in 2006: 1.0/1.1 (VS2003) compare with jl/jge;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool IsSkill(ActorValue::Index auiIndex) { return auiIndex >= SKILL_START && auiIndex < SKILL_END; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool IsCombatSkill(ActorValue::Index auiIndex) { return auiIndex >= SKILL_COMBAT_START && auiIndex < SKILL_COMBAT_END; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool IsMagicSkill(ActorValue::Index auiIndex) { return auiIndex >= SKILL_MAGIC_START && auiIndex < SKILL_MAGIC_END; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool IsStealthSkill(ActorValue::Index auiIndex) { return auiIndex >= SKILL_STEALTH_START && auiIndex < SKILL_STEALTH_END; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool IsVirtue(ActorValue::Index auiIndex) { return auiIndex >= VIRTUE_START && auiIndex < VIRTUE_END; }
    // Small level up icon of an attribute.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00565D30 XB1.2.1 ? PC1.2 0x00565C90 PC1.1 0x005595D0 PC1.0 0x00559C20 XB1.0 ?.
    static const char* GetActorValueIconSmall(ActorValue::Index aiIndex);
    // Display name of an attribute or skill.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00565D10 XB1.2.1 ? PC1.2 0x00565C70 PC1.1 0x005595B0 PC1.0 0x00559C00 XB1.0 ?.
    static const char* GetActorValueIcon(ActorValue::Index aiIndex);
    // Description of an attribute or skill.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00565CF0 XB1.2.1 ? PC1.2 0x00565C50 PC1.1 0x00559590 PC1.0 0x00559BE0 XB1.0 ?.
    static const char* GetActorValueDesc(ActorValue::Index aiIndex);
};


#endif
