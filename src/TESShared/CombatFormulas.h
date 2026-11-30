// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/CombatFormulas.h).
#ifndef TESSHARED_COMBATFORMULAS_H
#define TESSHARED_COMBATFORMULAS_H

#include "Types.h"
#include "OblivionVersion.h"
class TESCombatStyle;
class TESObjectWEAP;
class MagicItem;

// Type location src: OR PDB.
// CLASS CombatFormulas. Name src: OR PDB
class CombatFormulas
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00547280 XB1.2.1 0x8229C3D8 PC1.2 0x00547340 PC1.1 0x0053B470 PC1.0 0x0053BAF0 XB1.0 ?.
    static void CalcHandToHandDamage(SInt32 aiSkill, SInt32 aiLuck, SInt32 aiStrength, float afFatiguePercent, bool abOpponentKnockedOut, float& afHealthDamage, float& afFatigueDamage);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00547560 XB1.2.1 ? PC1.2 0x00547620 PC1.1 0x0053B6C0 PC1.0 0x0053BD40 XB1.0 ?.
    static float CalcFatigueAttacking(float afFatigue, bool abPowerAttack);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00546D40 XB1.2.1 0x8229B970 PC1.2 0x00546E00 PC1.1 0x0053AD10 PC1.0 0x0053B390 XB1.0 ?.
    static float ChooseBlock(TESCombatStyle* apStyle, SInt32 aiSkill, SInt32 aiLuck, bool abHasShield, bool abAttacking);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 have no adjusted-damage parameter: the score always uses the weapon's own damage.
    static float CalcWeaponScore(TESObjectWEAP* apWeapon, MagicItem* apEnchantment, float afCondition, SInt32 aiSkill, SInt32 aiLuck, SInt32 aiStrength, float afFatiguePercent);
    // Lets the 1.2-shaped callers compile against the 1.0/1.1 signature; the adjusted damage is dropped.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x0053B370 PC1.0 F0x0053B9F0 XB1.0 ?.
    static float CalcWeaponScore(TESObjectWEAP* apWeapon, MagicItem* apEnchantment, float afCondition, SInt32 aiSkill, SInt32 aiLuck, SInt32 aiStrength, float afFatiguePercent, float afAdjustedDamage)
    {
        return CalcWeaponScore(apWeapon, apEnchantment, afCondition, aiSkill, aiLuck, aiStrength, afFatiguePercent);
    }
