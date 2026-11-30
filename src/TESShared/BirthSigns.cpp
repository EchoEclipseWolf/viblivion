// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BirthSigns.cpp).
#include <malloc.h>
#include "TESShared/BirthSigns.h"
#include "TESShared/TESFile.h"

// FUNCTION PC1.2.1 0x00519530 XB1.2.1 ? PC1.2 0x00519790 PC1.1 0x0050E7A0 PC1.0 0x0050EC60 XB1.0 ?.
BirthSign::~BirthSign()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x005196B0 XB1.2.1 0x82267720 PC1.2 0x00519910 PC1.1 0x0050E900 PC1.0 0x0050EDC0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00519500 XB1.2.1 0x82267AD8 PC1.2 0x00519760 PC1.1 0x0050E770 PC1.0 0x0050EC30 XB1.0 ?.
void BirthSign::InitItem()
{
    if (!GetInitialized())
    {
        TESSpellList::InitItem(this);
        SetInitialized(1);
    }
}

// FUNCTION PC1.2.1 0x005195F0 XB1.2.1 0x82267658 PC1.2 0x00519850 PC1.1 0x0050E850 PC1.0 0x0050ED10 XB1.0 ?.
BirthSign::BirthSign()
{
    SetFormType(BSGN_ID);
    SetInitialized(1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00519330 XB1.2.1 0x822677E8 PC1.2 0x00519590 PC1.1 0x0050E5C0 PC1.0 0x0050EA80 XB1.0 ?.
void BirthSign::Save()
{
    StartForm();
    TESFullName::Save();
    TESTexture::Save(ICON_ID);
    TESDescription::Save();
    TESSpellList::Save();
    CloseForm();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005193E0 XB1.2.1 0x82267850 PC1.2 0x00519640 PC1.1 0x0050E600 PC1.0 0x0050EAC0 XB1.0 ?.
bool BirthSign::Load(TESFile* apFile)
{
    LoadForm(apFile);
    do
    {
        switch ((SInt32)apFile->GetTESChunk())
        {
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'CSED':
            TESDescription::LoadDescriptionData(this, apFile);
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'OLPS':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                TESSpellList::AddSpell((TESForm*)(uintptr_t)tempint);
            }
            break;
        case 'NOCI':
            TESTexture::LoadTextureChunk(this, apFile);
            break;
        }
    } while (apFile->NextChunk());
    SetInitialized(0);
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00519370 XB1.2.1 0x822679E8 PC1.2 0x005195D0 PC1.1 0x0050E700 PC1.0 0x0050EBC0 XB1.0 ?.
void BirthSign::Copy(TESForm* apCopy)
{
    BirthSign* pBS = dynamic_cast<BirthSign*>(apCopy);
    if (pBS)
        CopyAllComponents(apCopy);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005193A0 XB1.2.1 0x82267A50 PC1.2 0x00519600 PC1.1 0x0050E730 PC1.0 0x0050EBF0 XB1.0 ?.
bool BirthSign::Compare(TESForm* apCompare)
{
    BirthSign* pComp = dynamic_cast<BirthSign*>(apCompare);
    if (!pComp)
        return true;
    return CompareAllComponents(pComp) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00519320 XB1.2.1 ? PC1.2 F0x00519580 PC1.1 F0x0050E5B0 PC1.0 F0x0050EA70 XB1.0 ?.
bool BirthSign::SaveEdit(TESFile* apFile)
{
    return TESForm::Save(apFile);
}
