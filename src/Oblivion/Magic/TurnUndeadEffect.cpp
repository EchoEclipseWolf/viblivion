// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/TurnUndeadEffect.cpp).
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/Magic/CommandHumanoidEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/TurnUndeadEffect.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESSaveLoadGame.h"
#include "Oblivion/Magic/DemoralizeEffect.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A7EA0 XB1.2.1 0x82466050 PC1.2 0x006A7A50 PC1.1 0x0068F7B0 PC1.0 0x0068FA10 XB1.0 ?.
ActiveEffect* TurnUndeadEffect::Copy()
{
    TurnUndeadEffect* presult = new TurnUndeadEffect(pCaster, pSpell, pEffect);
    presult->bTurned = bTurned;
    CopyData(presult);
    return presult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A8010 XB1.2.1 0x824660F0 PC1.2 0x006A7BC0 PC1.1 0x0068F830 PC1.0 0x0068FA90 XB1.0 ?.
bool TurnUndeadEffect::CheckTarget(MagicTarget* apTarget)
{
    if (apTarget)
    {
        Actor* pactor = apTarget->GetTargetAsActor();
        if (pactor && !pactor->IsDead(false) && !pactor->IsDying())
        {
            float fMagnitude = this->fMagnitude;
            if (MagicFormulas::CheckTargetLevelMagnitude(pactor->GetLevel(), fMagnitude))
            {
                Creature* pcreature = dynamic_cast<Creature*>(apTarget);
                if (pcreature)
                {
                    TESCreature* pcreatureObject = (TESCreature*)pcreature->GetActorBase(false);
                    if (pcreatureObject->GetData()->eType == 2)
                        return true;
                }
                else if (pactor->IsReanimated())
                    return true;
            }
        }
    }
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A80D0 XB1.2.1 0x82466200 PC1.2 0x006A7C80 PC1.1 0x0068F8F0 PC1.0 0x0068FB50 XB1.0 ?.
void TurnUndeadEffect::Start()
{
    Actor* ptargetActor;
    if (GetTarget())
        ptargetActor = this->pTarget->GetTargetAsActor();
    else
        ptargetActor = 0;
    Actor* pcasterActor;
    if (GetCaster())
        pcasterActor = this->pCaster->GetCasterAsActor();
    else
        pcasterActor = 0;
    if (ptargetActor && pcasterActor && ptargetActor->GetCombatController())
    {
        ptargetActor->GetCombatController()->ForceFlee(pcasterActor, 0);
        bTurned = true;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A8130 XB1.2.1 0x824662A8 PC1.2 0x006A7CE0 PC1.1 0x0068F950 PC1.0 0x0068FBB0 XB1.0 ?.
void TurnUndeadEffect::Finish()
{
    if (bTurned)
    {
        Actor* ptargetActor;
        if (GetTarget())
            ptargetActor = this->pTarget->GetTargetAsActor();
        else
            ptargetActor = 0;
        Actor* pcasterActor;
        if (GetCaster())
            pcasterActor = this->pCaster->GetCasterAsActor();
        else
            pcasterActor = 0;
        if (ptargetActor && ptargetActor->IsInCombat(true))
        {
            ptargetActor->StopCombat(pcasterActor);
            if (pcasterActor)
            {
                if (ptargetActor->GetCurrentAIProcess())
                    ptargetActor->GetCurrentAIProcess()->EnterCombat(ptargetActor, pcasterActor, 0, false, 0, 0, 0, 0, 0, 1);
            }
        }
    }
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A7F30 XB1.2.1 0x824663A0 PC1.2 0x006A7AE0 PC1.1 0x0068F9D0 PC1.0 0x0068FC30 XB1.0 ?.
ActiveEffect* TurnUndeadEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new TurnUndeadEffect(apCaster, apSpell, apEffect);
}

// Static initializer registering the TurnUndead effect factory.
// INIT PC1.2.1 0x009FEDC0 XB1.2.1 0x82A0AC10 PC1.2 0x009FEAE0 PC1.1 0x009D7230 PC1.0 0x009C6560 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0EA XB1.2.1 ? PC1.2 0x00B3C0EA PC1.1 0x00AFFD68 PC1.0 0x00AE6330 XB1.0 ?. Name src: inferred
bool g_bTurnUndeadEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::TURN_UNDEAD, TurnUndeadEffect::Instantiate);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006A7FC0 XB1.2.1 ? PC1.2 F0x006A7B70 PC1.1 F0x0067C2C0 PC1.0 F0x0067D000 XB1.0 ?.
UInt16 TurnUndeadEffect::GetSaveSize(Actor* apActor)
{
    UInt16 size = ActiveEffect::GetSaveSize(apActor);
    size += 1;
    return size;
}
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x00691A50 XB1.2.1 ? PC1.2 F0x006929B0 PC1.1 F0x0068C050 PC1.0 F0x0067B230 XB1.0 ?.
bool TurnUndeadEffect::CheckDeletedCaster(MagicCaster* apCaster)
{
    bool bresult = ActiveEffect::CheckDeletedCaster(apCaster);
    if (bresult)
        Dispel(true);
    return bresult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A7FC0 XB1.2.1 0x8244C518 PC1.2 0x006A7B70 PC1.1 0x0067C2C0 PC1.0 F0x0067D000 XB1.0 ?.
UInt16 DemoralizeEffect::GetSaveSize(Actor* apActor)
{
    UInt16 size = ActiveEffect::GetSaveSize(apActor);
    size += 1;
    return size;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006A7FE0 XB1.2.1 ? PC1.2 F0x006A7B90 PC1.1 F0x0067C2D0 PC1.0 F0x0067C560 XB1.0 ?.
void TurnUndeadEffect::SaveGame(Actor* apActor)
{
    ActiveEffect::SaveGame(apActor);
    pSaveLoadGame->SaveGameData(&bTurned, 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A7FE0 XB1.2.1 0x82466418 PC1.2 0x006A7B90 PC1.1 0x0067C2D0 PC1.0 0x0067C560 XB1.0 ?.
void DemoralizeEffect::SaveGame(Actor* apActor)
{
    ActiveEffect::SaveGame(apActor);
    pSaveLoadGame->SaveGameData(&bTurned, 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00692ED0 XB1.2.1 ? PC1.2 F0x00692A70 PC1.1 F0x0068FA50 PC1.0 F0x0067C590 XB1.0 ?.
void TurnUndeadEffect::LoadGame(Actor* apActor)
{
    ActiveEffect::LoadGame(apActor);
    pSaveLoadGame->LoadGameData(&bTurned, 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00692ED0 XB1.2.1 0x82466458 PC1.2 0x00692A70 PC1.1 0x0068FA50 PC1.0 0x0067C590 XB1.0 ?.
void DemoralizeEffect::LoadGame(Actor* apActor)
{
    ActiveEffect::LoadGame(apActor);
    pSaveLoadGame->LoadGameData(&bTurned, 1);
}

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
TurnUndeadEffect::~TurnUndeadEffect()
{
}
