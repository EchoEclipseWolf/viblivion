// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/DisintegrateWeaponEffect.h).
#ifndef OBLIVION_DISINTEGRATEWEAPONEFFECT_H
#define OBLIVION_DISINTEGRATEWEAPONEFFECT_H

#include "Oblivion/Magic/ActiveEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS DisintegrateWeaponEffect. Name src: EXE
class DisintegrateWeaponEffect : public ActiveEffect
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00693880 XB1.2.1 0x8244D028 PC1.2 0x00693450 PC1.1 0x0067CA50 PC1.0 0x0067CD10 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~DisintegrateWeaponEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    DisintegrateWeaponEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : ActiveEffect(caster, item, effectItem) {}
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006937F0 XB1.2.1 0x8244CE70 PC1.2 0x006933C0 PC1.1 0x0067C960 PC1.0 0x0067CC20 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00693920 XB1.2.1 0x8244CF58 PC1.2 0x006934C0 PC1.1 0x0067C9E0 PC1.0 0x0067CCA0 XB1.0 ?.
    virtual void Start();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006938F0 XB1.2.1 ? PC1.2 F0x00693180 PC1.1 F0x0068B0A0 PC1.0 F0x0067CD70 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
};

#endif