#else
    static float CalcWeaponScore(TESObjectWEAP* apWeapon, MagicItem* apEnchantment, float afCondition, SInt32 aiSkill, SInt32 aiLuck, SInt32 aiStrength, float afFatiguePercent, float afAdjustedDamage);
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00547910 XB1.2.1 0x8229C988 PC1.2 0x005479D0 PC1.1 0x0053BA00 PC1.0 0x0053C080 XB1.0 ?.
    static float GetInitialTargetValue(float afTargetBaseHealth, float afTargetCurrentHealth, float afActorBaseHealth, float afTargetModfiedDamage, float afDistance);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00546A40 XB1.2.1 0x8229BDB0 PC1.2 0x00546B00 PC1.1 0x0053AFE0 PC1.0 0x0053B660 XB1.0 ?.
    static float ChooseDodge(TESCombatStyle* apStyle, SInt32 aiSpeed, float afFatiguePercent, bool abAttacking);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00546B20 XB1.2.1 0x8229C6E8 PC1.2 0x00546BE0 PC1.1 0x0053B800 PC1.0 0x0053BE80 XB1.0 ?.
    static float GetRandomBetween(float afMin, float afMax);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline float CalcFatigueMultForCombat(float afFatiguePercent);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00546C60 XB1.2.1 ? PC1.2 0x00546D20 PC1.1 0x0053AC60 PC1.0 0x0053B2E0 XB1.0 ?.
    static float ChooseMeleeWeapon(float afDamage, SInt32 aiUnused, bool abHand);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00546D10 XB1.2.1 ? PC1.2 0x00546DD0 PC1.1 0x0053ACE0 PC1.0 0x0053B360 XB1.0 ?.
    static float ChooseYield(float afDisposition, SInt32 aiFirst, SInt32 aiSecond);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00547070 XB1.2.1 0x8229C1C0 PC1.2 0x00547130 PC1.1 0x0053B2A0 PC1.0 0x0053B920 XB1.0 ?.
    static float CalcWeaponDamage(SInt32 skill, SInt32 luck, SInt32 health, float fatigue, SInt32 damage, float afWeaponCondition, float afDamageMultiplier, bool abIgnoreFatigue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00546CA0 XB1.2.1 ? PC1.2 F0x00546D60 PC1.1 F0x0053AC80 PC1.0 F0x0053B300 XB1.0 ?.
    static float ChooseMeleeMagic(float afSpellCost);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00546CA0 XB1.2.1 ? PC1.2 F0x00546D60 PC1.1 F0x0053AC80 PC1.0 F0x0053B300 XB1.0 ?.
    static float ChooseRangedMagic(float afSpellCost);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00547370 XB1.2.1 ? PC1.2 0x00547430 PC1.1 0x0053B540 PC1.0 0x0053BBC0 XB1.0 ?.
    static float CalcArmorRating(UInt16 rating, float skill, float luck, float afCondition);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00547240 XB1.2.1 ? PC1.2 0x00547300 PC1.1 0x0053B450 PC1.0 0x0053BAD0 XB1.0 ?.
    static float CalcDamageToWeapon(float afWeaponDamage);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00547260 XB1.2.1 ? PC1.2 0x00547320 PC1.1 0x0053B460 PC1.0 0x0053BAE0 XB1.0 ?.
    static float CalcDamageToArmor(float afHealthDamage, float afArmorRatingPercent);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00547540 XB1.2.1 ? PC1.2 0x00547600 PC1.1 0x0053B6B0 PC1.0 0x0053BD30 XB1.0 ?.
    static float CalcWeaponReach(float afReachMultiplier);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00546B00 XB1.2.1 ? PC1.2 0x00546BC0 PC1.1 0x0053B430 PC1.0 0x0053BAB0 XB1.0 ?.
    static float CalcCreatureDamage(float afFatiguePercent, SInt32 aiBaseDamage);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00547770 XB1.2.1 0x8229C800 PC1.2 0x00547830 PC1.1 0x0053B8D0 PC1.0 0x0053BF50 XB1.0 ?.
    static float GetDeathForce(float afDamage);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00547590 XB1.2.1 ? PC1.2 0x00547650 PC1.1 0x0053B6E0 PC1.0 0x0053BD60 XB1.0 ?.
    static float CalcFatigueBlocking(SInt32 aiBlockSkill, float afFullDamage, float afPercentBlocked);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00547690 XB1.2.1 ? PC1.2 0x00547750 PC1.1 0x0053B7B0 PC1.0 0x0053BE30 XB1.0 ?.
    static float GetKnockbackSpeed(SInt32 aiAgility, SInt32 aiLuck, float afFatiguePercent, SInt32 aiDamage);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00547700 XB1.2.1 0x8229C780 PC1.2 0x005477C0 PC1.1 0x0053B880 PC1.0 0x0053BF00 XB1.0 ?.
    static float GetArrowGravity(float afArrowPower, float afMarksmanSkill, SInt32 aiLuck);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005474A0 XB1.2.1 0x8229C4F0 PC1.2 0x00547560 PC1.1 0x0053B620 PC1.0 0x0053BCA0 XB1.0 ?.
    static float CalcBlock(SInt32 block, SInt32 agility, float fatigue, bool weaponBlock, bool handToHand);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005475D0 XB1.2.1 0x8229C5E0 PC1.2 0x00547690 PC1.1 0x0053B710 PC1.0 0x0053BD90 XB1.0 ?.
    static bool CheckKnockdown(SInt32 av3, SInt32 agility, float fatigue, SInt32 damage);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00546CC0 XB1.2.1 ? PC1.2 0x00546D80 PC1.1 0x0053AC90 PC1.0 0x0053B310 XB1.0 ?.
    static float ChooseFlee(float afValue, float afMax, SInt32 aiConfidence);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00546800 XB1.2.1 0x8229BA50 PC1.2 0x005468C0 PC1.1 0x0053ADC0 PC1.0 0x0053B440 XB1.0 ?.
    static float ChooseAttack(TESCombatStyle* apStyle, SInt32 aiSkill, SInt32 aiLuck, bool abAttacking, bool abHand, bool abRecoil, bool abUnconscious, bool abBlocking);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00546930 XB1.2.1 0x8229BC40 PC1.2 0x005469F0 PC1.1 0x0053AED0 PC1.0 0x0053B550 XB1.0 ?.
    static bool ChoosePowerAttack(TESCombatStyle* apCombatStyle, float afFatiguePercent, bool abTargetRecoiling, bool abTargetUnconscious, bool abEncumbered);
public:
    // Picks a dodge direction: 2 back/forward pick, 1 the other, 4/8 left/right (masked by auiFlags), 0 none.
    // Name src: FNV PDB. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00546E10 XB1.2.1 0x8229BE90 PC1.2 0x00546ED0 PC1.1 0x0053B070 PC1.0 0x0053B6F0 XB1.0 ?.
    static UInt16 SelectDodgeDirection(TESCombatStyle* apCombatStyle, bool abDodgerAttacking, bool abTargetAttacking, float fTargetDistance, float fWeaponReach,
        bool abFavorLeftRight, bool abDodgerUsingRanged, UInt16 asMovementRestrictions);
};

// Names unknown.
// Name src: inferred.
// FUNCTION PC1.2.1 0x005477F0 XB1.2.1 ? PC1.2 0x005478B0 PC1.1 0x0053B940 PC1.0 0x0053BFC0 XB1.0 ?.
float GetSneakAttackMult(SInt32 aiSneakLevel, SInt32 aiWeaponType);

// Name src: inferred.
// FUNCTION PC1.2.1 0x00546BA0 XB1.2.1 ? PC1.2 0x00546C60 PC1.1 0x0053ABD0 PC1.0 0x0053B250 XB1.0 ?.
float GetPowerAttackBonus(SInt32 skill, UInt32 animGroup);

#endif
