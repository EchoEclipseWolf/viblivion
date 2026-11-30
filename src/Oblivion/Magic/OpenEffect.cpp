// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/OpenEffect.cpp).
#include <intrin.h>
#include "Oblivion/Magic/NonActorMagicTarget.h"
#include "Oblivion/Magic/OpenEffect.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/TESObjectCONT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectREFR.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A3410 XB1.2.1 0x824605D8 PC1.2 0x006A2FD0 PC1.1 0x0068B6E0 PC1.0 0x0068B940 XB1.0 ?.
ActiveEffect* OpenEffect::Copy()
{
    OpenEffect* presult = new OpenEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A35C0 XB1.2.1 0x82460668 PC1.2 0x006A3180 PC1.1 0x0068B760 PC1.0 0x0068B9C0 XB1.0 ?.
void OpenEffect::Start()
{
    NonActorMagicTarget* pnaTarget = dynamic_cast<NonActorMagicTarget*>(GetTarget());
    if (pnaTarget)
    {
      MagicTarget* magicTarget = pnaTarget;
      if (magicTarget->GetTargetStatsObject())
      {
        REFR_LOCK* plock = magicTarget->GetTargetStatsObject()->GetLock();
        float openMagnitude = fMagnitude;
        SInt32 espellLevel = REFR_LOCK::NumericValueToEnum((SInt32)openMagnitude);
        SInt32 elockLevel = REFR_LOCK::NumericValueToEnum(magicTarget->GetTargetStatsObject()->GetLockLevel());
        if (plock && espellLevel >= elockLevel)
            magicTarget->GetTargetStatsObject()->UnLock();
      }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A34A0 XB1.2.1 ? PC1.2 0x006A3060 PC1.1 F0x0067DBE0 PC1.0 F0x0067DF00 XB1.0 ?.
bool OpenEffect::CheckTarget(MagicTarget* apTarget)
{
    NonActorMagicTarget* pnaTarget = dynamic_cast<NonActorMagicTarget*>(apTarget);
    if (pnaTarget && pnaTarget->GetTargetStatsObject())
    {
        TESObjectDOOR* pdoor = dynamic_cast<TESObjectDOOR*>((TESBoundObject*)pnaTarget->GetTargetStatsObject()->GetObjectReference());
        TESObjectCONT* pcontainer = dynamic_cast<TESObjectCONT*>((TESBoundObject*)pnaTarget->GetTargetStatsObject()->GetObjectReference());
        return pdoor || pcontainer;
    }
    return false;
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A3550 XB1.2.1 0x82460748 PC1.2 0x006A3110 PC1.1 F0x0067DC80 PC1.0 F0x0067DFA0 XB1.0 ?.
ActiveEffect* OpenEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new OpenEffect(apCaster, apSpell, apEffect);
}

// Static initializer registering the Open effect factory.
// INIT PC1.2.1 0x009FED00 XB1.2.1 0x82A0AA60 PC1.2 0x009FEA20 PC1.1 0x009D6510 PC1.0 0x009C59A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0DD XB1.2.1 ? PC1.2 0x00B3C0DD PC1.1 0x00AFF9F8 PC1.0 0x00AE6018 XB1.0 ?. Name src: inferred
bool g_bOpenEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::OPEN, OpenEffect::Instantiate);

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
OpenEffect::~OpenEffect()
{
}
