// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/InvisibilityEffect.cpp).
#include "BSShader/BSShaderManager.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/InvisibilityEffect.h"
#include "Oblivion/Magic/MagicModelHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"

const float InvisibilityEffect::REFRACTIONPOWER = 0.5f;


// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00693E70 XB1.2.1 0x8244D700 PC1.2 0x00693A50 PC1.1 0x0067D0B0 PC1.0 0x0067D3B0 XB1.0 ?.
ActiveEffect* InvisibilityEffect::Copy()
{
    InvisibilityEffect* presult = new InvisibilityEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00693F00 XB1.2.1 0x8244D790 PC1.2 0x00693AE0 PC1.1 0x0067CF20 PC1.0 0x0067D220 XB1.0 ?.
void InvisibilityEffect::Start()
{
    Actor* ptargetActor;
    if (GetTarget())
        ptargetActor = this->pTarget->GetTargetAsActor();
    else
        ptargetActor = 0;
    ValueModifierEffect::Start();
    if (!ptargetActor || !(ptargetActor->GetActorValue(ActorValue::INVISIBILITY) > 0.0f))
        return;
    if (BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2 && ptargetActor == pPlayer)
    {
        ptargetActor->SetAlpha(1.0f);
        ptargetActor->SetRefraction(true, REFRACTIONPOWER);
        return;
    }
    BaseProcess* baseProcess = ptargetActor->GetCurrentAIProcess();
    HighProcess* pprocess = dynamic_cast<HighProcess*>(baseProcess);
    if (pprocess && pprocess->GetFadeState() != BaseProcess::FADE_TELEPORT_OUT)
        pprocess->FadeOut(ptargetActor, 0, 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00694050 XB1.2.1 0x8244DC90 PC1.2 0x00693C30 PC1.1 0x0067D000 PC1.0 0x0067D300 XB1.0 ?.
void InvisibilityEffect::FinishInitLoadGame(Actor* apActor)
{
    ValueModifierEffect::FinishInitLoadGame(apActor);
    if (BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2 && apActor == pPlayer)
    {
        apActor->SetAlpha(1.0f);
        apActor->SetRefraction(true, REFRACTIONPOWER);
    }
    else
        apActor->UpdateAlpha();
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006A2D90 XB1.2.1 ? PC1.2 F0x006A2960 PC1.1 F0x0067B1C0 PC1.0 F0x0068B380 XB1.0 ?.
void InvisibilityEffect::Update(float afSecondsElapsed)
{
    ValueModifierEffect::Update(afSecondsElapsed);
}

// Refraction range of chameleon. Names unknown.

// Maps afValue from [afFrom, afTo] onto [afLow, afHigh]. Inlined by the game.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float InvisibilityEffect_Remap(float afValue, float afFrom, float afTo, float afLow, float afHigh)
{
    return afLow + (afValue - afFrom) / (afTo - afFrom) * (afHigh - afLow);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00694120 XB1.2.1 0x8244D918 PC1.2 0x00693D00 PC1.1 0x0067D130 PC1.0 0x0067D430 XB1.0 ?.
void InvisibilityEffect::Finish()
{
    ValueModifierEffect::Finish();
    if (!GetTarget())
        return;
    Actor* ptargetActor = this->pTarget->GetTargetAsActor();
    if (!ptargetActor)
        return;
    if (ptargetActor->GetActorValue(ActorValue::INVISIBILITY) != 0.0f)
        return;
    if (BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2 && ptargetActor == pPlayer)
        ptargetActor->SetRefraction(true, 0.0f);
    else
    {
        HighProcess* pprocess = dynamic_cast<HighProcess*>(ptargetActor->GetCurrentAIProcess());
        if (pprocess && static_cast<BaseProcess*>(pprocess)->GetFadeState() != BaseProcess::FADE_TELEPORT_OUT)
            pprocess->FadeIn(ptargetActor, 0);
    }
    float fChameleon = (float)(ptargetActor->GetActorFloatValue(ActorValue::CHAMELEON) / 100.0f);
    float fClamped = 0.0f > fChameleon ? 0.0f : fChameleon;
    fChameleon = 1.0f < fClamped ? 1.0f : fClamped;
    if (fChameleon > 0.0f && BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: blend factor first, interpolated from high
        float fBlend = 1.0f - fChameleon;
        float low = MagicSystem::GetChameleonMinRefraction();
        float high = MagicSystem::GetChameleonMaxRefraction();
        float fRefraction = (low - high) * fBlend + high;
        ptargetActor->SetRefraction(true, fRefraction);
#else
        float low = MagicSystem::GetChameleonMinRefraction();
        float high = MagicSystem::GetChameleonMaxRefraction();
        ptargetActor->SetRefraction(true, InvisibilityEffect_Remap(1.0f - fChameleon, 0.0f, 1.0f, low, high));
#endif
    }
    else
        ptargetActor->UpdateAlpha();
    MagicModelHitEffect* hitEffect = 0;
    EffectSetting* setting = pEffect->GetEffectSetting();
    if (setting->cModel.Length() > 0)
        hitEffect = new MagicModelHitEffect(ptargetActor, this->pEffect->GetEffectSetting()->GetModel(), -1.0f);
    if (hitEffect->Init())
        g_processManager.AddTempEffect(hitEffect);
    else
        delete hitEffect;
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00693FE0 XB1.2.1 0x8244DC20 PC1.2 0x00693BC0 PC1.1 0x0067D380 PC1.0 0x0067D680 XB1.0 ?.
ActiveEffect* InvisibilityEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new InvisibilityEffect(apCaster, apSpell, apEffect);
}

// Static initializer registering the Invisibility effect factory.
// INIT PC1.2.1 0x009FEC10 XB1.2.1 0x82A0A8D0 PC1.2 0x009FE930 PC1.1 0x009D4CC0 PC1.0 0x009C4410 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0B1 XB1.2.1 ? PC1.2 0x00B3C0B1 PC1.1 0x00AFF3C8 PC1.0 0x00AE5A98 XB1.0 ?. Name src: inferred
bool g_bInvisibilityEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::INVISIBILITY, InvisibilityEffect::Instantiate);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00693E60 XB1.2.1 ? PC1.2 F0x0068C630 PC1.1 F0x0068ED70 PC1.0 F0x0067B340 XB1.0 ?.
void InvisibilityEffect::CopyData(ActiveEffect* apDestination)
{
    ValueModifierEffect::CopyData(apDestination);
}
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x006938F0 XB1.2.1 ? PC1.2 F0x00693180 PC1.1 F0x0068B0A0 PC1.0 F0x0067CD70 XB1.0 ?.
bool InvisibilityEffect::CheckTarget(MagicTarget* apTarget)
{
    Actor* pActor = apTarget ? apTarget->GetTargetAsActor() : 0;
    return pActor != 0;
}

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
InvisibilityEffect::~InvisibilityEffect()
{
}
