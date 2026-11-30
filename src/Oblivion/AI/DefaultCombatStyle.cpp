// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/DefaultCombatStyle.cpp).
#include <malloc.h>
#include "Oblivion/AI/DefaultCombatStyle.h"
#include <string.h>
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESFile.h"

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004ABBA0 XB1.2.1 ? PC1.2 F0x004AB8B0 PC1.1 0x004A4B60 PC1.0 0x004A4CB0 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00625CD0 XB1.2.1 0x823BD500 PC1.2 0x00625A50 PC1.1 0x006147F0 PC1.0 0x00614990 XB1.0 ?.
bool DefaultCombatStyle::IsFlagSet(NewCombatStyleFlags aeFlag)
{
    switch (aeFlag)
    {
    case 1:
        return iAIDefaultDoNotAcquire.uValue.u ? true : false;
    default:
        return TESCombatStyle::IsFlagSet(aeFlag);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00625BC0 XB1.2.1 0x823BD228 PC1.2 0x00625940 PC1.1 0x006146E0 PC1.0 0x00614880 XB1.0 ?.
bool DefaultCombatStyle::IsFlagSet(CombatStyleFlags aeFlag)
{
    switch (aeFlag)
    {
    case FLEE_DISABLED:
        return iAIDefaultFleeDisabled.uValue.u ? true : false;
    case YIELD_ENABLED:
        return iAIDefaultYieldEnabled.uValue.u ? true : false;
    case REJECT_YIELD:
        return iAIDefaultRejectYield.uValue.u ? true : false;
    case PREFER_RANGED:
        return iAIDefaultPrefersRangedAttacks.uValue.u ? true : false;
    case MELEE_ALERT_ALLOWED:
        return iAIDefaultMeleeAlertAllowed.uValue.u ? true : false;
    case IGNORE_ALLIES_IN_AREA:
        return iAIDefaultIgnoreAlliesInArea.uValue.u ? true : false;
    default:
        return TESCombatStyle::IsFlagSet(aeFlag);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625990 XB1.2.1 0x823BCFF8 PC1.2 0x00625710 PC1.1 0x006144B0 PC1.0 0x00614650 XB1.0 ?.
char DefaultCombatStyle::GetDodgeChance()
{
    return iAIDefaultDodgeChance.uValue.i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006259A0 XB1.2.1 0x823BD008 PC1.2 0x00625720 PC1.1 0x006144C0 PC1.0 0x00614660 XB1.0 ?.
char DefaultCombatStyle::GetAcrobaticDodgeChance()
{
    return iAIDefaultAcrobaticDodgeChance.uValue.i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006259B0 XB1.2.1 0x823BD018 PC1.2 0x00625730 PC1.1 0x006144D0 PC1.0 0x00614670 XB1.0 ?.
char DefaultCombatStyle::GetDodgeLeftRightChance()
{
    return iAIDefaultDodgeLeftRightChance.uValue.i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006259C0 XB1.2.1 0x823BD028 PC1.2 0x00625740 PC1.1 0x006144E0 PC1.0 0x00614680 XB1.0 ?.
float DefaultCombatStyle::GetDodgeLeftRightMinTime()
{
    return fAIDefaultDodgeLeftRightMinTime.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006259D0 XB1.2.1 0x823BD038 PC1.2 0x00625750 PC1.1 0x006144F0 PC1.0 0x00614690 XB1.0 ?.
float DefaultCombatStyle::GetDodgeLeftRightMaxTime()
{
    return fAIDefaultDodgeLeftRightMaxTime.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006259E0 XB1.2.1 0x823BD048 PC1.2 0x00625760 PC1.1 0x00614500 PC1.0 0x006146A0 XB1.0 ?.
float DefaultCombatStyle::GetDodgeForwardMinTime()
{
    return fAIDefaultDodgeForwardMinTime.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006259F0 XB1.2.1 0x823BD058 PC1.2 0x00625770 PC1.1 0x00614510 PC1.0 0x006146B0 XB1.0 ?.
float DefaultCombatStyle::GetDodgeForwardMaxTime()
{
    return fAIDefaultDodgeForwardMaxTime.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625A00 XB1.2.1 0x823BD068 PC1.2 0x00625780 PC1.1 0x00614520 PC1.0 0x006146C0 XB1.0 ?.
float DefaultCombatStyle::GetDodgeBackwardMinTime()
{
    return fAIDefaultDodgeBackwardMinTime.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625A10 XB1.2.1 0x823BD078 PC1.2 0x00625790 PC1.1 0x00614530 PC1.0 0x006146D0 XB1.0 ?.
float DefaultCombatStyle::GetDodgeBackwardMaxTime()
{
    return fAIDefaultDodgeBackwardMaxTime.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625A20 XB1.2.1 0x823BD088 PC1.2 0x006257A0 PC1.1 0x00614540 PC1.0 0x006146E0 XB1.0 ?.
float DefaultCombatStyle::GetIdleMinTime()
{
    return fAIDefaultIdleMinTime.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625A30 XB1.2.1 0x823BD098 PC1.2 0x006257B0 PC1.1 0x00614550 PC1.0 0x006146F0 XB1.0 ?.
float DefaultCombatStyle::GetIdleMaxTime()
{
    return fAIDefaultIdleMaxTime.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625A40 XB1.2.1 0x823BD0A8 PC1.2 0x006257C0 PC1.1 0x00614560 PC1.0 0x00614700 XB1.0 ?.
char DefaultCombatStyle::GetBlockChance()
{
    return iAIDefaultBlockChance.uValue.i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625A50 XB1.2.1 0x823BD0B8 PC1.2 0x006257D0 PC1.1 0x00614570 PC1.0 0x00614710 XB1.0 ?.
char DefaultCombatStyle::GetAttackChance()
{
    return iAIDefaultAttackChance.uValue.i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625A60 XB1.2.1 0x823BD0C8 PC1.2 0x006257E0 PC1.1 0x00614580 PC1.0 0x00614720 XB1.0 ?.
float DefaultCombatStyle::GetAttackDuringRecoilStaggerBonus()
{
    return fAIDefaultAttackDuringRecoilStaggerBonus.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625A70 XB1.2.1 0x823BD0D8 PC1.2 0x006257F0 PC1.1 0x00614590 PC1.0 0x00614730 XB1.0 ?.
float DefaultCombatStyle::GetAttackDuringUnconsciousBonus()
{
    return fAIDefaultAttackDuringUnconsciousBonus.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625A80 XB1.2.1 0x823BD0E8 PC1.2 0x00625800 PC1.1 0x006145A0 PC1.0 0x00614740 XB1.0 ?.
float DefaultCombatStyle::GetAttackHandBonus()
{
    return fAIDefaultAttackHandBonus.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625A90 XB1.2.1 0x823BD0F8 PC1.2 0x00625810 PC1.1 0x006145B0 PC1.0 0x00614750 XB1.0 ?.
char DefaultCombatStyle::GetPowerAttackChance()
{
    return iAIDefaultPowerAttackChance.uValue.i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625AA0 XB1.2.1 0x823BD108 PC1.2 0x00625820 PC1.1 0x006145C0 PC1.0 0x00614760 XB1.0 ?.
float DefaultCombatStyle::GetPowerAttackRecoilStaggerBonus()
{
    return fAIDefaultPowerAttackRecoilStaggerBonus.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625AB0 XB1.2.1 0x823BD118 PC1.2 0x00625830 PC1.1 0x006145D0 PC1.0 0x00614770 XB1.0 ?.
float DefaultCombatStyle::GetPowerAttackUnconsciousBonus()
{
    return fAIDefaultPowerAttackUnconsciousBonus.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625AC0 XB1.2.1 0x823BD128 PC1.2 0x00625840 PC1.1 0x006145E0 PC1.0 0x00614780 XB1.0 ?.
char DefaultCombatStyle::GetPowerAttackNormalChance()
{
    return iAIDefaultPowerAttackNormalChance.uValue.i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625AD0 XB1.2.1 0x823BD138 PC1.2 0x00625850 PC1.1 0x006145F0 PC1.0 0x00614790 XB1.0 ?.
char DefaultCombatStyle::GetPowerAttackForwardChance()
{
    return iAIDefaultPowerAttackForwardChance.uValue.i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625AE0 XB1.2.1 0x823BD148 PC1.2 0x00625860 PC1.1 0x00614600 PC1.0 0x006147A0 XB1.0 ?.
char DefaultCombatStyle::GetPowerAttackBackwardChance()
{
    return iAIDefaultPowerAttackBackwardChance.uValue.i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625AF0 XB1.2.1 0x823BD158 PC1.2 0x00625870 PC1.1 0x00614610 PC1.0 0x006147B0 XB1.0 ?.
char DefaultCombatStyle::GetPowerAttackLeftChance()
{
    return iAIDefaultPowerAttackLeftChance.uValue.i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625B00 XB1.2.1 0x823BD168 PC1.2 0x00625880 PC1.1 0x00614620 PC1.0 0x006147C0 XB1.0 ?.
char DefaultCombatStyle::GetPowerAttackRightChance()
{
    return iAIDefaultPowerAttackRightChance.uValue.i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625B10 XB1.2.1 0x823BD178 PC1.2 0x00625890 PC1.1 0x00614630 PC1.0 0x006147D0 XB1.0 ?.
float DefaultCombatStyle::GetHoldMinTime()
{
    return fAIDefaultHoldMinTime.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625B20 XB1.2.1 0x823BD188 PC1.2 0x006258A0 PC1.1 0x00614640 PC1.0 0x006147E0 XB1.0 ?.
float DefaultCombatStyle::GetHoldMaxTime()
{
    return fAIDefaultHoldMaxTime.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625B30 XB1.2.1 0x823BD198 PC1.2 0x006258B0 PC1.1 0x00614650 PC1.0 0x006147F0 XB1.0 ?.
float DefaultCombatStyle::GetOptimalRangeMult()
{
    return fAIDefaultOptimalRangeMult.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625B40 XB1.2.1 0x823BD1A8 PC1.2 0x006258C0 PC1.1 0x00614660 PC1.0 0x00614800 XB1.0 ?.
float DefaultCombatStyle::GetMaximumRangeMult()
{
    return fAIDefaultMaximumRangeMult.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625B50 XB1.2.1 0x823BD1B8 PC1.2 0x006258D0 PC1.1 0x00614670 PC1.0 0x00614810 XB1.0 ?.
float DefaultCombatStyle::GetSwitchToMeleeDistance()
{
    return fAIDefaultSwitchToMeleeDistance.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625B60 XB1.2.1 0x823BD1C8 PC1.2 0x006258E0 PC1.1 0x00614680 PC1.0 0x00614820 XB1.0 ?.
float DefaultCombatStyle::GetSwitchToRangedDistance()
{
    return fAIDefaultSwitchToRangedDistance.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625B70 XB1.2.1 0x823BD1D8 PC1.2 0x006258F0 PC1.1 0x00614690 PC1.0 0x00614830 XB1.0 ?.
float DefaultCombatStyle::GetBuffStandoffDistance()
{
    return fAIDefaultBuffStandoffDistance.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625B80 XB1.2.1 0x823BD1E8 PC1.2 0x00625900 PC1.1 0x006146A0 PC1.0 0x00614840 XB1.0 ?.
float DefaultCombatStyle::GetRangedStandoffDistance()
{
    return fAIDefaultRangedStandoffDistance.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625B90 XB1.2.1 0x823BD1F8 PC1.2 0x00625910 PC1.1 0x006146B0 PC1.0 0x00614850 XB1.0 ?.
float DefaultCombatStyle::GetGroupStandoffDistance()
{
    return fAIDefaultGroupStandoffDistance.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625BA0 XB1.2.1 0x823BD208 PC1.2 0x00625920 PC1.1 0x006146C0 PC1.0 0x00614860 XB1.0 ?.
char DefaultCombatStyle::GetRushingAttackPercentChance()
{
    return iAIDefaultRushingAttackPercentChance.uValue.i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00625BB0 XB1.2.1 0x823BD218 PC1.2 0x00625930 PC1.1 0x006146D0 PC1.0 0x00614870 XB1.0 ?.
float DefaultCombatStyle::GetRushingAttackDistanceMult()
{
    return fAIDefaultRushingAttackDistanceMult.uValue.f;
}
