// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/MagicItem.cpp).
#include "TESShared/Magic/MagicSystem.h"
#ifdef VIBLIVION_OBSE
#include "TESShared/Magic/MagicExtensions.h"
#endif
#include <float.h>
#include <intrin.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "TESShared/MessageHandler.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/BSString.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESAnimation.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectWEAP.h"
#include <time.h>
#include <windows.h>


// FUNCTION PC1.2.1 0x00412AE0 XB1.2.1 ? PC1.2 0x00412B70 PC1.1 0x004123C0 PC1.0 0x00412570 XB1.0 ?.
MagicItem::MagicItem()
{
}

// Rounds a float through a CRT call.

// FUNCTION PC1.2.1 0x0041A5A0 XB1.2.1 0x8212D2A8 PC1.2 0x0041A360 PC1.1 0x00419D70 PC1.0 0x00419EC0 XB1.0 ?.
MagicItem::~MagicItem()
{
    RemoveAllEffects();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00419A20 XB1.2.1 0x8212D300 PC1.2 0x004197E0 PC1.1 0x00418720 PC1.0 0x00418850 XB1.0 ?.
UInt32 MagicItem::GetMagicItemFormID()
{
    MagicItemForm* pmagicItemForm = dynamic_cast<MagicItemForm*>(this);
    MagicItemObject* pmagicItemObject = dynamic_cast<MagicItemObject*>(this);
    if (pmagicItemForm)
        return pmagicItemForm->GetFormID();
    if (pmagicItemObject)
        return pmagicItemObject->GetFormID();
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004199C0 XB1.2.1 0x8212D388 PC1.2 0x00419780 PC1.1 0x00418770 PC1.0 0x004188A0 XB1.0 ?.
MagicItem* MagicItem::GetMagicItemByNumericID(UInt32 aiFormID)
{
    TESForm* pform = TESForm::GetFormByNumericID(aiFormID);
    if (pform)
    {
        MagicItemForm* pmagicItemForm = dynamic_cast<MagicItemForm*>(pform);
        MagicItemObject* pmagicItemObject = dynamic_cast<MagicItemObject*>(pform);
        if (pmagicItemForm)
            return pmagicItemForm;
        if (pmagicItemObject)
            return pmagicItemObject;
    }
    return 0;
}


// Name settings of the magic item types, null-terminated.

// GLOBAL PC1.2.1 0x00B37DE8 XB1.2.1 ? PC1.2 0x00B37DE8 PC1.1 0x00AF7214 PC1.0 0x00ADE5E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicCasterSkillCostBase;

// GLOBAL PC1.2.1 0x00B37DF0 XB1.2.1 ? PC1.2 0x00B37DF0 PC1.1 0x00AF73E0 PC1.0 0x00ADE3A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicCasterSkillCostMult;

// INIT PC1.2.1 0x009DA080 XB1.2.1 0x829DBF48 PC1.2 0x009D9DA0 PC1.1 0x0099BAF0 PC1.0 0x00999C90 XB1.0 ?.
// DEST PC1.2.1 0x00A175E0 XB1.2.1 0x82A16F90 PC1.2 0x00A17300 PC1.1 0x009EF7F0 PC1.0 0x009DE1A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3351C XB1.2.1 ? PC1.2 0x00B3351C PC1.1 0x00AEB4C4 PC1.0 0x00AD579C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicCastOKText("sMagicCastOKText", "");

// INIT PC1.2.1 0x009DA0A0 XB1.2.1 0x829DBF88 PC1.2 0x009D9DC0 PC1.1 0x0099BB10 PC1.0 0x00999CB0 XB1.0 ?.
// DEST PC1.2.1 0x00A175F0 XB1.2.1 0x82A16FA0 PC1.2 0x00A17310 PC1.1 0x009EF800 PC1.0 0x009DE1B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33524 XB1.2.1 ? PC1.2 0x00B33524 PC1.1 0x00AEB4CC PC1.0 0x00AD57A4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicCastInsufficientMagicka("sMagicCastInsufficientMagicka", "You don't have enough Magicka");

// INIT PC1.2.1 0x009DA0C0 XB1.2.1 0x829DBFC8 PC1.2 0x009D9DE0 PC1.1 0x0099BB30 PC1.0 0x00999CD0 XB1.0 ?.
// DEST PC1.2.1 0x00A17600 XB1.2.1 0x82A16FB0 PC1.2 0x00A17320 PC1.1 0x009EF810 PC1.0 0x009DE1C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3352C XB1.2.1 ? PC1.2 0x00B3352C PC1.1 0x00AEB49C PC1.0 0x00AD5774 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicCastInsufficientSkill("sMagicCastInsufficientSkill", "Your Skill level is too low");

// INIT PC1.2.1 0x009DA0E0 XB1.2.1 0x829DC008 PC1.2 0x009D9E00 PC1.1 0x0099BB50 PC1.0 0x00999CF0 XB1.0 ?.
// DEST PC1.2.1 0x00A17610 XB1.2.1 0x82A16FC0 PC1.2 0x00A17330 PC1.1 0x009EF820 PC1.0 0x009DE1D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33534 XB1.2.1 ? PC1.2 0x00B33534 PC1.1 0x00AEB464 PC1.0 0x00AD573C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicCastSilenced("sMagicCastSilenced", "You are currently Silenced");

// INIT PC1.2.1 0x009DA100 XB1.2.1 0x829DC048 PC1.2 0x009D9E20 PC1.1 0x0099BB70 PC1.0 0x00999D10 XB1.0 ?.
// DEST PC1.2.1 0x00A17620 XB1.2.1 0x82A16FD0 PC1.2 0x00A17340 PC1.1 0x009EF830 PC1.0 0x009DE1E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3353C XB1.2.1 ? PC1.2 0x00B3353C PC1.1 0x00AEB4BC PC1.0 0x00AD5794 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicCastPowerUsed("sMagicCastPowerUsed", "You can only cast Powers once per day");

// INIT PC1.2.1 0x009DA120 XB1.2.1 0x829DC088 PC1.2 0x009D9E40 PC1.1 0x0099BB90 PC1.0 0x00999D30 XB1.0 ?.
// DEST PC1.2.1 0x00A17630 XB1.2.1 0x82A16FE0 PC1.2 0x00A17350 PC1.1 0x009EF840 PC1.0 0x009DE1F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33544 XB1.2.1 ? PC1.2 0x00B33544 PC1.1 0x00AEB4A4 PC1.0 0x00AD577C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicCastMultipleBoundEffects("sMagicCastMultipleBoundEffects", "You already have that kind of Bound Item");

// INIT PC1.2.1 0x009DA140 XB1.2.1 0x829DC0C8 PC1.2 0x009D9E60 PC1.1 0x0099BBB0 PC1.0 0x00999D50 XB1.0 ?.
// DEST PC1.2.1 0x00A17640 XB1.2.1 0x82A16FF0 PC1.2 0x00A17360 PC1.1 0x009EF850 PC1.0 0x009DE200 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3354C XB1.2.1 ? PC1.2 0x00B3354C PC1.1 0x00AEB48C PC1.0 0x00AD5764 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicCastRangedUnderwater("sMagicCastRangedUnderwater", "You cannot cast ranged spells underwater");

// Message shown when a spell can't be cast.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0041A4B0 XB1.2.1 0x8212F3C8 PC1.2 0x0041A270 PC1.1 0x00419C80 PC1.0 0x00419DD0 XB1.0 ?.
BSStringT<char> MagicItem::GetCannotCastString(MagicItem::CannotCastReason aeReason)
{
    switch (aeReason)
    {
    case MagicItem::NOCAST_MAGICKA:
        return BSStringT<char>(sMagicCastInsufficientMagicka.String());
    case MagicItem::NOCAST_SKILLCHECK:
        return BSStringT<char>(sMagicCastInsufficientSkill.String());
    case MagicItem::NOCAST_POWERUSED:
        return BSStringT<char>(sMagicCastPowerUsed.String());
    case MagicItem::NOCAST_SILENCED:
        return BSStringT<char>(sMagicCastSilenced.String());
    case MagicItem::NOCAST_MULTIPLEBOUNDEFFECTS:
        return BSStringT<char>(sMagicCastMultipleBoundEffects.String());
    case MagicItem::NOCAST_RANGEDUNDERWATER:
        return BSStringT<char>(sMagicCastRangedUnderwater.String());
    default:
        return BSStringT<char>(sMagicCastOKText.String());
    }
}

// INIT PC1.2.1 0x009DA160 XB1.2.1 0x829DC108 PC1.2 0x009D9E80 PC1.1 0x0099BBD0 PC1.0 0x00999D70 XB1.0 ?.
// DEST PC1.2.1 0x00A17650 XB1.2.1 0x82A17000 PC1.2 0x00A17370 PC1.1 0x009EF860 PC1.0 0x009DE210 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33554 XB1.2.1 ? PC1.2 0x00B33554 PC1.1 0x00AEB4E8 PC1.0 0x00AD57C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iMagicMaxSummonedCreatureTypes("iMagicMaxSummonedCreatureTypes", 10);

// Number of summoned creature types.
// GLOBAL PC1.2.1 0x00B33518 XB1.2.1 ? PC1.2 0x00B33518 PC1.1 0x00AEB460 PC1.0 0x00AD5738 XB1.0 ?. Name src: OR PDB
SInt32 MagicItem::iSummonedCreatureLoadedCount;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00419C50 XB1.2.1 0x8212D630 PC1.2 0x00419A10 PC1.1 0x004188F0 PC1.0 0x00418A40 XB1.0 ?.
bool MagicItem::CanLoadSpell()
{
    if (MagicItem::iSummonedCreatureLoadedCount < iMagicMaxSummonedCreatureTypes.uValue.i)
        return true;
    if (MagicItem::iSummonedCreatureLoadedCount == iMagicMaxSummonedCreatureTypes.uValue.i && pPlayer->GetSelectedSpell()
        && pPlayer->GetSelectedSpell()->HasEffect(EffectSetting::USE_ASSOCIATED_CREATURE))
        return true;
    for (EffectItemList* plist = this; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
    {
        if (plist->IsEmpty())
            break;
        EffectSetting* pes = plist->m_item->GetEffectSetting();
        if (pes->IsAssociatedItemUsed() && pes->IsFlagSet(EffectSetting::USE_ASSOCIATED_CREATURE) && !pes->IsAssociatedItemLoaded()
            && !pes->IsAssociatedItemQueued())
            return false;
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00419CF0 XB1.2.1 0x8212E780 PC1.2 0x00419AB0 PC1.1 0x004189A0 PC1.0 0x00418AF0 XB1.0 ?.
bool MagicItem::IsLoaded()
{
    EffectSetting* pavEffectSetting = GetAVEffect((MagicSystem::Range)0);
    if (pavEffectSetting && pavEffectSetting->cModel.Length() > 0 && !pavEffectSetting->IsEffectLoaded())
        return false;
    EffectItemList* plist = this;
    if (!plist->IsEmpty())
    {
        for (; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
        {
            EffectItem* pitem = plist->m_item;
            EffectSetting* pes = pitem ? pitem->GetEffectSetting() : 0;
            if (pes && pes->IsAssociatedItemUsed() && !pes->IsAssociatedItemLoaded())
                return false;
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00419D90 XB1.2.1 0x8212E8E8 PC1.2 0x00419B50 PC1.1 0x00418A40 PC1.0 0x00418B90 XB1.0 ?.
bool MagicItem::IsLoadingOrLoaded()
{
    EffectSetting* pavEffectSetting = GetAVEffect((MagicSystem::Range)0);
    if (pavEffectSetting && pavEffectSetting->cModel.Length() > 0 && !pavEffectSetting->IsEffectLoaded() && !pavEffectSetting->IsEffectQueued())
        return false;
    EffectItemList* plist = this;
    if (!plist->IsEmpty())
    {
        for (; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
        {
            EffectItem* pitem = plist->m_item;
            EffectSetting* pes = pitem ? pitem->GetEffectSetting() : 0;
            if (pes && pes->IsAssociatedItemUsed() && !pes->IsAssociatedItemLoaded()
                && !pes->IsAssociatedItemQueued())
                return false;
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00419E50 XB1.2.1 0x8212EA78 PC1.2 0x00419C10 PC1.1 0x00418AF0 PC1.0 0x00418C40 XB1.0 ?.
bool MagicItem::IsLoading()
{
    EffectSetting* pavEffectSetting = GetAVEffect((MagicSystem::Range)0);
    bool bfinished = true;
    if (pavEffectSetting && pavEffectSetting->cModel.Length() > 0 && !pavEffectSetting->IsEffectLoaded() && (bfinished = false, !pavEffectSetting->IsEffectQueued()))
        return false;
    else
    {
        EffectItemList* plist = this;
        if (!plist->IsEmpty())
        {
            for (; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
            {
                EffectItem* pitem = plist->m_item;
                EffectSetting* pes = pitem ? pitem->GetEffectSetting() : 0;
                if (pes && pes->IsFlagSetAny(0x70000) && !pes->IsAssociatedItemLoaded())
                {
                    bfinished = false;
                    if (!pes->IsAssociatedItemQueued())
                        return false;
                }
            }
        }
        return (bool)!bfinished;
    }
}

extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;
// Name settings of the magic item types.

// Draws the MAGIC INFO debug text of a reference: its name, as a caster the magicka, the current spell and the
// casting state, and as a target every active effect with its magnitude, duration and source.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041CBB0 XB1.2.1 ? PC1.2 0x0041C970 PC1.1 0x0041A700 PC1.0 0x0041A850 XB1.0 ?.
void MagicSystem::DisplayDebugText(TESObjectREFR* apRef, SInt32 aiStep, SInt32* apY, SInt32* apX)
{
    SInt32 iY = *apY;
    SInt32 iX = *apX;
    char acLine[200];
    Interface::Print("MAGIC INFO", (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
    iY += aiStep;
    Interface::Print(apRef->GetFullName(), (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
    iY += aiStep;
    MagicCaster* pCaster = dynamic_cast<MagicCaster*>(apRef);
    if (pCaster && !((UInt8)(apRef->GetFormFlags() >> 11) & 1))
    {
        Actor* pActor = dynamic_cast<Actor*>(pCaster);
        if (pActor)
        {
            sprintf(acLine, "Caster Magicka: %d/%d", pActor->GetActorValue(ActorValue::MAGICKA), pActor->GetBaseActorValue(ActorValue::MAGICKA));
            Interface::Print(acLine, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
            iY += aiStep;
        }
        if (!pCaster->GetCurrentSpell())
        {
            Interface::Print("Caster Inactive", (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
            iY += aiStep;
        }
        else
        {
            const char* pcName = pCaster->GetCurrentSpell()->GetFullName();
            sprintf(acLine, "Current Spell: %s:", pcName);
            Interface::Print(acLine, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
            iY += aiStep;
            const char* pcState;
            if (!pCaster->GetCastingState())
                pcState = "NO_SPELL";
            else if (pCaster->GetCastingState() == 1)
                pcState = "AIM";
            else if (pCaster->GetCastingState() == 2)
                pcState = "CAST";
            else if (pCaster->GetCastingState() == 4)
                pcState = "FIND_TARGETS";
            else if (pCaster->GetCastingState() == 5)
                pcState = "ERR_SPELL_DISABLED";
            else if (pCaster->GetCastingState() == 6)
                pcState = "ERR_ALREADY_CASTING";
            else if (pCaster->GetCastingState() == 7)
                pcState = "ERR_CANNOT_CAST";
            else
                pcState = "UNKNOWN";
            sprintf(acLine, "Casting State: %s", pcState);
            Interface::Print(acLine, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
            iY += aiStep;
        }
    }
    else
    {
        Interface::Print("Current ref is not a MagicCaster.", (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
        iY += aiStep;
    }
    MagicTarget* pTarget = dynamic_cast<MagicTarget*>(apRef);
    if (pTarget && !((UInt8)(apRef->GetFormFlags() >> 11) & 1))
    {
        BSSimpleList<ActiveEffect*>* pList = pTarget->GetActiveEffectList();
        if (pList)
        {
            if (!pList->IsEmpty())
            {
                Interface::Print("CURRENT EFFECTS:", (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
                iY += aiStep;
            }
            do
            {
                ActiveEffect* pEffect = pList->m_item;
                pList = pList->m_pkNext;
                if (pEffect && pEffect->GetEffectItem())
                {
                    Actor* pActor = dynamic_cast<Actor*>(pCaster);
                    char acDuration[100];
                    char acEffect[100];
                    char acSource[100];
                    if (pEffect->GetDuration() == 0.0f)
                        sprintf(acDuration, "");
                    else
                        sprintf(acDuration, ", %0.f/%0.fsec", pEffect->GetElapsedTime(), pEffect->GetDuration());
                    pEffect->GetEffectItem()->GetEffectName(acEffect, sizeof(acEffect));
                    if (pEffect->GetSpell()->GetSpellType() == MagicSystem::ENCHANTMENT)
                    {
                        TESFullName* pName = dynamic_cast<TESFullName*>((TESBoundObject*)pEffect->GetEnchantmentSource());
                        if (pName)
                        {
                            const char* pcName = pName->GetFullName();
                            sprintf(acSource, "%s %s", MagicSystem::GetMagicTypeName((MagicSystem::SpellType)pEffect->GetSpell()->GetSpellType()), pcName);
                        }
                        else
                            strcpy(acSource, "Unknown Enchantment");
                    }
                    else
                    {
                        const char* pcType = MagicSystem::GetMagicTypeName((MagicSystem::SpellType)pEffect->GetSpell()->GetSpellType());
                        const char* pcName = pEffect->GetSpell()->GetFullName();
                        sprintf(acSource, "%s %s", pcName, pcType);
                    }
                    if (pActor && pEffect->GetEffectItem()->data.iActorValue != ActorValue::ACTOR_VALUE_COUNT)
                    {
                        sprintf(acLine, "%s: Mag=%.2f, %s=%d/%d%s from %s", acEffect, pEffect->GetMagnitude(), ActorValue::GetActorValueName(pEffect->GetEffectItem()->data.iActorValue),
                            pActor->GetActorValue(pEffect->GetEffectItem()->data.iActorValue), pActor->GetBaseActorValue(pEffect->GetEffectItem()->data.iActorValue), acDuration, acSource);
                    }
                    else
                        sprintf(acLine, "%s: Mag=%.2f, %s from %s", acEffect, pEffect->GetMagnitude(), acDuration, acSource);
                    Interface::Print(acLine, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
                    iY += aiStep;
                }
            } while (pList);
        }
    }
    else
    {
        Interface::Print("Current ref is not a MagicTarget.", (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
        iY += aiStep;
    }
    *apY = iY;
    *apX = iX;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00419B30 XB1.2.1 0x8212D438 PC1.2 0x004198F0 PC1.1 0x004187D0 PC1.0 0x00418920 XB1.0 ?.
EffectSetting* MagicItem::GetAVEffect(MagicSystem::Range aeRange)
{
    if (GetSpellType() == MagicSystem::POISON || (GetSpellType() == MagicSystem::POTION && CanBePoison()))
        return EffectSettingCollection::GetEffectSetting((MagicSystem::EffectID)'NSOP');
    if (GetSpellType() == MagicSystem::DISEASE)
        return EffectSettingCollection::GetEffectSetting((MagicSystem::EffectID)'ESID');
    EffectItem* pavEffect = 0;
    EffectItemList* plist = this;
    if (plist->IsEmpty())
        return 0;
    SInt32 imaxCost = -1;
    MagicSystem::Range erange = aeRange;
    for (; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
    {
        EffectItem* pitem = plist->m_item;
        SInt32 ithisCost = (SInt32)pitem->GetCost(0);
        MagicSystem::Range ethisRange = (MagicSystem::Range)pitem->data.iRange;
        if (pitem->GetEffectSetting()->IsDisabled())
            continue;
        if (ethisRange > erange || (ethisRange == erange && ithisCost > imaxCost))
        {
            pavEffect = pitem;
            imaxCost = ithisCost;
            erange = ethisRange;
        }
    }
    if (pavEffect)
    {
        bool useVisual = pavEffect->data.iEffectID == 'FFES';
#ifdef VIBLIVION_OBSE
        auto ext = MagicExtensions::Find(pavEffect);
        if (ext && (ext->mask & MagicExtensions::Visual)) useVisual = true;
#endif
        if (useVisual) {
            UInt32 uiCode = pavEffect->GetScriptVisualEffectCode();
            if (uiCode) return EffectSettingCollection::GetEffectSetting((MagicSystem::EffectID)uiCode);
        }
        return pavEffect->GetEffectSetting();
    }
    return 0;
}

// Finishes the queued model loads of the spell: when the spell is ready the spell art of the first effect and
// the models of every queued associated item (bound weapon or armor, summoned creature or NPC, with the creature
// skeleton animations) get the queued reference counts; otherwise the queued loads are dropped.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041AB90 XB1.2.1 0x8212DF98 PC1.2 0x0041A950 PC1.1 0x004196D0 PC1.0 0x00419820 XB1.0 ?.
void MagicItem::FinishedLoading()
{
    EffectSetting* pavEffectSetting = GetAVEffect((MagicSystem::Range)0);
    if (!IsLoading())
    {
        Preload(1);
        Unload(1);
        return;
    }
    if (pavEffectSetting)
    {
        SInt32 icount = 0;
        if (pavEffectSetting->IsEffectQueued())
            icount = pavEffectSetting->QueueEffectFinished();
        if (pavEffectSetting->cModel.Length() > 0)
        {
            Model* pmodel = pModelLoader->FindModel(pavEffectSetting->GetModel());
            if (pmodel)
                pmodel->ModRefCount(icount);
        }
        else if (pavEffectSetting->GetEffectID() != 'FFES')
            Warning("The %s effect has no associated spell art.", pavEffectSetting->GetEffectName().String());
    }
    EffectItemList* plist = this;
    if (plist->IsEmpty())
        return;
    for (; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
    {
        EffectSetting* pes = plist->GetItem()->GetEffectSetting();
        UInt32 uiID = pes->data.iAssociatedItem;
        TESForm* pform = TESForm::GetFormByNumericID(uiID);
        if (!pes->IsAssociatedItemQueued())
            continue;
        SInt32 icount = pes->QueueAssociatedItemFinished();
        if (!icount || !pform)
            continue;
        if (pes->IsFlagSet(EffectSetting::USE_ASSOCIATED_WEAPON))
        {
            TESObjectWEAP* pweapon = dynamic_cast<TESObjectWEAP*>(pform);
            if (!pweapon)
                continue;
            TESModel* pWeaponModel = static_cast<TESModel*>(pweapon);
            if (pWeaponModel->GetModelLength() <= 0)
                continue;
            Model* pmodel = pModelLoader->FindModel(pWeaponModel->GetModel());
            if (pmodel)
                pmodel->ModRefCount(icount);
        }
        else if (pes->IsFlagSet(EffectSetting::USE_ASSOCIATED_ARMOR))
        {
            TESObjectARMO* parmor = dynamic_cast<TESObjectARMO*>(pform);
            if (!parmor)
                continue;
            TESBipedModelForm* pBiped = static_cast<TESBipedModelForm*>(parmor);
            Model* pmodel = pModelLoader->FindModel(pBiped->GetBipedModel(SEX_MALE));
            if (pmodel)
                pmodel->ModRefCount(icount);
            pmodel = pModelLoader->FindModel(pBiped->GetBipedModel(SEX_FEMALE));
            if (pmodel)
                pmodel->ModRefCount(icount);
        }
        else if (pes->IsFlagSet(EffectSetting::USE_ASSOCIATED_CREATURE))
        {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: a leveled creature resolves to its creature at the player's level.
            if (pform->GetFormType() == LVLC_ID)
            {
                TESContainer tempcont;
                ((TESLevCreature*)pform)->CalculateCurrentFormList(pPlayer->GetLevel(), 1, &tempcont);
                pform = tempcont.GetObjectbyIndex(0);
            }
#endif
            TESNPC* pnpc = dynamic_cast<TESNPC*>(pform);
            if (pnpc)
            {
                BSSimpleList<const char*>* plistModel = pnpc->BuildDefaultModelList(true, true);
                for (BSSimpleList<const char*>* modelList = plistModel; modelList; modelList = modelList->m_pkNext)
                {
                    if (!modelList->m_pkNext && !modelList->m_item)
                        break;
                    Model* pmodel = pModelLoader->FindModel(modelList->GetItem());
                    if (pmodel)
                        pmodel->ModRefCount(icount);
                }
                plistModel->RemoveAll();
                delete plistModel;
            }
            TESCreature* pcreature = dynamic_cast<TESCreature*>(pform);
            if (!pcreature)
                continue;
            Model* pmodel = pModelLoader->FindModel(static_cast<TESModel*>(pcreature)->GetModel());
            if (!pmodel)
                continue;
            for (SInt32 i = 0; i < icount; i++)
                pmodel->IncRefCount();
            const char* pcPath = *(const char**)pmodel;
            BSSimpleList<const char*>* pNIFs = static_cast<TESModelList*>(pcreature)->GetNIFFiles();
            char path[0x104];
            strcpy(path, pcPath);
            char* plastBackSlash = strrchr(path, '\\');
            {
                for (BSSimpleList<const char*>* pNode = pNIFs; plastBackSlash && pNode; pNode = pNode->m_pkNext)
                {
                    plastBackSlash[1] = 0;
                    if (!pNode->m_item)
                        continue;
                    strcat(path, pNode->m_item);
                    Model* pmodelCreature = pModelLoader->FindModel(path);
                    if (pmodelCreature)
                        pmodelCreature->ModRefCount(icount);
                }
            }
            const char* plastSlash = strrchr(pcPath, '\\');
            if (plastSlash && !_strnicmp(plastSlash + 1, "Skeleton", 8))
            {
                BSSimpleList<const char*>* pkfList = pModelLoader->BuildKFFileList(pcPath, 0);
                for (BSSimpleList<const char*>* pFilenameList = pkfList; pFilenameList; pFilenameList = pFilenameList->m_pkNext)
                {
                    const char* pitemKF = pFilenameList->m_item;
                    if (pitemKF)
                    {
                        for (SInt32 i = 0; i < icount; i++)
                            pModelLoader->LoadKF(pitemKF);
                    }
                    delete pitemKF;
                }
                pkfList->RemoveAll();
                delete pkfList;
            }
            TESAnimation* pAnimation = static_cast<TESAnimation*>(pcreature);
            if (!pAnimation->HasKFFiles())
                continue;
            plastBackSlash[1] = 0;
            strcat(path, "SpecialAnims");
            strcat(path, "\\");
            plastBackSlash = strrchr(path, '\\');
            for (BSSimpleList<const char*>* pNode = pAnimation->GetKFFiles(); pNode; pNode = pNode->m_pkNext)
            {
                plastBackSlash[1] = 0;
                if (!pNode->m_item)
                    continue;
                strcat(path, pNode->m_item);
                for (SInt32 i = 0; i < icount; i++)
                    pModelLoader->LoadKF(path);
            }
        }
    }
}


// Number of associated items being loaded.

// Loads the models the magic item needs (or queues the load): the effect model of its strongest effect and the
// models of the items and creatures its bound and summon effects make.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0041A610 XB1.2.1 0x8212D7A8 PC1.2 0x0041A3D0 PC1.1 0x00419120 PC1.0 0x00419270 XB1.0 ?.
void MagicItem::Preload(bool abNow)
{
    EffectSetting* pavEffectSetting = GetAVEffect((MagicSystem::Range)0);
    bool bProceed = false;
    bool bloadNow = false;
    if (abNow || IsLoaded())
    {
        bProceed = true;
        bloadNow = true;
    }
    else if (IsLoading())
    {
        bProceed = true;
        bloadNow = false;
    }
    if (!bProceed)
    {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        pModelLoader->QueueMagicItem(this, pavEffectSetting, IO_TASK_PRIORITY_CRITICAL);
#else
        // 1.2 change: the old IO system took a numeric priority (10) instead of IO_TASK_PRIORITY_CRITICAL.
        pModelLoader->QueueMagicItem(this, pavEffectSetting, 10);
#endif
        return;
    }
    if (pavEffectSetting)
    {
        if (bloadNow && pavEffectSetting->cModel.Length() > 0)
            pModelLoader->LoadFile(pavEffectSetting->GetModel(), false, NiBSLODNode::LOD_MULT_NONE, 1);
        pavEffectSetting->IncEffectLoadedCount();
    }
    EffectItemList* plist = this;
    if (plist->IsEmpty())
        return;
    for (; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
    {
        EffectSetting* pes = plist->GetItem()->GetEffectSetting();
        if (pes->data.iFlags & (EffectSetting::USE_ASSOCIATED_WEAPON | EffectSetting::USE_ASSOCIATED_ARMOR | EffectSetting::USE_ASSOCIATED_CREATURE))
        {
            TESForm* pform;
            if (bloadNow && (pform = TESForm::GetFormByNumericID(pes->GetAssociatedItemID())) != 0)
            {
                if (pes->IsFlagSet(EffectSetting::USE_ASSOCIATED_WEAPON))
                {
                    TESObjectWEAP* pweapon = dynamic_cast<TESObjectWEAP*>(pform);
                    if (pweapon && ((TESModel*)pweapon)->GetModelLength() > 0)
                        pModelLoader->LoadFile(((TESModel*)pweapon)->GetModel(), false, NiBSLODNode::LOD_MULT_NONE, 1);
                }
                else if (pes->IsFlagSet(EffectSetting::USE_ASSOCIATED_ARMOR))
                {
                    TESObjectARMO* parmor = dynamic_cast<TESObjectARMO*>(pform);
                    if (parmor)
                    {
                        TESBipedModelForm* pBiped = (TESBipedModelForm*)parmor;
                        pModelLoader->LoadFile(pBiped->GetBipedModel(SEX_MALE), false, NiBSLODNode::LOD_MULT_NONE, 1);
                        pModelLoader->LoadFile(pBiped->GetBipedModel(SEX_FEMALE), false, NiBSLODNode::LOD_MULT_NONE, 1);
                    }
                }
                else if (pes->IsFlagSet(EffectSetting::USE_ASSOCIATED_CREATURE))
                {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: a leveled creature resolves to its creature at the player's level.
                    if (pform->GetFormType() == LVLC_ID)
                    {
                        TESContainer tempcont;
                        ((TESLevCreature*)pform)->CalculateCurrentFormList(
                            ((Actor*)pPlayer)->GetLevel(), 1, &tempcont);
                        pform = tempcont.GetObjectbyIndex(0);
                    }
#endif
                    TESNPC* pnpc = dynamic_cast<TESNPC*>(pform);
                    if (pnpc)
                    {
                        BSSimpleList<const char*>* plistModel = pnpc->BuildDefaultModelList(true, true);
                        for (BSSimpleList<const char*>* modelList = plistModel; modelList && (modelList->m_pkNext || modelList->GetItem()); modelList = modelList->m_pkNext)
                        {
                            pModelLoader->LoadFile(modelList->GetItem(), false, NiBSLODNode::LOD_MULT_NONE, 1);
                            if (!modelList->m_pkNext)
                                break;
                        }
                        plistModel->RemoveAll();
                        delete plistModel;
                    }
                    TESCreature* pcreature = dynamic_cast<TESCreature*>(pform);
                    if (pcreature)
                    {
                        TESModel* pSkeleton = pcreature;
                        pModelLoader->LoadFile(pSkeleton->GetModel(), false, NiBSLODNode::LOD_MULT_NONE, 1);
                        const char* pSkeletonPath = pSkeleton->GetModel();
                        BSSimpleList<const char*>* pModels =
                        pcreature->GetNIFFiles();
                        char path[0x104];
                        strcpy(path, pSkeletonPath);
                        char* plastBackSlash = strrchr(path, '\\');
                        for (BSSimpleList<const char*>* plist = pModels; plastBackSlash && plist; plist = plist->m_pkNext)
                        {
                            plastBackSlash[1] = 0;
                            if (plist->GetItem())
                            {
                                strcat(path, plist->GetItem());
                                pModelLoader->LoadFile(path, false, NiBSLODNode::LOD_MULT_NONE, 1);
                            }
                        }
                        const char* plastSlash = strrchr(pSkeletonPath, '\\');
                        if (plastSlash && !_strnicmp(plastSlash + 1, "Skeleton", 8))
                        {
                            BSSimpleList<const char*>* pkfList =
                                pModelLoader->BuildKFFileList(pSkeletonPath, 0);
                            for (BSSimpleList<const char*>* pFilenameList = pkfList; pFilenameList; pFilenameList = pFilenameList->m_pkNext)
                            {
                                const char* pitemKF = pFilenameList->GetItem();
                                if (pitemKF)
                                    pModelLoader->LoadKF(pitemKF);
                                delete pitemKF;
                            }
                            pkfList->RemoveAll();
                            delete pkfList;
                        }
                        TESAnimation* pAnimation = pcreature;
                        if (pAnimation->HasKFFiles())
                        {
                            plastBackSlash[1] = 0;
                            strcat(path, "SpecialAnims");
                            strcat(path, "\\");
                            plastBackSlash = strrchr(path, '\\');
                            for (BSSimpleList<const char*>* plist =
                                     pAnimation->GetKFFiles();
                                 plist; plist = plist->m_pkNext)
                            {
                                plastBackSlash[1] = 0;
                                if (plist->GetItem())
                                {
                                    strcat(path, plist->GetItem());
                                    pModelLoader->LoadKF(path);
                                }
                            }
                        }
                    }
                }
            }
            if (!pes->IsAssociatedItemLoaded() && !pes->IsAssociatedItemQueued()
                && pes->IsFlagSet(EffectSetting::USE_ASSOCIATED_CREATURE))
                MagicItem::iSummonedCreatureLoadedCount++;
            pes->IncAssociatedItemLoadedCount();
        }
    }
}

// Releases the models the magic item keeps loaded: the effect model of its strongest effect and the models of the
// items and creatures its bound and summon effects make.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00419F10 XB1.2.1 0x8212EC18 PC1.2 0x00419CD0 PC1.1 0x00418BB0 PC1.0 0x00418D00 XB1.0 ?.
void MagicItem::Unload(bool abRelease)
{
    if (!IsLoadingOrLoaded())
        return;
    EffectSetting* pavEffectSetting = GetAVEffect((MagicSystem::Range)0);
    bool binProgess = false;
    if (IsLoading())
        binProgess = true;
    if (pavEffectSetting && pavEffectSetting->cModel.Length())
    {
        if (!binProgess)
            pModelLoader->ReleaseModel(pavEffectSetting->GetModel(), abRelease, 1);
        pavEffectSetting->DecEffectLoadedCount();
    }
    EffectItemList* plist = this;
    if (plist->IsEmpty())
        return;
    for (; plist; plist = static_cast<EffectItemList*>(plist->GetNext()))
    {
        EffectSetting* pes = plist->GetItem()->GetEffectSetting();
        if (pes->data.iFlags & (EffectSetting::USE_ASSOCIATED_WEAPON | EffectSetting::USE_ASSOCIATED_ARMOR | EffectSetting::USE_ASSOCIATED_CREATURE))
        {
            TESForm* pform;
            if (!binProgess && (pform = TESForm::GetFormByNumericID(pes->GetAssociatedItemID())) != 0)
            {
                if (pes->IsFlagSet(EffectSetting::USE_ASSOCIATED_WEAPON))
                {
                    TESObjectWEAP* pweapon = dynamic_cast<TESObjectWEAP*>(pform);
                    if (pweapon && ((TESModel*)pweapon)->GetModelLength() > 0)
                        pModelLoader->ReleaseModel(((TESModel*)pweapon)->GetModel(), abRelease, 1);
                }
                else if (pes->IsFlagSet(EffectSetting::USE_ASSOCIATED_ARMOR))
                {
                    TESObjectARMO* parmor = dynamic_cast<TESObjectARMO*>(pform);
                    if (parmor)
                    {
                        TESBipedModelForm* pBiped = (TESBipedModelForm*)parmor;
                        pModelLoader->ReleaseModel(pBiped->GetBipedModel(SEX_MALE), abRelease, 1);
                        pModelLoader->ReleaseModel(pBiped->GetBipedModel(SEX_FEMALE), abRelease, 1);
                    }
                }
                else if (pes->IsFlagSet(EffectSetting::USE_ASSOCIATED_CREATURE))
                {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: a leveled creature resolves to its creature at the player's level.
                    if (pform->GetFormType() == LVLC_ID)
                    {
                        TESContainer tempcont;
                        ((TESLevCreature*)pform)->CalculateCurrentFormList(
                            ((Actor*)pPlayer)->GetLevel(), 1, &tempcont);
                        pform = tempcont.GetObjectbyIndex(0);
                    }
#endif
                    TESNPC* pnpc = dynamic_cast<TESNPC*>(pform);
                    if (pnpc)
                    {
                        BSSimpleList<const char*>* plistModel = pnpc->BuildDefaultModelList(true, true);
                        for (BSSimpleList<const char*>* modelList = plistModel; modelList && (!modelList->IsEmpty()); modelList = modelList->m_pkNext)
                        {
                            pModelLoader->ReleaseModel(modelList->m_item, abRelease, 1);
                            if (!modelList->m_pkNext)
                                break;
                        }
                        plistModel->RemoveAll();
                        delete plistModel;
                    }
                    TESCreature* pcreature = dynamic_cast<TESCreature*>(pform);
                    if (pcreature)
                    {
                        TESModel* pSkeleton = pcreature;
                        pModelLoader->ReleaseModel(pSkeleton->GetModel(), abRelease, 1);
                        const char* pSkeletonPath = pSkeleton->GetModel();
                        BSSimpleList<const char*>* pModels =
                        pcreature->GetNIFFiles();
                        char path[0x104];
                        strcpy(path, pSkeletonPath);
                        char* plastBackSlash = strrchr(path, '\\');
                        for (BSSimpleList<const char*>* plist = pModels; plastBackSlash && plist; plist = plist->m_pkNext)
                        {
                            plastBackSlash[1] = 0;
                            if (plist->m_item)
                            {
                                strcat(path, plist->m_item);
                                pModelLoader->ReleaseModel(path, abRelease, 1);
                            }
                        }
                        const char* plastSlash = strrchr(pSkeletonPath, '\\');
                        if (plastSlash && !_strnicmp(plastSlash + 1, "Skeleton", 8))
                        {
                            BSSimpleList<const char*>* pkfList =
                                pModelLoader->BuildKFFileList(pSkeletonPath, 0);
                            for (BSSimpleList<const char*>* pFilenameList = pkfList; pFilenameList; pFilenameList = pFilenameList->m_pkNext)
                            {
                                const char* pitemKF = pFilenameList->m_item;
                                if (pitemKF)
                                    pModelLoader->ReleaseKF(pitemKF, abRelease);
                                delete pitemKF;
                            }
                            pkfList->RemoveAll();
                            delete pkfList;
                        }
                        TESAnimation* pAnimation = pcreature;
                        if (pAnimation->HasKFFiles())
                        {
                            plastBackSlash[1] = 0;
                            strcat(path, "SpecialAnims");
                            strcat(path, "\\");
                            plastBackSlash = strrchr(path, '\\');
                            for (BSSimpleList<const char*>* plist =
                                     pAnimation->GetKFFiles();
                                 plist; plist = plist->m_pkNext)
                            {
                                plastBackSlash[1] = 0;
                                if (plist->m_item)
                                {
                                    strcat(path, plist->m_item);
                                    pModelLoader->ReleaseKF(path, abRelease);
                                }
                            }
                        }
                    }
                }
            }
            pes->DecAssociatedItemLoadedCount();
            if (!pes->IsAssociatedItemLoaded() && !pes->IsAssociatedItemQueued()
                && ((UInt8)(pes->data.iFlags >> 18) & 1))
                MagicItem::iSummonedCreatureLoadedCount--;
        }
    }
}
