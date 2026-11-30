// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/InvisibilityEffect.h).
#ifndef OBLIVION_INVISIBILITYEFFECT_H
#define OBLIVION_INVISIBILITYEFFECT_H

#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS InvisibilityEffect. Name src: EXE
class InvisibilityEffect : public ValueModifierEffect
{
public:
    // Refraction strength while invisible. Name src: OR PDB
    static const float REFRACTIONPOWER;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00693FE0 XB1.2.1 0x8244DC20 PC1.2 0x00693BC0 PC1.1 0x0067D380 PC1.0 0x0067D680 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~InvisibilityEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    InvisibilityEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : ValueModifierEffect(caster, item, effectItem) {}
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00693E70 XB1.2.1 0x8244D700 PC1.2 0x00693A50 PC1.1 0x0067D0B0 PC1.0 0x0067D3B0 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A2D90 XB1.2.1 ? PC1.2 F0x006A2960 PC1.1 F0x0067B1C0 PC1.0 F0x0068B380 XB1.0 ?.
    virtual void Update(float afSecondsElapsed);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006940C0 XB1.2.1 0x8244DD68 PC1.2 0x00693CA0 PC1.1 0x0067D060 PC1.0 0x0067D360 XB1.0 ?.
    virtual void Revert(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00694050 XB1.2.1 0x8244DC90 PC1.2 0x00693C30 PC1.1 0x0067D000 PC1.0 0x0067D300 XB1.0 ?.
    virtual void FinishInitLoadGame(Actor* apActor);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00693F00 XB1.2.1 0x8244D790 PC1.2 0x00693AE0 PC1.1 0x0067CF20 PC1.0 0x0067D220 XB1.0 ?.
    virtual void Start();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00694120 XB1.2.1 0x8244D918 PC1.2 0x00693D00 PC1.1 0x0067D130 PC1.0 0x0067D430 XB1.0 ?.
    virtual void Finish();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00693E60 XB1.2.1 ? PC1.2 F0x0068C630 PC1.1 F0x0068ED70 PC1.0 F0x0067B340 XB1.0 ?.
    virtual void CopyData(ActiveEffect* apDestination);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x006938F0 XB1.2.1 ? PC1.2 F0x00693180 PC1.1 F0x0068B0A0 PC1.0 F0x0067CD70 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
};

#endif
