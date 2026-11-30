// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/ShieldEffect.cpp).
#include "Oblivion/AI/Actor.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/ShieldEffect.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/TESSaveLoadGame.h"

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006A4870 XB1.2.1 0x82462010 PC1.2 0x006A4410 PC1.1 0x0068C970 PC1.0 0x0068CBA0 XB1.0 ?.
ShieldEffect::ShieldEffect(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
    : ValueModifierEffect(apCaster, apSpell, apEffect)
{
    if (apEffect->data.iEffectID != 'DLHS')
    {
        UInt32 value = apEffect->data.iActorValue;
        eWhichActorValue = (ActorValue::Index)value;
        eAdditionalActorValue = ActorValue::DEFEND_BONUS;
    }
    else
        this->eAdditionalActorValue = ActorValue::ACTOR_VALUE_COUNT;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A48C0 XB1.2.1 0x82462088 PC1.2 0x006A4460 PC1.1 0x0068C9C0 PC1.0 0x0068CC10 XB1.0 ?.
ActiveEffect* ShieldEffect::Copy()
{
    ShieldEffect* presult = new ShieldEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A4830 XB1.2.1 0x82462110 PC1.2 0x006A43D0 PC1.1 0x0068C8B0 PC1.0 0x0068CAE0 XB1.0 ?.
void ShieldEffect::CopyData(ActiveEffect* apDestination)
{
    ValueModifierEffect::CopyData(apDestination);
    ShieldEffect* pvme = dynamic_cast<ShieldEffect*>(apDestination);
    if (pvme)
        pvme->eAdditionalActorValue = eAdditionalActorValue;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A4AD0 XB1.2.1 0x82462178 PC1.2 0x006A4670 PC1.1 0x0068CB20 PC1.0 0x0068CD70 XB1.0 ?.
void ShieldEffect::Start()
{
    ValueModifierEffect::Start();
    if ((pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::RECOVER)) || fDuration == 0.0f)
    {
        Actor* pActor = GetTarget() ? GetTarget()->GetTargetAsActor() : 0;
        ModifyAdditionalActorValue(pActor, fMagnitude);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A4B30 XB1.2.1 0x824621F8 PC1.2 0x006A46D0 PC1.1 0x0068CB70 PC1.0 0x0068CDC0 XB1.0 ?.
void ShieldEffect::Update(float afSecondsElapsed)
{
    ValueModifierEffect::Update(afSecondsElapsed);
    if (!(pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::RECOVER)))
    {
        Actor* pActor = GetTarget() ? pTarget->GetTargetAsActor() : 0;
        if (fDuration > 0.0f || eSpellType == MagicSystem::ABILITY)
        {
            afSecondsElapsed = fMagnitude * afSecondsElapsed;
            ModifyAdditionalActorValue(pActor, afSecondsElapsed);
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A4BA0 XB1.2.1 0x82462298 PC1.2 0x006A4740 PC1.1 0x0068CBD0 PC1.0 0x0068CE20 XB1.0 ?.
void ShieldEffect::Finish()
{
    ValueModifierEffect::Finish();
    if (pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::RECOVER))
    {
        Actor* pActor = GetTarget() ? GetTarget()->GetTargetAsActor() : 0;
        ModifyAdditionalActorValue(pActor, -fMagnitude);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A49F0 XB1.2.1 0x82462308 PC1.2 0x006A4590 PC1.1 0x0068CA60 PC1.0 0x0068CCB0 XB1.0 ?.
void ShieldEffect::ModifyAdditionalActorValue(Actor* apActor, float afModifier)
{
    if (!apActor || eAdditionalActorValue == ActorValue::INT_END)
        return;
    if (eSpellType == 4)
    {
        apActor->ModActorBaseValue((ActorValue::Index)this->eAdditionalActorValue, afModifier);
        return;
    }
    if (pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::RECOVER))
    {
        apActor->MagicModActorValue((ActorValue::Index)this->eAdditionalActorValue, afModifier, 0);
        return;
    }
    if (afModifier < 0.0f && eWhichActorValue != ActorValue::FATIGUE)
    {
        float fnewValue = afModifier + apActor->GetActorFloatValue((ActorValue::Index)this->eWhichActorValue);
        if (fnewValue < 0.0f)
            afModifier = afModifier - fnewValue;
    }
    apActor->GameModActorValue((ActorValue::Index)this->eAdditionalActorValue, afModifier, 0);
}

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
ShieldEffect::~ShieldEffect()
{
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A4970 XB1.2.1 0x82462410 PC1.2 0x006A4510 PC1.1 0x0068C8F0 PC1.0 0x0068CB20 XB1.0 ?.
UInt16 ShieldEffect::GetSaveSize(Actor* apActor)
{
    UInt16 isize = ActiveEffect::GetSaveSize(apActor);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6E)
        isize += 4;
    return isize;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006A3680 XB1.2.1 ? PC1.2 F0x00693A30 PC1.1 F0x0068B120 PC1.0 F0x0068CBF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006A4990 XB1.2.1 0x82462450 PC1.2 0x006A4530 PC1.1 0x0068C910 PC1.0 0x0068CB40 XB1.0 ?.
void ShieldEffect::SaveGame(Actor* apActor)
{
    ActiveEffect::SaveGame(apActor);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6E)
    pSaveLoadGame->SaveGameData(&eAdditionalActorValue, 4);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A49C0 XB1.2.1 0x824624A0 PC1.2 0x006A4560 PC1.1 0x0068C940 PC1.0 0x0068CB70 XB1.0 ?.
void ShieldEffect::LoadGame(Actor* apActor)
{
    ActiveEffect::LoadGame(apActor);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6E)
    pSaveLoadGame->LoadGameData(&eAdditionalActorValue, 4);
}
