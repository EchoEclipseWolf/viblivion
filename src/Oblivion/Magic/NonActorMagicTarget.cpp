// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/NonActorMagicTarget.cpp).
#include "Oblivion/Magic/NonActorMagicTarget.h"

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006A3310 XB1.2.1 ? PC1.2 0x006A2ED0 PC1.1 0x0068B600 PC1.0 0x0068B860 XB1.0 ?.
NonActorMagicTarget::NonActorMagicTarget(TESObjectREFR* apTargetObject) : BSExtraData(EXTRA_MAGICTARGET)
{
    this->pTargetObject = apTargetObject;
}

// The game's destructor is the compiler-generated one: it null-checks the
// MagicTarget base adjustment and stores no vtables, which a user-written
// empty destructor never does. This helper only forces it to be emitted.
// FUNCTION PC1.2.1 0x006A3390 XB1.2.1 ? PC1.2 0x006A2F50 PC1.1 0x0068B690 PC1.0 0x0068B8F0 XB1.0 ?.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A32D0 XB1.2.1 0x82460580 PC1.2 0x006A2E90 PC1.1 0x0068B5C0 PC1.0 0x0068B820 XB1.0 ?.
bool NonActorMagicTarget::AddTarget(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect, bool abAreaTarget)
{
    bool bresult = MagicTarget::AddTarget(apCaster, apSpell, apActiveEffect, abAreaTarget);
    if (bresult)
        UpdateTarget(1.0f);
    return bresult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
TESObjectREFR* NonActorMagicTarget::GetTargetStatsObject()
{
    return pTargetObject;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00760C40 XB1.2.1 ? PC1.2 F0x00899B10 PC1.1 F0x00803F10 PC1.0 F0x00803DD0 XB1.0 ?.
BSSimpleList<ActiveEffect*>* NonActorMagicTarget::GetActiveEffectList()
{
    return &lActiveEffectList;
}

// FUNCTION PC1.2.1 0x006A33F0 XB1.2.1 0x82460510 PC1.2 0x006A2FB0 PC1.1 0x0068B670 PC1.0 0x0068B8D0 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A32C0 XB1.2.1 ? PC1.2 0x006A2E80 PC1.1 0x0068B5B0 PC1.0 0x0061BB00 XB1.0 ?.
void NonActorMagicTarget::SetTargetStatsObject(TESObjectREFR* apTarget)
{
    pTargetObject = apTarget;
}

