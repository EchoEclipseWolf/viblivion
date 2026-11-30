// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/OpenEffect.h).
#ifndef OBLIVION_OPENEFFECT_H
#define OBLIVION_OPENEFFECT_H

#include "Oblivion/Magic/ActiveEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS OpenEffect. Name src: EXE
class OpenEffect : public ActiveEffect
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A3550 XB1.2.1 0x82460748 PC1.2 0x006A3110 PC1.1 F0x0067DC80 PC1.0 F0x0067DFA0 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~OpenEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    OpenEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : ActiveEffect(caster, item, effectItem) {}
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A3410 XB1.2.1 0x824605D8 PC1.2 0x006A2FD0 PC1.1 0x0068B6E0 PC1.0 0x0068B940 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A34A0 XB1.2.1 ? PC1.2 0x006A3060 PC1.1 F0x0067DBE0 PC1.0 F0x0067DF00 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A35C0 XB1.2.1 0x82460668 PC1.2 0x006A3180 PC1.1 0x0068B760 PC1.0 0x0068B9C0 XB1.0 ?.
    virtual void Start();
};

#endif
