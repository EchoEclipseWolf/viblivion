// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/ParalysisEffect.h).
#ifndef OBLIVION_PARALYSISEFFECT_H
#define OBLIVION_PARALYSISEFFECT_H

#include "Oblivion/AI/Actor.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Types.h"

class NiNode;

// Fixes or releases every rigid body of a scene graph.

// Type location src: OR PDB.
// CLASS ParalysisEffect. Name src: EXE
class ParalysisEffect : public ValueModifierEffect
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A37B0 XB1.2.1 0x82460940 PC1.2 0x006A3350 PC1.1 0x0068B970 PC1.0 0x0068BBD0 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
protected:
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A3770 XB1.2.1 0x824608B8 PC1.2 0x006A3310 PC1.1 0x0068B890 PC1.0 0x0068BAF0 XB1.0 ?.
    virtual void Update(float afSecondsElapsed);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A3670 XB1.2.1 0x824609B0 PC1.2 0x006A3230 PC1.1 0x0068B8E0 PC1.0 0x0068BB40 XB1.0 ?.
    virtual void FinishInitLoadGame(Actor* apActor);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A3730 XB1.2.1 0x82460848 PC1.2 0x006A32D0 PC1.1 0x0068B850 PC1.0 0x0068BAB0 XB1.0 ?.
    virtual void Start();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A3660 XB1.2.1 0x82460938 PC1.2 0x006A3220 PC1.1 0x0068B8D0 PC1.0 0x0068BB30 XB1.0 ?.
    virtual void Finish();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A3820 XB1.2.1 0x824609B8 PC1.2 0x006A33C0 PC1.1 0x0068B9D0 PC1.0 0x0068BC30 XB1.0 ?.
    virtual void Revert(Actor* apActor);
public:
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~ParalysisEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ParalysisEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : ValueModifierEffect(caster, item, effectItem) {}
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A36A0 XB1.2.1 0x824607B8 PC1.2 0x006A3240 PC1.1 0x0068B8F0 PC1.0 0x0068BB50 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00693E60 XB1.2.1 ? PC1.2 F0x0068C630 PC1.1 F0x0068ED70 PC1.0 F0x0067B340 XB1.0 ?.
    virtual void CopyData(ActiveEffect* apDestination);
};

#endif
