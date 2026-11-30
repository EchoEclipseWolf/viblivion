// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/CommandHumanoidEffect.h).
#ifndef OBLIVION_COMMANDHUMANOIDEFFECT_H
#define OBLIVION_COMMANDHUMANOIDEFFECT_H

#include "Oblivion/Magic/CommandEffect.h"
#include "Types.h"

class MagicTarget;

// Whether a command effect of a magnitude can affect an actor of a level.

// Type location src: OR PDB.
// CLASS CommandHumanoidEffect. Name src: EXE
class CommandHumanoidEffect : public CommandEffect
{
public:
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~CommandHumanoidEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CommandHumanoidEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : CommandEffect(caster, item, effectItem) {}
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006927E0 XB1.2.1 0x8244BAB8 PC1.2 0x00692350 PC1.1 0x0067BAE0 PC1.0 0x0067BD80 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00692870 XB1.2.1 0x8244BB48 PC1.2 0x006923E0 PC1.1 0x0067BA80 PC1.0 0x0067BD20 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006928D0 XB1.2.1 0x8244BBE8 PC1.2 0x00692440 PC1.1 0x0067BB60 PC1.0 0x0067BE00 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
};

#endif
