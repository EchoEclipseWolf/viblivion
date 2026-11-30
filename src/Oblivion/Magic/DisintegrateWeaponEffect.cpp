// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/DisintegrateWeaponEffect.cpp).
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Magic/DisintegrateWeaponEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "TESShared/InventoryChanges.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006937F0 XB1.2.1 0x8244CE70 PC1.2 0x006933C0 PC1.1 0x0067C960 PC1.0 0x0067CC20 XB1.0 ?.
ActiveEffect* DisintegrateWeaponEffect::Copy()
{
    DisintegrateWeaponEffect* presult = new DisintegrateWeaponEffect(pCaster, pSpell, pEffect);
    ActiveEffect::CopyData(presult);
    return presult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00693920 XB1.2.1 0x8244CF58 PC1.2 0x006934C0 PC1.1 0x0067C9E0 PC1.0 0x0067CCA0 XB1.0 ?.
void DisintegrateWeaponEffect::Start()
{
    if (GetTarget())
    {
        Actor* pactor = this->pTarget->GetTargetAsActor();
        if (pactor)
        {
            ItemChange* pweapon = pactor->GetCurrentAIProcess()->GetCurrentWeapon(true);
            if (pweapon)
                pactor->DamageEquipment(pweapon, fMagnitude, false);
            if (CombatController::GetShowVerboseMessages())
            {
                float damage = this->fMagnitude;
                Interface::PrintLine("%s's %s takes %0.2f disintegrate weapon damage!", pactor->GetFullName(),
                    pweapon->GetFullName(), damage);
            }
        }
    }
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00693880 XB1.2.1 0x8244D028 PC1.2 0x00693450 PC1.1 0x0067CA50 PC1.0 0x0067CD10 XB1.0 ?.
ActiveEffect* DisintegrateWeaponEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new DisintegrateWeaponEffect(apCaster, apSpell, apEffect);
}

// Static initializer registering the DisintegrateWeapon effect factory.
// INIT PC1.2.1 0x009FEBB0 XB1.2.1 0x82A0A7B0 PC1.2 0x009FE8D0 PC1.1 0x009D4840 PC1.0 0x009C3F90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0AE XB1.2.1 ? PC1.2 0x00B3C0AE PC1.1 0x00AFF2C0 PC1.0 0x00AE5990 XB1.0 ?. Name src: inferred
bool g_bDisintegrateWeaponEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::DISINTEGRATE_WEAPON, DisintegrateWeaponEffect::Instantiate);

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006938F0 XB1.2.1 ? PC1.2 F0x00693180 PC1.1 F0x0068B0A0 PC1.0 F0x0067CD70 XB1.0 ?.
bool DisintegrateWeaponEffect::CheckTarget(MagicTarget* apTarget)
{
    Actor* pActor = apTarget ? apTarget->GetTargetAsActor() : 0;
    return pActor != 0;
}

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
DisintegrateWeaponEffect::~DisintegrateWeaponEffect()
{
}
