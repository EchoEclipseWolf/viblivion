// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/DetectLifeEffect.h).
#ifndef OBLIVION_DETECTLIFEEFFECT_H
#define OBLIVION_DETECTLIFEEFFECT_H

#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS DetectLifeEffect. Name src: EXE
class DetectLifeEffect : public ValueModifierEffect
{
    friend class HighProcess;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0067C300 PC1.0 0x0067C5C0 XB1.0 ? DetectLifeEffect::~DetectLifeEffect.
    virtual ~DetectLifeEffect() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    DetectLifeEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : ValueModifierEffect(caster, item, effectItem) {}
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00693140 XB1.2.1 0x8244C5B0 PC1.2 0x00692CE0 PC1.1 0x0067C540 PC1.0 0x0067C800 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A2D90 XB1.2.1 ? PC1.2 F0x006A2960 PC1.1 F0x0067B1C0 PC1.0 F0x0068B380 XB1.0 ?.
    virtual void Update(float afSecondsElapsed);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006931D0 XB1.2.1 0x8244C640 PC1.2 0x00692D70 PC1.1 0x0067C5C0 PC1.0 0x0067C880 XB1.0 ?.
    virtual void Start();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00693410 XB1.2.1 0x8244C920 PC1.2 0x00692FB0 PC1.1 0x0067C4F0 PC1.0 0x0067C7B0 XB1.0 ?.
    virtual void Finish();

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006930F0 XB1.2.1 0x8244C698 PC1.2 0x00692C90 PC1.1 0x0067C310 PC1.0 0x0067C5D0 XB1.0 ?.
    static void CheckPlayerRunningDetectLife();

protected:
    // Whether the player has a detect life effect running.
    // GLOBAL PC1.2.1 0x00B3C0AB XB1.2.1 0x82AF1683 PC1.2 0x00B3C0AB PC1.1 0x00AFF200 PC1.0 0x00AE58D0 XB1.0 ?. Name src: OR PDB
    static bool bPlayerDetectingLife;
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00693210 XB1.2.1 0x8244C6E8 PC1.2 0x00692DB0 PC1.1 0x0067C330 PC1.0 0x0067C5F0 XB1.0 ?.
    static bool CheckActorDetected(Actor* apTarget, bool abCurrentlyDetected);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00693450 XB1.2.1 0x8244C978 PC1.2 0x00692FF0 PC1.1 0x0067C5F0 PC1.0 0x0067C8B0 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
};

#endif
