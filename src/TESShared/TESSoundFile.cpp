// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESSoundFile.cpp).
#include "TESShared/TESForm.h"
#include "TESShared/TESSoundFile.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x005A6A20 XB1.2.1 ? PC1.2 F0x005A68F0 PC1.1 F0x00429B60 PC1.0 F0x0050D630 XB1.0 ?.
void TESSoundFile::InitializeDataComponent()
{
    cSoundFile.Free();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046F100 XB1.2.1 ? PC1.2 0x0046F000 PC1.1 0x00468690 PC1.0 0x00468770 XB1.0 ?.
void TESSoundFile::Save()
{
    if (GetSoundFileLength())
        TESForm::AddChunk(FNAM_ID, (const void*)cSoundFile.c_str(), GetSoundFileLength() + 1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 TESSoundFile::GetSoundFileLength()
{
    return this->cSoundFile.Length();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046F170 XB1.2.1 0x82197D18 PC1.2 0x0046F070 PC1.1 0x004686F0 PC1.0 0x004687D0 XB1.0 ?.
void TESSoundFile::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESSoundFile* pcopy = dynamic_cast<TESSoundFile*>(apCopyFC);
    if (pcopy)
        SetSoundFile(pcopy->cSoundFile.c_str());
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046F1B0 XB1.2.1 0x82197D90 PC1.2 0x0046F0B0 PC1.1 0x00468730 PC1.0 0x00468810 XB1.0 ?.
bool TESSoundFile::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESSoundFile* pcompare = dynamic_cast<TESSoundFile*>(apCompareFC);
    if (!pcompare)
        return true;
    if (GetSoundFileLength() || pcompare->GetSoundFileLength())
    {
        if (GetSoundFileLength() != pcompare->GetSoundFileLength())
            return true;
        if (_stricmp(cSoundFile.c_str(), pcompare->cSoundFile.c_str()))
            return true;
    }
    return false;
}

// Shared with TESModel::SetModel.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0046E080 XB1.2.1 ? PC1.2 F0x0046DF70 PC1.1 F0x004677A0 PC1.0 F0x00467420 XB1.0 ?.
void TESSoundFile::SetSoundFile(const char* apSound)
{
    cSoundFile.Set(apSound, 0);
}
