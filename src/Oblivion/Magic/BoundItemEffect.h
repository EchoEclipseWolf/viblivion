// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/BoundItemEffect.h).
#ifndef OBLIVION_BOUNDITEMEFFECT_H
#define OBLIVION_BOUNDITEMEFFECT_H

#include "Oblivion/Magic/AssociatedItemEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS BoundItemEffect. Name src: EXE
class BoundItemEffect : public AssociatedItemEffect
{
protected:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00690310 XB1.2.1 0x8244A870 PC1.2 0x0068FEB0 PC1.1 0x0067A130 PC1.0 0x0067A3A0 XB1.0 ?.
    static bool FindConflictingBoundItems(class Actor* apTarget, class ItemChange* apDisplacedItem, BoundItemEffect* apSource);
public:
    // FUNCTION PC1.2.1 0x006904B0 XB1.2.1 0x82448620 PC1.2 0x00690050 PC1.1 0x006798C0 PC1.0 0x00679B30 XB1.0 ?.
    virtual ~BoundItemEffect();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006918B0 XB1.2.1 0x824485C0 PC1.2 0x00691450 PC1.1 0x0067A2B0 PC1.0 0x0067A520 XB1.0 ?.
    BoundItemEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00690730 XB1.2.1 0x82448990 PC1.2 0x006902D0 PC1.1 0x00679B20 PC1.0 0x00679D90 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006918D0 XB1.2.1 0x82448E60 PC1.2 0x00691470 PC1.1 0x0067ACC0 PC1.0 0x0067AF30 XB1.0 ?.
    virtual void Update(float afSecondsElapsed);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00690A00 XB1.2.1 0x82448CC8 PC1.2 0x006905A0 PC1.1 0x00679D60 PC1.0 0x00679FD0 XB1.0 ?.
    virtual void Start();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00691030 XB1.2.1 0x82449740 PC1.2 0x00690BD0 PC1.1 0x0067A7C0 PC1.0 0x0067AA30 XB1.0 ?.
    virtual void Finish();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068FCE0 XB1.2.1 0x82449E90 PC1.2 0x0068F880 PC1.1 0x00679210 PC1.0 0x00679480 XB1.0 ?.
    virtual UInt16 GetSaveSize(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068FDF0 XB1.2.1 0x82449FE0 PC1.2 0x0068F990 PC1.1 0x00679300 PC1.0 0x00679570 XB1.0 ?.
    virtual void SaveGame(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068FFE0 XB1.2.1 0x8244A1C0 PC1.2 0x0068FB80 PC1.1 0x006794E0 PC1.0 0x00679750 XB1.0 ?.
    virtual void LoadGame(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00691570 XB1.2.1 0x8244A480 PC1.2 0x00691110 PC1.1 0x00679E50 PC1.0 0x0067A0C0 XB1.0 ?.
    virtual void InitLoadGame(Actor* apActor);
protected:
    // Adds the bound item to the target.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00690AF0 XB1.2.1 0x82449070 PC1.2 0x00690690 PC1.1 0x0067A2D0 PC1.0 0x0067A540 XB1.0 ?.
    void DoSummon();

private:
    ItemChange* pDisplacedWeapon;           // 3C. Name src: OR PDB
    ItemChange* pDisplacedItems[16]; // 40 bound items per equip slot. Name src: OR PDB
    float fAppearTime;                    // 80. Name src: OR PDB
    bool bItemSummoned;                    // 84. Name src: OR PDB
    bool bSpellModelCached;                    // 85. Name src: OR PDB
    bool bWeaponCached;                    // 86. Name src: OR PDB
    bool bWornCached;                    // 87. Name src: OR PDB
    bool bSetupItem;                    // 88. Name src: OR PDB
public:
    UInt8 pad89[3];                 // 89. Name src: inferred
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A8AA0 XB1.2.1 ? PC1.2 F0x006935D0 PC1.1 F0x006902A0 PC1.0 F0x00679450 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
};

#endif
