// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectWEAP.cpp).
#include "BSHavok/bhkRigidBody.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include <malloc.h>
#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/BSString.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESScript.h"

// GLOBAL PC1.2.1 0x00B35588 XB1.2.1 ? PC1.2 0x00B35588 PC1.1 0x00AF1C04 PC1.0 0x00AD9FEC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iMaxArrowsInQuiver;

// FUNCTION PC1.2.1 0x004BB4B0 XB1.2.1 ? PC1.2 0x004BB1F0 PC1.1 0x004B2500 PC1.0 0x004B2650 XB1.0 ?.
TESObjectWEAP::~TESObjectWEAP()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004BB610 XB1.2.1 0x821EECA8 PC1.2 0x004BB350 PC1.1 0x004B2650 PC1.0 0x004B27A0 XB1.0 ?.
TESObjectWEAP::TESObjectWEAP()
{
    SetFormType(WEAP_ID);
    memset(&data, 0, sizeof(data));
    TESForm::InitializeData();
    SetCastingType(MagicSystem::WHEN_STRIKES);
}

// FUNCTION PC1.2.1 0x004BB600 XB1.2.1 0x821EF660 PC1.2 0x004BB330 PC1.1 0x004B2610 PC1.0 0x004B2760 XB1.0 ?.
// FUNCTION PC1.2.1 0x004BB760 XB1.2.1 0x821EEE40 PC1.2 0x004BB4A0 PC1.1 0x004B2790 PC1.0 0x004B28E0 XB1.0 ?.

// FUNCTION PC1.2.1 0x004A9400 XB1.2.1 0x821DA040 PC1.2 0x004A9190 PC1.1 0x004A1BA0 PC1.0 0x004A1CF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004A9540 XB1.2.1 0x821D97F0 PC1.2 0x004A92B0 PC1.1 0x004A1E30 PC1.0 0x004A1F80 XB1.0 ?.

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BB5E0 XB1.2.1 0x821EF668 PC1.2 0x004BB310 PC1.1 0x004B2620 PC1.0 0x004B2770 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BB070 XB1.2.1 ? PC1.2 0x004BADB0 PC1.1 0x004B2480 PC1.0 0x004B25D0 XB1.0 ?.
UInt16 TESObjectWEAP::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = TESForm::GetSaveSize(aiFlags);
    isize = static_cast<UInt16>(isize + TESValueForm::GetSaveSize(aiFlags));
    return isize;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BB0F0 XB1.2.1 0x821EEFD0 PC1.2 0x004BAE30 PC1.1 0x004B2100 PC1.0 0x004B2250 XB1.0 ?.
