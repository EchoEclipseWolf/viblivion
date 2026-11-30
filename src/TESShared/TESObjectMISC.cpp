// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectMISC.cpp).
#include <malloc.h>
#include "TESShared/TESFile.h"
#include "TESShared/TESKey.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"

// FUNCTION PC1.2.1 0x004B9770 XB1.2.1 ? PC1.2 0x004B94C0 PC1.1 0x004B0AD0 PC1.0 0x004B0C70 XB1.0 ?.
TESObjectMISC::~TESObjectMISC()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004B9850 XB1.2.1 0x821ED138 PC1.2 0x004B95A0 PC1.1 0x004B0BB0 PC1.0 0x004B0D50 XB1.0 ?.
// FUNCTION PC1.2.1 0x004B9950 XB1.2.1 0x821ECC28 PC1.2 0x004B96A0 PC1.1 0x004B0CA0 PC1.0 0x004B0E40 XB1.0 ?.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x004B48F0 XB1.2.1 ? PC1.2 F0x004AF220 PC1.1 F0x004ABF50 PC1.0 F0x004A7850 XB1.0 ?.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004B48F0 XB1.2.1 0x821E6520 PC1.2 0x004AF220 PC1.1 0x004ABF50 PC1.0 0x004A7850 XB1.0 ?.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x004AF4C0 XB1.2.1 ? PC1.2 F0x004B4650 PC1.1 F0x004ABF60 PC1.0 F0x004A7860 XB1.0 ?.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004AF4C0 XB1.2.1 0x821E6530 PC1.2 0x004B4650 PC1.1 0x004ABF60 PC1.0 0x004A7860 XB1.0 ?.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x004AF4B0 XB1.2.1 ? PC1.2 F0x004B4670 PC1.1 F0x004ABF70 PC1.0 F0x004A7870 XB1.0 ?.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004AF4B0 XB1.2.1 0x821E6528 PC1.2 0x004B4670 PC1.1 0x004ABF70 PC1.0 0x004A7870 XB1.0 ?.

// FUNCTION PC1.2.1 0x004AF4D0 XB1.2.1 0x821DF690 PC1.2 0x004AF210 PC1.1 0x004A76C0 PC1.0 0x004A7840 XB1.0 ?.
// FUNCTION PC1.2.1 0x004AF570 XB1.2.1 0x821DF5D8 PC1.2 0x004AF2C0 PC1.1 0x004A76D0 PC1.0 0x004A7880 XB1.0 ?.

// FUNCTION PC1.2.1 0x004BBD00 XB1.2.1 0x821F0248 PC1.2 0x004BBA30 PC1.1 0x004B2FE0 PC1.0 0x004B3120 XB1.0 ?.
// FUNCTION PC1.2.1 0x004BBDA0 XB1.2.1 0x821EFCC8 PC1.2 0x004BBAD0 PC1.1 0x004B3070 PC1.0 0x004B31B0 XB1.0 ?.

// FUNCTION PC1.2.1 0x004BB950 XB1.2.1 0x821EFC20 PC1.2 0x004BB680 PC1.1 0x004B2970 PC1.0 0x004B2AB0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004BBA10 XB1.2.1 0x821EF740 PC1.2 0x004BB740 PC1.1 0x004B2BC0 PC1.0 0x004B2D00 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B4590 XB1.2.1 0x821ECD78 PC1.2 0x004B42F0 PC1.1 0x004B0860 PC1.0 0x004B09D0 XB1.0 ?.
void TESObjectMISC::InitItem()
{
    if (!GetInitialized())
    {
        TESScriptableForm::InitItem(this);
        SetInitialized(1);
    }
}

// FUNCTION PC1.2.1 0x004B9860 XB1.2.1 0x821ECB08 PC1.2 0x004B95B0 PC1.1 0x004B0BC0 PC1.0 0x004B0D60 XB1.0 ?.
TESObjectMISC::TESObjectMISC()
{
    SetFormType(MISC_ID);
    SetInitialized(1);
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B9600 XB1.2.1 0x821ECDC8 PC1.2 0x004B9350 PC1.1 0x004B0890 PC1.0 0x004B0A00 XB1.0 ?.
bool TESObjectMISC::Load(TESFile* apFile)
{
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'ATAD':
            LoadData(apFile, 0, 0);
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
// FUNCTION PC1.2.1 0x004B94F0 XB1.2.1 0x821ECF98 PC1.2 0x004B9260 PC1.1 0x004B09F0 PC1.0 0x004B0B60 XB1.0 ?.
void TESObjectMISC::Save()
{
    StartForm();
    TESFullName::Save();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    TESTexture::Save(ICON_ID);
    TESScriptableForm::Save();
    SaveData(0, 0);
    CloseForm();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B9540 XB1.2.1 0x821ED048 PC1.2 0x004B92B0 PC1.1 0x004B0A40 PC1.0 0x004B0BB0 XB1.0 ?.
void TESObjectMISC::Copy(TESForm* apCopy)
{
    TESObjectMISC* pmisc = dynamic_cast<TESObjectMISC*>(apCopy);
    if (pmisc)
        CopyAllComponents(apCopy);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B9570 XB1.2.1 0x821ED0B0 PC1.2 0x004B92E0 PC1.1 0x004B0A70 PC1.0 0x004B0BE0 XB1.0 ?.
bool TESObjectMISC::Compare(TESForm* apCompare)
{
    TESObjectMISC* pcomp = dynamic_cast<TESObjectMISC*>(apCompare);
    if (!pcomp)
        return true;
    return CompareAllComponents(pcomp) ? true : false;
}
