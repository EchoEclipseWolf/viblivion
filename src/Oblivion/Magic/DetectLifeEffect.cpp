// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/DetectLifeEffect.cpp).
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/AI/ProcessLists.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/Magic/ChameleonEffect.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/Magic/InvisibilityEffect.h"
#include "TESShared/Magic/EffectItem.h"
// GLOBAL PC1.2.1 0x00B3BD00 XB1.2.1 0x82AF34FC PC1.2 0x00B3BD00 PC1.1 0x00AFE438 PC1.0 0x00AE4C60 XB1.0 ?. Name src: inferred
extern ProcessLists g_processManager;
// GLOBAL PC1.2.1 0x00B37DB8 XB1.2.1 0x82A72D84 PC1.2 0x00B37DB8 PC1.1 0x00AF7400 PC1.0 0x00ADE338 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;

// FUNCTION PC1.2.1 0x00693110 XB1.2.1 0x8244C548 PC1.2 0x00692CB0 PC1.1 0x0067C520 PC1.0 0x0067C7E0 XB1.0 ?.

// GLOBAL PC1.2.1 0x00B3C0AB XB1.2.1 0x82AF1683 PC1.2 0x00B3C0AB PC1.1 0x00AFF200 PC1.0 0x00AE58D0 XB1.0 ?. Name src: OR PDB
bool DetectLifeEffect::bPlayerDetectingLife;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00693140 XB1.2.1 0x8244C5B0 PC1.2 0x00692CE0 PC1.1 0x0067C540 PC1.0 0x0067C800 XB1.0 ?.
ActiveEffect* DetectLifeEffect::Copy()
{
    DetectLifeEffect* presult = new DetectLifeEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006931D0 XB1.2.1 0x8244C640 PC1.2 0x00692D70 PC1.1 0x0067C5C0 PC1.0 0x0067C880 XB1.0 ?.
void DetectLifeEffect::Start()
{
    ValueModifierEffect::Start();
    if (pTarget->GetTargetStatsObject() == (TESObjectREFR*)pPlayer)
        bPlayerDetectingLife = pPlayer->GetActorValue(ActorValue::DETECT_LIFE_RANGE) > 0;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006A2D90 XB1.2.1 ? PC1.2 F0x006A2960 PC1.1 F0x0067B1C0 PC1.0 F0x0068B380 XB1.0 ?.
void DetectLifeEffect::Update(float afSecondsElapsed)
{
    ValueModifierEffect::Update(afSecondsElapsed);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006930F0 XB1.2.1 0x8244C698 PC1.2 0x00692C90 PC1.1 0x0067C310 PC1.0 0x0067C5D0 XB1.0 ?.
void DetectLifeEffect::CheckPlayerRunningDetectLife()
{
    bPlayerDetectingLife = pPlayer->GetActorValue(ActorValue::DETECT_LIFE_RANGE) > 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00693210 XB1.2.1 0x8244C6E8 PC1.2 0x00692DB0 PC1.1 0x0067C330 PC1.0 0x0067C5F0 XB1.0 ?.
bool DetectLifeEffect::CheckActorDetected(Actor* apTarget, bool abCurrentlyDetected)
{
    TESEffectShader* pEffectData = MagicSystem::GetDetectLifeShaderEffect();
    if (!pEffectData || !apTarget || apTarget == pPlayer || !apTarget->GetCurrentAIProcess())
        return 0;
    float fdetectRange = pPlayer->GetActorValue(ActorValue::DETECT_LIFE_RANGE);
    fdetectRange = fMagicUnitsPerFoot.uValue.f * fdetectRange;
    fdetectRange = fdetectRange * fdetectRange;
    NiPoint3 location = pPlayer->GetLocationOnReference();
    if (fdetectRange > (location - apTarget->GetLocationOnReference()).SqrLength() && !apTarget->IsDead(false) && !apTarget->GetCurrentAIProcess()->GetProcessLevel() && !apTarget->GetDestroyed())
    {
        if (!abCurrentlyDetected)
        {
            MagicShaderHitEffect* peffect = new MagicShaderHitEffect(apTarget, pEffectData, -1.0f);
            if (peffect->Init())
            {
                g_processManager.AddTempEffect(peffect);
                return 1;
            }
            delete peffect;
        }
        return 1;
    }
    if (abCurrentlyDetected)
        g_processManager.FinishMagicShaderHitEffect(apTarget, pEffectData);
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00693410 XB1.2.1 0x8244C920 PC1.2 0x00692FB0 PC1.1 0x0067C4F0 PC1.0 0x0067C7B0 XB1.0 ?.
void DetectLifeEffect::Finish()
{
    ValueModifierEffect::Finish();
    if (pTarget->GetTargetStatsObject() == (TESObjectREFR*)pPlayer)
        bPlayerDetectingLife = pPlayer->GetActorValue(ActorValue::DETECT_LIFE_RANGE) > 0;
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00693450 XB1.2.1 0x8244C978 PC1.2 0x00692FF0 PC1.1 0x0067C5F0 PC1.0 0x0067C8B0 XB1.0 ?.
ActiveEffect* DetectLifeEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new DetectLifeEffect(apCaster, apSpell, apEffect);
}

// Static initializer registering the DetectLife effect factory.
// INIT PC1.2.1 0x009FEB70 XB1.2.1 0x82A0A768 PC1.2 0x009FE890 PC1.1 0x009D4540 PC1.0 0x009C3C90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0AC XB1.2.1 ? PC1.2 0x00B3C0AC PC1.1 0x00AFF201 PC1.0 0x00AE58D1 XB1.0 ?. Name src: inferred
bool g_bDetectLifeEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::DETECT_LIFE, DetectLifeEffect::Instantiate);

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006A2D90 XB1.2.1 0x8244B0A0 PC1.2 0x006A2960 PC1.1 0x0067B1C0 PC1.0 0x0068B380 XB1.0 ?.
void ChameleonEffect::Update(float afSecondsElapsed)
{
    ValueModifierEffect::Update(afSecondsElapsed);
}
