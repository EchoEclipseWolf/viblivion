// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/SummonCreatureEffect.h).
#ifndef OBLIVION_SUMMONCREATUREEFFECT_H
#define OBLIVION_SUMMONCREATUREEFFECT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/Magic/AssociatedItemEffect.h"
#include "Types.h"

class Actor;
class TESObjectREFR;

// Type location src: OR PDB.
// CLASS SummonCreatureEffect. Name src: EXE
class SummonCreatureEffect : public AssociatedItemEffect
{
    friend class Actor;
public:
    // FUNCTION PC1.2.1 0x006A5240 XB1.2.1 ? PC1.2 0x006A4DF0 PC1.1 0x0068D080 PC1.0 0x0068D2E0 XB1.0 ?.
    virtual ~SummonCreatureEffect();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A54F0 XB1.2.1 0x82462C90 PC1.2 0x006A50A0 PC1.1 0x0068D3A0 PC1.0 0x0068D600 XB1.0 ?.
    virtual UInt16 GetSaveSize(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00691A50 XB1.2.1 0x824616D0 PC1.2 F0x006929B0 PC1.1 F0x0068C050 PC1.0 F0x0067B230 XB1.0 ?.
    virtual bool CheckDeletedCaster(MagicCaster* apCaster);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A5180 XB1.2.1 0x824644C0 PC1.2 0x006A4D30 PC1.1 0x0068D2E0 PC1.0 0x0068D540 XB1.0 ?.
    virtual void InitLoadGame(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A5460 XB1.2.1 0x824642B8 PC1.2 0x006A5010 PC1.1 0x0068D1C0 PC1.0 0x0068D420 XB1.0 ?.
    virtual void SaveGame(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A50F0 XB1.2.1 0x82464378 PC1.2 0x006A4CA0 PC1.1 0x0068D250 PC1.0 0x0068D4B0 XB1.0 ?.
    virtual void LoadGame(Actor* apActor);
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A51D0 XB1.2.1 0x82462BF0 PC1.2 0x006A4D80 PC1.1 0x0068D330 PC1.0 0x0068D590 XB1.0 ?.
    SummonCreatureEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A52B0 XB1.2.1 0x82462D18 PC1.2 0x006A4E60 PC1.1 0x0068D3C0 PC1.0 0x0068D620 XB1.0 ?.
    virtual ActiveEffect* Copy();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A5E50 XB1.2.1 0x824632C8 PC1.2 0x006A5A00 PC1.1 0x0068DC40 PC1.0 0x0068DEA0 XB1.0 ?.
    virtual void Update(float afSecondsElapsed);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A5390 XB1.2.1 0x82463058 PC1.2 0x006A4F40 PC1.1 0x0068D0E0 PC1.0 0x0068D340 XB1.0 ?.
    virtual void Finish();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A65B0 XB1.2.1 0x82462E28 PC1.2 0x006A6160 PC1.1 0x0068E3A0 PC1.0 0x0068E600 XB1.0 ?.
    virtual void Start();
    // Finds where to place the summoned creature.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A64D0 XB1.2.1 0x824633D8 PC1.2 0x006A6080 PC1.1 0x0068E2D0 PC1.0 0x0068E530 XB1.0 ?.
    bool GetBestSummonLocation(Actor* apOwnerActor, Actor* apSummonedActor, NiPoint3* returnLocation);
    // Tests whether the summoned actor fits at a point.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A5C60 XB1.2.1 0x82463FE8 PC1.2 0x006A5810 PC1.1 0x0068DAC0 PC1.0 0x0068DD20 XB1.0 ?.
    void DoSummon(Actor* pOwner);
    // Dispels the oldest player summon when there are too many.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A5B70 XB1.2.1 0x82464548 PC1.2 0x006A5720 PC1.1 0x0068D9E0 PC1.0 0x0068DC40 XB1.0 ?.
    void LimitPlayerSummonedCreatures();
    // Candidate summon positions around a reference.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A5510 XB1.2.1 0x824634E8 PC1.2 0x006A50C0 PC1.1 0x0068D4A0 PC1.0 0x0068D700 XB1.0 ?.
    SInt32 GeneratePointCloud(NiPoint3** returnArray, Actor* apOwnerActor, Actor* apSummonedActor);

private:
    // Fields inferred.
    Actor* pSummonedCreature;                // 3C. Name src: OR PDB
    bool bTargetSet;                    // 40. Name src: OR PDB
public:
    UInt8 pad41[3];                 // 41. Name src: inferred
private:
    float fAppearTime;                    // 44. Name src: OR PDB
    NiPoint3 AppearLocation;                 // 48. Name src: OR PDB
    NiPoint3 AppearRotation;                 // 54. Name src: OR PDB
    bool bPlacement;                    // 60. Name src: OR PDB
    bool bcached;                     // 61. Name src: OR PDB
    bool bWaitingForBestSummonLocation;                     // 62. Name src: OR PDB
public:
    UInt8 pad63;                                            // 63. Name src: inferred
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x006938F0 XB1.2.1 ? PC1.2 F0x00693180 PC1.1 F0x0068B0A0 PC1.0 F0x0067CD70 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A5A10 XB1.2.1 0x82463990 PC1.2 0x006A55C0 PC1.1 0x0068D8C0 PC1.0 0x0068DB20 XB1.0 ?.
    static float computeDesirability(Actor* summoner, const NiPoint3& aLocation);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A5EF0 XB1.2.1 0x82463B48 PC1.2 0x006A5AA0 PC1.1 0x0068DCE0 PC1.0 0x0068DF40 XB1.0 ?.
    bool CheckSummonLocation(Actor* apSummoned, NiPoint3& location);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Actor* GetSummonedCreature();
};

#endif
