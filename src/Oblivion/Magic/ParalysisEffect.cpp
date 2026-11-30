// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/ParalysisEffect.cpp).
#include "BSHavok/bhkRigidBody.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/Magic/ParalysisEffect.h"
#include "Oblivion/Magic/ValueModifierEffect.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A36A0 XB1.2.1 0x824607B8 PC1.2 0x006A3240 PC1.1 0x0068B8F0 PC1.0 0x0068BB50 XB1.0 ?.
ActiveEffect* ParalysisEffect::Copy()
{
    ParalysisEffect* presult = new ParalysisEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A3730 XB1.2.1 0x82460848 PC1.2 0x006A32D0 PC1.1 0x0068B850 PC1.0 0x0068BAB0 XB1.0 ?.
void ParalysisEffect::Start()
{
    if (GetTarget())
    {
        Actor* ptargetActor = this->pTarget->GetTargetAsActor();
        if (ptargetActor)
        {
            ptargetActor->StopCurrentDialogue();
            ptargetActor->IsParalyzed();
            ValueModifierEffect::Start();
        }
    }
}

// Ends the paralysis once the target dies.
// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A3770 XB1.2.1 0x824608B8 PC1.2 0x006A3310 PC1.1 0x0068B890 PC1.0 0x0068BAF0 XB1.0 ?.
void ParalysisEffect::Update(float afSecondsElapsed)
{
    ValueModifierEffect::Update(afSecondsElapsed);
    if (GetTarget())
    {
        Actor* ptargetActor = this->pTarget->GetTargetAsActor();
        if (ptargetActor && ptargetActor->IsDead(false))
            Dispel(true);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A3660 XB1.2.1 0x82460938 PC1.2 0x006A3220 PC1.1 0x0068B8D0 PC1.0 0x0068BB30 XB1.0 ?.
void ParalysisEffect::Finish()
{
    ValueModifierEffect::Finish();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A3670 XB1.2.1 0x824609B0 PC1.2 0x006A3230 PC1.1 0x0068B8E0 PC1.0 0x0068BB40 XB1.0 ?.
void ParalysisEffect::FinishInitLoadGame(Actor* apActor)
{
    ValueModifierEffect::FinishInitLoadGame(apActor);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A3820 XB1.2.1 0x824609B8 PC1.2 0x006A33C0 PC1.1 0x0068B9D0 PC1.0 0x0068BC30 XB1.0 ?.
void ParalysisEffect::Revert(Actor* apActor)
{
    ValueModifierEffect::Revert(apActor);
    NiAVObject* pobj3D = apActor->m_spData3D;
    if (pobj3D)
        bhkRigidBody::SetFixed(pobj3D, 0);
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A37B0 XB1.2.1 0x82460940 PC1.2 0x006A3350 PC1.1 0x0068B970 PC1.0 0x0068BBD0 XB1.0 ?.
ActiveEffect* ParalysisEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new ParalysisEffect(apCaster, apSpell, apEffect);
}

// Static initializer registering the Paralysis effect factory.
// INIT PC1.2.1 0x009FED20 XB1.2.1 0x82A0AAA8 PC1.2 0x009FEA40 PC1.1 0x009D6690 PC1.0 0x009C5B20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0DE XB1.2.1 ? PC1.2 0x00B3C0DE PC1.1 0x00AFFA60 PC1.0 0x00AE6080 XB1.0 ?. Name src: inferred
bool g_bParalysisEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::PARALYZE, ParalysisEffect::Instantiate);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00693E60 XB1.2.1 ? PC1.2 F0x0068C630 PC1.1 F0x0068ED70 PC1.0 F0x0067B340 XB1.0 ?.
void ParalysisEffect::CopyData(ActiveEffect* apDestination)
{
    ValueModifierEffect::CopyData(apDestination);
}

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
ParalysisEffect::~ParalysisEffect()
{
}
