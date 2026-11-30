// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/SunDamageEffect.cpp).
#include "BSShader/BSShaderManager.h"
#include "BSShader/HDRShader.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/SunDamageEffect.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/Renderer.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/TES.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESWeather.h"
#include "BSShader/BlurShader.h"
#include "BSShader/BSShader.h"

// GLOBAL PC1.2.1 0x00B15EB0 XB1.2.1 ? PC1.2 0x00B15EB0 PC1.1 0x00AD6588 PC1.0 0x00AC0F98 XB1.0 ?. Name src: OR PDB
float SunDamageEffect::fPlayerPainCountdown = 3.4028234663852886e+38f;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A67E0 XB1.2.1 0x82464640 PC1.2 0x006A6390 PC1.1 0x0068E580 PC1.0 0x0068E7E0 XB1.0 ?.
ActiveEffect* SunDamageEffect::Copy()
{
    SunDamageEffect* presult = new SunDamageEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    presult->fGlowEffect = fGlowEffect;
    presult->bHitEffectApplied = bHitEffectApplied;
    presult->bDoNotTakeDamageNextUpdate = bDoNotTakeDamageNextUpdate;
    return presult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A7260 XB1.2.1 0x82464E60 PC1.2 0x006A6E10 PC1.1 0x0068EA70 PC1.0 0x0068ECD0 XB1.0 ?.
bool SunDamageEffect::IsCausingDamage()
{
    if (pTarget == pPlayer && SunDamageEffect::GetDamageAmount() > 0.01f)
        return true;
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A6C90 XB1.2.1 0x824650F8 PC1.2 0x006A6840 PC1.1 0x0068E850 PC1.0 0x0068EAB0 XB1.0 ?.
UInt16 SunDamageEffect::GetSaveSize(Actor* apActor)
{
    UInt16 isize = ActiveEffect::GetSaveSize(apActor);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
        isize += 4;
    return isize;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A6CB0 XB1.2.1 0x82465138 PC1.2 0x006A6860 PC1.1 0x0068E870 PC1.0 0x0068EAD0 XB1.0 ?.
void SunDamageEffect::SaveGame(Actor* apActor)
{
    ActiveEffect::SaveGame(apActor);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
    pSaveLoadGame->SaveGameData(&fGlowEffect, 4);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A6CE0 XB1.2.1 0x82465188 PC1.2 0x006A6890 PC1.1 0x0068E8A0 PC1.0 0x0068EB00 XB1.0 ?.
void SunDamageEffect::LoadGame(Actor* apActor)
{
    ActiveEffect::LoadGame(apActor);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
    pSaveLoadGame->LoadGameData(&fGlowEffect, 4);
}

// Sun damage glare parameters. Names unknown.

// Resets the sun damage glare.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A6920 XB1.2.1 0x82464B18 PC1.2 0x006A64D0 PC1.1 0x0068E8D0 PC1.0 0x0068EB30 XB1.0 ?.
void SunDamageEffect::UpdateHitEffect(bool abDamaging)
{
    TESEffectShader* pEffectData = pEffect->GetEffectSetting()->GetEffectShader();
    if (!pEffectData || !GetTarget() || eSpellType != 4)
        return;
    if (abDamaging)
    {
        if (pHitEffects && !pHitEffects->IsEmpty())
            return;
        if (this->pHitEffects)
        {
            pHitEffects->RemoveAll();
            delete pHitEffects;
            pHitEffects = 0;
        }
        MagicShaderHitEffect* peffect = new MagicShaderHitEffect(this->pTarget->GetTargetStatsObject(), pEffectData, -1.0f);
        if (peffect->Init())
        {
            g_processManager.AddTempEffect(peffect);
            pHitEffects = new BSSimpleList<MagicHitEffect*>(peffect);
            peffect->SetActiveEffect(this);
        }
        else
            delete peffect;
    }
    else if (pHitEffects)
    {
        for (BSSimpleList<MagicHitEffect*>* plist = pHitEffects; plist && !(plist->IsEmpty()); plist = plist->m_pkNext)
        {
            MagicHitEffect* pEffect = plist->m_item;
            pEffect->SetFinished(1);
            pEffect->SetActiveEffect(0);
        }
        pHitEffects->RemoveAll();
        delete pHitEffects;
        pHitEffects = 0;
        g_processManager.FinishMagicShaderHitEffect(pTarget->GetTargetStatsObject(), pEffectData);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A6AA0 XB1.2.1 0x82464D80 PC1.2 0x006A6650 PC1.1 0x0068E630 PC1.0 0x0068E890 XB1.0 ?.
void SunDamageEffect::Finish()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    if (BSShaderManager::bHDR)
        HDRShader::fBrightMult = 1.0f;
    else
#endif
        BSShaderManager::SetImageSpaceGlowParam(Renderer::iIniBlendType.uValue.u, Renderer::iIniBlurPasses.uValue.u, Renderer::fIniBlurRadius.uValue.f, Renderer::fIniAlphaAddInterior.uValue.f, Renderer::fIniAlphaAddExterior.uValue.f, Renderer::iIniBlurTexSize.uValue.u);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A6D10 XB1.2.1 0x82465208 PC1.2 0x006A68C0 PC1.1 - PC1.0 - XB1.0 ?.
void SunDamageEffect::FinishInitLoadGame(Actor* apActor)
{
    ActiveEffect::FinishInitLoadGame(apActor);
    if (!bStarted || !(fGlowEffect > 1.0f))
        return;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    if (BSShaderManager::bHDR)
    {
        float value = fGlowEffect / 1.5f;
        HDRShader::fBrightMult = 1.0f > value ? 1.0f : value;
    }
    else
#endif
        BSShaderManager::SetImageSpaceGlowParam(Renderer::iIniBlendType.uValue.u, Renderer::iIniBlurPasses.uValue.u, Renderer::fIniBlurRadius.uValue.f, Renderer::fIniAlphaAddInterior.uValue.f * fGlowEffect, Renderer::fIniAlphaAddExterior.uValue.f * fGlowEffect, Renderer::iIniBlurTexSize.uValue.u);
}

// GLOBAL PC1.2.1 0x00B37FB8 XB1.2.1 ? PC1.2 0x00B37FB8 PC1.1 0x00AF74B8 PC1.0 0x00ADE5B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicSunDamageScreenGlowMult;
// GLOBAL PC1.2.1 0x00B37FC0 XB1.2.1 ? PC1.2 0x00B37FC0 PC1.1 0x00AF7528 PC1.0 0x00ADE2E8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicSunDamageScreenGlowRateUp;
// GLOBAL PC1.2.1 0x00B37FC8 XB1.2.1 ? PC1.2 0x00B37FC8 PC1.1 0x00AF7244 PC1.0 0x00ADE340 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicSunDamageScreenGlowRateDown;
// GLOBAL PC1.2.1 0x00B37FD0 XB1.2.1 ? PC1.2 0x00B37FD0 PC1.1 0x00AF71FC PC1.0 0x00ADE318 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicSunDamagePainTimer;
// GLOBAL PC1.2.1 0x00B37FD8 XB1.2.1 ? PC1.2 0x00B37FD8 PC1.1 0x00AF73CC PC1.0 0x00ADE570 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicSunDamagePainInitialDelay;

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006A6DE0 XB1.2.1 0x82464750 PC1.2 0x006A6990 PC1.1 0x0068EAA0 PC1.0 0x0068ED00 XB1.0 ?.
void SunDamageEffect::Update(float afSecondsElapsed)
{
    if (bDoNotTakeDamageNextUpdate)
    {
        bDoNotTakeDamageNextUpdate = 0;
        return;
    }
    if (!GetTarget() || !GetTarget()->GetTargetStatsObject())
        return;
    TESObjectREFR* pref = this->pTarget->GetTargetStatsObject();
    TESObjectCELL* pcell = pref->GetParentCell();
    if (pref->GetInterior() && (!pcell || !pcell->GetFakeExterior()))
    {
        UpdateHitEffect(false);
        if (pref != pPlayer)
            return;
        SunDamageEffect::fPlayerPainCountdown = *fMagicSunDamagePainInitialDelay.GetFloatPtr();
        if (!(fGlowEffect > 1.0f))
            return;
        float fade = NiMax(1.0f, (float)(fGlowEffect - *fMagicSunDamageScreenGlowRateDown.GetFloatPtr() * afSecondsElapsed));
        fGlowEffect = fade;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
        if (BSShaderManager::bHDR)
            HDRShader::fBrightMult = NiMax(1.0f, (float)(fGlowEffect / 1.5f));
        else
#endif
            BSShaderManager::SetImageSpaceGlowParam(Renderer::iIniBlendType.uValue.u, Renderer::iIniBlurPasses.uValue.u, Renderer::fIniBlurRadius.uValue.f, Renderer::fIniAlphaAddInterior.uValue.f * fGlowEffect, Renderer::fIniAlphaAddExterior.uValue.f * fGlowEffect, Renderer::iIniBlurTexSize.uValue.u);
    }
    else
    {
        float fdamage = SunDamageEffect::GetDamageAmount();
        UpdateHitEffect(fdamage > 0.01f);
        if (pref != pPlayer)
            return;
        if (fdamage > 0.01f)
        {
            pPlayer->DoDamage(fdamage * afSecondsElapsed, 0.0f, 0);
            if (SunDamageEffect::fPlayerPainCountdown < 0.0f)
            {
                pPlayer->TriggerPain(true, true);
                SunDamageEffect::fPlayerPainCountdown = *fMagicSunDamagePainTimer.GetFloatPtr();
            }
            else if (SunDamageEffect::fPlayerPainCountdown == 3.4028234663852886e+38f)
                SunDamageEffect::fPlayerPainCountdown = *fMagicSunDamagePainInitialDelay.GetFloatPtr();
            SunDamageEffect::fPlayerPainCountdown -= afSecondsElapsed;
        }
        Sky* psky = tes->GetSky();
        float fweatherScale = psky->GetCurrentWeather() ? psky->GetCurrentWeather()->GetWeatherData(TESWeather::WD_SUN_DAMAGE, 1.0f, 0.0f) : 0.0f;
        if (psky->GetLastWeather())
        {
            float fratio = psky->GetCurrentWeatherPct();
            float weighted = fweatherScale * fratio;
            fweatherScale = psky->GetLastWeather()->GetWeatherData(TESWeather::WD_SUN_DAMAGE, 1.0f, 0.0f) * (1.0f - fratio) + weighted;
        }
        float ftargetGlowMult = 1.0f + (fMagicSunDamageScreenGlowMult.uValue.f - 1.0f) * fweatherScale;
        if (fGlowEffect < ftargetGlowMult)
        {
            float fade = NiMin(ftargetGlowMult, fGlowEffect + afSecondsElapsed * *fMagicSunDamageScreenGlowRateUp.GetFloatPtr());
            fGlowEffect = fade;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
            if (BSShaderManager::bHDR)
                HDRShader::fBrightMult = NiMax(1.0f, (float)(fGlowEffect / 1.5f));
            else
#endif
                BSShaderManager::SetImageSpaceGlowParam(Renderer::iIniBlendType.uValue.u, Renderer::iIniBlurPasses.uValue.u, Renderer::fIniBlurRadius.uValue.f, Renderer::fIniAlphaAddInterior.uValue.f * fGlowEffect, Renderer::fIniAlphaAddExterior.uValue.f * fGlowEffect, Renderer::iIniBlurTexSize.uValue.u);
        }
        else if (fGlowEffect > ftargetGlowMult)
        {
            float fade = NiMax(ftargetGlowMult, (float)(fGlowEffect - *fMagicSunDamageScreenGlowRateDown.GetFloatPtr() * afSecondsElapsed));
            fGlowEffect = fade;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
            if (BSShaderManager::bHDR)
                HDRShader::fBrightMult = NiMax(1.0f, (float)(fGlowEffect / 1.5f));
            else
#endif
                BSShaderManager::SetImageSpaceGlowParam(Renderer::iIniBlendType.uValue.u, Renderer::iIniBlurPasses.uValue.u, Renderer::fIniBlurRadius.uValue.f, Renderer::fIniAlphaAddInterior.uValue.f * fGlowEffect, Renderer::fIniAlphaAddExterior.uValue.f * fGlowEffect, Renderer::iIniBlurTexSize.uValue.u);
        }
    }
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A6890 XB1.2.1 0x82464DD8 PC1.2 0x006A6440 PC1.1 0x0068E670 PC1.0 0x0068E8D0 XB1.0 ?.
ActiveEffect* SunDamageEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new SunDamageEffect(apCaster, apSpell, apEffect);
}

// Static initializer registering the SunDamage effect factory.
// INIT PC1.2.1 0x009FED80 XB1.2.1 0x82A0AB80 PC1.2 0x009FEAA0 PC1.1 0x009D6F30 PC1.0 0x009C6260 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0E8 XB1.2.1 ? PC1.2 0x00B3C0E8 PC1.1 0x00AFFC5C PC1.0 0x00AE6224 XB1.0 ?. Name src: inferred
bool g_bSunDamageEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::SUN_DAMAGE, SunDamageEffect::Instantiate);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A6AF0 XB1.2.1 0x82464EC0 PC1.2 0x006A66A0 PC1.1 0x0068E6F0 PC1.0 0x0068E950 XB1.0 ?.
float SunDamageEffect::GetDamageAmount()
{
    MagicTarget* pTarget = this->pTarget;
    if (GetTarget())
    {
        TESObjectREFR* pref = pTarget->GetTargetStatsObject();
        if (pref)
        {
            TESObjectCELL* pcell = pref->GetParentCell();
            if (!pref->GetInterior() || (pcell && pcell->GetFakeExterior()))
            {
                Sky* psky = tes->GetSky();
                float ftimeOfDay = psky->GetCurrentGameHour();
                float fsunriseTime = psky->GetSunriseBegin();
                float fsunsetTime = psky->GetSunsetEnd();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                float fweatherScale = psky->pCurrentWeather ? psky->GetCurrentWeather()->GetWeatherDataRaw(TESWeather::WD_SUN_DAMAGE) * (1.0f / 255.0f) : 0.0f;
                if (psky->GetLastWeather())
                {
                    float fratio = psky->GetCurrentWeatherPct();
                    fweatherScale = (1.0f - fratio) * psky->GetLastWeather()->GetWeatherDataRaw(TESWeather::WD_SUN_DAMAGE) * (1.0f / 255.0f) + fweatherScale * fratio;
                }
                bool bunderWater = false;
                if (pref->GetParentCell()->HasWater())
                {
                    float fWater = pref->GetParentCell()->GetWaterHeight();
                    if (fWater >= pref->GetLocationOnReference().z)
                        bunderWater = true;
                }
#else
                float fweatherScale = psky->pCurrentWeather
                    ? psky->GetCurrentWeather()->GetWeatherData(TESWeather::WD_SUN_DAMAGE, 1.0f, 0.0f)
                    : 0.0f;
                if (psky->GetLastWeather())
                {
                    float fratio = psky->GetCurrentWeatherPct();
                    float fOther = psky->GetLastWeather()->GetWeatherData(TESWeather::WD_SUN_DAMAGE, 1.0f, 0.0f);
                    float fWeighted = fweatherScale * fratio;
                    fweatherScale = fOther * (1.0f - fratio) + fWeighted;
                }
                bool bunderWater = false;
                if (pref->GetParentCell()->HasWater())
                {
                    double dWater = pref->GetParentCell()->GetWaterHeight();
                    if (pref->GetLocationOnReference().z <= dWater)
                        bunderWater = true;
                }
#endif
                float fMagnitude = this->fMagnitude;
                return MagicFormulas::CalcSunDamage(fMagnitude, ftimeOfDay, fsunriseTime, fsunsetTime, true, fweatherScale, bunderWater);
            }
        }
    }
    return 0.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006A8A90 XB1.2.1 ? PC1.2 F0x006A4820 PC1.1 0x0068E620 PC1.0 0x0068E880 XB1.0 ?.
void SunDamageEffect::CopyData(ActiveEffect* apDestination)
{
    ActiveEffect::CopyData(apDestination);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006A8AA0 XB1.2.1 ? PC1.2 F0x006935D0 PC1.1 F0x006902A0 PC1.0 F0x00679450 XB1.0 ?.
bool SunDamageEffect::CheckTarget(MagicTarget* apTarget)
{
    return dynamic_cast<Character*>(apTarget) != 0;
}

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
SunDamageEffect::~SunDamageEffect()
{
}
