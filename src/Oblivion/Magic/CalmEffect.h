// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/CalmEffect.h).
#ifndef OBLIVION_CALMEFFECT_H
#define OBLIVION_CALMEFFECT_H

#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS CalmEffect. Name src: EXE
class CalmEffect : public ValueModifierEffect
{
public:
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~CalmEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CalmEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : ValueModifierEffect(caster, item, effectItem) {}
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00691A80 XB1.2.1 0x8244AA48 PC1.2 0x006915F0 PC1.1 0x0067AFC0 PC1.0 0x0067B260 XB1.0 ?.
    virtual ActiveEffect* Copy();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00691CA0 XB1.2.1 0x8244AE28 PC1.2 0x00691810 PC1.1 0x0067B040 PC1.0 0x0067B2E0 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00691B10 XB1.2.1 0x8244AAD8 PC1.2 0x00691680 PC1.1 0x0067AE40 PC1.0 0x0067B0B0 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00691BD0 XB1.2.1 0x8244ACB8 PC1.2 0x00691740 PC1.1 0x0067AF00 PC1.0 0x0067B170 XB1.0 ?.
    virtual void Update(float afSecondsElapsed);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00691B90 XB1.2.1 0x8244ABC8 PC1.2 0x00691700 PC1.1 0x0067AEC0 PC1.0 0x0067B130 XB1.0 ?.
    virtual void Start();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00691C60 XB1.2.1 0x8244AD90 PC1.2 0x006917D0 PC1.1 0x0067AF80 PC1.0 0x0067B1F0 XB1.0 ?.
    virtual void Finish();
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x00691A50 XB1.2.1 ? PC1.2 F0x006929B0 PC1.1 F0x0068C050 PC1.0 0x0067B230 XB1.0 ?.
    virtual bool CheckDeletedCaster(MagicCaster* apCaster);
};

#endif
