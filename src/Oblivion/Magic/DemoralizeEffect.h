// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/DemoralizeEffect.h).
#ifndef OBLIVION_DEMORALIZEEFFECT_H
#define OBLIVION_DEMORALIZEEFFECT_H

#include "Oblivion/Magic/ActiveEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS DemoralizeEffect. Name src: EXE
class DemoralizeEffect : public ActiveEffect
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00692E40 XB1.2.1 0x8244C4A0 PC1.2 0x006929E0 PC1.1 0x0067C240 PC1.0 0x0067C4E0 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~DemoralizeEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    DemoralizeEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : ActiveEffect(caster, item, effectItem) { bTurned = 0; }
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00692DB0 XB1.2.1 0x8244C0D0 PC1.2 0x00692920 PC1.1 0x0067BFF0 PC1.0 0x0067C290 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00692F00 XB1.2.1 0x8244C170 PC1.2 0x00692AA0 PC1.1 0x0067C070 PC1.0 0x0067C310 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00692FC0 XB1.2.1 0x8244C288 PC1.2 0x00692B60 PC1.1 0x0067C120 PC1.0 0x0067C3C0 XB1.0 ?.
    virtual void Start();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00693050 XB1.2.1 0x8244C380 PC1.2 0x00692BF0 PC1.1 0x0067C1B0 PC1.0 0x0067C450 XB1.0 ?.
    virtual void Finish();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A7FC0 XB1.2.1 0x8244C518 PC1.2 0x006A7B70 PC1.1 0x0067C2C0 PC1.0 F0x0067D000 XB1.0 ?.
    virtual UInt16 GetSaveSize(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A7FE0 XB1.2.1 0x82466418 PC1.2 0x006A7B90 PC1.1 0x0067C2D0 PC1.0 0x0067C560 XB1.0 ?.
    virtual void SaveGame(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00692ED0 XB1.2.1 0x82466458 PC1.2 0x00692A70 PC1.1 0x0068FA50 PC1.0 0x0067C590 XB1.0 ?.
    virtual void LoadGame(Actor* apActor);

private:
    bool bTurned; // 38. Name src: OR PDB
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x00691A50 XB1.2.1 ? PC1.2 0x006929B0 PC1.1 F0x0068C050 PC1.0 F0x0067B230 XB1.0 ?.
    virtual bool CheckDeletedCaster(MagicCaster* apCaster);
};

#endif
