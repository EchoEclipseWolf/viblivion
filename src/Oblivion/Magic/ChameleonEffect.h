// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/ChameleonEffect.h).
#ifndef OBLIVION_CHAMELEONEFFECT_H
#define OBLIVION_CHAMELEONEFFECT_H

#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS ChameleonEffect. Name src: EXE
class ChameleonEffect : public ValueModifierEffect
{
public:
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~ChameleonEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ChameleonEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : ValueModifierEffect(caster, item, effectItem) {}
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00691D10 XB1.2.1 0x8244AE98 PC1.2 0x00691880 PC1.1 0x0067B450 PC1.0 0x0067B6F0 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Shared with the other actor-only effects.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x006938F0 XB1.2.1 0x82464220 PC1.2 F0x00693180 PC1.1 0x0068B0A0 PC1.0 0x0067CD70 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2D90 XB1.2.1 0x8244B0A0 PC1.2 0x006A2960 PC1.1 0x0067B1C0 PC1.0 0x0068B380 XB1.0 ?.
    virtual void Update(float afSecondsElapsed);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006921D0 XB1.2.1 0x8244B3D0 PC1.2 0x00691D40 PC1.1 0x0067B400 PC1.0 0x0067B6A0 XB1.0 ?.
    virtual void Revert(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006920B0 XB1.2.1 0x8244B288 PC1.2 0x00691C20 PC1.1 0x0067B300 PC1.0 0x0067B5A0 XB1.0 ?.
    virtual void FinishInitLoadGame(Actor* apActor);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00691DA0 XB1.2.1 0x8244AF28 PC1.2 0x00691910 PC1.1 0x0067B0A0 PC1.0 0x0067B350 XB1.0 ?.
    virtual void Start();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00691EE0 XB1.2.1 0x8244B0A8 PC1.2 0x00691A50 PC1.1 0x0067B1D0 PC1.0 0x0067B470 XB1.0 ?.
    virtual void Finish();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00693E60 XB1.2.1 ? PC1.2 F0x0068C630 PC1.1 F0x0068ED70 PC1.0 F0x0067B340 XB1.0 ?.
    virtual void CopyData(ActiveEffect* apDestination);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00692040 XB1.2.1 0x8244B218 PC1.2 0x00691BB0 PC1.1 0x0067B4D0 PC1.0 0x0067B770 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
};

#endif
