// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/NonActorMagicTarget.h).
#ifndef GAME_NONACTORMAGICTARGET_H
#define GAME_NONACTORMAGICTARGET_H

#include "Oblivion/Magic/MagicTarget.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/ExtraDataList.h"

class TESObjectREFR;
class ActiveEffect;

// Magic target of a reference that is not an actor, kept as extra data.
// Type location src: OR PDB.
// CLASS NonActorMagicTarget. Name src: EXE
class NonActorMagicTarget : public BSExtraData, public MagicTarget
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A3310 XB1.2.1 ? PC1.2 0x006A2ED0 PC1.1 0x0068B600 PC1.0 0x0068B860 XB1.0 ?.
    NonActorMagicTarget(TESObjectREFR* ref);
    // The destructor is compiler-generated; see NonActorMagicTarget.cpp.

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A32D0 XB1.2.1 0x82460580 PC1.2 0x006A2E90 PC1.1 0x0068B5C0 PC1.0 0x0068B820 XB1.0 ?.
    virtual bool AddTarget(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect, bool abAreaTarget); // C:00
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    virtual TESObjectREFR* GetTargetStatsObject();          // C:01
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00760C40 XB1.2.1 ? PC1.2 F0x00899B10 PC1.1 F0x00803F10 PC1.0 F0x00803DD0 XB1.0 ?.
    virtual BSSimpleList<ActiveEffect*>* GetActiveEffectList(); // C:02

    // Sets the reference the target belongs to.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A32C0 XB1.2.1 ? PC1.2 0x006A2E80 PC1.1 0x0068B5B0 PC1.0 0x0061BB00 XB1.0 ?.
    void SetTargetStatsObject(TESObjectREFR* apTarget);

private:
    TESObjectREFR* pTargetObject;             // 14. Name src: OR PDB
    BSSimpleList<ActiveEffect*> lActiveEffectList; // 18 active effects. Name src: OR PDB
};

#endif
