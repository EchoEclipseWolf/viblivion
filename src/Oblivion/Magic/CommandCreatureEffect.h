// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/CommandCreatureEffect.h).
#ifndef OBLIVION_COMMANDCREATUREEFFECT_H
#define OBLIVION_COMMANDCREATUREEFFECT_H

#include "Oblivion/Magic/CommandEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS CommandCreatureEffect. Name src: EXE
class CommandCreatureEffect : public CommandEffect
{
public:
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~CommandCreatureEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CommandCreatureEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : CommandEffect(caster, item, effectItem) {}
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00692220 XB1.2.1 0x8244B438 PC1.2 0x00691D90 PC1.1 0x0067B580 PC1.0 0x0067B820 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006922B0 XB1.2.1 0x8244B4C8 PC1.2 0x00691E20 PC1.1 0x0067B530 PC1.0 0x0067B7D0 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00692300 XB1.2.1 0x8244B570 PC1.2 0x00691E70 PC1.1 0x0067B600 PC1.0 0x0067B8A0 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
};

#endif
