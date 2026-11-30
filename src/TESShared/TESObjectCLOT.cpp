// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectCLOT.cpp).
#include <malloc.h>
#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESScript.h"

// FUNCTION PC1.2.1 0x004B5CB0 XB1.2.1 0x821E7F80 PC1.2 0x004B5A20 PC1.1 0x004AD600 PC1.0 0x004AD7C0 XB1.0 ?.
TESObjectCLOT::~TESObjectCLOT()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004B6150 XB1.2.1 0x821E7DF8 PC1.2 0x004B5EC0 PC1.1 0x004AD700 PC1.0 0x004AD890 XB1.0 ?.
TESObjectCLOT::TESObjectCLOT()
{
    SetFormType(CLOT_ID);
    TESForm::InitializeData();
    SetCastingType(MagicSystem::CONSTANT_EFFECT);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B5C40 XB1.2.1 0x821E8050 PC1.2 0x004B59B0 PC1.1 0x004AD0C0 PC1.0 0x004AD290 XB1.0 ?.
void TESObjectCLOT::InitializeData()
{
    TESForm::InitializeData();
    SetCastingType(MagicSystem::CONSTANT_EFFECT);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B5C60 XB1.2.1 0x821E8088 PC1.2 0x004B59D0 PC1.1 0x004AD0E0 PC1.0 0x004AD2B0 XB1.0 ?.
void TESObjectCLOT::InitItem()
{
    if (!GetInitialized())
    {
        if (!bipedModelData.sBipedObjectSlots)
            Warning("Clothing '%s' needs to have biped slots selected in the editor.", GetFormEditorID());
        TESScriptableForm::InitItem(this);
        TESEnchantableForm::InitItem(this);
        SetInitialized(1);
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004B5DB0 XB1.2.1 0x821E80E8 PC1.2 0x004B5B20 PC1.1 0x004AD240 PC1.0 0x004AD400 XB1.0 ?.
bool TESObjectCLOT::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != CLOT_ID)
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
            LoadData(apFile, 0, 0);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B5B30 XB1.2.1 0x821E8670 PC1.2 0x004B58B0 PC1.1 0x004AD130 PC1.0 0x004AD300 XB1.0 ?.
void TESObjectCLOT::Save()
{
    StartForm();
    TESFullName::Save();
    TESScriptableForm::Save();
    TESEnchantableForm::Save();
    TESBipedModelForm::Save();
    SaveData(0, 0);
    CloseForm();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B5B70 XB1.2.1 0x821E8700 PC1.2 0x004B58F0 PC1.1 0x004AD170 PC1.0 0x004AD340 XB1.0 ?.
void TESObjectCLOT::Copy(TESForm* apCopy)
{
    TESObjectCLOT* pClothing = dynamic_cast<TESObjectCLOT*>(apCopy);
    if (pClothing)
        CopyAllComponents(apCopy);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B5BA0 XB1.2.1 0x821E8768 PC1.2 0x004B5920 PC1.1 0x004AD1A0 PC1.0 0x004AD370 XB1.0 ?.
bool TESObjectCLOT::Compare(TESForm* apCompare)
{
    TESObjectCLOT* pClothing = dynamic_cast<TESObjectCLOT*>(apCompare);
    if (!pClothing)
        return true;
    return CompareAllComponents(pClothing) ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x004B5BE0 XB1.2.1 ? PC1.2 F0x004B5960 PC1.1 F0x004AD1E0 PC1.0 F0x004AC390 XB1.0 ?.
UInt16 TESObjectCLOT::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = TESForm::GetSaveSize(aiFlags);
    isize = static_cast<UInt16>(isize + TESValueForm::GetSaveSize(aiFlags));
    return isize;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004B4B50 XB1.2.1 ? PC1.2 F0x004B5990 PC1.1 F0x004AC200 PC1.0 F0x004AD3B0 XB1.0 ?.
void TESObjectCLOT::SaveGame(UInt32 aiFlags)
{
    TESForm::SaveGame(aiFlags);
    TESValueForm::SaveGame(aiFlags);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004B5C10 XB1.2.1 ? PC1.2 F0x004B48C0 PC1.1 F0x004AD210 PC1.0 F0x004AD3D0 XB1.0 ?.
void TESObjectCLOT::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    TESForm::LoadGame(aiFlags, aiCurrentFlags);
    TESValueForm::LoadGame(aiFlags, aiCurrentFlags);
}
