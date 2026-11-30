// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectARMO.cpp).
#include <malloc.h>
#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESScript.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009E2790 XB1.2.1 ? PC1.2 0x009E24B0 PC1.1 0x009AB720 PC1.0 0x009A1460 XB1.0 ?.
// DEST PC1.2.1 0x00A1B690 XB1.2.1 ? PC1.2 0x00A1B3B0 PC1.1 0x009F1B60 PC1.0 0x009E04E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35ADC XB1.2.1 ? PC1.2 0x00B35ADC PC1.1 0x00AF2A08 PC1.0 0x00ADAB78 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sArmorWeightLight("sArmorWeightLight", "Light");
// INIT PC1.2.1 0x009E27B0 XB1.2.1 ? PC1.2 0x009E24D0 PC1.1 0x009AB740 PC1.0 0x009A1480 XB1.0 ?.
// DEST PC1.2.1 0x00A1B6A0 XB1.2.1 ? PC1.2 0x00A1B3C0 PC1.1 0x009F1B70 PC1.0 0x009E04F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35AE4 XB1.2.1 ? PC1.2 0x00B35AE4 PC1.1 0x00AF29E8 PC1.0 0x00ADAB88 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sArmorWeightHeavy("sArmorWeightHeavy", "Heavy");
// Names of the armor weights (light, heavy).
// GLOBAL PC1.2.1 0x00B084E8 XB1.2.1 ? PC1.2 0x00B084E8 PC1.1 0x00AC9688 PC1.0 0x00AB4088 XB1.0 ?. Name src: inferred
Setting* g_apArmorWeightNames[2] = { &sArmorWeightLight, &sArmorWeightHeavy };
// INIT PC1.2.1 0x009E27D0 XB1.2.1 ? PC1.2 0x009E24F0 PC1.1 0x009AB760 PC1.0 0x009A14A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B6B0 XB1.2.1 ? PC1.2 0x00A1B3D0 PC1.1 F0x009F1B80 PC1.0 F0x009E0500 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35AEC XB1.2.1 ? PC1.2 0x00B35AEC PC1.1 0x00AF29D8 PC1.0 0x00ADAB90 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iArmorWeightHelmet("iArmorWeightHelmet", 5);
// INIT PC1.2.1 0x009E27F0 XB1.2.1 ? PC1.2 0x009E2510 PC1.1 0x009AB780 PC1.0 0x009A14C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B6C0 XB1.2.1 ? PC1.2 0x00A1B3E0 PC1.1 0x009F1B90 PC1.0 0x009E0510 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35AF4 XB1.2.1 ? PC1.2 0x00B35AF4 PC1.1 0x00AF2998 PC1.0 0x00ADAB68 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iArmorWeightCuirass("iArmorWeightCuirass", 30);
// INIT PC1.2.1 0x009E2810 XB1.2.1 ? PC1.2 0x009E2530 PC1.1 0x009AB7A0 PC1.0 0x009A14E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B6D0 XB1.2.1 ? PC1.2 0x00A1B3F0 PC1.1 0x009F1BA0 PC1.0 0x009E0520 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35AFC XB1.2.1 ? PC1.2 0x00B35AFC PC1.1 0x00AF29C8 PC1.0 0x00ADAB98 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iArmorWeightGreaves("iArmorWeightGreaves", 15);
// INIT PC1.2.1 0x009E2830 XB1.2.1 ? PC1.2 0x009E2550 PC1.1 0x009AB7C0 PC1.0 0x009A1500 XB1.0 ?.
// DEST PC1.2.1 0x00A1B6E0 XB1.2.1 ? PC1.2 0x00A1B400 PC1.1 0x009F1BB0 PC1.0 0x009E0530 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35B04 XB1.2.1 ? PC1.2 0x00B35B04 PC1.1 0x00AF29E0 PC1.0 0x00ADAB70 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iArmorWeightGauntlets("iArmorWeightGauntlets", 5);
// INIT PC1.2.1 0x009E2850 XB1.2.1 ? PC1.2 0x009E2570 PC1.1 0x009AB7E0 PC1.0 0x009A1520 XB1.0 ?.
// DEST PC1.2.1 0x00A1B6F0 XB1.2.1 ? PC1.2 0x00A1B410 PC1.1 0x009F1BC0 PC1.0 0x009E0540 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35B0C XB1.2.1 ? PC1.2 0x00B35B0C PC1.1 0x00AF29A4 PC1.0 0x00ADABA0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iArmorWeightBoots("iArmorWeightBoots", 20);
// INIT PC1.2.1 0x009E2870 XB1.2.1 ? PC1.2 0x009E2590 PC1.1 0x009AB800 PC1.0 0x009A1540 XB1.0 ?.
// DEST PC1.2.1 0x00A1B700 XB1.2.1 ? PC1.2 0x00A1B420 PC1.1 0x009F1BD0 PC1.0 0x009E0550 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35B14 XB1.2.1 ? PC1.2 0x00B35B14 PC1.1 0x00AF29F8 PC1.0 0x00ADAB80 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iArmorWeightShield("iArmorWeightShield", 15);

