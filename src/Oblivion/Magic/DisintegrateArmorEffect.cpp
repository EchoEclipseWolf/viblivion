// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/DisintegrateArmorEffect.cpp).
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Magic/DisintegrateArmorEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESSaveLoadGame.h"

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006936D0 XB1.2.1 0x8244CCA0 PC1.2 0x006932A0 PC1.1 0x0067C7C0 PC1.0 0x0067CA80 XB1.0 ?.
UInt16 DisintegrateArmorEffect::GetSaveSize(Actor* apActor)
{
    UInt16 isize = ActiveEffect::GetSaveSize(apActor);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x37)
        isize += 4;
    return isize;
}

// FUNCTION PC1.2.1 0x006937D0 XB1.2.1 0x8244C9E8 PC1.2 0x006933A0 PC1.1 0x0067C940 PC1.0 0x0067CC00 XB1.0 ?.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00693780 XB1.2.1 0x8244CDB0 PC1.2 0x00693350 PC1.1 0x0067C870 PC1.0 0x0067CB30 XB1.0 ?.
void DisintegrateArmorEffect::LoadGame(Actor* apActor)
{
    ActiveEffect::LoadGame(apActor);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x37)
    {
        BIPED_OBJECT earmorPosition;
        pSaveLoadGame->LoadGameData(&earmorPosition, 4);
        if (earmorPosition != BO_NONE)
        {
            InventoryChanges* pinventory = apActor->GetExtra()->GetContainerChanges();
            if (pinventory)
                pArmor = pinventory->GetWornItem(earmorPosition, true);
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006934C0 XB1.2.1 0x8244CA68 PC1.2 0x00693060 PC1.1 0x0067C650 PC1.0 0x0067C910 XB1.0 ?.
ActiveEffect* DisintegrateArmorEffect::Copy()
{
    DisintegrateArmorEffect* presult = new DisintegrateArmorEffect(pCaster, pSpell, pEffect);
    ActiveEffect::CopyData(presult);
    return presult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00693650 XB1.2.1 0x8244CB58 PC1.2 0x00693220 PC1.1 0x0067C6D0 PC1.0 0x0067C990 XB1.0 ?.
void DisintegrateArmorEffect::Start()
{
    if (GetTarget())
    {
        Actor* pactor = this->pTarget->GetTargetAsActor();
        if (pactor)
        {
            pArmor = pactor->GetRandomWornArmor();
            if (this->pArmor)
            {
                pactor->DamageEquipment(pArmor, fMagnitude, true);
                if (CombatController::GetShowVerboseMessages())
                {
                    float damage = this->fMagnitude;
                    Interface::PrintLine("%s's %s takes %0.2f disintegrate armor damage!", pactor->GetFullName(),
                        pArmor->GetFullName(), damage);
                }
            }
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006936F0 XB1.2.1 0x8244CCE0 PC1.2 0x006932C0 PC1.1 0x0067C7E0 PC1.0 0x0067CAA0 XB1.0 ?.
void DisintegrateArmorEffect::SaveGame(Actor* apActor)
{
    ActiveEffect::SaveGame(apActor);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x37)
    {
        BIPED_OBJECT earmorPosition = BO_NONE;
        if (pArmor && pArmor->GetContainerObject())
        {
            TESObjectARMO* parmor = dynamic_cast<TESObjectARMO*>((TESBoundObject*)this->pArmor->GetContainerObject());
            if (parmor)
            {
                for (UInt32 ibiped = 0; ibiped < BIPED_OBJECT_COUNT; ibiped++)
                {
                    if (parmor->FillsBipedSlot((BIPED_OBJECT)ibiped, false))
                    {
                        earmorPosition = (BIPED_OBJECT)ibiped;
                        break;
                    }
                }
            }
        }
        pSaveLoadGame->SaveGameData(&earmorPosition, 4);
    }
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00693550 XB1.2.1 0x8244CC28 PC1.2 0x006930F0 PC1.1 0x0067C740 PC1.0 0x0067CA00 XB1.0 ?.
ActiveEffect* DisintegrateArmorEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new DisintegrateArmorEffect(apCaster, apSpell, apEffect);
}

// Static initializer registering the DisintegrateArmor effect factory.
// INIT PC1.2.1 0x009FEB90 XB1.2.1 ? PC1.2 0x009FE8B0 PC1.1 0x009D46C0 PC1.0 0x009C3E10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0AD XB1.2.1 ? PC1.2 0x00B3C0AD PC1.1 0x00AFF2A4 PC1.0 0x00AE5974 XB1.0 ?. Name src: inferred
bool g_bDisintegrateArmorEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::DISINTEGRATE_ARMOR, DisintegrateArmorEffect::Instantiate);

// FUNCTION PC1.2.1 0x006935E0 XB1.2.1 ? PC1.2 0x006931B0 PC1.1 0x0067C8D0 PC1.0 0x0067CB90 XB1.0 ?.
DisintegrateArmorEffect::~DisintegrateArmorEffect()
{
    delete pArmor;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x006938F0 XB1.2.1 ? PC1.2 0x00693180 PC1.1 F0x0068B0A0 PC1.0 F0x0067CD70 XB1.0 ?.
bool DisintegrateArmorEffect::CheckTarget(MagicTarget* apTarget)
{
    Actor* pActor = apTarget ? apTarget->GetTargetAsActor() : 0;
    return pActor != 0;
}
