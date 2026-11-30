// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/DemoralizeEffect.cpp).
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/Magic/CommandHumanoidEffect.h"
#include "Oblivion/Magic/DemoralizeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESSaveLoadGame.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00692DB0 XB1.2.1 0x8244C0D0 PC1.2 0x00692920 PC1.1 0x0067BFF0 PC1.0 0x0067C290 XB1.0 ?.
ActiveEffect* DemoralizeEffect::Copy()
{
    DemoralizeEffect* presult = new DemoralizeEffect(pCaster, pSpell, pEffect);
    presult->bTurned = bTurned;
    CopyData(presult);
    return presult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00692F00 XB1.2.1 0x8244C170 PC1.2 0x00692AA0 PC1.1 0x0067C070 PC1.0 0x0067C310 XB1.0 ?.
bool DemoralizeEffect::CheckTarget(MagicTarget* apTarget)
{
    Actor* pactor = apTarget ? apTarget->GetTargetAsActor() : 0;
    if (!pactor || pactor->IsDead(false) || pactor->IsDying())
        return false;
    float fMagnitude = this->fMagnitude;
    if (!MagicFormulas::CheckTargetLevelMagnitude(pactor->GetLevel(), fMagnitude))
        return false;
    Creature* pcreature = dynamic_cast<Creature*>(apTarget);
    if (pcreature)
    {
        TESCreature* pcreatureObject = (TESCreature*)pcreature->GetActorBase(false);
        if (pcreatureObject && pcreatureObject->GetData()->eType == 2)
            return false;
    }
    else if (pactor->IsReanimated())
        return false;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00692FC0 XB1.2.1 0x8244C288 PC1.2 0x00692B60 PC1.1 0x0067C120 PC1.0 0x0067C3C0 XB1.0 ?.
void DemoralizeEffect::Start()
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
    if (ptargetActor && pcasterActor)
    {
        if (ptargetActor->GetCombatController())
        {
            ptargetActor->GetCombatController()->ForceFlee(pcasterActor, 0);
            bTurned = 1;
        }
        else if (!ptargetActor->IsFleeing(0))
        {
            ptargetActor->EndInterruptPackage();
            ptargetActor->InitiateFlee(pcasterActor, true, 1, 0, 0);
            this->bTurned = 1;
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00693050 XB1.2.1 0x8244C380 PC1.2 0x00692BF0 PC1.1 0x0067C1B0 PC1.0 0x0067C450 XB1.0 ?.
void DemoralizeEffect::Finish()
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
        if (ptargetActor)
        {
            if (ptargetActor->IsInCombat(true))
            {
                ptargetActor->StopCombat(pcasterActor);
                if (pcasterActor)
                {
                    if (ptargetActor->GetCurrentAIProcess())
                        ptargetActor->GetCurrentAIProcess()->EnterCombat(ptargetActor, pcasterActor, 0, false, 0, 0, 0, 0, 0, 1);
                }
            }
            else if (ptargetActor->IsFleeing(0))
                ptargetActor->RemoveFleeTarget(pcasterActor);
        }
    }
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00692E40 XB1.2.1 0x8244C4A0 PC1.2 0x006929E0 PC1.1 0x0067C240 PC1.0 0x0067C4E0 XB1.0 ?.
ActiveEffect* DemoralizeEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new DemoralizeEffect(apCaster, apSpell, apEffect);
}

// Static initializer registering the Demoralize effect factory.
// INIT PC1.2.1 0x009FEB50 XB1.2.1 0x82A0A720 PC1.2 0x009FE870 PC1.1 0x009D43C0 PC1.0 0x009C3B10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0AA XB1.2.1 ? PC1.2 0x00B3C0AA PC1.1 0x00AFF1A4 PC1.0 0x00AE5874 XB1.0 ?. Name src: inferred
bool g_bDemoralizeEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::DEMORALIZE, DemoralizeEffect::Instantiate);

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x00691A50 XB1.2.1 ? PC1.2 0x006929B0 PC1.1 F0x0068C050 PC1.0 F0x0067B230 XB1.0 ?.
bool DemoralizeEffect::CheckDeletedCaster(MagicCaster* apCaster)
{
    bool bresult = ActiveEffect::CheckDeletedCaster(apCaster);
    if (bresult)
        Dispel(true);
    return bresult;
}

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
DemoralizeEffect::~DemoralizeEffect()
{
}
