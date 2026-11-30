// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/ChameleonEffect.cpp).
#include "BSShader/BSShaderManager.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/Magic/ChameleonEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "TESShared/GlobalFunc.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/InvisibilityEffect.h"
#include "Oblivion/Magic/MagicModelHitEffect.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"


// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00691D10 XB1.2.1 0x8244AE98 PC1.2 0x00691880 PC1.1 0x0067B450 PC1.0 0x0067B6F0 XB1.0 ?.
ActiveEffect* ChameleonEffect::Copy()
{
    ChameleonEffect* presult = new ChameleonEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006921D0 XB1.2.1 0x8244B3D0 PC1.2 0x00691D40 PC1.1 0x0067B400 PC1.0 0x0067B6A0 XB1.0 ?.
void ChameleonEffect::Revert(Actor* apActor)
{
    ActiveEffect::Revert(apActor);
    if (BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2)
        apActor->SetRefraction(true, 0.0f);
    else
        apActor->UpdateAlpha();
}

// Refraction range of chameleon. Names unknown.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00691DA0 XB1.2.1 0x8244AF28 PC1.2 0x00691910 PC1.1 0x0067B0A0 PC1.0 0x0067B350 XB1.0 ?.
void ChameleonEffect::Start()
{
    Actor* ptargetActor;
    if (GetTarget())
        ptargetActor = this->pTarget->GetTargetAsActor();
    else
        ptargetActor = 0;
    ValueModifierEffect::Start();
    if (!ptargetActor)
        return;
    bool bRefraction = BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2 && ptargetActor->GetActorFloatValue(ActorValue::INVISIBILITY) == 0.0f;
    if (bRefraction)
    {
        ptargetActor->SetAlpha(1.0f);
        float fRefractionPower = (float)(ptargetActor->GetActorFloatValue(ActorValue::CHAMELEON) / 100.0f);
        float fClamped = 0.0f > fRefractionPower ? 0.0f : fRefractionPower;
        fRefractionPower = 1.0f < fClamped ? 1.0f : fClamped;
        float t = 1.0f - fRefractionPower;
        ptargetActor->SetRefraction(true, FLerp(MagicSystem::GetChameleonMinRefraction(), MagicSystem::GetChameleonMaxRefraction(), 0.0f, 1.0f, t));
    }
    else
        ptargetActor->UpdateAlpha();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00691EE0 XB1.2.1 0x8244B0A8 PC1.2 0x00691A50 PC1.1 0x0067B1D0 PC1.0 0x0067B470 XB1.0 ?.
void ChameleonEffect::Finish()
{
    ValueModifierEffect::Finish();
    if (!GetTarget())
        return;
    Actor* ptargetActor = this->pTarget->GetTargetAsActor();
    if (!ptargetActor)
        return;
    bool bRefraction = BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2 && ptargetActor->GetActorFloatValue(ActorValue::INVISIBILITY) == 0.0f;
    if (bRefraction)
    {
        float amount = (float)(ptargetActor->GetActorFloatValue(ActorValue::CHAMELEON) / 100.0f);
        float fClamped = 0.0f > amount ? 0.0f : amount;
        amount = 1.0f < fClamped ? 1.0f : fClamped;
        if (amount > 0.0f)
        {
            float low = MagicSystem::GetChameleonMinRefraction();
            float high = MagicSystem::GetChameleonMaxRefraction();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            ptargetActor->SetRefraction(true, FLerp(high, low, 0.0f, 1.0f, 1.0f - amount / 100.0f));
#else
            ptargetActor->SetRefraction(true, FLerp(low, high, 0.0f, 1.0f, 1.0f - amount / 100.0f));
#endif
            return;
        }
        ptargetActor->SetRefraction(true, 0.0f);
    }
    ptargetActor->UpdateAlpha();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006920B0 XB1.2.1 0x8244B288 PC1.2 0x00691C20 PC1.1 0x0067B300 PC1.0 0x0067B5A0 XB1.0 ?.
void ChameleonEffect::FinishInitLoadGame(Actor* apActor)
{
    ValueModifierEffect::FinishInitLoadGame(apActor);
    if (BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2 && apActor->GetActorFloatValue(ActorValue::INVISIBILITY) == 0.0f)
    {
        apActor->SetAlpha(1.0f);
        float fRefractionPower = (float)(apActor->GetActorFloatValue(ActorValue::CHAMELEON) / 100.0f);
        float fClamped = 0.0f > fRefractionPower ? 0.0f : fRefractionPower;
        fRefractionPower = 1.0f < fClamped ? 1.0f : fClamped;
        float low = MagicSystem::GetChameleonMinRefraction();
        float high = MagicSystem::GetChameleonMaxRefraction();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float t = 1.0f - fRefractionPower;
        apActor->SetRefraction(true, FLerp(high, low, 0.0f, 1.0f, t));
#else
        apActor->SetRefraction(true, FLerp(low, high, 0.0f, 1.0f, 1.0f - fRefractionPower));
#endif
    }
    else
        apActor->UpdateAlpha();
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00692040 XB1.2.1 0x8244B218 PC1.2 0x00691BB0 PC1.1 0x0067B4D0 PC1.0 0x0067B770 XB1.0 ?.
ActiveEffect* ChameleonEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new ChameleonEffect(apCaster, apSpell, apEffect);
}

// Static initializer registering the Chameleon effect factory.
// INIT PC1.2.1 0x009FEAD0 XB1.2.1 0x82A0A600 PC1.2 0x009FE7F0 PC1.1 0x009D3B00 PC1.0 0x009C3250 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0A6 XB1.2.1 ? PC1.2 0x00B3C0A6 PC1.1 0x00AFEFA8 PC1.0 0x00AE5678 XB1.0 ?. Name src: inferred
bool g_bChameleonEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::CHAMELEON, ChameleonEffect::Instantiate);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00693E60 XB1.2.1 ? PC1.2 F0x0068C630 PC1.1 F0x0068ED70 PC1.0 F0x0067B340 XB1.0 ?.
void ChameleonEffect::CopyData(ActiveEffect* apDestination)
{
    ValueModifierEffect::CopyData(apDestination);
}

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
ChameleonEffect::~ChameleonEffect()
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006940C0 XB1.2.1 0x8244DD68 PC1.2 0x00693CA0 PC1.1 0x0067D060 PC1.0 0x0067D360 XB1.0 ?.
void InvisibilityEffect::Revert(Actor* apActor)
{
    ActiveEffect::Revert(apActor);
    if (BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2 && apActor == pPlayer)
        apActor->SetRefraction(true, 0.0f);
    else
        apActor->UpdateAlpha();
}
