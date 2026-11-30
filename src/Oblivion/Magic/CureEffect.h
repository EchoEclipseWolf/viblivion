// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/CureEffect.h).
#ifndef OBLIVION_CUREEFFECT_H
#define OBLIVION_CUREEFFECT_H

#include "Oblivion/Magic/ActiveEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS CureEffect. Name src: EXE
class CureEffect : public ActiveEffect
{
public:
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~CureEffect();
    // Cures by flags.
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A3680 XB1.2.1 ? PC1.2 F0x00693A30 PC1.1 F0x0068B120 PC1.0 F0x0068CBF0 XB1.0 ?.
    CureEffect(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect, MagicSystem::SpellType aeSpellType);
    // Cures by effect type.
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00692980 XB1.2.1 ? PC1.2 0x006924F0 PC1.1 0x0067BC00 PC1.0 0x0067BEA0 XB1.0 ?.
    CureEffect(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect, MagicSystem::EffectID aeEffectID);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006929C0 XB1.2.1 0x8244BC58 PC1.2 0x00692530 PC1.1 0x0067BC40 PC1.0 0x0067BEE0 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00692AA0 XB1.2.1 0x8244BD30 PC1.2 0x00692610 PC1.1 0x0067BD10 PC1.0 0x0067BFB0 XB1.0 ?.
    virtual void Start();

private:
    MagicSystem::SpellType eSpellType;                   // 38. Name src: OR PDB
    MagicSystem::EffectID eEffectID;                   // 3C. Name src: OR PDB
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x006938F0 XB1.2.1 ? PC1.2 F0x00693180 PC1.1 F0x0068B0A0 PC1.0 F0x0067CD70 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
};

#endif
