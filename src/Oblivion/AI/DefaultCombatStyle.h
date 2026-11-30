// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/DefaultCombatStyle.h).
#ifndef OBLIVION_DEFAULTCOMBATSTYLE_H
#define OBLIVION_DEFAULTCOMBATSTYLE_H

#include "TESShared/Settings/Setting.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESForm.h"

// The combat style used when an actor has none; every value comes from a game setting.
// Type location src: OR PDB.
// CLASS DefaultCombatStyle. Name src: EXE
class DefaultCombatStyle : public TESCombatStyle
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00625BC0 XB1.2.1 0x823BD228 PC1.2 0x00625940 PC1.1 0x006146E0 PC1.0 0x00614880 XB1.0 ?.
    virtual bool IsFlagSet(CombatStyleFlags flag);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00625CD0 XB1.2.1 0x823BD500 PC1.2 0x00625A50 PC1.1 0x006147F0 PC1.0 0x00614990 XB1.0 ?.
    virtual bool IsFlagSet(NewCombatStyleFlags flag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625990 XB1.2.1 0x823BCFF8 PC1.2 0x00625710 PC1.1 0x006144B0 PC1.0 0x00614650 XB1.0 ?.
    virtual char GetDodgeChance();                  // 37
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006259A0 XB1.2.1 0x823BD008 PC1.2 0x00625720 PC1.1 0x006144C0 PC1.0 0x00614660 XB1.0 ?.
    virtual char GetAcrobaticDodgeChance();              // 38
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006259B0 XB1.2.1 0x823BD018 PC1.2 0x00625730 PC1.1 0x006144D0 PC1.0 0x00614670 XB1.0 ?.
    virtual char GetDodgeLeftRightChance();                // 39
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006259C0 XB1.2.1 0x823BD028 PC1.2 0x00625740 PC1.1 0x006144E0 PC1.0 0x00614680 XB1.0 ?.
    virtual float GetDodgeLeftRightMinTime();              // 3A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006259D0 XB1.2.1 0x823BD038 PC1.2 0x00625750 PC1.1 0x006144F0 PC1.0 0x00614690 XB1.0 ?.
    virtual float GetDodgeLeftRightMaxTime();              // 3B
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006259E0 XB1.2.1 0x823BD048 PC1.2 0x00625760 PC1.1 0x00614500 PC1.0 0x006146A0 XB1.0 ?.
    virtual float GetDodgeForwardMinTime();              // 3C
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006259F0 XB1.2.1 0x823BD058 PC1.2 0x00625770 PC1.1 0x00614510 PC1.0 0x006146B0 XB1.0 ?.
    virtual float GetDodgeForwardMaxTime();              // 3D
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625A00 XB1.2.1 0x823BD068 PC1.2 0x00625780 PC1.1 0x00614520 PC1.0 0x006146C0 XB1.0 ?.
    virtual float GetDodgeBackwardMinTime();            // 3E
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625A10 XB1.2.1 0x823BD078 PC1.2 0x00625790 PC1.1 0x00614530 PC1.0 0x006146D0 XB1.0 ?.
    virtual float GetDodgeBackwardMaxTime();            // 3F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625A20 XB1.2.1 0x823BD088 PC1.2 0x006257A0 PC1.1 0x00614540 PC1.0 0x006146E0 XB1.0 ?.
    virtual float GetIdleMinTime();                 // 40
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625A30 XB1.2.1 0x823BD098 PC1.2 0x006257B0 PC1.1 0x00614550 PC1.0 0x006146F0 XB1.0 ?.
    virtual float GetIdleMaxTime();                 // 41
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625A40 XB1.2.1 0x823BD0A8 PC1.2 0x006257C0 PC1.1 0x00614560 PC1.0 0x00614700 XB1.0 ?.
    virtual char GetBlockChance();                  // 42
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625A50 XB1.2.1 0x823BD0B8 PC1.2 0x006257D0 PC1.1 0x00614570 PC1.0 0x00614710 XB1.0 ?.
    virtual char GetAttackChance();                 // 43
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625A60 XB1.2.1 0x823BD0C8 PC1.2 0x006257E0 PC1.1 0x00614580 PC1.0 0x00614720 XB1.0 ?.
    virtual float GetAttackDuringRecoilStaggerBonus();         // 44
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625A70 XB1.2.1 0x823BD0D8 PC1.2 0x006257F0 PC1.1 0x00614590 PC1.0 0x00614730 XB1.0 ?.
    virtual float GetAttackDuringUnconsciousBonus();       // 45
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625A80 XB1.2.1 0x823BD0E8 PC1.2 0x00625800 PC1.1 0x006145A0 PC1.0 0x00614740 XB1.0 ?.
    virtual float GetAttackHandBonus();             // 46
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625A90 XB1.2.1 0x823BD0F8 PC1.2 0x00625810 PC1.1 0x006145B0 PC1.0 0x00614750 XB1.0 ?.
    virtual char GetPowerAttackChance();            // 47
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625AA0 XB1.2.1 0x823BD108 PC1.2 0x00625820 PC1.1 0x006145C0 PC1.0 0x00614760 XB1.0 ?.
    virtual float GetPowerAttackRecoilStaggerBonus();          // 48
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625AB0 XB1.2.1 0x823BD118 PC1.2 0x00625830 PC1.1 0x006145D0 PC1.0 0x00614770 XB1.0 ?.
    virtual float GetPowerAttackUnconsciousBonus();        // 49
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625AC0 XB1.2.1 0x823BD128 PC1.2 0x00625840 PC1.1 0x006145E0 PC1.0 0x00614780 XB1.0 ?.
    virtual char GetPowerAttackNormalChance();           // 4A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625AD0 XB1.2.1 0x823BD138 PC1.2 0x00625850 PC1.1 0x006145F0 PC1.0 0x00614790 XB1.0 ?.
    virtual char GetPowerAttackForwardChance();          // 4B
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625AE0 XB1.2.1 0x823BD148 PC1.2 0x00625860 PC1.1 0x00614600 PC1.0 0x006147A0 XB1.0 ?.
    virtual char GetPowerAttackBackwardChance();             // 4C
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625AF0 XB1.2.1 0x823BD158 PC1.2 0x00625870 PC1.1 0x00614610 PC1.0 0x006147B0 XB1.0 ?.
    virtual char GetPowerAttackLeftChance();             // 4D
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625B00 XB1.2.1 0x823BD168 PC1.2 0x00625880 PC1.1 0x00614620 PC1.0 0x006147C0 XB1.0 ?.
    virtual char GetPowerAttackRightChance();            // 4E
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625B10 XB1.2.1 0x823BD178 PC1.2 0x00625890 PC1.1 0x00614630 PC1.0 0x006147D0 XB1.0 ?.
    virtual float GetHoldMinTime();                 // 4F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625B20 XB1.2.1 0x823BD188 PC1.2 0x006258A0 PC1.1 0x00614640 PC1.0 0x006147E0 XB1.0 ?.
    virtual float GetHoldMaxTime();                 // 50
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625B30 XB1.2.1 0x823BD198 PC1.2 0x006258B0 PC1.1 0x00614650 PC1.0 0x006147F0 XB1.0 ?.
    virtual float GetOptimalRangeMult();             // 51
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625B40 XB1.2.1 0x823BD1A8 PC1.2 0x006258C0 PC1.1 0x00614660 PC1.0 0x00614800 XB1.0 ?.
    virtual float GetMaximumRangeMult();                 // 52
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625B50 XB1.2.1 0x823BD1B8 PC1.2 0x006258D0 PC1.1 0x00614670 PC1.0 0x00614810 XB1.0 ?.
    virtual float GetSwitchToMeleeDistance();              // 53
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625B60 XB1.2.1 0x823BD1C8 PC1.2 0x006258E0 PC1.1 0x00614680 PC1.0 0x00614820 XB1.0 ?.
    virtual float GetSwitchToRangedDistance();             // 54
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625B70 XB1.2.1 0x823BD1D8 PC1.2 0x006258F0 PC1.1 0x00614690 PC1.0 0x00614830 XB1.0 ?.
    virtual float GetBuffStandoffDistance();             // 55
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625B80 XB1.2.1 0x823BD1E8 PC1.2 0x00625900 PC1.1 0x006146A0 PC1.0 0x00614840 XB1.0 ?.
    virtual float GetRangedStandoffDistance();           // 56
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625B90 XB1.2.1 0x823BD1F8 PC1.2 0x00625910 PC1.1 0x006146B0 PC1.0 0x00614850 XB1.0 ?.
    virtual float GetGroupStandoffDistance();            // 57
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625BA0 XB1.2.1 0x823BD208 PC1.2 0x00625920 PC1.1 0x006146C0 PC1.0 0x00614860 XB1.0 ?.
    virtual char GetRushingAttackPercentChance();             // 58
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00625BB0 XB1.2.1 0x823BD218 PC1.2 0x00625930 PC1.1 0x006146D0 PC1.0 0x00614870 XB1.0 ?.
    virtual float GetRushingAttackDistanceMult();           // 59
};

extern DefaultCombatStyle gDefaultCombatStyle;

#endif
