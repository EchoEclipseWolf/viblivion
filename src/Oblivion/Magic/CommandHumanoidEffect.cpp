// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/CommandHumanoidEffect.cpp).
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/Magic/CommandHumanoidEffect.h"
#include "Oblivion/Magic/MagicTarget.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006927E0 XB1.2.1 0x8244BAB8 PC1.2 0x00692350 PC1.1 0x0067BAE0 PC1.0 0x0067BD80 XB1.0 ?.
ActiveEffect* CommandHumanoidEffect::Copy()
{
    CommandHumanoidEffect* presult = new CommandHumanoidEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00692870 XB1.2.1 0x8244BB48 PC1.2 0x006923E0 PC1.1 0x0067BA80 PC1.0 0x0067BD20 XB1.0 ?.
bool CommandHumanoidEffect::CheckTarget(MagicTarget* apTarget)
{
    Character* ptargetActor = dynamic_cast<Character*>(apTarget);
    if (!ptargetActor)
        return false;
    if (ptargetActor->IsPc())
        return false;
    float fMagnitude = this->fMagnitude;
    return MagicFormulas::CheckTargetLevelMagnitude(ptargetActor->GetLevel(), fMagnitude);
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006928D0 XB1.2.1 0x8244BBE8 PC1.2 0x00692440 PC1.1 0x0067BB60 PC1.0 0x0067BE00 XB1.0 ?.
ActiveEffect* CommandHumanoidEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new CommandHumanoidEffect(apCaster, apSpell, apEffect);
}

// Static initializer registering the CommandHumanoid effect factory.
// INIT PC1.2.1 0x009FEB10 XB1.2.1 0x82A0A648 PC1.2 0x009FE830 PC1.1 0x009D3F60 PC1.0 0x009C36B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0A8 XB1.2.1 ? PC1.2 0x00B3C0A8 PC1.1 0x00AFF0CC PC1.0 0x00AE579C XB1.0 ?. Name src: inferred
bool g_bCommandHumanoidEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::COMMAND_HUMANOID, CommandHumanoidEffect::Instantiate);

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
CommandHumanoidEffect::~CommandHumanoidEffect()
{
}
