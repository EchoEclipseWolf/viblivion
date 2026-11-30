// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESHair.cpp).
#include <malloc.h>
#include "TESShared/TESEyes.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESHair.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESRace.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESHair::CanBeMale()
{
    return !(cFlags & 2);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESHair::CanBeFemale()
{
    return !(cFlags & 4);
}

// FUNCTION PC1.2.1 0x005200F0 XB1.2.1 ? PC1.2 0x00520330 PC1.1 0x00514FA0 PC1.0 0x00515520 XB1.0 ?.
TESHair::TESHair()
{
    SetFormType(HAIR_ID);
    cFlags = 0;
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051FD90 XB1.2.1 0x8226FBB0 PC1.2 0x0051FFD0 PC1.1 0x00514C50 PC1.0 0x005151D0 XB1.0 ?.
void TESHair::InitializeData()
{
    cFlags = 0;
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051FDA0 XB1.2.1 0x8226FBC8 PC1.2 0x0051FFE0 PC1.1 0x00514C60 PC1.0 0x005151E0 XB1.0 ?.
void TESHair::Save()
{
    StartForm();
    TESFullName::Save();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    TESTexture::Save(ICON_ID);
    SaveData(&cFlags, 1);
    CloseForm();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051FEA0 XB1.2.1 0x8226FC48 PC1.2 0x005200E0 PC1.1 0x00514CB0 PC1.0 0x00515230 XB1.0 ?.
bool TESHair::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != HAIR_ID)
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
        case 'LDOM':
        case 'BDOM':
        case 'TDOM':
            TESModel::LoadModelChunk(this, apFile);
            break;
        case 'NOCI':
            TESTexture::LoadTextureChunk(this, apFile);
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051FDF0 XB1.2.1 0x8226FDF8 PC1.2 0x00520030 PC1.1 0x00514DE0 PC1.0 0x00515360 XB1.0 ?.
void TESHair::Copy(TESForm* apCopy)
{
    TESHair* pcopy = dynamic_cast<TESHair*>(apCopy);
    if (pcopy)
    {
        CopyAllComponents(apCopy);
        cFlags = pcopy->cFlags;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051FE30 XB1.2.1 0x8226FE58 PC1.2 0x00520070 PC1.1 0x00514E20 PC1.0 0x005153A0 XB1.0 ?.
bool TESHair::Compare(TESForm* apCompare)
{
    TESHair* pcomp = dynamic_cast<TESHair*>(apCompare);
    if (!pcomp)
        return true;
    else if (CompareAllComponents(pcomp))
        return true;
    else
        return pcomp->cFlags != cFlags ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051FE80 XB1.2.1 ? PC1.2 0x005200C0 PC1.1 0x00514E70 PC1.0 0x005153F0 XB1.0 ?.
bool TESHair::IsPlayable()
{
    return (cFlags & 1) ? true : false;
}

// FUNCTION PC1.2.1 0x00520030 XB1.2.1 ? PC1.2 0x00520270 PC1.1 0x00514EF0 PC1.0 0x00515470 XB1.0 ?.
TESHair::~TESHair()
{
    TESForm::ClearData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051FE90 XB1.2.1 ? PC1.2 0x005200D0 PC1.1 0x00514E80 PC1.0 0x00515400 XB1.0 ?.
bool TESHair::IsFixedColor()
{
    return ((SInt8)cFlags & 8) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051FFD0 XB1.2.1 ? PC1.2 0x00520210 PC1.1 0x00514E90 PC1.0 0x00515410 XB1.0 ?.
bool TESHair::CanBeHairForNPC(TESNPC* apNPC)
{
    bool bretval = false;
    if (apNPC && apNPC->GetFormRace())
    {
        BSSimpleList<TESHair*>* pNode = apNPC->GetFormRace()->GetHairList();
        while (pNode)
        {
            if (pNode->m_item == this)
            {
                switch (apNPC->GetSex())
                {
                case SEX_MALE:
                    if (!(cFlags & 2))
                        bretval = true;
                    break;
                case SEX_FEMALE:
                    if (!(this->cFlags & 4))
                        bretval = true;
                    break;
                }
                break;
            }
            pNode = pNode->m_pkNext;
        }
    }
    return bretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0051ED30 XB1.2.1 ? PC1.2 F0x004EEEC0 PC1.1 F0x004A6FE0 PC1.0 F0x004A7150 XB1.0 ?.
void TESHair::ClearData()
{
    TESForm::ClearData();
}
