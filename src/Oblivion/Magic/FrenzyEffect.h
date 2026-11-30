// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/FrenzyEffect.h).
#ifndef OBLIVION_FRENZYEFFECT_H
#define OBLIVION_FRENZYEFFECT_H

#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS FrenzyEffect. Name src: EXE
class FrenzyEffect : public ValueModifierEffect
{
public:
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~FrenzyEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FrenzyEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : ValueModifierEffect(caster, item, effectItem) { bStartedInCombat = 0; }
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00693BB0 XB1.2.1 0x8244D2C0 PC1.2 0x00693780 PC1.1 0x0067CD70 PC1.0 0x0067D070 XB1.0 ?.
    virtual ActiveEffect* Copy();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00693B50 XB1.2.1 0x8244D670 PC1.2 0x00693720 PC1.1 0x0067CD10 PC1.0 0x0067D010 XB1.0 ?.
    virtual void SaveGame(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00693B80 XB1.2.1 0x8244D6B0 PC1.2 0x00693750 PC1.1 0x0067CD40 PC1.0 0x0067D040 XB1.0 ?.
    virtual void LoadGame(Actor* apActor);
protected:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00693CC0 XB1.2.1 0x8244D440 PC1.2 0x00693890 PC1.1 0x0067CCC0 PC1.0 0x0067CFB0 XB1.0 ?.
    virtual void Start();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00693C40 XB1.2.1 0x8244D360 PC1.2 0x00693810 PC1.1 0x0067CC40 PC1.0 0x0067CF30 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00693D10 XB1.2.1 0x8244D4E8 PC1.2 0x006938E0 PC1.1 0x0067CDF0 PC1.0 0x0067D0F0 XB1.0 ?.
    virtual void Finish();

private:
    bool bStartedInCombat; // 3C. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A7FC0 XB1.2.1 ? PC1.2 F0x006A7B70 PC1.1 F0x0067C2C0 PC1.0 0x0067D000 XB1.0 ?.
    virtual UInt16 GetSaveSize(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x00691A50 XB1.2.1 ? PC1.2 F0x006929B0 PC1.1 F0x0068C050 PC1.0 F0x0067B230 XB1.0 ?.
    virtual bool CheckDeletedCaster(MagicCaster* apCaster);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00693DD0 XB1.2.1 0x8244D5F8 PC1.2 0x006939A0 PC1.1 0x0067CEA0 PC1.0 0x0067D1A0 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
};

#endif
