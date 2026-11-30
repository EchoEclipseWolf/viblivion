// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/ShieldEffect.h).
#ifndef OBLIVION_SHIELDEFFECT_H
#define OBLIVION_SHIELDEFFECT_H

#include "Oblivion/Magic/ValueModifierEffect.h"
#include "TESShared/Magic/EffectItem.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS ShieldEffect. Name src: EXE
class ShieldEffect : public ValueModifierEffect
{
public:
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~ShieldEffect();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4870 XB1.2.1 0x82462010 PC1.2 0x006A4410 PC1.1 0x0068C970 PC1.0 0x0068CBA0 XB1.0 ?.
    ShieldEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A48C0 XB1.2.1 0x82462088 PC1.2 0x006A4460 PC1.1 0x0068C9C0 PC1.0 0x0068CC10 XB1.0 ?.
    virtual ActiveEffect* Copy();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4970 XB1.2.1 0x82462410 PC1.2 0x006A4510 PC1.1 0x0068C8F0 PC1.0 0x0068CB20 XB1.0 ?.
    virtual UInt16 GetSaveSize(Actor* apActor);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4830 XB1.2.1 0x82462110 PC1.2 0x006A43D0 PC1.1 0x0068C8B0 PC1.0 0x0068CAE0 XB1.0 ?.
    virtual void CopyData(ActiveEffect* apDestination);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A3680 XB1.2.1 ? PC1.2 F0x00693A30 PC1.1 F0x0068B120 PC1.0 F0x0068CBF0 XB1.0 ?.
    virtual void SaveGame(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A49C0 XB1.2.1 0x824624A0 PC1.2 0x006A4560 PC1.1 0x0068C940 PC1.0 0x0068CB70 XB1.0 ?.
    virtual void LoadGame(Actor* apActor);
protected:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4BA0 XB1.2.1 0x82462298 PC1.2 0x006A4740 PC1.1 0x0068CBD0 PC1.0 0x0068CE20 XB1.0 ?.
    virtual void Finish();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4AD0 XB1.2.1 0x82462178 PC1.2 0x006A4670 PC1.1 0x0068CB20 PC1.0 0x0068CD70 XB1.0 ?.
    virtual void Start();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4B30 XB1.2.1 0x824621F8 PC1.2 0x006A46D0 PC1.1 0x0068CB70 PC1.0 0x0068CDC0 XB1.0 ?.
    virtual void Update(float afSecondsElapsed);

private:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A49F0 XB1.2.1 0x82462308 PC1.2 0x006A4590 PC1.1 0x0068CA60 PC1.0 0x0068CCB0 XB1.0 ?.
    void ModifyAdditionalActorValue(Actor* apActor, float afModifier);

    ActorValue::Index eAdditionalActorValue; // 3C. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ActorValue::Index GetAdditionalActorValue();
};

#endif
