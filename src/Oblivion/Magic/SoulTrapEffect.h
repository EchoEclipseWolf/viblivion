// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/SoulTrapEffect.h).
#ifndef OBLIVION_SOULTRAPEFFECT_H
#define OBLIVION_SOULTRAPEFFECT_H

#include "Oblivion/Magic/ActiveEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS SoulTrapEffect. Name src: EXE
class SoulTrapEffect : public ActiveEffect
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4D10 XB1.2.1 0x82462B80 PC1.2 0x006A48C0 PC1.1 F0x0068CD80 PC1.0 0x0068CFD0 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~SoulTrapEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SoulTrapEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : ActiveEffect(caster, item, effectItem) {}
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4BF0 XB1.2.1 0x82462520 PC1.2 0x006A4790 PC1.1 0x0068CC20 PC1.0 0x0068CE70 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4D80 XB1.2.1 0x824625B0 PC1.2 0x006A4930 PC1.1 0x0068CCA0 PC1.0 0x0068CEF0 XB1.0 ?.
    virtual void Update(float afSecondsElapsed);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A5050 XB1.2.1 0x82462660 PC1.2 0x006A4C00 PC1.1 0x0068D010 PC1.0 0x0068D270 XB1.0 ?.
    virtual void Finish();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4C80 XB1.2.1 0x82462A48 PC1.2 0x006A4830 PC1.1 0x0068CD00 PC1.0 0x0068CF50 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);

private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4DF0 XB1.2.1 0x82462730 PC1.2 0x006A49A0 PC1.1 0x0068CD80 PC1.0 0x0068D040 XB1.0 ?.
    void TrapSoul();
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x00691A50 XB1.2.1 ? PC1.2 F0x006929B0 PC1.1 F0x0068C050 PC1.0 F0x0067B230 XB1.0 ?.
    virtual bool CheckDeletedCaster(MagicCaster* apCaster);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A8A90 XB1.2.1 ? PC1.2 0x006A4820 PC1.1 F0x0068E620 PC1.0 F0x0068E880 XB1.0 ?.
    virtual void CopyData(ActiveEffect* apDestination);
};

#endif