// FUNCTION PC1.2.1 0x004B4C90 XB1.2.1 0x821E6828 PC1.2 0x004B4A10 PC1.1 0x004AC670 PC1.0 0x004AC810 XB1.0 ?.
TESObjectARMO::~TESObjectARMO()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004B5140 XB1.2.1 0x821E6540 PC1.2 0x004B4EC0 PC1.1 0x004AC750 PC1.0 0x004AC920 XB1.0 ?.
TESObjectARMO::TESObjectARMO()
{
    SetFormType(ARMO_ID);
    memset(&data.sRating, 0, sizeof(data.sRating));
    TESForm::InitializeData();
    SetCastingType(MagicSystem::CONSTANT_EFFECT);
}

// FUNCTION PC1.2.1 0x004B5240 XB1.2.1 0x821E6688 PC1.2 0x004B4FC0 PC1.1 0x004AC850 PC1.0 0x004ACA20 XB1.0 ?.

// FUNCTION PC1.2.1 0x004B6230 XB1.2.1 0x821E7F20 PC1.2 0x004B5FA0 PC1.1 0x004AD7E0 PC1.0 0x004AD970 XB1.0 ?.

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x004B5D90 XB1.2.1 ? PC1.2 F0x004B5B10 PC1.1 F0x004AD6D0 PC1.0 F0x004AC8F0 XB1.0 ?.
// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B5D90 XB1.2.1 0x821E7158 PC1.2 0x004B5B10 PC1.1 0x004AD6D0 PC1.0 0x004AC8F0 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B5BE0 XB1.2.1 ? PC1.2 0x004B5960 PC1.1 0x004AD1E0 PC1.0 0x004AC390 XB1.0 ?.
UInt16 TESObjectARMO::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = TESForm::GetSaveSize(aiFlags);
    isize = static_cast<UInt16>(isize + TESValueForm::GetSaveSize(aiFlags));
    return isize;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B4C00 XB1.2.1 0x821E6910 PC1.2 0x004B4980 PC1.1 0x004AC090 PC1.0 0x004AC220 XB1.0 ?.
void TESObjectARMO::InitializeData()
{
    data.sRating = 0;
    TESForm::InitializeData();
    SetCastingType(MagicSystem::CONSTANT_EFFECT);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B4C20 XB1.2.1 ? PC1.2 0x004B49A0 PC1.1 0x004AC0B0 PC1.0 0x004AC240 XB1.0 ?.
void TESObjectARMO::InitItem()
{
    if (!GetInitialized())
    {
        if (!bipedModelData.sBipedObjectSlots)
            Warning("Armor '%s' needs to have biped slots selected in the editor.", GetFormEditorID());
        TESScriptableForm::InitItem(this);
        TESEnchantableForm::InitItem(this);
        SetInitialized(1);
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004B4D90 XB1.2.1 0x821E6950 PC1.2 0x004B4B10 PC1.1 0x004AC2A0 PC1.0 0x004AC440 XB1.0 ?.
bool TESObjectARMO::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != ARMO_ID)
        return false;
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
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
        case 'TDMB':
            apFile->GetChunkData(&bipedModelData, 4);
            break;
        case 'LDOM':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0);
                TESModel* model = &bipedModel[SEX_MALE];
                model->SetModel(pMessage);
            }
            break;
        case 'BDOM':
            {
                float fTemp;
                apFile->GetChunkData(fTemp);
                bipedModel[SEX_MALE].SetModelBoundSize(fTemp);
            }
            break;
        case 'TDOM':
            TESModel::LoadModelTextureChunk(&bipedModel[SEX_MALE], apFile);
            break;
        case '2DOM':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0);
                TESModel* model = &worldModel[SEX_MALE];
                model->SetModel(pMessage);
            }
            break;
        case 'B2OM':
            {
                float fTemp;
                apFile->GetChunkData(fTemp);
                this->worldModel[SEX_MALE].SetModelBoundSize(fTemp);
            }
            break;
        case 'T2OM':
            TESModel::LoadModelTextureChunk(&worldModel[SEX_MALE], apFile);
            break;
        case '3DOM':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0);
                TESModel* model = &bipedModel[SEX_FEMALE];
                model->SetModel(pMessage);
            }
            break;
        case 'B3OM':
            {
                float fTemp;
                apFile->GetChunkData(fTemp);
                bipedModel[SEX_FEMALE].SetModelBoundSize(fTemp);
            }
            break;
        case 'T3OM':
            TESModel::LoadModelTextureChunk(&bipedModel[SEX_FEMALE], apFile);
            break;
        case '4DOM':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0);
                TESModel* model = &worldModel[SEX_FEMALE];
                model->SetModel(pMessage);
            }
            break;
        case 'B4OM':
            {
                float fTemp;
                apFile->GetChunkData(fTemp);
                worldModel[SEX_FEMALE].SetModelBoundSize(fTemp);
            }
            break;
        case 'T4OM':
            TESModel::LoadModelTextureChunk(&worldModel[SEX_FEMALE], apFile);
            break;
        case 'NOCI':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0);
                inventoryIcon[SEX_MALE].SetTextureName(pMessage);
            }
            break;
        case '2OCI':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0);
                this->inventoryIcon[SEX_FEMALE].SetTextureName(pMessage);
            }
            break;
        case 'ATAD':
            LoadData(apFile, &data.sRating, 2);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B4A30 XB1.2.1 0x821E6F08 PC1.2 0x004B47A0 PC1.1 0x004AC100 PC1.0 0x004AC290 XB1.0 ?.
