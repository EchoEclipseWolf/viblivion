// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/CommandCreatureEffect.cpp).
#include "Oblivion/AI/Actor.h"
#include "Oblivion/Magic/CommandCreatureEffect.h"
#include "Oblivion/Magic/CommandHumanoidEffect.h"
#include "Oblivion/Magic/MagicTarget.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00692220 XB1.2.1 0x8244B438 PC1.2 0x00691D90 PC1.1 0x0067B580 PC1.0 0x0067B820 XB1.0 ?.
ActiveEffect* CommandCreatureEffect::Copy()
{
    CommandCreatureEffect* presult = new CommandCreatureEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006922B0 XB1.2.1 0x8244B4C8 PC1.2 0x00691E20 PC1.1 0x0067B530 PC1.0 0x0067B7D0 XB1.0 ?.
bool CommandCreatureEffect::CheckTarget(MagicTarget* apTarget)
{
    Actor* pactor = 0;
    if (apTarget)
        pactor = apTarget->GetTargetAsActor();
    bool valid = pactor && pactor->IsCreature();
    if (!valid)
        return false;
    float fMagnitude = this->fMagnitude;
    return MagicFormulas::CheckTargetLevelMagnitude(pactor->GetLevel(), fMagnitude);
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00692300 XB1.2.1 0x8244B570 PC1.2 0x00691E70 PC1.1 0x0067B600 PC1.0 0x0067B8A0 XB1.0 ?.
ActiveEffect* CommandCreatureEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new CommandCreatureEffect(apCaster, apSpell, apEffect);
}

// Static initializer registering the CommandCreature effect factory.
// INIT PC1.2.1 0x009FEAF0 XB1.2.1 ? PC1.2 0x009FE810 PC1.1 0x009D3C80 PC1.0 0x009C33D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0A7 XB1.2.1 ? PC1.2 0x00B3C0A7 PC1.1 0x00AFF004 PC1.0 0x00AE56D4 XB1.0 ?. Name src: inferred
bool g_bCommandCreatureEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::COMMAND_CREATURE, CommandCreatureEffect::Instantiate);

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
CommandCreatureEffect::~CommandCreatureEffect()
{
}
