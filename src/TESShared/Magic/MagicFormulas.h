// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/MagicFormulas.h).
#ifndef TESSHARED_MAGICFORMULAS_H
#define TESSHARED_MAGICFORMULAS_H

#include "Types.h"
#include "TESShared/TESObjectDef.h"

// Type location src: OR PDB.
// CLASS MagicFormulas. Name src: OR PDB
class MagicFormulas
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005490C0 XB1.2.1 ? PC1.2 0x00549180 PC1.1 0x0053CEA0 PC1.0 0x0053D520 XB1.0 ?.
    static float CalcDiseaseTransferChance(SInt32 aiResistance);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00548CD0 XB1.2.1 0x8229D990 PC1.2 0x00548D90 PC1.1 0x0053CB10 PC1.0 0x0053D190 XB1.0 ?.
    static float CheckExplosionStrength(SInt32 aiPower, SInt32 aiRadius, float afDistance, SInt32 aiSkill, SInt32 aiLuck, float afFatigue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00548EA0 XB1.2.1 ? PC1.2 0x00548F60 PC1.1 0x0053CCA0 PC1.0 0x0053D320 XB1.0 ?.
    static float GetWortcraftEffectStrength(float value);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00548B50 XB1.2.1 0x8229D808 PC1.2 0x00548C10 PC1.1 0x0053C990 PC1.0 0x0053D010 XB1.0 ?.
    static float GetMagicEffectCost(float afBaseEffectCost, SInt32 aiArea, SInt32 aiDuration, SInt32 aiMagnitude, bool abIsRangeTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00548D60 XB1.2.1 ? PC1.2 0x00548E20 PC1.1 0x0053CB80 PC1.0 0x0053D200 XB1.0 ?.
    static float CalcMagickaReturn(SInt32 willpower, SInt32 aiStuntedMagicka, float maxMagicka);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00548DC0 XB1.2.1 ? PC1.2 0x00548E80 PC1.1 0x0053CBD0 PC1.0 0x0053D250 XB1.0 ?.
    static float GetMagicArmorModifier(SInt32 av1B, SInt32 lightCoverage, SInt32 lightSkill, SInt32 heavyCoverage, SInt32 heavySkill);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00548FD0 XB1.2.1 0x8229DB40 PC1.2 0x00549090 PC1.1 0x0053CDC0 PC1.0 0x0053D440 XB1.0 ?.
    static SInt32 GetMaxPotionCount(SInt32 aiAlchemySkill);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00549060 XB1.2.1 ? PC1.2 0x00549120 PC1.1 0x0053CE50 PC1.0 0x0053D4D0 XB1.0 ?.
    static float CalcConstantEffectMagnitude(float afEffectBaseCost, float afConstantEffectEnchantFactor, SOUL_LEVEL aeSoulLevel, SInt32 aiAmountofEnchantment);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00548EC0 XB1.2.1 ? PC1.2 0x00548F80 PC1.1 0x0053CCC0 PC1.0 0x0053D340 XB1.0 ?.
    static float CalcSunDamage(float afMagnitude, float afTimeOfDay, float afSunrise, float afSunset, bool abSunVisible, float afWeatherScale, bool abUnderWater);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00548C00 XB1.2.1 ? PC1.2 0x00548CC0 PC1.1 0x0053CA20 PC1.0 0x0053D0A0 XB1.0 ?.
    static float AdjustMagicSpellCost(float cost, SInt32 skill, SInt32 luck);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00548C50 XB1.2.1 0x8229D918 PC1.2 0x00548D10 PC1.1 0x0053CA50 PC1.0 0x0053D0D0 XB1.0 ?.
    static SkillLevel::Value GetMagicSpellLevel(float afSpellCost);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00548DA0 XB1.2.1 ? PC1.2 0x00548E60 PC1.1 0x0053CBB0 PC1.0 0x0053D230 XB1.0 ?.
    static float CalcFatigueCasting(float afSpellCost);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00548FB0 XB1.2.1 ? PC1.2 0x00549070 PC1.1 0x0053CDA0 PC1.0 0x0053D420 XB1.0 ?.
    static float CalcConstantEffectEnchantmentDrain(float afSpellCost);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00548B30 XB1.2.1 ? PC1.2 0x00548BF0 PC1.1 0x0053C970 PC1.0 0x0053CFF0 XB1.0 ?.
    static float GetMagicFatigueModifier(float afFatigue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00549020 XB1.2.1 0x8229DC00 PC1.2 0x005490E0 PC1.1 0x0053CE10 PC1.0 0x0053D490 XB1.0 ?.
    static bool CheckTargetLevelMagnitude(SInt32 aiTargetLevel, float afMagnitude);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00548AD0 XB1.2.1 ? PC1.2 0x00548B90 PC1.1 0x0053CAC0 PC1.0 0x0053D140 XB1.0 ?.
    static float GetMagicTargetResistance(SInt32 aiCasterSkill, SInt32 aiCasterLuck, SInt32 aiTargetWillpower, float afTargetMagicTypeResistance, float afTargetEffectResistance);
};

#endif
