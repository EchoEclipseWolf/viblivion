// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/NightEyeEffect.h).
#ifndef OBLIVION_NIGHTEYEEFFECT_H
#define OBLIVION_NIGHTEYEEFFECT_H

#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Types.h"

class Actor;
class MagicCaster;
class MagicItem;
class EffectItem;

// Type location src: OR PDB.
// CLASS NightEyeEffect. Name src: EXE
class NightEyeEffect : public ValueModifierEffect
{
public:
    // Refreshes the player's night eye screen effect and ambient light.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2EA0 XB1.2.1 0x824601C8 PC1.2 0x006A2A70 PC1.1 0x0068B0D0 PC1.0 0x0068B390 XB1.0 ?.
    static void ApplyVisualEffect();
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~NightEyeEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NightEyeEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : ValueModifierEffect(caster, item, effectItem) {}
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2DA0 XB1.2.1 0x8245FF78 PC1.2 0x006A2970 PC1.1 0x0068B140 PC1.0 0x0068B3E0 XB1.0 ?.
    virtual ActiveEffect* Copy();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2F60 XB1.2.1 0x82460130 PC1.2 0x006A2B30 PC1.1 0x0068B270 PC1.0 0x0068B510 XB1.0 ?.
    virtual void InitLoadGame(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2F80 XB1.2.1 0x82460170 PC1.2 0x006A2B50 PC1.1 0x0068B290 PC1.0 0x0068B530 XB1.0 ?.
    virtual void Revert(Actor* apActor);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2F00 XB1.2.1 0x82460008 PC1.2 0x006A2AD0 PC1.1 0x0068B1C0 PC1.0 0x0068B460 XB1.0 ?.
    virtual void Start();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2F30 XB1.2.1 0x82460068 PC1.2 0x006A2B00 PC1.1 0x0068B1F0 PC1.0 0x0068B490 XB1.0 ?.
    virtual void Finish();
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A2D90 XB1.2.1 ? PC1.2 F0x006A2960 PC1.1 F0x0067B1C0 PC1.0 F0x0068B380 XB1.0 ?.
    virtual void Update(float afSecondsElapsed);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00693E60 XB1.2.1 ? PC1.2 F0x0068C630 PC1.1 F0x0068ED70 PC1.0 F0x0067B340 XB1.0 ?.
    virtual void CopyData(ActiveEffect* apDestination);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x006938F0 XB1.2.1 ? PC1.2 F0x00693180 PC1.1 F0x0068B0A0 PC1.0 F0x0067CD70 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2E30 XB1.2.1 0x824600C0 PC1.2 0x006A2A00 PC1.1 0x0068B210 PC1.0 0x0068B4B0 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
};

#endif
