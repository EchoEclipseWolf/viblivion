// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESFullName.cpp).
#include <malloc.h>
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"

// Shared with TESTexture/TESSoundFile::Init.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A6A20 XB1.2.1 ? PC1.2 0x005A68F0 PC1.1 F0x00429B60 PC1.0 0x0050D630 XB1.0 ?.
void TESFullName::InitializeDataComponent()
{
    cFullName.Free();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046C730 XB1.2.1 0x82194B70 PC1.2 0x0046C630 PC1.1 0x00466260 PC1.0 0x004662B0 XB1.0 ?.
void TESFullName::Save()
{
    if (GetFullNameLength())
        TESForm::AddChunk(FULL_ID, GetFullName(), GetFullNameLength() + 1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046C7A0 XB1.2.1 0x82194C00 PC1.2 0x0046C6A0 PC1.1 0x004663D0 PC1.0 0x00466420 XB1.0 ?.
void TESFullName::LoadFullNameChunk(TESFullName* apFullName, TESFile* apFile)
{
    CHUNK_ID chunk;
    if (apFile && apFullName && (chunk = apFile->GetTESChunk()) == 'LLUF')
    {
        if (apFile->GetChunkSize())
        {
            char* pMessage = (char*)_alloca(apFile->GetChunkSize());
            apFile->GetChunkData(pMessage, 0);
            apFullName->SetFullName(pMessage);
        }
        else
        {
            delete apFullName->cFullName.m_data;
            apFullName->cFullName.m_data = 0;
            apFullName->cFullName.m_bufLen = 0;
            apFullName->cFullName.m_dataLen = 0;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046C840 XB1.2.1 0x82194CA8 PC1.2 0x0046C740 PC1.1 0x00466450 PC1.0 0x004664A0 XB1.0 ?.
void TESFullName::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESFullName* pCopy = dynamic_cast<TESFullName*>(apCopyFC);
    if (pCopy)
        cFullName.Set(pCopy->GetFullName(), 0);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046C880 XB1.2.1 0x82194D18 PC1.2 0x0046C780 PC1.1 0x004662C0 PC1.0 0x00466310 XB1.0 ?.
bool TESFullName::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESFullName* pCompare = dynamic_cast<TESFullName*>(apCompareFC);
    if (!pCompare)
        return true;
    if (GetFullNameLength() || pCompare->GetFullNameLength())
    {
        if (GetFullNameLength() != pCompare->GetFullNameLength())
            return true;
        if (cFullName.Compare(pCompare->GetFullName(), false))
            return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00413490 XB1.2.1 ? PC1.2 0x00413490 PC1.1 0x00412D60 PC1.0 0x00412F80 XB1.0 ?.
BSStringT<char> TESFullName::GetFullNameString() const
{
    return cFullName;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void BaseFormComponent::ClearDataComponent()
{
}
