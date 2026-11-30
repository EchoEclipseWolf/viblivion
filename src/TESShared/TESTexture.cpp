// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESTexture.cpp).
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESTexture.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x005A6A20 XB1.2.1 ? PC1.2 F0x005A68F0 PC1.1 F0x00429B60 PC1.0 F0x0050D630 XB1.0 ?.
void TESTexture::InitializeDataComponent()
{
    TextureName.Free();
}
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00470170 XB1.2.1 0x82198ED0 PC1.2 0x00470070 PC1.1 0x00469620 PC1.0 0x00469720 XB1.0 ?.
void TESTexture::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESTexture* pcopy = dynamic_cast<TESTexture*>(apCopyFC);
    if (pcopy)
        SetTextureName(pcopy->GetTextureName());
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004701B0 XB1.2.1 0x82198F40 PC1.2 0x004700B0 PC1.1 0x00469480 PC1.0 0x00469580 XB1.0 ?.
bool TESTexture::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESTexture* pcompare = dynamic_cast<TESTexture*>(apCompareFC);
    if (!pcompare)
        return true;
    if (TextureName.Length() || pcompare->GetTextureNameLength())
    {
        if (this->TextureName.Length() != pcompare->GetTextureNameLength())
            return true;
        if (_stricmp(GetTextureName(), pcompare->GetTextureName()))
            return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046FF20 XB1.2.1 0x821990F0 PC1.2 0x0046FE20 PC1.1 0x00469660 PC1.0 0x00469760 XB1.0 ?.
const char* TESTexture::GetAsNormalFile(BSStringT<char>& aOutFilename, const char* apTextureName)
{
    char base[0x104];
    char normal[0x104];
    if (!apTextureName)
        return 0;
    strcpy(base, apTextureName);
    char* ext = strrchr(base, '.');
    if (!ext)
        return 0;
    *ext = 0;
    sprintf(normal, "%s_n.dds", base);
    aOutFilename.Set(normal, 0);
    return aOutFilename.m_data;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004702B0 XB1.2.1 0x821990C8 PC1.2 0x004701B0 PC1.1 0x00469790 PC1.0 0x00469890 XB1.0 ?.
const char* TESTexture::GetAsNormalFile(BSStringT<char>& aOutFilename) const
{
    return GetAsNormalFile(aOutFilename, GetTextureName());
}

class Actor;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004702D0 XB1.2.1 0x82199288 PC1.2 0x004701D0 PC1.1 0x00469570 PC1.0 0x00469670 XB1.0 ?.
const char* TESTexture::GetTextureName(TESForm* apObj, TESObjectREFR* apRef)
{
    TESTexture* ptexture = dynamic_cast<TESTexture*>(apObj);
    const char* piconFilename;
    if (!ptexture)
        piconFilename = TESBipedModelForm::GetIcon(apObj, apRef);
    else
        return ptexture->TextureName.c_str();
    return piconFilename ? piconFilename : "";
}

#ifdef XENON
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821991A0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
const char* TESTexture::GetAsSpecularFile(BSStringT<char>* aOutFilename)
{
    return GetAsSpecularFile(aOutFilename, TextureName.c_str());
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821991C8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
const char* TESTexture::GetAsSpecularFile(BSStringT<char>* aOutFilename, const char* apTextureName)
{
    char base[0x104];
    char specular[0x104];
    if (!apTextureName)
        return 0;
    strcpy(base, apTextureName);
    char* ext = strrchr(base, '.');
    if (!ext)
        return 0;
    *ext = 0;
    sprintf(specular, "%s_s.dds", base);
    aOutFilename->Set(specular, 0);
    return aOutFilename->m_data;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046FF10 XB1.2.1 0x82199278 PC1.2 F0x0046C9A0 PC1.1 0x00469400 PC1.0 0x00469500 XB1.0 ?.
char* TESTexture::GetDefaultPath() const
{
    return "Textures\\";
}


// FUNCTION PC1.2.1 0x0046FFD0 XB1.2.1 0x82198D60 PC1.2 0x0046FED0 PC1.1 0x00469700 PC1.0 0x00469800 XB1.0 ?.
TESTexture::TESTexture()
{
    TextureName.Free(0);
}

// FUNCTION PC1.2.1 0x00470040 XB1.2.1 ? PC1.2 0x0046FF40 PC1.1 0x00469760 PC1.0 0x00469860 XB1.0 ?.
TESTexture::~TESTexture()
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00470070 XB1.2.1 0x82198DB8 PC1.2 0x0046FF70 PC1.1 0x00469410 PC1.0 0x00469510 XB1.0 ?.
void TESTexture::Save(CHUNK_ID aeTextureID)
{
    if (GetTextureNameLength())
        TESForm::AddChunk(aeTextureID, GetTextureName(), GetTextureNameLength() + 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046FF00 XB1.2.1 ? PC1.2 0x0046FE00 PC1.1 0x004693F0 PC1.0 0x004694F0 XB1.0 ?.
bool TESTexture::IsTextureChunk(CHUNK_ID aChunk)
{
    return aChunk == 'NOCI' ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004700E0 XB1.2.1 0x82198E48 PC1.2 0x0046FFE0 PC1.1 0x004695B0 PC1.0 0x004696B0 XB1.0 ?.
void TESTexture::LoadTextureChunk(TESTexture* apTexture, TESFile* apFile)
{
    if (apFile && apTexture)
    {
        if (apFile->GetChunkSize())
        {
            char* pmessage = (char*)_alloca(apFile->GetChunkSize());
            apFile->GetChunkData(pmessage, 0);
            apTexture->SetTextureName(pmessage);
        }
        else
            apTexture->TextureName.Free();
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x00449190 XB1.2.1 ? PC1.2 F0x00449370 PC1.1 F0x004432C0 PC1.0 F0x00418900 XB1.0 ?.
UInt32 TESTexture::GetPathLength()
{
    return TextureName.Length();
}