void TESObjectARMO::Save()
{
    StartForm();
    TESFullName::Save();
    TESScriptableForm::Save();
    TESEnchantableForm::Save();
    TESBipedModelForm::Save();
    SaveData(&data.sRating, 2);
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B4A70 XB1.2.1 0x821E6FB8 PC1.2 0x004B47E0 PC1.1 0x004AC140 PC1.0 0x004AC2D0 XB1.0 ?.
void TESObjectARMO::Copy(TESForm* apCopy)
{
    TESObjectARMO* parmo = dynamic_cast<TESObjectARMO*>(apCopy);
    if (parmo)
    {
        CopyAllComponents(apCopy);
        data.sRating = parmo->data.sRating;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B4AC0 XB1.2.1 0x821E7018 PC1.2 0x004B4830 PC1.1 0x004AC190 PC1.0 0x004AC320 XB1.0 ?.
bool TESObjectARMO::Compare(TESForm* apCompare)
{
    TESObjectARMO* pcomp = dynamic_cast<TESObjectARMO*>(apCompare);
    if (!pcomp)
        return true;
    else if (CompareAllComponents(pcomp))
        return true;
    else
        return memcmp(&data.sRating, &pcomp->data.sRating, 2) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B4C70 XB1.2.1 ? PC1.2 0x004B49F0 PC1.1 0x004AC1E0 PC1.0 0x004AC370 XB1.0 ?.
bool TESObjectARMO::GetArmorWeight()
{
    return bipedModelData.sFlags >> 7;
}

// Heavy or light armor skill actor value.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B4C80 XB1.2.1 ? PC1.2 0x004B4A00 PC1.1 0x004AC1F0 PC1.0 0x004AC380 XB1.0 ?.
ActorValue::Index TESObjectARMO::GetArmorSkill()
{
    return (ActorValue::Index)((bipedModelData.sFlags & 0x80) ? 0x12 : 0x1B);
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // 1.2 change: inline in the header before 1.2.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004887F0 XB1.2.1 ? PC1.2 0x00488620 PC1.1 - PC1.0 - XB1.0 ?.
float TESObjectARMO::GetArmorRating()
{
    return (float)(data.sRating / 100.0);
}
#endif

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x004B4D80 XB1.2.1 ? PC1.2 F0x004B5B00 PC1.1 F0x004AD6E0 PC1.0 F0x004AC900 XB1.0 ?.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004B4D80 XB1.2.1 0x821E8850 PC1.2 0x004B5B00 PC1.1 0x004AD6E0 PC1.0 0x004AC900 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B4B50 XB1.2.1 0x821E87F0 PC1.2 0x004B5990 PC1.1 0x004AC200 PC1.0 0x004AD3B0 XB1.0 ?.
void TESObjectARMO::SaveGame(UInt32 aiFlags)
{
    TESForm::SaveGame(aiFlags);
    TESValueForm::SaveGame(aiFlags);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x004B5DA0 XB1.2.1 ? PC1.2 F0x004B4B00 PC1.1 F0x004AD6F0 PC1.0 F0x004AC910 XB1.0 ?.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004B5DA0 XB1.2.1 0x821E7160 PC1.2 0x004B4B00 PC1.1 0x004AD6F0 PC1.0 0x004AC910 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B5C10 XB1.2.1 0x821E70D0 PC1.2 0x004B48C0 PC1.1 0x004AD210 PC1.0 0x004AD3D0 XB1.0 ?.
void TESObjectARMO::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    TESForm::LoadGame(aiFlags, aiCurrentFlags);
    TESValueForm::LoadGame(aiFlags, aiCurrentFlags);
}
