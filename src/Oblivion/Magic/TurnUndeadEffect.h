// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/TurnUndeadEffect.h).
#ifndef OBLIVION_TURNUNDEADEFFECT_H
#define OBLIVION_TURNUNDEADEFFECT_H

#include "Oblivion/Magic/ActiveEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS TurnUndeadEffect. Name src: EXE
class TurnUndeadEffect : public ActiveEffect
{
public:
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~TurnUndeadEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TurnUndeadEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : ActiveEffect(caster, item, effectItem) { bTurned = 0; }
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A7EA0 XB1.2.1 0x82466050 PC1.2 0x006A7A50 PC1.1 0x0068F7B0 PC1.0 0x0068FA10 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8010 XB1.2.1 0x824660F0 PC1.2 0x006A7BC0 PC1.1 0x0068F830 PC1.0 0x0068FA90 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A80D0 XB1.2.1 0x82466200 PC1.2 0x006A7C80 PC1.1 0x0068F8F0 PC1.0 0x0068FB50 XB1.0 ?.
    virtual void Start();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8130 XB1.2.1 0x824662A8 PC1.2 0x006A7CE0 PC1.1 0x0068F950 PC1.0 0x0068FBB0 XB1.0 ?.
    virtual void Finish();

private:
    bool bTurned;                     // 38. Name src: OR PDB
public:
    UInt8 pad39[3];                 // 39. Name src: inferred
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A7FC0 XB1.2.1 ? PC1.2 F0x006A7B70 PC1.1 F0x0067C2C0 PC1.0 F0x0067D000 XB1.0 ?.
    virtual UInt16 GetSaveSize(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A7FE0 XB1.2.1 ? PC1.2 F0x006A7B90 PC1.1 F0x0067C2D0 PC1.0 F0x0067C560 XB1.0 ?.
    virtual void SaveGame(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00692ED0 XB1.2.1 ? PC1.2 F0x00692A70 PC1.1 F0x0068FA50 PC1.0 F0x0067C590 XB1.0 ?.
    virtual void LoadGame(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x00691A50 XB1.2.1 ? PC1.2 F0x006929B0 PC1.1 F0x0068C050 PC1.0 F0x0067B230 XB1.0 ?.
    virtual bool CheckDeletedCaster(MagicCaster* apCaster);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A7F30 XB1.2.1 0x824663A0 PC1.2 0x006A7AE0 PC1.1 0x0068F9D0 PC1.0 0x0068FC30 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
};

#endif
