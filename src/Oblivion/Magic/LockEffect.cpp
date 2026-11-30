// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/LockEffect.cpp).
#include <intrin.h>
#include "Oblivion/Magic/LockEffect.h"
#include "Oblivion/Magic/NonActorMagicTarget.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/TESObjectCONT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectREFR.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00694B40 XB1.2.1 0x8244E710 PC1.2 0x00694720 PC1.1 0x0067DAC0 PC1.0 0x0067DDE0 XB1.0 ?.
ActiveEffect* LockEffect::Copy()
{
    LockEffect* presult = new LockEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00694C40 XB1.2.1 0x8244E7A0 PC1.2 0x00694820 PC1.1 0x0067DB40 PC1.0 0x0067DE60 XB1.0 ?.
void LockEffect::Start()
{
    NonActorMagicTarget* pnaTarget = dynamic_cast<NonActorMagicTarget*>(GetTarget());
    if (pnaTarget)
    {
        MagicTarget* magicTarget = pnaTarget;
        if (magicTarget->GetTargetStatsObject())
        {
            REFR_LOCK* plock = magicTarget->GetTargetStatsObject()->GetLock();
            if (plock && (!(plock->cFlags & 2) || (plock->cFlags & 1)))
            {
                Dispel(0);
            }
            else
            {
                REFR_LOCK* newLock = magicTarget->GetTargetStatsObject()->AddLock();
                newLock->cBaseLevel = (SInt8)fMagnitude;
                newLock->pKey = 0;
                newLock->cFlags = 2;
                magicTarget->GetTargetStatsObject()->AddLockChange();
                magicTarget->GetTargetStatsObject()->Lock();
            }
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x006A34A0 XB1.2.1 0x8244E8F8 PC1.2 F0x006A3060 PC1.1 0x0067DBE0 PC1.0 0x0067DF00 XB1.0 ?.
bool LockEffect::CheckTarget(MagicTarget* apTarget)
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
// FUNCTION PC1.2.1 0x00694BD0 XB1.2.1 0x8244EA08 PC1.2 0x006947B0 PC1.1 0x0067DC80 PC1.0 0x0067DFA0 XB1.0 ?.
ActiveEffect* LockEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new LockEffect(apCaster, apSpell, apEffect);
}

// Static initializer registering the Lock effect factory.
// INIT PC1.2.1 0x009FEC50 XB1.2.1 0x82A0A960 PC1.2 0x009FE970 PC1.1 0x009D4FC0 PC1.0 0x009C4710 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0B9 XB1.2.1 ? PC1.2 0x00B3C0B9 PC1.1 0x00AFF4D8 PC1.0 0x00AE5BA8 XB1.0 ?. Name src: inferred
bool g_bLockEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::LOCK, LockEffect::Instantiate);

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
LockEffect::~LockEffect()
{
}
