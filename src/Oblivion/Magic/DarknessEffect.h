// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/DarknessEffect.h).
#ifndef OBLIVION_DARKNESSEFFECT_H
#define OBLIVION_DARKNESSEFFECT_H

#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Types.h"

class NiNode;

// Applies a darkness amount to a node tree.

// Type location src: OR PDB.
// CLASS DarknessEffect. Name src: EXE
class DarknessEffect : public ValueModifierEffect
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00692C90 XB1.2.1 0x8244BFB0 PC1.2 0x00692800 PC1.1 0x0067BEF0 PC1.0 0x0067C190 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~DarknessEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    DarknessEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : ValueModifierEffect(caster, item, effectItem) {}
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00692AD0 XB1.2.1 0x8244BD58 PC1.2 0x00692640 PC1.1 0x0067BE70 PC1.0 0x0067C110 XB1.0 ?.
    virtual ActiveEffect* Copy();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00692D80 XB1.2.1 0x8244C0B0 PC1.2 0x006928F0 PC1.1 0x0067BFC0 PC1.0 0x0067C260 XB1.0 ?.
    virtual void Revert(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00692D00 XB1.2.1 0x8244C020 PC1.2 0x00692870 PC1.1 0x0067BF50 PC1.0 0x0067C1F0 XB1.0 ?.
    virtual void FinishInitLoadGame(Actor* apActor);
protected:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00692B60 XB1.2.1 0x8244BDE8 PC1.2 0x006926D0 PC1.1 0x0067BD40 PC1.0 0x0067BFE0 XB1.0 ?.
    virtual void Start();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00692C00 XB1.2.1 0x8244BED8 PC1.2 0x00692770 PC1.1 0x0067BDE0 PC1.0 0x0067C080 XB1.0 ?.
    virtual void Finish();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00693E60 XB1.2.1 ? PC1.2 F0x0068C630 PC1.1 F0x0068ED70 PC1.0 F0x0067B340 XB1.0 ?.
    virtual void CopyData(ActiveEffect* apDestination);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x006938F0 XB1.2.1 ? PC1.2 F0x00693180 PC1.1 F0x0068B0A0 PC1.0 F0x0067CD70 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
};

#endif
