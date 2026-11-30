// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/VampirismEffect.h).
#ifndef OBLIVION_VAMPIRISMEFFECT_H
#define OBLIVION_VAMPIRISMEFFECT_H

#include "Oblivion/Magic/ActiveEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS VampirismEffect. Name src: EXE
class VampirismEffect : public ActiveEffect
{
public:
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~VampirismEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    VampirismEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : ActiveEffect(caster, item, effectItem) {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8AD0 XB1.2.1 0x824674F8 PC1.2 0x006A8640 PC1.1 0x006903E0 PC1.0 0x006905D0 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8A00 XB1.2.1 0x82467278 PC1.2 0x006A85B0 PC1.1 0x00690220 PC1.0 0x00690450 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8B40 XB1.2.1 0x82467308 PC1.2 0x006A86B0 PC1.1 0x006902D0 PC1.0 0x006904D0 XB1.0 ?.
    virtual void Start();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8BD0 XB1.2.1 0x824673F8 PC1.2 0x006A8740 PC1.1 0x00690350 PC1.0 0x00690550 XB1.0 ?.
    virtual void Finish();
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8C70 XB1.2.1 0x82467568 PC1.2 0x006A87E0 PC1.1 0x00690440 PC1.0 0x00690630 XB1.0 ?.
    virtual void InitLoadGame(Actor* apActor);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A8A90 XB1.2.1 ? PC1.2 F0x006A4820 PC1.1 F0x0068E620 PC1.0 F0x0068E880 XB1.0 ?.
    virtual void CopyData(ActiveEffect* apDestination);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void Revert(Actor* apActor);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A8AA0 XB1.2.1 ? PC1.2 F0x006935D0 PC1.1 0x006902A0 PC1.0 F0x00679450 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
};

#endif
