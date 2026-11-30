// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectAPPA.cpp).
#include <malloc.h>
#include <string.h>
#include "TESShared/TESFile.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESScript.h"

// FUNCTION PC1.2.1 0x004B47F0 XB1.2.1 0x821E5F68 PC1.2 0x004B4550 PC1.1 0x004ABE50 PC1.0 0x004AC010 XB1.0 ?.
TESObjectAPPA::~TESObjectAPPA()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004B4910 XB1.2.1 0x821E5DC8 PC1.2 0x004B4680 PC1.1 0x004ABF80 PC1.0 0x004AC110 XB1.0 ?.
TESObjectAPPA::TESObjectAPPA()
{
    SetFormType(APPA_ID);
    memset(&data.eType, 0, sizeof(data.eType));
    TESForm::InitializeData();
}

// FUNCTION PC1.2.1 0x004B4900 XB1.2.1 0x821E6538 PC1.2 0x004B4660 PC1.1 0x004ABF40 PC1.0 0x004AC100 XB1.0 ?.
// FUNCTION PC1.2.1 0x004B4A10 XB1.2.1 0x821E5F08 PC1.2 0x004B4780 PC1.1 0x004AC070 PC1.0 0x004AC200 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B44F0 XB1.2.1 0x821E6070 PC1.2 0x004B4230 PC1.1 0x004ABB80 PC1.0 0x004ABD70 XB1.0 ?.
void TESObjectAPPA::InitializeData()
{
    data.eType = 0;
    TESForm::InitializeData();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B45C0 XB1.2.1 0x821E6080 PC1.2 0x004B4320 PC1.1 0x004ABB90 PC1.0 0x004ABD80 XB1.0 ?.
bool TESObjectAPPA::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != APPA_ID)
        return false;
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'ATAD':
            LoadData(apFile, &data.eType, 1);
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'IRCS':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                pFormScript = (Script*)(uintptr_t)tempint;
                TESScriptableForm::InitItem(this);
            }
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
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
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B4500 XB1.2.1 0x821E6270 PC1.2 0x004B4240 PC1.1 0x004ABD00 PC1.0 0x004ABEF0 XB1.0 ?.
void TESObjectAPPA::Save()
{
    StartForm();
    TESFullName::Save();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    TESTexture::Save(ICON_ID);
    TESScriptableForm::Save();
    SaveData(&data.eType, 1);
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B4740 XB1.2.1 0x821E6320 PC1.2 0x004B44A0 PC1.1 0x004ABD60 PC1.0 0x004ABF50 XB1.0 ?.
void TESObjectAPPA::Copy(TESForm* apCopy)
{
    TESObjectAPPA* appa = dynamic_cast<TESObjectAPPA*>(apCopy);
    if (appa)
    {
        CopyAllComponents(apCopy);
        data.eType = appa->data.eType;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B4780 XB1.2.1 0x821E6380 PC1.2 0x004B44E0 PC1.1 0x004ABDA0 PC1.0 0x004ABF90 XB1.0 ?.
bool TESObjectAPPA::Compare(TESForm* apCompare)
{
    TESObjectAPPA* pComp = dynamic_cast<TESObjectAPPA*>(apCompare);
    if (!pComp)
        return true;
    else if (CompareAllComponents(pComp))
        return true;
    else
        return memcmp(&data.eType, &pComp->data.eType, 1) ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x004B4560 XB1.2.1 ? PC1.2 F0x004B9320 PC1.1 F0x004ABDF0 PC1.0 0x004ABFE0 XB1.0 ?.
UInt16 TESObjectAPPA::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = TESForm::GetSaveSize(aiFlags);
    isize = static_cast<UInt16>(isize + TESValueForm::GetSaveSize(aiFlags));
    return isize;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004B95B0 XB1.2.1 ? PC1.2 F0x004B42A0 PC1.1 F0x004B0AB0 PC1.0 F0x004B0C20 XB1.0 ?.
void TESObjectAPPA::SaveGame(UInt32 aiFlags)
{
    TESForm::SaveGame(aiFlags);
    TESValueForm::SaveGame(aiFlags);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004B95D0 XB1.2.1 ? PC1.2 F0x004B42C0 PC1.1 F0x004ABE20 PC1.0 F0x004B0C40 XB1.0 ?.
void TESObjectAPPA::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    TESForm::LoadGame(aiFlags, aiCurrentFlags);
    TESValueForm::LoadGame(aiFlags, aiCurrentFlags);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004B4590 XB1.2.1 ? PC1.2 F0x004B42F0 PC1.1 F0x004B0860 PC1.0 F0x004B09D0 XB1.0 ?.
void TESObjectAPPA::InitItem()
{
    if (!GetInitialized())
    {
        TESScriptableForm::InitItem(this);
        SetInitialized(1);
    }
}