void TESObjectWEAP::InitializeData()
{
    memset(&data, 0, sizeof(data));
    TESForm::InitializeData();
    SetCastingType(MagicSystem::WHEN_STRIKES);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BB120 XB1.2.1 0x821EF018 PC1.2 0x004BAE60 PC1.1 0x004B2130 PC1.0 0x004B2280 XB1.0 ?.
void TESObjectWEAP::InitItem()
{
    if (!GetInitialized())
    {
        TESScriptableForm::InitItem(this);
        TESEnchantableForm::InitItem(this);
        SetInitialized(1);
    }
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BB150 XB1.2.1 0x821EF078 PC1.2 0x004BAE90 PC1.1 0x004B2160 PC1.0 0x004B22B0 XB1.0 ?.
bool TESObjectWEAP::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != WEAP_ID)
        return false;
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'ATAD':
            LoadData(apFile, &data, 0x10);
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'IRCS':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                pFormScript = (Script*)(uintptr_t)tempint;
                TESScriptableForm::InitItem(this);
            }
            break;
        case 'MANE':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                SetFormEnchanting((EnchantmentItem*)(uintptr_t)tempint);
            }
            break;
        case 'MANA':
            {
                UInt16 stempval = 0;
                apFile->GetChunkData(stempval);
                iAmountofEnchantment = stempval;
            }
            break;
        case 'NOCI':
            TESTexture::LoadTextureChunk(this, apFile);
            break;
        case 'LDOM':
        case 'BDOM':
        case 'TDOM':
            TESModel::LoadModelChunk(this, apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    if (data.eType >= 6)
    {
        Warning("Clearing invalid type on weapon '%s' (%08X).", GetFormEditorID(), GetFormID());
        data.eType = 0;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BB000 XB1.2.1 0x821EF310 PC1.2 0x004BAD40 PC1.1 0x004B2340 PC1.0 0x004B2490 XB1.0 ?.
void TESObjectWEAP::Save()
{
    StartForm();
    TESFullName::Save();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    TESTexture::Save(ICON_ID);
    TESScriptableForm::Save();
    TESEnchantableForm::Save();
    SaveData(&data, sizeof(data));
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BB350 XB1.2.1 0x821EF408 PC1.2 0x004BB090 PC1.1 0x004B23A0 PC1.0 0x004B24F0 XB1.0 ?.
void TESObjectWEAP::Copy(TESForm* apCopy)
{
    TESObjectWEAP* weap = dynamic_cast<TESObjectWEAP*>(apCopy);
    if (weap)
    {
        CopyAllComponents(apCopy);
        memcpy(&data, &weap->data, sizeof(data));
        SetFormType(weap->GetFormType());
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BB3C0 XB1.2.1 0x821EF490 PC1.2 0x004BB100 PC1.1 0x004B2400 PC1.0 0x004B2550 XB1.0 ?.
bool TESObjectWEAP::Compare(TESForm* apCompare)
{
    TESObjectWEAP* pComp = dynamic_cast<TESObjectWEAP*>(apCompare);
    if (!pComp)
        return true;
    else if (CompareAllComponents(pComp))
        return true;
    else
        return memcmp(&data, &pComp->data, sizeof(data)) ? true : false;
}

// Staves are cast when used, other weapons on strikes.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BB4A0 XB1.2.1 0x821EF548 PC1.2 0x004BB1E0 PC1.1 0x004B2470 PC1.0 0x004B25C0 XB1.0 ?.
MagicSystem::CastingType TESObjectWEAP::GetCastingType()
{
    return (MagicSystem::CastingType)(((SInt8)data.eType != 4) + 1);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004BB5D0 XB1.2.1 0x821EF658 PC1.2 0x004BB340 PC1.1 0x004B2630 PC1.0 0x004B2780 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BB0A0 XB1.2.1 0x821EF568 PC1.2 0x004BADE0 PC1.1 0x004B24B0 PC1.0 0x004B2600 XB1.0 ?.
void TESObjectWEAP::SaveGame(UInt32 aiFlags)
{
    TESForm::SaveGame(aiFlags);
    TESValueForm::SaveGame(aiFlags);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004BB5F0 XB1.2.1 0x821EF650 PC1.2 0x004BB320 PC1.1 0x004B2640 PC1.0 0x004B2790 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BB0C0 XB1.2.1 0x821EF5C8 PC1.2 0x004BAE00 PC1.1 0x004B24D0 PC1.0 0x004B2620 XB1.0 ?.
void TESObjectWEAP::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    TESForm::LoadGame(aiFlags, aiCurrentFlags);
    TESValueForm::LoadGame(aiFlags, aiCurrentFlags);
}

// Skill actor value of each weapon type.
// GLOBAL PC1.2.1 0x00B086A0 XB1.2.1 ? PC1.2 0x00B086A0 PC1.1 0x00AC9840 PC1.0 0x00AB4240 XB1.0 ?. Name src: OR PDB
UInt32 weaponToWeaponSkill[6] = { 14, 14, 16, 16, 16, 28 };

// Animation weapon type of each weapon type.
// GLOBAL PC1.2.1 0x00B086B8 XB1.2.1 0x82A6E98C PC1.2 0x00B086B8 PC1.1 0x00AC9858 PC1.0 0x00AB4258 XB1.0 ?. Name src: OR PDB
UInt32 weaponToAnimGroupWeapon[6] = { 2, 3, 2, 3, 4, 5 };

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BB060 XB1.2.1 ? PC1.2 0x004BADA0 PC1.1 0x004B2460 PC1.0 0x004B25B0 XB1.0 ?.
ActorValue::Index TESObjectWEAP::GetWeaponSkill()
{
    return (ActorValue::Index)(weaponToWeaponSkill[data.eType]);
}
