#include "NativeMods/GameActions.h"
// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/ValueModifierEffect.cpp).
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include <stdio.h>
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#include "TESShared/ActorValue.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESSaveLoadGame.h"

// GLOBAL PC1.2.1 0x00B38D28 XB1.2.1 ? PC1.2 0x00B38D28 PC1.1 0x00AF7B70 PC1.0 0x00ADEBC0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sYour;
// GLOBAL PC1.2.1 0x00B38E00 XB1.2.1 ? PC1.2 0x00B38E00 PC1.1 0x00AF7BE8 PC1.0 0x00ADF730 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sAttributeDamaged;
// GLOBAL PC1.2.1 0x00B38E08 XB1.2.1 ? PC1.2 0x00B38E08 PC1.1 0x00AF83B0 PC1.0 0x00ADE7E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sAttributeDrained;

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006A82F0 XB1.2.1 0x824664A8 PC1.2 0x006A7EA0 PC1.1 0x0068FBB0 PC1.0 0x0068FDE0 XB1.0 ?.
ValueModifierEffect::ValueModifierEffect(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
    : ActiveEffect(apCaster, apSpell, apEffect)
{
    auto* setting = apEffect->GetEffectSetting();
    UInt32 av = setting->IsFlagSet(EffectSetting::FIXED_ACTOR_VALUE)
        ? setting->GetAssociatedItemID() : UInt32(apEffect->GetActorValueIndex());
    eWhichActorValue = static_cast<ActorValue::Index>(
        NativeMods::MagicEffectValue(VIB_MAGIC_ACTOR_VALUE, av, setting, apEffect, apSpell));
    if (apEffect->GetEffectSetting()->IsFlagSet(EffectSetting::NO_MAGNITUDE))
        fMagnitude = 1.0f;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A8350 XB1.2.1 0x82466538 PC1.2 0x006A7F00 PC1.1 0x0068FC10 PC1.0 0x0068FE40 XB1.0 ?.
ActiveEffect* ValueModifierEffect::Copy()
{
    ValueModifierEffect* presult = new ValueModifierEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A81B0 XB1.2.1 0x824665C0 PC1.2 0x006A7D60 PC1.1 0x0068FA80 PC1.0 0x0068FCB0 XB1.0 ?.
void ValueModifierEffect::CopyData(ActiveEffect* apDestination)
{
    ActiveEffect::CopyData(apDestination);
    ValueModifierEffect* pvme = dynamic_cast<ValueModifierEffect*>(apDestination);
    if (pvme) {
        pvme->eWhichActorValue = eWhichActorValue;
        pvme->defaultPartResolved = defaultPartResolved;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A81F0 XB1.2.1 0x82466688 PC1.2 0x006A7DA0 PC1.1 0x0068FAC0 PC1.0 0x0068FCF0 XB1.0 ?.
bool ValueModifierEffect::CheckTarget(MagicTarget* apTarget)
{
    Actor* pActor;
    return apTarget && (pActor = apTarget->GetTargetAsActor()) != 0 && !pActor->IsDead(false);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool InRange(UInt32 value, UInt32 low, UInt32 high)
{
    return value >= low && value <= high;
}

// Tells the player that a harmful effect lowered an attribute or skill.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A83D0 XB1.2.1 0x824666E8 PC1.2 0x006A7F80 PC1.1 0x0068FC80 PC1.0 0x0068FEB0 XB1.0 ?.
void ValueModifierEffect::ShowAttributeReductionMessage()
{
    if (pTarget != pPlayer)
        return;
    if (!ActorValue::IsAttribute(pEffect->data.iActorValue) && !ActorValue::IsSkill(pEffect->data.iActorValue))
        return;
    if (!this->pEffect->IsHostile())
        return;
    if (pSpell->GetSpellType() == MagicSystem::ABILITY)
        return;
    if (!pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::DETRIMENTAL))
        return;
    bool brecover = pEffect->pEffectSetting->IsFlagSet(EffectSetting::RECOVER) || FromWornEnchantment();
    const char* pType = brecover ? sAttributeDrained.uValue.str : sAttributeDamaged.uValue.str;
    ActorValue::Index eAV = (ActorValue::Index)pEffect->data.iActorValue;
    const char* pYour = sYour.uValue.str;
    char buffer[200];
    sprintf(buffer, "%s %s %s", pYour, ActorValue::GetActorValueName(eAV), pType);
    Interface::ShowText(buffer, 0, 1, 3.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006292C0 XB1.2.1 0x824451D8 PC1.2 0x00629090 PC1.1 0x00676270 PC1.0 0x00676590 XB1.0 ?.
void ValueModifierEffect::SetActorValue(ActorValue::Index aeWhichActorValue)
{
    this->eWhichActorValue = aeWhichActorValue;
    defaultPartResolved = false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00780F70 XB1.2.1 0x825DCE00 PC1.2 0x0093BAE0 PC1.1 0x0061B910 PC1.0 0x00948F80 XB1.0 ?.
ActorValue::Index ValueModifierEffect::GetActorValue()
{
    return (ActorValue::Index)eWhichActorValue;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A86F0 XB1.2.1 0x82466880 PC1.2 0x006A82A0 PC1.1 0x0068FF40 PC1.0 0x00690170 XB1.0 ?.
void ValueModifierEffect::Start()
{
    Actor* pActor = GetTarget() ? pTarget->GetTargetAsActor() : 0;
    if (pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::DETRIMENTAL))
    {
        fMagnitude = -fMagnitude;
        if (pActor && GetActorValue() == ActorValue::HEALTH && this->pEffect->data.iRange)
        {
            Actor* pcasterActor = GetCaster() ? pCaster->GetCasterAsActor() : 0;
            this->fMagnitude = pActor->DifficultyLevelAdjustHealthModifier(this->fMagnitude, pcasterActor);
        }
    }
    if ((pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::RECOVER))
        || (GetDuration() == 0.0f && !FromWornEnchantment()))
    {
        float amount = CheckAdjustNoNegativeMagnitude(fMagnitude);
        fMagnitude = amount;
        ModifyActorValue(pActor, amount);
        if (eWhichActorValue == ActorValue::ENDURANCE && fMagnitude < 0.0f && pActor->GetActorFloatValue(ActorValue::HEALTH) <= 1.0f)
        {
            Actor* pcasterActor = GetCaster() ? this->pCaster->GetCasterAsActor() : 0;
            pActor->Kill(pcasterActor, 0.0f);
        }
    }
    ShowAttributeReductionMessage();
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A8800 XB1.2.1 0x82466A60 PC1.2 0x006A83B0 PC1.1 0x00690040 PC1.0 0x00690270 XB1.0 ?.
void ValueModifierEffect::Update(float afSecondsElapsed)
{
    if (pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::RECOVER))
        return;
    Actor* pActor = GetTarget() ? pTarget->GetTargetAsActor() : 0;
    if (FromWornEnchantment() || fDuration > 0.0f || eSpellType == MagicSystem::ABILITY)
    {
        ModifyActorValue(pActor, (fMagnitude * afSecondsElapsed));
        if (eWhichActorValue == ActorValue::ENDURANCE && this->fMagnitude < 0.0f && pActor->GetActorFloatValue(ActorValue::HEALTH) <= 1.0f)
        {
            Actor* pcasterActor = GetCaster() ? pCaster->GetCasterAsActor() : 0;
            pActor->Kill(pcasterActor, 0.0f);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A88D0 XB1.2.1 0x82466BD0 PC1.2 0x006A8480 PC1.1 0x00690100 PC1.0 0x00690330 XB1.0 ?.
void ValueModifierEffect::Finish()
{
    if (!(pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::RECOVER)))
        return;
    Actor* pActor = GetTarget() ? pTarget->GetTargetAsActor() : 0;
    if (!pActor) return;
    if (ModifierPart(pActor) != VIB_PART_DEFAULT || UInt32(eWhichActorValue) >= ActorValue::ACTOR_VALUE_COUNT) {
        ModifyActorValue(pActor, -fMagnitude);
        return;
    }
    if (fMagnitude > 0.0f)
    {
        float adjust = CheckAdjustNoNegativeMagnitude(-this->fMagnitude) + this->fMagnitude;
        if (GetActorValue() == ActorValue::HEALTH)
        {
            if (pActor->GetHealth() + adjust <= fMagnitude + 1.0f)
                adjust += 1.0f;
        }
        pActor->GameModActorValue((ActorValue::Index)eWhichActorValue, adjust, GetCaster() ? GetCaster()->GetCasterAsActor() : 0);
    }
    ModifyActorValue(pActor, -fMagnitude);
    if (pActor->IsDead(false))
    {
        if (this->eWhichActorValue == ActorValue::HEALTH || this->eWhichActorValue == ActorValue::ENDURANCE)
        {
            float health = (float)pActor->GetActorValue(ActorValue::HEALTH);
            if (health > 0.0f)
                pActor->GameModActorValue(ActorValue::HEALTH, -health, 0);
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A84D0 XB1.2.1 0x82466D88 PC1.2 0x006A8080 PC1.1 0x0068FD70 PC1.0 0x0068FFA0 XB1.0 ?.
void ValueModifierEffect::ModifyActorValue(Actor* apActor, float afModifier)
{
    if (!apActor)
        return;
    int part = ModifierPart(apActor);
    if (UInt32(eWhichActorValue) >= ActorValue::ACTOR_VALUE_COUNT) {
#ifdef VIBLIVION_OBSE
        if (part == VIB_PART_DEFAULT) {
            bool recover = GetEffectSetting()->IsFlagSet(EffectSetting::RECOVER);
            part = recover ? VIB_PART_MAX : VIB_PART_DAMAGE;
            if (recover && apActor->IsPc() && eSpellType == MagicSystem::ABILITY) part = VIB_PART_BASE;
        }
        static const char* const components[] = {"max", "offset", "damage", "base"};
        OBSEHooks::ModifyCustomActorValue(apActor, eWhichActorValue, components[part], afModifier);
#endif
        return;
    }
    switch (part) {
    case VIB_PART_MAX: apActor->MagicModActorValue(eWhichActorValue, afModifier, nullptr); return;
    case VIB_PART_OFFSET: apActor->ScriptModActorValue(eWhichActorValue, afModifier, nullptr); return;
    case VIB_PART_DAMAGE: apActor->GameModActorValue(eWhichActorValue, afModifier, nullptr); return;
    case VIB_PART_BASE: apActor->ModActorBaseValue(eWhichActorValue, afModifier); return;
    }
    if (apActor->IsPc() && eSpellType == 4 && pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::RECOVER))
    {
        apActor->ModActorBaseValue((ActorValue::Index)eWhichActorValue, afModifier);
        return;
    }
    Actor* pcasterActor = GetCaster() ? pCaster->GetCasterAsActor() : 0;
    if (!this->pEffect->data.iRange || !this->pEffect->IsHostile())
        pcasterActor = 0;
    if (pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::RECOVER))
    {
        apActor->MagicModActorValue((ActorValue::Index)this->eWhichActorValue, afModifier, pcasterActor);
        return;
    }
    if (afModifier < 0.0f && eWhichActorValue != ActorValue::FATIGUE)
    {
        float fnewValue = apActor->GetActorFloatValue((ActorValue::Index)eWhichActorValue) + afModifier;
        if (fnewValue < 0.0f)
            afModifier = afModifier - fnewValue;
    }
    apActor->GameModActorValue((ActorValue::Index)eWhichActorValue, afModifier, pcasterActor);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void ValueModifierEffect::Revert(class Actor *)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A85F0 XB1.2.1 0x82466F08 PC1.2 0x006A81A0 PC1.1 0x0068FE60 PC1.0 0x00690090 XB1.0 ?.
bool ValueModifierEffect::IsCausingDamage()
{
    return eWhichActorValue == ActorValue::HEALTH
        && (pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::DETRIMENTAL) ? true : false)
        && !(this->pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::RECOVER) ? true : false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A8620 XB1.2.1 0x82466F48 PC1.2 0x006A81D0 PC1.1 0x0068FE80 PC1.0 0x006900B0 XB1.0 ?.
void ValueModifierEffect::FinishInitLoadGame(Actor* apActor)
{
    ActiveEffect::FinishInitLoadGame(apActor);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x5F && pSaveLoadGame->GetCurrentVersion() < 0x62 && GetTarget())
    {
        Actor* ptarget = this->pTarget->GetTargetAsActor();
        if (ptarget && ptarget->IsPc() && FromWornEnchantment()
            && (pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::RECOVER)))
        {
            Actor* pcaster;
            if (GetCaster())
                pcaster = this->pCaster->GetCasterAsActor();
            else
                pcaster = 0;
            float amount = fMagnitude;
            ptarget->ModActorBaseValue(GetActorValue(), -amount);
            amount = this->fMagnitude;
            ptarget->MagicModActorValue(GetActorValue(), amount, pcaster);
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A8220 XB1.2.1 0x824670A0 PC1.2 0x006A7DD0 PC1.1 0x0068FAF0 PC1.0 0x0068FD20 XB1.0 ?.
float ValueModifierEffect::CheckAdjustNoNegativeMagnitude(float afMagnitude)
{
    float fresult = afMagnitude;
    if ((ActorValue::IsAttribute(GetActorValue()) || ActorValue::IsDerivedAttribute(GetActorValue()) || ActorValue::IsSkill(GetActorValue()))
        && GetActorValue() != ActorValue::FATIGUE
        && pEffect->GetEffectSetting()->GetEffectID() != 'EHBA'
        && afMagnitude <= 0.0f)
    {
        Actor* ptarget = GetTarget() ? pTarget->GetTargetAsActor() : 0;
        float fnew = ptarget->GetActorFloatValue(GetActorValue()) + afMagnitude;
        if (fnew < 0.0f)
            fresult = afMagnitude - fnew;
    }
    return fresult;
}


// Keep the original component for ticks, magnitude edits, and reversal after a save/load.
// ActiveEffect already copies and serializes iFlags. Older saves resolve on first use.
int ValueModifierEffect::ModifierPart(Actor* actor)
{
    constexpr unsigned shift = 16, mask = 7u << shift;
    unsigned saved = (UInt32(iFlags) & mask) >> shift;
    if (saved >= 1 && saved <= 5) return int(saved) - 2;
    if (defaultPartResolved) return VIB_PART_DEFAULT;
    bool resolved = false;
    int part = int(NativeMods::MagicEffectValue(VIB_MAGIC_MODIFIER_PART, VIB_PART_DEFAULT,
        GetEffectSetting(), pEffect, pSpell, actor, &resolved));
    // If a provider failed, persist the actual choice, even the fallback. A later
    // retry (including after reload) must never reverse a different component.
    defaultPartResolved = resolved && part == VIB_PART_DEFAULT;
    if (!defaultPartResolved)
        iFlags = (UInt32(iFlags) & ~mask) | (UInt32(part + 2) << shift);
    return part;
}

void ValueModifierEffect::SetAppliedMagnitude(float value)
{
    float delta = value - GetMagnitude();
    SetMagnitude(value);
    if (IsStarted() && GetEffectSetting()->IsFlagSet(EffectSetting::RECOVER))
        ModifyActorValue(GetTarget()->GetTargetAsActor(), delta);
}
