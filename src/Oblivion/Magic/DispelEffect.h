// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/DispelEffect.h).
#ifndef OBLIVION_DISPELEFFECT_H
#define OBLIVION_DISPELEFFECT_H

#include "Oblivion/Magic/ActiveEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS DispelEffect. Name src: EXE
class DispelEffect : public ActiveEffect
{
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8A90 XB1.2.1 ? PC1.2 F0x006A4820 PC1.1 F0x0068E620 PC1.0 F0x0068E880 XB1.0 ?.
    virtual void CopyData(ActiveEffect* apDestination);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8AA0 XB1.2.1 0x82464700 PC1.2 0x006935D0 PC1.1 F0x006902A0 PC1.0 0x00679450 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
public:
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~DispelEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    DispelEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : ActiveEffect(caster, item, effectItem) {}
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006939A0 XB1.2.1 0x8244D098 PC1.2 0x00693540 PC1.1 0x0067CAB0 PC1.0 0x0067CDA0 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00693AA0 XB1.2.1 0x8244D128 PC1.2 0x00693670 PC1.1 0x0067CB90 PC1.0 0x0067CE80 XB1.0 ?.
    virtual void Start();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00693A30 XB1.2.1 0x8244D250 PC1.2 0x00693600 PC1.1 0x0067CB30 PC1.0 0x0067CE20 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
};

#endif
