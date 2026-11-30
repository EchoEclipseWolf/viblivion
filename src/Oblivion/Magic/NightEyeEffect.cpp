// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/NightEyeEffect.cpp).
#include "BSShader/BSShader.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/NightEyeEffect.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESSaveLoadGame.h"
#include <math.h>
#include "Oblivion/Magic/AbsorbEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/ValueModifierEffect.h"

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A2F60 XB1.2.1 0x82460130 PC1.2 0x006A2B30 PC1.1 0x0068B270 PC1.0 0x0068B510 XB1.0 ?.
void NightEyeEffect::InitLoadGame(Actor* apActor)
{
    ActiveEffect::InitLoadGame(apActor);
    if (apActor == (Actor*)pPlayer)
        ApplyVisualEffect();
}


// GLOBAL PC1.2.1 0x00B46924 XB1.2.1 ? PC1.2 0x00BA24A4 PC1.1 0x00B6C8D4 PC1.0 0x00B52C4C XB1.0 ?. Name src: inferred
extern float g_fShadowLightFade;

// GLOBAL PC1.2.1 0x00B380A0 XB1.2.1 ? PC1.2 0x00B380A0 PC1.1 0x00AF721C PC1.0 0x00ADE660 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicNightEyeAmbient;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A2DA0 XB1.2.1 0x8245FF78 PC1.2 0x006A2970 PC1.1 0x0068B140 PC1.0 0x0068B3E0 XB1.0 ?.
ActiveEffect* NightEyeEffect::Copy()
{
    NightEyeEffect* presult = new NightEyeEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A2F00 XB1.2.1 0x82460008 PC1.2 0x006A2AD0 PC1.1 0x0068B1C0 PC1.0 0x0068B460 XB1.0 ?.
void NightEyeEffect::Start()
{
    fMagnitude = 1.0f;
    ValueModifierEffect::Start();
    if (pTarget->GetTargetStatsObject() == (TESObjectREFR*)pPlayer)
        ApplyVisualEffect();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A2F30 XB1.2.1 0x82460068 PC1.2 0x006A2B00 PC1.1 0x0068B1F0 PC1.0 0x0068B490 XB1.0 ?.
void NightEyeEffect::Finish()
{
    ValueModifierEffect::Finish();
    if (pTarget->GetTargetStatsObject() == (TESObjectREFR*)pPlayer)
        ApplyVisualEffect();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A2F80 XB1.2.1 0x82460170 PC1.2 0x006A2B50 PC1.1 0x0068B290 PC1.0 0x0068B530 XB1.0 ?.
void NightEyeEffect::Revert(Actor* apActor)
{
    ActiveEffect::Revert(apActor);
    if (pSaveLoadGame->GetRevertBefore() && apActor == (Actor*)pPlayer)
        ApplyVisualEffect();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A2EA0 XB1.2.1 0x824601C8 PC1.2 0x006A2A70 PC1.1 0x0068B0D0 PC1.0 0x0068B390 XB1.0 ?.
void NightEyeEffect::ApplyVisualEffect()
{
    if (pPlayer->GetActorValue(ActorValue::NIGHT_EYE_BONUS) > 0)
    {
        NighteyeShader::SetSpellInputs(1.0f, 0.0f, 0.0f, 0.0f);
        g_fShadowLightFade = fMagicNightEyeAmbient.uValue.f;
    }
    else
    {
        NighteyeShader::SetSpellInputs(0.0f, 0.0f, 0.0f, 0.0f);
        g_fShadowLightFade = 0.0f;
    }
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A2E30 XB1.2.1 0x824600C0 PC1.2 0x006A2A00 PC1.1 0x0068B210 PC1.0 0x0068B4B0 XB1.0 ?.
ActiveEffect* NightEyeEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new NightEyeEffect(apCaster, apSpell, apEffect);
}

// Static initializer registering the NightEye effect factory.
// INIT PC1.2.1 0x009FECE0 XB1.2.1 0x82A0AA18 PC1.2 0x009FEA00 PC1.1 F0x009D60D0 PC1.0 F0x009C56C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0DC XB1.2.1 ? PC1.2 0x00B3C0DC PC1.1 0x00AFF908 PC1.0 0x00AE5F80 XB1.0 ?. Name src: inferred
bool g_bNightEyeEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::NIGHT_EYE, NightEyeEffect::Instantiate);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00693E60 XB1.2.1 ? PC1.2 F0x0068C630 PC1.1 F0x0068ED70 PC1.0 F0x0067B340 XB1.0 ?.
void NightEyeEffect::CopyData(ActiveEffect* apDestination)
{
    ValueModifierEffect::CopyData(apDestination);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006A2D90 XB1.2.1 ? PC1.2 F0x006A2960 PC1.1 F0x0067B1C0 PC1.0 F0x0068B380 XB1.0 ?.
void NightEyeEffect::Update(float afSecondsElapsed)
{
    ValueModifierEffect::Update(afSecondsElapsed);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x006938F0 XB1.2.1 ? PC1.2 F0x00693180 PC1.1 F0x0068B0A0 PC1.0 F0x0067CD70 XB1.0 ?.
bool NightEyeEffect::CheckTarget(MagicTarget* apTarget)
{
    Actor* pActor = apTarget ? apTarget->GetTargetAsActor() : 0;
    return pActor != 0;
}

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
NightEyeEffect::~NightEyeEffect()
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068D720 XB1.2.1 0x82444658 PC1.2 0x0068D110 PC1.1 0x006769A0 PC1.0 0x00676CC0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00693E60 XB1.2.1 0x82444838 PC1.2 0x0068C630 PC1.1 F0x0068ED70 PC1.0 0x0067B340 XB1.0 ?.
void AbsorbEffect::CopyData(ActiveEffect* apDestination)
{
    ValueModifierEffect::CopyData(apDestination);
}
