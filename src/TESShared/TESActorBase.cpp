// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESActorBase.cpp).
#include <ctype.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include <intrin.h>
#include <malloc.h>
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/zlib/zlib121/zlib.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/BSString.h"
#include "TESShared/CombatFormulas.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimation.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESAttributes.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESModelList.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESProduceForm.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESRaceForm.h"
#include "TESShared/TESReactionForm.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSoundFile.h"
#include "TESShared/TESSpellList.h"
#include "TESShared/TESTexture.h"
#include "TESShared/TESUsesForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWeightForm.h"
#include <time.h>
#include "Types.h"
#include <windows.h>

// FUNCTION PC1.2.1 0x0051E560 XB1.2.1 0x8226B468 PC1.2 0x0051E7C0 PC1.1 0x00513450 PC1.0 0x005139D0 XB1.0 ?.
TESActorBase::TESActorBase()
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00519C30 XB1.2.1 ? PC1.2 0x00519E90 PC1.1 0x0050F380 PC1.0 0x0050F8C0 XB1.0 ?.
void TESActorBase::Revert(UInt32 aiFlags)
{
    if (aiFlags & kModified_BaseModifiers)
        pModifierList.Revert();
}

// FUNCTION PC1.2.1 0x0051E700 XB1.2.1 0x8226E360 PC1.2 0x0051E9E0 PC1.1 0x00513710 PC1.0 0x00513C90 XB1.0 ?.
// FUNCTION PC1.2.1 0x0051E980 XB1.2.1 0x8226B7A8 PC1.2 0x0051EBE0 PC1.1 0x00513840 PC1.0 0x00513DC0 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051E7B0 XB1.2.1 0x8226E498 PC1.2 0x0051EA10 PC1.1 0x005135C0 PC1.0 0x00513B40 XB1.0 ?.
void TESActorBase::SetActorValue(ActorValue::Index aiWhich, float afValue)
{
    SetActorValue(aiWhich, (SInt32)afValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00519C10 XB1.2.1 ? PC1.2 0x00519E70 PC1.1 0x0050EEA0 PC1.0 0x0050F3E0 XB1.0 ?.
SInt32 TESActorBase::GetHealth()
{
    return GetFormHealth();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00519C50 XB1.2.1 ? PC1.2 0x00519EB0 PC1.1 0x0050EEB0 PC1.0 0x0050F3F0 XB1.0 ?.
void TESActorBase::SetHealth(SInt32 aiValue)
{
    iHealth = aiValue;
    TESForm::AddChange(kModified_BaseHealth);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00519D00 XB1.2.1 ? PC1.2 0x00519F60 PC1.1 0x0050EF60 PC1.0 0x0050F4A0 XB1.0 ?.
bool TESActorBase::GetUseWeaponShield()
{
    if (GetFormType() == CREA_ID)
        return TESActorBaseData::GetFlagBit(2);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00519D20 XB1.2.1 ? PC1.2 0x00519F80 PC1.1 0x0050EF80 PC1.0 0x0050F4C0 XB1.0 ?.
SEX TESActorBase::GetSex()
{
    if (GetFormType() == NPC__ID)
        return (SEX)GetFlagBit(0);
    return SEX_NONE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00519D40 XB1.2.1 0x82268388 PC1.2 0x00519FA0 PC1.1 0x0050EFA0 PC1.0 0x0050F4E0 XB1.0 ?.
bool TESActorBase::IsAutoCalc()
{
    if (GetFormType() == NPC__ID)
        return TESActorBaseData::GetFlagBit(4);
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00519D60 XB1.2.1 0x822683A8 PC1.2 0x00519FC0 PC1.1 0x0050EFC0 PC1.0 0x0050F500 XB1.0 ?.
void TESActorBase::SetAutoCalc(bool abAC)
{
    if (GetFormType() == NPC__ID)
    {
        TESActorBaseData* data = this;
        data->SetFlagBit(0x10, abAC);
        data->AddChange(CHANGE_ACTOR_BASE_DATA);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00519D90 XB1.2.1 0x82268750 PC1.2 0x00519FF0 PC1.1 0x0050EFF0 PC1.0 0x0050F530 XB1.0 ?.
SInt32 TESActorBase::GetActorValue(ActorValue::Index aiWhich)
{
    SInt32 result = 0;
    switch (aiWhich)
    {
    case ActorValue::AGILITY: result = TESAttributes::GetAgility(); break;
    case ActorValue::ENDURANCE: result = TESAttributes::GetEndurance(); break;
    case ActorValue::INTELLIGENCE: result = TESAttributes::GetIntelligence(); break;
    case ActorValue::LUCK: result = TESAttributes::GetLuck(); break;
    case ActorValue::PERSONALITY: result = TESAttributes::GetPersonality(); break;
    case ActorValue::SPEED: result = TESAttributes::GetSpeed(); break;
    case ActorValue::STRENGTH: result = TESAttributes::GetStrength(); break;
    case ActorValue::WILLPOWER: result = TESAttributes::GetWillpower(); break;
    case ActorValue::HEALTH: result = GetHealth(); break;
    case ActorValue::FATIGUE: result = GetFatigue(); break;
    case ActorValue::MAGICKA: result = GetSpellPoints(); break;
    case ActorValue::ENCUMBRANCE: result = TESContainer::GetContainerWeight(); break;
    case ActorValue::AGGRESSION: result = TESAIForm::GetAggression(); break;
    case ActorValue::CONFIDENCE: result = TESAIForm::GetConfidence(); break;
    case ActorValue::ENERGY: result = TESAIForm::GetEnergy(); break;
    case ActorValue::RESPONSIBILITY: result = TESAIForm::GetResponsibility(); break;
    case ActorValue::ARMORER: case ActorValue::ATHLETICS: case ActorValue::BLADE: case ActorValue::BLOCK: case ActorValue::BLUNT: case ActorValue::HANDTOHAND: case ActorValue::HEAVYARMOR: case ActorValue::ALCHEMY:
    case ActorValue::ALTERATION: case ActorValue::CONJURATION: case ActorValue::DESTRUCTION: case ActorValue::ILLUSION: case ActorValue::MYSTICISM: case ActorValue::RESTORATION: case ActorValue::ACROBATICS: case ActorValue::LIGHTARMOR:
    case ActorValue::MARKSMAN: case ActorValue::MERCANTILE: case ActorValue::SECURITY: case ActorValue::SNEAK: case ActorValue::SPEECHCRAFT: case ActorValue::BOUNTY: case ActorValue::FAME: case ActorValue::INFAMY:
        break;
    default:
        result = pModifierList.GetModifier(aiWhich);
        break;
    }
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00519F50 XB1.2.1 0x82268A98 PC1.2 0x0051A1B0 PC1.1 0x0050F1B0 PC1.0 0x0050F6F0 XB1.0 ?.
void TESActorBase::SetActorValue(ActorValue::Index aiWhich, SInt32 aiValue)
{
    switch (aiWhich)
    {
    case ActorValue::AGILITY: TESAttributes::SetAgility(aiValue); break;
    case ActorValue::ENDURANCE: TESAttributes::SetEndurance(aiValue); break;
    case ActorValue::INTELLIGENCE: TESAttributes::SetIntelligence(aiValue); break;
    case ActorValue::LUCK: TESAttributes::SetLuck(aiValue); break;
    case ActorValue::PERSONALITY: TESAttributes::SetPersonality(aiValue); break;
    case ActorValue::SPEED: TESAttributes::SetSpeed(aiValue); break;
    case ActorValue::STRENGTH: TESAttributes::SetStrength(aiValue); break;
    case ActorValue::WILLPOWER: TESAttributes::SetWillpower(aiValue); break;
    case ActorValue::HEALTH: SetHealth(aiValue); break;
    case ActorValue::FATIGUE: TESActorBaseData::SetFatigue(aiValue); break;
    case ActorValue::MAGICKA: TESActorBaseData::SetSpellPoints(aiValue); break;
    case ActorValue::AGGRESSION: TESAIForm::SetAggression(aiValue); break;
    case ActorValue::CONFIDENCE: TESAIForm::SetConfidence(aiValue); break;
    case ActorValue::ENERGY: TESAIForm::SetEnergy(aiValue); break;
    case ActorValue::RESPONSIBILITY: TESAIForm::SetResponsibility(aiValue); break;
    case ActorValue::ENCUMBRANCE: case ActorValue::ARMORER: case ActorValue::ATHLETICS: case ActorValue::BLADE: case ActorValue::BLOCK: case ActorValue::BLUNT: case ActorValue::HANDTOHAND: case ActorValue::HEAVYARMOR: case ActorValue::ALCHEMY:
    case ActorValue::ALTERATION: case ActorValue::CONJURATION: case ActorValue::DESTRUCTION: case ActorValue::ILLUSION: case ActorValue::MYSTICISM: case ActorValue::RESTORATION: case ActorValue::ACROBATICS: case ActorValue::LIGHTARMOR:
    case ActorValue::MARKSMAN: case ActorValue::MERCANTILE: case ActorValue::SECURITY: case ActorValue::SNEAK: case ActorValue::SPEECHCRAFT: case ActorValue::BOUNTY: case ActorValue::FAME: case ActorValue::INFAMY:
        break;
    default:
        pModifierList.SetModifier(aiWhich, aiValue);
        TESForm::AddChange(kModified_BaseModifiers);
        break;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051E6F0 XB1.2.1 0x8226E370 PC1.2 F0x004678C0 PC1.1 0x00513650 PC1.0 0x00513BD0 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051E720 XB1.2.1 0x8226E398 PC1.2 F0x00468270 PC1.1 0x005136B0 PC1.0 0x00513C30 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051E730 XB1.2.1 0x8226E3A0 PC1.2 F0x004689F0 PC1.1 0x005136E0 PC1.0 0x00513C60 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051E770 XB1.2.1 0x8226E3D8 PC1.2 F0x0046F520 PC1.1 0x00513680 PC1.0 0x00513C00 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051A3B0 XB1.2.1 0x82268DF8 PC1.2 0x0051A610 PC1.1 0x0050F600 PC1.0 0x0050FB40 XB1.0 ?.
UInt16 TESActorBase::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize = 6;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6D)
        isize += TESForm::GetSaveSize(aiFlags);
    isize += TESAttributes::GetSaveSize(aiFlags);
    isize += TESActorBaseData::GetSaveSize(aiFlags);
    isize += TESSpellList::GetSaveSize(aiFlags);
    isize += TESAIForm::GetSaveSize(aiFlags);
    if (aiFlags & kModified_BaseHealth)
        isize += 4;
    if (aiFlags & kModified_BaseModifiers)
        isize += pModifierList.GetSaveSize();
    if (aiFlags & kModified_FullName)
    {
        isize += 1;
        isize += strlen(GetFullName());
    }
    LOG_SAVE_SIZE(isize, 0x207, "..\\TES Shared\\TESActorBase.cpp");
    return isize;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051E6D0 XB1.2.1 0x8226E350 PC1.2 F0x00468290 PC1.1 0x005136C0 PC1.0 0x00513C40 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051E6E0 XB1.2.1 0x8226E358 PC1.2 F0x00468A10 PC1.1 0x005136F0 PC1.0 0x00513C70 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051E710 XB1.2.1 0x8226E388 PC1.2 F0x0046F610 PC1.1 0x00513690 PC1.0 0x00513C10 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051E780 XB1.2.1 0x8226E320 PC1.2 F0x00467990 PC1.1 0x00513660 PC1.0 0x00513BE0 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051A520 XB1.2.1 0x82268FB0 PC1.2 0x0051A780 PC1.1 0x0050F730 PC1.0 0x0050FC70 XB1.0 ?.
void TESActorBase::SaveGame(UInt32 aiFlags)
{
    SAVE_BLOCK_BEGIN_LOG();
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6D)
        TESForm::SaveGame(aiFlags);
    TESAttributes::SaveGame(aiFlags);
    TESActorBaseData::SaveGame(aiFlags);
    TESSpellList::SaveGame(aiFlags);
    TESAIForm::SaveGame(aiFlags);
    if (aiFlags & kModified_BaseHealth)
    {
        UInt32 ihealth = iHealth;
        SaveGameData(&ihealth, 4);
    }
    if (aiFlags & kModified_BaseModifiers)
        pModifierList.SaveGame();
    if (aiFlags & kModified_FullName)
    {
        const char* pfullname = GetFullName();
        UInt8 clength = strlen(pfullname);
        SaveGameData(&clength, 1);
        if (clength)
            SaveGameData((void*)pfullname, clength);
    }
    SAVE_BLOCK_END(0x231, "..\\TES Shared\\TESActorBase.cpp");
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051E6C0 XB1.2.1 0x8226E338 PC1.2 F0x0046F7E0 PC1.1 0x005136A0 PC1.0 0x00513C20 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051E740 XB1.2.1 0x8226E3A8 PC1.2 F0x00467B40 PC1.1 0x00513670 PC1.0 0x00513BF0 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051E750 XB1.2.1 0x8226E3C8 PC1.2 F0x004682F0 PC1.1 0x005136D0 PC1.0 0x00513C50 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051E760 XB1.2.1 0x8226E3D0 PC1.2 F0x00468A30 PC1.1 0x00513700 PC1.0 0x00513C80 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051A6F0 XB1.2.1 0x822691C8 PC1.2 0x0051A950 PC1.1 0x0050F910 PC1.0 0x0050FE50 XB1.0 ?.
void TESActorBase::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    LOAD_BLOCK_BEGIN_OUTER(0x23A, "..\\TES Shared\\TESActorBase.cpp");
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6D)
        TESForm::LoadGame(aiFlags, aiCurrentFlags);
    TESAttributes::LoadGame(aiFlags, aiCurrentFlags);
    TESActorBaseData::LoadGame(aiFlags, aiCurrentFlags);
    TESSpellList::LoadGame(aiFlags, aiCurrentFlags);
    TESAIForm::LoadGame(aiFlags, aiCurrentFlags);
    if (aiFlags & kModified_BaseHealth)
    {
        UInt32 ihealth;
        LoadGameData(&ihealth, 4);
        iHealth = ihealth;
    }
    if (aiFlags & kModified_BaseModifiers)
        pModifierList.LoadGame();
    if (aiFlags & kModified_FullName)
    {
        char pfullname[0x104];
        memset(pfullname, 0, sizeof(pfullname));
        UInt8 clength;
        LoadGameData(&clength, 1);
        if (clength)
            LoadGameData(pfullname, clength);
        SetFullName(pfullname);
    }
    LOAD_BLOCK_END(0x25E, "..\\TES Shared\\TESActorBase.cpp");
}

// Score of a weapon.

// Score of armor.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051A120 XB1.2.1 0x822683F0 PC1.2 0x0051A380 PC1.1 0x0050F3A0 PC1.0 0x0050F8E0 XB1.0 ?.
float TESActorBase::GetDesirability(TESForm* apForm)
{
    float fRetVal = 0.0f;
    if (apForm)
    {
        switch (apForm->GetFormType())
        {
        case AMMO_ID:
        {
            TESAmmo* pAmmo = dynamic_cast<TESAmmo*>((TESForm*)apForm);
            if (pAmmo)
                fRetVal = GamePlayFormulas::GetActorAmmoDesirability(pAmmo->GetAttackDamage());
            break;
        }
        case WEAP_ID:
        {
            TESObjectWEAP* pWeap = dynamic_cast<TESObjectWEAP*>((TESForm*)apForm);
            if (pWeap && TESHealthForm::GetFormHealth(pWeap))
            {
                float fskill = GetActorFloatValue(pWeap->GetWeaponSkill());
                float fluck = GetActorFloatValue(ActorValue::LUCK);
                float fstrength = (float)GetActorValue(ActorValue::STRENGTH);
                float ffatigue = GetActorFloatValue(ActorValue::FATIGUE);
                SInt32 fattack = pWeap->GetAttackDamage();
                fRetVal = CombatFormulas::CalcWeaponDamage((SInt32)fskill, (SInt32)fluck, (SInt32)fstrength, ffatigue,
                                      fattack, 1.0f, 1.0f, 0);
            }
            break;
        }
        case CLOT_ID:
        {
            TESObjectCLOT* pClothing = dynamic_cast<TESObjectCLOT*>((TESForm*)apForm);
            if (pClothing)
                fRetVal = GamePlayFormulas::GetActorClothingDesirability(pClothing->GetFormValue());
            break;
        }
        case ARMO_ID:
        {
            TESObjectARMO* pArmor = dynamic_cast<TESObjectARMO*>((TESForm*)apForm);
            if (pArmor && TESHealthForm::GetFormHealth(pArmor))
            {
                float fCondition = 1.0f;
                fRetVal = CombatFormulas::CalcArmorRating((UInt16)pArmor->GetArmorRating(),
                                      GetActorFloatValue((ActorValue::Index)pArmor->GetArmorSkill()), GetActorFloatValue(ActorValue::LUCK), fCondition);
            }
            break;
        }
        case LIGH_ID:
            fRetVal = 100.0f;
            break;
        }
    }
    return fRetVal;
}

// The retail standalone destructor does not install TESActorBase vtables.

// The destructor is compiler-generated; this helper forces its emission.
// FUNCTION PC1.2.1 0x0051E850 XB1.2.1 0x8226B660 PC1.2 0x0051EAB0 PC1.1 0x00513720 PC1.0 0x00513CA0 XB1.0 ?.
void EmitTESActorBaseDtor(TESActorBase* p) { p->TESActorBase::~TESActorBase(); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00519C70 XB1.2.1 ? PC1.2 0x00519ED0 PC1.1 0x0050EED0 PC1.0 0x0050F410 XB1.0 ?.
bool TESActorBase::DoesSwim()
{
    bool result = true;
    if (GetFormType() == CREA_ID)
    {
        bool bSwims = TESActorBaseData::GetFlagBit(4);
        bool bBiped = TESActorBaseData::actorData.iActorBaseFlags & 1;
        if (!bSwims && !bBiped)
            result = false;
    }
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00519C90 XB1.2.1 ? PC1.2 0x00519EF0 PC1.1 0x0050EEF0 PC1.0 0x0050F430 XB1.0 ?.
bool TESActorBase::FightsInWater()
{
    if (!DoesSwim())
        return false;
    if (GetFormType() == CREA_ID)
    {
        bool bNoFight = TESActorBaseData::GetFlagBit(18);
        if (bNoFight)
            return false;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00519CC0 XB1.2.1 ? PC1.2 0x00519F20 PC1.1 0x0050EF20 PC1.0 0x0050F460 XB1.0 ?.
bool TESActorBase::DoesWalk()
{
    bool result = true;
    if (GetFormType() == CREA_ID)
    {
        if (!TESActorBaseData::GetFlagBit(6) && !TESActorBaseData::GetFlagBit(0))
            result = false;
    }
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00519CE0 XB1.2.1 ? PC1.2 0x00519F40 PC1.1 0x0050EF40 PC1.0 0x0050F480 XB1.0 ?.
bool TESActorBase::DoesFly()
{
    if (GetFormType() == CREA_ID)
        return static_cast<TESActorBase*>(this)->TESActorBaseData::GetFlagBit(5);
    return false;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt8 TESAttributes::GetLuck()
{
    return GetAttributeValue(ActorValue::LUCK);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt8 TESAttributes::GetPersonality()
{
    return GetAttributeValue(ActorValue::PERSONALITY);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESAttributes::SetAgility(UInt8 aiValue)
{
    SetAttributeValue(ActorValue::AGILITY, aiValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESAttributes::SetEndurance(UInt8 aiValue)
{
    SetAttributeValue(ActorValue::ENDURANCE, aiValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESAttributes::SetIntelligence(UInt8 aiValue)
{
    SetAttributeValue(ActorValue::INTELLIGENCE, aiValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESAttributes::SetLuck(UInt8 aiValue)
{
    SetAttributeValue(ActorValue::LUCK, aiValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESAttributes::SetWillpower(UInt8 aiValue)
{
    SetAttributeValue(ActorValue::WILLPOWER, aiValue);
}
