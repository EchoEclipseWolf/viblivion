// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/CalmEffect.cpp).
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/Magic/CalmEffect.h"
#include "Oblivion/Magic/CommandHumanoidEffect.h"
#include "Oblivion/Magic/MagicTarget.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00691A80 XB1.2.1 0x8244AA48 PC1.2 0x006915F0 PC1.1 0x0067AFC0 PC1.0 0x0067B260 XB1.0 ?.
ActiveEffect* CalmEffect::Copy()
{
    CalmEffect* presult = new CalmEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00691B10 XB1.2.1 0x8244AAD8 PC1.2 0x00691680 PC1.1 0x0067AE40 PC1.0 0x0067B0B0 XB1.0 ?.
bool CalmEffect::CheckTarget(MagicTarget* apTarget)
{
    Actor* pactor = apTarget ? apTarget->GetTargetAsActor() : 0;
    if (pactor && !pactor->IsDead(false) && !pactor->IsDying() && pactor->IsInCombat(true))
    {
        float fMagnitude = this->fMagnitude;
        if (MagicFormulas::CheckTargetLevelMagnitude(pactor->GetLevel(), fMagnitude))
            return true;
    }
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00691B90 XB1.2.1 0x8244ABC8 PC1.2 0x00691700 PC1.1 0x0067AEC0 PC1.0 0x0067B130 XB1.0 ?.
void CalmEffect::Start()
{
    ValueModifierEffect::Start();
    if (GetTarget())
    {
        Actor* ptarget = this->pTarget->GetTargetAsActor();
        if (ptarget && ptarget->GetCombatController())
            ptarget->GetCombatController()->StartCalmed();
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00691BD0 XB1.2.1 0x8244ACB8 PC1.2 0x00691740 PC1.1 0x0067AF00 PC1.0 0x0067B170 XB1.0 ?.
void CalmEffect::Update(float afSecondsElapsed)
{
    ValueModifierEffect::Update(afSecondsElapsed);
    if (GetTarget())
    {
        Actor* ptarget = this->pTarget->GetTargetAsActor();
        if (ptarget)
        {
            bool bcalmed;
            if (ptarget->GetCombatController())
                bcalmed = ptarget->GetCombatController()->IsCalmed();
            else
                bcalmed = true;
            if (ptarget->IsDead(false) || ptarget->IsDying() || !bcalmed)
                Dispel(false);
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00691C60 XB1.2.1 0x8244AD90 PC1.2 0x006917D0 PC1.1 0x0067AF80 PC1.0 0x0067B1F0 XB1.0 ?.
void CalmEffect::Finish()
{
    ValueModifierEffect::Finish();
    if (GetTarget())
    {
        Actor* ptarget = this->pTarget->GetTargetAsActor();
        if (ptarget && ptarget->GetCombatController())
            ptarget->GetCombatController()->StopCalmed();
    }
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Static initializer registering the Calm effect factory.
// INIT PC1.2.1 0x009FEAB0 XB1.2.1 0x82A0A5B8 PC1.2 0x009FE7D0 PC1.1 0x009D3980 PC1.0 0x009C30D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0A5 XB1.2.1 ? PC1.2 0x00B3C0A5 PC1.1 0x00AFEF60 PC1.0 0x00AE5630 XB1.0 ?. Name src: inferred
bool g_bCalmEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::CALM, CalmEffect::Instantiate);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00691CA0 XB1.2.1 0x8244AE28 PC1.2 0x00691810 PC1.1 0x0067B040 PC1.0 0x0067B2E0 XB1.0 ?.
ActiveEffect* CalmEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new CalmEffect(apCaster, apSpell, apEffect);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x00691A50 XB1.2.1 ? PC1.2 F0x006929B0 PC1.1 F0x0068C050 PC1.0 0x0067B230 XB1.0 ?.
bool CalmEffect::CheckDeletedCaster(MagicCaster* apCaster)
{
    bool bresult = ActiveEffect::CheckDeletedCaster(apCaster);
    if (bresult)
        Dispel(true);
    return bresult;
}

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
CalmEffect::~CalmEffect()
{
}
