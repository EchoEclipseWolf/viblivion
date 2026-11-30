// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/GamePlayFormulas.h).
#ifndef TESSHARED_GAMEPLAYFORMULAS_H
#define TESSHARED_GAMEPLAYFORMULAS_H

#include "Types.h"
#include "TESShared/TESSkillDef.h"

// Type location src: OR PDB.
// CLASS GamePlayFormulas. Name src: OR PDB
class GamePlayFormulas
{
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005489A0 XB1.2.1 ? PC1.2 0x00548A60 PC1.1 0x0053C840 PC1.0 0x0053CEC0 XB1.0 ?.
    static float CalculateEnchantmentCost(float afCondition, float afA, float afB);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00548400 XB1.2.1 ? PC1.2 0x005484C0 PC1.1 0x0053C3E0 PC1.0 0x0053CA60 XB1.0 ?.
    static float CalculatePotionStrength(float afValue, float afOffset);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005483E0 XB1.2.1 ? PC1.2 0x005484A0 PC1.1 0x0053C3C0 PC1.0 0x0053CA40 XB1.0 ?.
    static SInt32 BuyRecharge(float afA, float afB);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005489E0 XB1.2.1 ? PC1.2 0x00548AA0 PC1.1 0x0053C880 PC1.0 0x0053CF00 XB1.0 ?.
    static float GetBarterDispostionMod(SInt32 iValue);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00547B90 XB1.2.1 ? PC1.2 0x00547C50 PC1.1 0x0053BA80 PC1.0 0x0053C100 XB1.0 ?.
    static float GetLuckModifiedSkill(SInt32 aiSkillValue, SInt32 aiLuckValue);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00547C00 XB1.2.1 0x8229CAB8 PC1.2 0x00547CC0 PC1.1 0x0053BB00 PC1.0 0x0053C180 XB1.0 ?.
    static float GetActorWalkSpeed(float afSpeed, float afEncumbrance, bool abSneaking, bool abNoWeapon, bool abIsNPC);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00547D00 XB1.2.1 ? PC1.2 0x00547DC0 PC1.1 0x0053BC10 PC1.0 0x0053C290 XB1.0 ?.
    static float GetActorRunSpeed(float afSpeed, float afEncumbrance, bool abNoWeapon, float afAthletics, bool abIsNPC, bool abIsSneaking);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00547D60 XB1.2.1 ? PC1.2 0x00547E20 PC1.1 0x0053BC50 PC1.0 0x0053C2D0 XB1.0 ?.
    static float GetActorSwimWalkSpeed(float afSpeed, float afEncumbrance, bool abNoWeapon, bool abIsNPC, float afAthletics, float afActorIntSwimSpeedMult);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00547DD0 XB1.2.1 ? PC1.2 0x00547E90 PC1.1 0x0053BCA0 PC1.0 0x0053C320 XB1.0 ?.
    static float GetActorSwimRunSpeed(float afSpeed, float afEncumbrance, bool abNoWeapon, bool abIsNPC, float afAthletics, float afActorIntSwimSpeedMult);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00547E70 XB1.2.1 ? PC1.2 0x00547F30 PC1.1 0x0053BD10 PC1.0 0x0053C390 XB1.0 ?.
    static float GetActorFlySpeed(float afSpeed, float afEncumbrance);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005482B0 XB1.2.1 ? PC1.2 0x00548370 PC1.1 0x0053C110 PC1.0 0x0053C790 XB1.0 ?.
    static SInt32 CalculateMagicka(SInt32 aiIntelligence, bool abIsPC);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00548020 XB1.2.1 ? PC1.2 0x005480E0 PC1.1 0x0053BE90 PC1.0 0x0053C510 XB1.0 ?.
    static SInt32 CalcPCBaseHealth(SInt32 aiStrength, SInt32 aiEndurance);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00547F00 XB1.2.1 ? PC1.2 0x00547FC0 PC1.1 0x0053BD80 PC1.0 0x0053C400 XB1.0 ?.
    static float CalcFatigueMult(float afFatiguePercent);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00547F80 XB1.2.1 ? PC1.2 0x00548040 PC1.1 0x0053BE00 PC1.0 0x0053C480 XB1.0 ?.
    static SInt32 CalcNPCBaseHealth(SInt32 aiSTR, SInt32 aiEND, SInt32 aiCalcLevel, bool abENDClass, SPECIALIZATION aeClassSpec);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005480A0 XB1.2.1 0x8229CCE0 PC1.2 0x00548160 PC1.1 0x0053BF00 PC1.0 0x0053C580 XB1.0 ?.
    static SInt32 GetLevelUpBonusMult(SInt32 aiLevel);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005481C0 XB1.2.1 ? PC1.2 0x00548280 PC1.1 0x0053C020 PC1.0 0x0053C6A0 XB1.0 ?.
    static float GetBuyValuePercentage(SInt32 aiSkill, SInt32 aiDisposition);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00548240 XB1.2.1 ? PC1.2 0x00548300 PC1.1 0x0053C090 PC1.0 0x0053C710 XB1.0 ?.
    static float GetSellValuePercentage(SInt32 aiSkill, SInt32 aiDisposition);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00548130 XB1.2.1 0x8229CDB0 PC1.2 0x005481F0 PC1.1 0x0053BF90 PC1.0 0x0053C610 XB1.0 ?.
    static bool GetBarterOfferChance(SInt32 aiSkill, SInt32 aiMerchantSkill, SInt32 aiDisposition, float afOffer);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005482F0 XB1.2.1 ? PC1.2 0x005483B0 PC1.1 0x0053C2E0 PC1.0 0x0053C960 XB1.0 ?.
    static SInt32 RepairItem(SInt32 aiArmorSkill, SInt32 aiStrength, float afFatigueMult);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00548330 XB1.2.1 0x8229D120 PC1.2 0x005483F0 PC1.1 0x0053C310 PC1.0 0x0053C990 XB1.0 ?.
    static bool BreakHammer(SInt32 aiArmorerSkill, SInt32 aiLuckValue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline float CalcLowLevelNPCHealthMult(SInt32 aiCalcLevel);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00547F20 XB1.2.1 ? PC1.2 0x00547FE0 PC1.1 0x0053BDA0 PC1.0 0x0053C420 XB1.0 ?.
    static float CalcFatigueReturn(SInt32 aiEndurance);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00547F60 XB1.2.1 ? PC1.2 0x00548020 PC1.1 0x0053BDE0 PC1.0 0x0053C460 XB1.0 ?.
    static float CalcFatigueJump(float afEncumbrance);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005483C0 XB1.2.1 ? PC1.2 0x00548480 PC1.1 0x0053C3A0 PC1.0 0x0053CA20 XB1.0 ?.
    static SInt32 BuyRepair(float afMaxHealth, float afCurrentHealth, float afItemValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00548960 XB1.2.1 ? PC1.2 0x00548A20 PC1.1 0x0053C810 PC1.0 0x0053CE90 XB1.0 ?.
    static float SwimBreathTime(SInt32 aiEndurance);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00548980 XB1.2.1 ? PC1.2 0x00548A40 PC1.1 0x0053C830 PC1.0 0x0053CEB0 XB1.0 ?.
    static float SwimBreathDamage(SInt32 aiMaxHealth);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005479A0 XB1.2.1 ? PC1.2 0x00547A60 PC1.1 0x0053BAD0 PC1.0 0x0053C150 XB1.0 ?.
    static float GetActorAmmoDesirability(UInt16 asAmmoDamage);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00548A10 XB1.2.1 ? PC1.2 0x00548AD0 PC1.1 0x0053C8A0 PC1.0 0x0053CF20 XB1.0 ?.
    static float CalcImpactShaderAmount(float afDistance);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00547ED0 XB1.2.1 ? PC1.2 0x00547F90 PC1.1 0x0053BD60 PC1.0 0x0053C3E0 XB1.0 ?.
    static float GetActorMaxEncumbrance(float afStrength);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005486A0 XB1.2.1 ? PC1.2 0x00548760 PC1.1 0x0053C5C0 PC1.0 0x0053CC40 XB1.0 ?.
    static void CalculatePotionDuration(float& aiDuration, float afEffectCost, float afPotionStrength, int aiEquipment, bool bhostile, float afRetortQuality, float afAlembicQuality, float afCalcinatorQuality, bool abPoison);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00547B00 XB1.2.1 0x8229CFB8 PC1.2 0x00547BC0 PC1.1 0x0053C250 PC1.0 0x0053C8D0 XB1.0 ?.
    static SInt32 CalculateBribeAmount(float afBribeScale, SInt32 aiPCLevel, SInt32 aiNPCLevel, float afBribeNPCLevelMult, SInt32 aiBribeAmountMax, float afBribeCostCurve, SInt32 aiPCSpeech, SInt32 aiNPCSpeech, float afBribeSpeechcraftMult);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00547B40 XB1.2.1 0x8229D070 PC1.2 0x00547C00 PC1.1 0x0053C290 PC1.0 0x0053C910 XB1.0 ?.
    static SInt32 CalculateBribeDisposition(SInt32 aiNPCDisposition, float afBribeCurve, SInt32 aiResponsibility, SInt32 aiPCSpeech, SInt32 aiNPCSpeech);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005479B0 XB1.2.1 ? PC1.2 0x00547A70 PC1.1 0x0053BAE0 PC1.0 0x0053C160 XB1.0 ?.
    static float GetActorClothingDesirability(UInt32 aiClothingValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00547A90 XB1.2.1 ? PC1.2 0x00547B50 PC1.1 0x0053C1F0 PC1.0 0x0053C870 XB1.0 ?.
    static SInt32 CalculateMaxAward(SInt32 aiNPCDisposition, SInt32 aiPCSpeechcraft, SInt32 aiNPCSpeechcraft, float afPersuasionMod, float afPersuasionCurve);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00548A60 XB1.2.1 ? PC1.2 0x00548B20 PC1.1 0x0053C920 PC1.0 0x0053CFA0 XB1.0 ?.
    static float GetLockPickAutoAttemptOdds(float afBase, float afDifficulty, float afOffset, SInt32 aiPlayerSecurity, SInt32 aiNumTumblers);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00548030 XB1.2.1 ? PC1.2 0x005480F0 PC1.1 0x0053BEA0 PC1.0 0x0053C520 XB1.0 ?.
    static float GetSkillAdvancementUses(SInt32 level, bool classSpecialization, bool majorSkill);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005479F0 XB1.2.1 ? PC1.2 0x00547AB0 PC1.1 0x0053C150 PC1.0 0x0053C7D0 XB1.0 ?.
    static void CalculateReactions(UInt32 speakerID, SInt32& love, SInt32& like, SInt32& dislike, SInt32& hate);
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x005479D0 XB1.2.1 ? PC1.2 0x00547A90 PC1.1 0x0053C0F0 PC1.0 0x0053C770 XB1.0 ?.
SInt32 Calc_ActorBaseFatigue(SInt32 aiStrength, SInt32 aiWillpower, SInt32 aiAgility, SInt32 aiEndurance);

#endif
