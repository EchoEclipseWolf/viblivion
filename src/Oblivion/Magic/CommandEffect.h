// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/CommandEffect.h).
#ifndef OBLIVION_COMMANDEFFECT_H
#define OBLIVION_COMMANDEFFECT_H

#include "Oblivion/Magic/ActiveEffect.h"
#include "Types.h"

class Actor;

// Type location src: OR PDB.
// CLASS CommandEffect. Name src: EXE
class CommandEffect : public ActiveEffect
{
public:
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~CommandEffect();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00692370 XB1.2.1 ? PC1.2 0x00691EE0 PC1.1 0x0067B660 PC1.0 0x0067B900 XB1.0 ?.
    CommandEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006923A0 XB1.2.1 ? PC1.2 F0x00691D90 PC1.1 0x0067B690 PC1.0 0x0067B930 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A3680 XB1.2.1 ? PC1.2 F0x00693A30 PC1.1 F0x0068B120 PC1.0 F0x0068CBF0 XB1.0 ?.
    virtual void Start();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006926F0 XB1.2.1 0x8244B660 PC1.2 0x00692260 PC1.1 0x0067B9A0 PC1.0 0x0067BC40 XB1.0 ?.
    virtual void Update(float afSecondsElapsed);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00692770 XB1.2.1 0x8244B720 PC1.2 0x006922E0 PC1.1 0x0067BA10 PC1.0 0x0067BCB0 XB1.0 ?.
    virtual void Finish();

public:
    // Makes an actor follow its commander.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00692430 XB1.2.1 0x8244B7A8 PC1.2 0x00691FA0 PC1.1 0x0067B710 PC1.0 0x0067B9B0 XB1.0 ?.
    static void InitCommandedActor(Actor* apTarget, Actor* apCaster);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006925C0 XB1.2.1 0x8244B908 PC1.2 0x00692130 PC1.1 0x0067B880 PC1.0 0x0067BB20 XB1.0 ?.
    static void UpdateCommandedActor(Actor* apTarget, Actor* apCaster);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00692660 XB1.2.1 0x8244BA18 PC1.2 0x006921D0 PC1.1 0x0067B910 PC1.0 0x0067BBB0 XB1.0 ?.
    static void CleanupCommandedActor(Actor* apTarget, Actor* apCaster, bool abClearCommander);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x00691A50 XB1.2.1 ? PC1.2 F0x006929B0 PC1.1 F0x0068C050 PC1.0 F0x0067B230 XB1.0 ?.
    virtual bool CheckDeletedCaster(MagicCaster* apCaster);
};

#endif
