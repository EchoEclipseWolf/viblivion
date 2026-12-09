// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESSkill.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include <malloc.h>
#ifdef TES4_OBSE
#include "OBSE/PortableSkills.h"
#include "TESShared/TESObjectMISC.h"
#endif
#include "Oblivion/Interface/Tile.h"
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/BSString.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSkill.h"
#include <intrin.h>
#include <mbstring.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/TESDataHandler.h"

// Name of a skill actor value, or 0 if it is not a skill.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052E800 XB1.2.1 ? PC1.2 0x0052E510 PC1.1 0x00523210 PC1.0 0x00523670 XB1.0 ?.
const char* GSSkillNames::GetSkillName(ActorValue::Index aIndex)
{
    if (ActorValue::IsSkill(aIndex))
        return ActorValue::GetActorValueName(aIndex);
    return 0;
}

// FUNCTION PC1.2.1 0x0052E660 XB1.2.1 0x82281C28 PC1.2 0x0052E370 PC1.1 0x00523230 PC1.0 0x00523690 XB1.0 ?.
TESSkill::~TESSkill()
{
#ifdef TES4_OBSE
    PortableSkills::Forget(this);
#endif
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x0052E820 XB1.2.1 0x82281B08 PC1.2 0x0052E530 PC1.1 0x005235C0 PC1.0 0x00523A20 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052EB70 XB1.2.1 0x82281B68 PC1.2 0x0052E880 PC1.1 0x00523660 PC1.0 0x00523AC0 XB1.0 ?.
void TESSkill::InitializeData()
{
    ResetData();
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052EAF0 XB1.2.1 0x82281BA0 PC1.2 0x0052E800 PC1.1 0x005235E0 PC1.0 0x00523A40 XB1.0 ?.
void TESSkill::ResetData()
{
    data.eIndex = ActorValue::VALUE_NONE;
    data.eSpecialization = SPECIALIZATION_COMBAT;
    data.eAttribute = ActorValue::STRENGTH;
    for (UInt32 j = 0; j < 2; ++j)
        data.fActionValue[j] = 1.0f;
    for (UInt32 i = 0; i < 4; i++)
    {
        SkillLevelText[i].InitializeDataComponent();
    }
    SetAltered(false);
    BSSimpleList<TESFile*>* list = &pSourceFiles;
    if (list)
        list->RemoveAll();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052E6E0 XB1.2.1 0x82281CA8 PC1.2 0x0052E3F0 PC1.1 0x005232A0 PC1.0 0x00523700 XB1.0 ?.
void TESSkill::Save()
{
    StartForm();
    AddChunk(INDX_ID, &data.eIndex, 4);
    TESDescription::Save();
    TESTexture::Save(ICON_ID);
    SaveData(&data, sizeof(data));
    TESDescription::SaveDescriptionData(&SkillLevelText[0], ANAM_ID);
    TESDescription::SaveDescriptionData(&SkillLevelText[1], JNAM_ID);
    TESDescription::SaveDescriptionData(&SkillLevelText[2], ENAM_ID);
    TESDescription::SaveDescriptionData(&SkillLevelText[3], MNAM_ID);
    CloseForm();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052E840 XB1.2.1 0x82281D70 PC1.2 0x0052E550 PC1.1 0x00523320 PC1.0 0x00523780 XB1.0 ?.
bool TESSkill::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != SKIL_ID)
        return false;
    LoadForm(apFile);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'CSED':
            TESDescription::LoadDescriptionData(this, apFile);
            break;
        case 'ATAD':
            LoadData(apFile, &data, 0x14);
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'MANA':
            TESDescription::LoadDescriptionData(&SkillLevelText[0], apFile);
            break;
        case 'MANJ':
            TESDescription::LoadDescriptionData(&SkillLevelText[1], apFile);
            break;
        case 'MANE':
            TESDescription::LoadDescriptionData(&SkillLevelText[2], apFile);
            break;
        case 'MANM':
            TESDescription::LoadDescriptionData(&SkillLevelText[3], apFile);
            break;
        case 'NOCI':
            TESTexture::LoadTextureChunk(this, apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
#ifdef TES4_OBSE
    // MenuQue's extended SKIL encodes a MISC token FormID in DATA.eIndex.
    UInt32 tokenId = UInt32(data.eIndex);
    if (tokenId >= 0x800 && tokenId != 0xffffffff) {
        TESForm::AddCompileIndex(tokenId, apFile);
        data.eIndex = ActorValue::Index(PortableSkills::Bind(this, tokenId));
    } else {
        PortableSkills::Forget(this);
    }
#endif
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052E760 XB1.2.1 0x82281FC8 PC1.2 0x0052E470 PC1.1 0x00523460 PC1.0 0x005238C0 XB1.0 ?.
void TESSkill::Copy(TESForm* apCopy)
{
    TESSkill* pSk = dynamic_cast<TESSkill*>(apCopy);
    if (pSk)
    {
        CopyAllComponents(apCopy);
        memcpy(&data, &pSk->data, sizeof(data));
        for (SInt32 i = 0; i < 4; i++)
            SkillLevelText[i].CopyComponent(&pSk->SkillLevelText[i]);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052E990 XB1.2.1 0x82282078 PC1.2 0x0052E6A0 PC1.1 0x005234E0 PC1.0 0x00523940 XB1.0 ?.
bool TESSkill::Compare(TESForm* apCompare)
{
    TESSkill* pComp = dynamic_cast<TESSkill*>(apCompare);
    if (!pComp)
        return true;
    if (CompareAllComponents(pComp))
        return true;
    if (memcmp(&data, &pComp->data, sizeof(data)) ? true : false)
        return true;
    for (SInt32 i = 0; i < 4; i++)
    {
        if (SkillLevelText[i].CompareComponent(&pComp->SkillLevelText[i]))
            return true;
    }
    return false;
}

// Text shown for mastery level 0.
// GLOBAL PC1.2.1 0x00B36500 XB1.2.1 ? PC1.2 0x00B36500 PC1.1 0x00AF4B54 PC1.0 0x00ADC0F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoviceSkillLevelText;
// Subrecord signatures of the level quotes, indexed by mastery level.
// GLOBAL PC1.2.1 0x00B10D7C XB1.2.1 ? PC1.2 0x00B10D7C PC1.1 0x00AD1D18 PC1.0 0x00ABC718 XB1.0 ?. Name src: OR PDB
UInt32 eChunkID[5] = { 0xA54EAC, 0x4D414E41, 0x4D414E4A, 0x4D414E45, 0x4D414E4D };

// FUNCTION PC1.2.1 0x0052EB80 XB1.2.1 0x82281A40 PC1.2 0x0052E890 PC1.1 0x00523670 PC1.0 0x00523AD0 XB1.0 ?.
TESSkill::TESSkill()
{
    SetFormType(SKIL_ID);
    ResetData();
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052EA90 XB1.2.1 ? PC1.2 0x0052E7A0 PC1.1 0x00523560 PC1.0 0x005239C0 XB1.0 ?.
const char* TESSkill::GetSkillName()
{
#ifdef TES4_OBSE
    if (auto* token = PortableSkills::Token(this)) return TESFullName::GetFullName(token);
#endif
    return GSSkillNames::GetSkillName((ActorValue::Index)data.eIndex);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052EAB0 XB1.2.1 ? PC1.2 0x0052E7C0 PC1.1 0x00523580 PC1.0 0x005239E0 XB1.0 ?.
const char* TESSkill::GetLevelText(SkillLevel::Value aeValue)
{
    if (!aeValue)
        return sNoviceSkillLevelText.uValue.str;
    if (aeValue - 1 < 4)
        return SkillLevelText[aeValue - 1].GetDescription(this, (CHUNK_ID)eChunkID[aeValue]);
    return "";
}

// Game settings defined in this file.
// INIT PC1.2.1 0x009E4180 XB1.2.1 0x829E5CF0 PC1.2 0x009E3EA0 PC1.1 0x009B18A0 PC1.0 0x009A4720 XB1.0 ?.
// DEST PC1.2.1 0x00A1C4A0 XB1.2.1 0x82A199E0 PC1.2 0x00A1C1C0 PC1.1 0x009F23D0 PC1.0 0x009E0D50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B364E8 XB1.2.1 ? PC1.2 0x00B364E8 PC1.1 0x00AF4B88 PC1.0 0x00ADC0E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSpecNameCombat("sSpecNameCombat", "Combat");
// INIT PC1.2.1 0x009E41A0 XB1.2.1 0x829E5D30 PC1.2 0x009E3EC0 PC1.1 0x009B18C0 PC1.0 0x009A4740 XB1.0 ?.
// DEST PC1.2.1 0x00A1C4B0 XB1.2.1 0x82A199F0 PC1.2 0x00A1C1D0 PC1.1 0x009F23E0 PC1.0 0x009E0D60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B364F0 XB1.2.1 ? PC1.2 0x00B364F0 PC1.1 0x00AF4B70 PC1.0 0x00ADC0E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSpecNameMagic("sSpecNameMagic", "Magic");
// INIT PC1.2.1 0x009E41C0 XB1.2.1 0x829E5D70 PC1.2 0x009E3EE0 PC1.1 0x009B18E0 PC1.0 0x009A4760 XB1.0 ?.
// DEST PC1.2.1 0x00A1C4C0 XB1.2.1 0x82A19A00 PC1.2 0x00A1C1E0 PC1.1 0x009F23F0 PC1.0 0x009E0D70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B364F8 XB1.2.1 ? PC1.2 0x00B364F8 PC1.1 0x00AF4B68 PC1.0 0x00ADC0F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSpecNameStealth("sSpecNameStealth", "Stealth");
// INIT PC1.2.1 0x009E41E0 XB1.2.1 0x829E5DB0 PC1.2 0x009E3F00 PC1.1 0x009B1900 PC1.0 0x009A4780 XB1.0 ?.
// DEST PC1.2.1 0x00A1C4D0 XB1.2.1 0x82A19A10 PC1.2 0x00A1C1F0 PC1.1 0x009F2400 PC1.0 0x009E0D80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36500 XB1.2.1 ? PC1.2 0x00B36500 PC1.1 0x00AF4B54 PC1.0 0x00ADC0F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sNoviceSkillLevelText("sNoviceSkillLevelText", "You have a basic understanding of this skill.");
// String with no readers besides its destructor.
// INIT PC1.2.1 0x009E4200 XB1.2.1 0x829E5DF0 PC1.2 0x009E3F20 PC1.1 0x009B1A80 PC1.0 0x009A4900 XB1.0 ?.
// DEST PC1.2.1 0x00A1C4E0 XB1.2.1 0x82A19A38 PC1.2 0x00A1C200 PC1.1 0x009F2410 PC1.0 0x009E0D90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36514 XB1.2.1 ? PC1.2 0x00B36514 PC1.1 0x00AF4BFC PC1.0 0x00ADC14C XB1.0 ?. Name src: inferred
BSStringT<char> g_kUnusedSkillStringA;


// INIT PC1.2.1 0x009E4210 XB1.2.1 0x829E5E00 PC1.2 0x009E3F30 PC1.1 0x009B1A90 PC1.0 0x009A4910 XB1.0 ?.
// DEST PC1.2.1 0x00A1C510 XB1.2.1 0x82A19A38 PC1.2 0x00A1C230 PC1.1 0x009F2440 PC1.0 0x009E0DC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3651C XB1.2.1 ? PC1.2 0x00B3651C PC1.1 0x00AF4BE4 PC1.0 0x00ADC134 XB1.0 ?. Name src: inferred
BSStringT<char> g_kUnusedSkillStringB;



// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void TESDescription::ClearDataComponent(void)
{
}

// GLOBAL PC1.2.1 0x00B10D90 XB1.2.1 ? PC1.2 0x00B10D90 PC1.1 0x00AD1D2C PC1.0 0x00ABC72C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection>* GSSpecializationNames::SpecNameGameSettings[3] = { &sSpecNameCombat, &sSpecNameMagic, &sSpecNameStealth };

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052E7E0 XB1.2.1 ? PC1.2 0x0052E4F0 PC1.1 0x005231F0 PC1.0 0x00523650 XB1.0 ?.
const char* GSSpecializationNames::GetSpecializationName(SPECIALIZATION aIndex)
{
    if (aIndex < SPECIALIZATION_COMBAT || aIndex >= SPECIALIZATION_COUNT || !GSSpecializationNames::SpecNameGameSettings[aIndex]) return 0;
    return GSSpecializationNames::SpecNameGameSettings[aIndex]->String();
}
