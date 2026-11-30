// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESEyes.cpp).
#include <malloc.h>
#include "TESShared/TESEyes.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESHair.h"

// GLOBAL PC1.2.1 0x00B362BC XB1.2.1 ? PC1.2 0x00B362BC PC1.1 0x00AF4514 PC1.0 0x00ADBC1C XB1.0 ?. Name src: OR PDB
TESEyes* pReanimateEyes;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051ED80 XB1.2.1 ? PC1.2 0x0051EFD0 PC1.1 0x00513D10 PC1.0 0x00514290 XB1.0 ?.
bool TESEyes::IsPlayable()
{
    return (cFlags & 1) ? true : false;
}

// FUNCTION PC1.2.1 0x0051EF30 XB1.2.1 ? PC1.2 0x0051F180 PC1.1 0x00513DC0 PC1.0 0x00514340 XB1.0 ?.
TESEyes::~TESEyes()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x0051F070 XB1.2.1 0x8226E5A0 PC1.2 0x0051F2C0 PC1.1 0x00513EE0 PC1.0 0x00514460 XB1.0 ?.

// FUNCTION PC1.2.1 0x005200E0 XB1.2.1 0x8226FFA8 PC1.2 0x00520320 PC1.1 0x00514F90 PC1.0 0x00515510 XB1.0 ?.
// FUNCTION PC1.2.1 0x005201A0 XB1.2.1 0x8226FAF8 PC1.2 0x005203E0 PC1.1 0x00515040 PC1.0 0x005155C0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051ED20 XB1.2.1 0x8226E640 PC1.2 0x0051EF80 PC1.1 0x00513BC0 PC1.0 0x00514140 XB1.0 ?.
void TESEyes::InitializeData()
{
    cFlags = 0;
    TESForm::InitializeData();
}

// FUNCTION PC1.2.1 0x0051EFD0 XB1.2.1 0x8226E518 PC1.2 0x0051F220 PC1.1 0x00513E50 PC1.0 0x005143D0 XB1.0 ?.
TESEyes::TESEyes()
{
    SetFormType(EYES_ID);
    cFlags = 0;
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051ED40 XB1.2.1 0x8226E650 PC1.2 0x0051EF90 PC1.1 0x00513BD0 PC1.0 0x00514150 XB1.0 ?.
void TESEyes::Save()
{
    StartForm();
    TESFullName::Save();
    TESTexture::Save(ICON_ID);
    SaveData(&cFlags, 1);
    CloseForm();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051ED90 XB1.2.1 0x8226E6B0 PC1.2 0x0051EFE0 PC1.1 0x00513C10 PC1.0 0x00514190 XB1.0 ?.
bool TESEyes::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != EYES_ID)
        return false;
    LoadForm(apFile);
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
        case 'ATAD':
            LoadData(apFile, &cFlags, 1);
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'NOCI':
            TESTexture::LoadTextureChunk(this, apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051EE90 XB1.2.1 0x8226E818 PC1.2 0x0051F0E0 PC1.1 0x00513D20 PC1.0 0x005142A0 XB1.0 ?.
void TESEyes::Copy(TESForm* apCopy)
{
    TESEyes* pcopy = dynamic_cast<TESEyes*>(apCopy);
    if (pcopy)
    {
        CopyAllComponents(apCopy);
        SetPlayable((pcopy->cFlags & 1) != 0);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051EEE0 XB1.2.1 0x8226E8A0 PC1.2 0x0051F130 PC1.1 0x00513D70 PC1.0 0x005142F0 XB1.0 ?.
bool TESEyes::Compare(TESForm* apCompare)
{
    TESEyes* pcomp = dynamic_cast<TESEyes*>(apCompare);
    if (!pcomp)
        return true;
    else if (CompareAllComponents(pcomp))
        return true;
    else
        return ((pcomp->cFlags ^ cFlags) & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051ED30 XB1.2.1 ? PC1.2 F0x004EEEC0 PC1.1 F0x004A6FE0 PC1.0 F0x004A7150 XB1.0 ?.
void TESEyes::ClearData()
{
    TESForm::ClearData();
}
