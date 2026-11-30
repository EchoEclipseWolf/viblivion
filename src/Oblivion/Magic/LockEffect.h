// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/LockEffect.h).
#ifndef OBLIVION_LOCKEFFECT_H
#define OBLIVION_LOCKEFFECT_H

#include "Oblivion/Magic/ActiveEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS LockEffect. Name src: EXE
class LockEffect : public ActiveEffect
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00694BD0 XB1.2.1 0x8244EA08 PC1.2 0x006947B0 PC1.1 0x0067DC80 PC1.0 0x0067DFA0 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~LockEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    LockEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : ActiveEffect(caster, item, effectItem) {}
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00694B40 XB1.2.1 0x8244E710 PC1.2 0x00694720 PC1.1 0x0067DAC0 PC1.0 0x0067DDE0 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A34A0 XB1.2.1 0x8244E8F8 PC1.2 F0x006A3060 PC1.1 0x0067DBE0 PC1.0 0x0067DF00 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00694C40 XB1.2.1 0x8244E7A0 PC1.2 0x00694820 PC1.1 0x0067DB40 PC1.0 0x0067DE60 XB1.0 ?.
    virtual void Start();
};

#endif
