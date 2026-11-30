// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESClass.cpp).
#include "BSShared/BSAssert.h"
#include <float.h>
#include <malloc.h>
#include "TESShared/MessageHandler.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESSkill.h"
#include <time.h>

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051C090 XB1.2.1 0x8226AF48 PC1.2 0x0051C2F0 PC1.1 0x00511290 PC1.0 0x00511820 XB1.0 ?.
bool TESClass::IsMajorSkill(ActorValue::Index aiSkill)
{
    bool bResult = false;
    if (GetFormID() == iClassCharactergenClass.uValue.u)
        return false;
    for (SInt32 i = 0; i < 7; i++)
    {
        if (bResult)
            break;
        if (data.eMajorSkills[i] == aiSkill)
            bResult = true;
    }
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051C0D0 XB1.2.1 ? PC1.2 0x0051C330 PC1.1 0x00511110 PC1.0 0x00511690 XB1.0 ?.
void TESClass::SetPrimaryAttribute(ActorValue::Index aeAttribute)
{
    if (ActorValue::IsAttribute(aeAttribute))
        data.ePrimaryAttribute = aeAttribute;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051C0E0 XB1.2.1 ? PC1.2 0x0051C340 PC1.1 0x00511130 PC1.0 0x005116B0 XB1.0 ?.
void TESClass::SetSecondaryAttribute(ActorValue::Index aeAttribute)
{
    if (ActorValue::IsAttribute(aeAttribute))
        data.eSecondaryAttribute = aeAttribute;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051C0F0 XB1.2.1 ? PC1.2 0x0051C350 PC1.1 0x005111A0 PC1.0 0x00511730 XB1.0 ?.
void TESClass::SetMajorSkill(SInt32 aiIndex, ActorValue::Index aeSkill)
{
    if (ActorValue::IsSkill(aeSkill))
        data.eMajorSkills[aiIndex] = aeSkill;
}

// FUNCTION PC1.2.1 0x0051C110 XB1.2.1 ? PC1.2 0x0051C370 PC1.1 0x00511620 PC1.0 0x00511BB0 XB1.0 ?.
TESClass::~TESClass()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x0051C620 XB1.2.1 0x8226A9C0 PC1.2 0x0051C880 PC1.1 0x00511750 PC1.0 0x00511CE0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051BE70 XB1.2.1 0x8226AB10 PC1.2 0x0051C0C0 PC1.1 0x00511010 PC1.0 0x00511570 XB1.0 ?.
void TESClass::Save()
{
    StartForm();
    TESFullName::Save();
    TESDescription::Save();
    TESTexture::Save(ICON_ID);
    SaveData(&data, sizeof(data));
    CloseForm();
}

// FUNCTION PC1.2.1 0x0051C580 XB1.2.1 ? PC1.2 0x0051C7E0 PC1.1 0x005116B0 PC1.0 0x00511C40 XB1.0 ?.
TESClass::TESClass()
{
    SetFormType(CLAS_ID);
    InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051C1B0 XB1.2.1 0x8226AA70 PC1.2 0x0051C410 PC1.1 0x005111C0 PC1.0 0x00511750 XB1.0 ?.
void TESClass::InitializeData()
{
    memset(&data, 0, sizeof(data));
    for (SInt32 n = 0; n < 7; n++)
    {
        ActorValue::Index skill = ActorValue::ToActorValue(ActorValue::SKILL, n);
        if (ActorValue::IsSkill(skill))
            data.eMajorSkills[n] = skill;
    }
    data.ePrimaryAttribute = ActorValue::STRENGTH;
    data.eSecondaryAttribute = ActorValue::INTELLIGENCE;
    TESForm::InitializeData();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051C210 XB1.2.1 0x8226AB80 PC1.2 0x0051C470 PC1.1 0x00511400 PC1.0 0x00511990 XB1.0 ?.
bool TESClass::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != CLAS_ID)
        return false;
    LoadForm(apFile);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'CSED':
            TESDescription::LoadDescriptionData(this, apFile);
            break;
        case 'ATAD':
            LoadData(apFile, &data, 0x34);
            break;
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
        case 'NOCI':
            TESTexture::LoadTextureChunk(this, apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    if (!CheckData())
        Warning("Class %s contains invalid data. Make sure all attributes and skills are unique.",
                     GetFormEditorID());
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051C030 XB1.2.1 ? PC1.2 0x0051C290 PC1.1 0x00511220 PC1.0 0x005117B0 XB1.0 ?.
bool TESClass::CheckData()
{
    bool valid = true;
    if (data.ePrimaryAttribute == data.eSecondaryAttribute)
        valid = false;
    if (!ActorValue::IsAttribute(data.ePrimaryAttribute) || !ActorValue::IsAttribute(data.eSecondaryAttribute))
        valid = false;
    for (SInt32 i = 0; i < 7 && valid; i++)
    {
        for (SInt32 j = i + 1; j < 7 && valid; j++)
        {
            if (data.eMajorSkills[j] == data.eMajorSkills[i])
                valid = false;
        }
    }
    return valid;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051BF10 XB1.2.1 0x8226AE28 PC1.2 0x0051C170 PC1.1 0x00511050 PC1.0 0x005115B0 XB1.0 ?.
bool TESClass::Compare(TESForm* apCompare)
{
    TESClass* pComp = dynamic_cast<TESClass*>(apCompare);
    if (!pComp)
        return true;
    else if (CompareAllComponents(pComp))
        return true;
    else
        return memcmp(&data, &pComp->data, sizeof(data)) ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051BFE0 XB1.2.1 0x8226AEE0 PC1.2 0x0051C240 PC1.1 0x005110B0 PC1.0 0x00511610 XB1.0 ?.
void TESClass::Copy(TESForm* apCopy)
{
    TESClass* cl = dynamic_cast<TESClass*>(apCopy);
    if (cl)
    {
        CopyAllComponents(apCopy);
        memcpy(&data, cl->GetData(), sizeof(data));
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051BEB0 XB1.2.1 ? PC1.2 0x0051C100 PC1.1 0x00511100 PC1.0 0x00511660 XB1.0 ?.
ActorValue::Index TESClass::GetTrainingSkill()
{
    ActorValue::Index eskill = (ActorValue::Index)(data.cTrainingSkill + 0xC);
    BS_ASSERT_LINE(ActorValue::IsSkill(eskill), "C:\\Projects\\tes4\\TES Shared\\TESClass.cpp", 173);
    return eskill;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0060E0D0 XB1.2.1 ? PC1.2 F0x0060DD70 PC1.1 F0x005FDAC0 PC1.0 0x005116D0 XB1.0 ?.
void TESClass::SetSpecialization(SPECIALIZATION aeSpecialization)
{
    data.eSpecialization = aeSpecialization;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006ECC80 XB1.2.1 ? PC1.2 0x0051C110 PC1.1 F0x007B4860 PC1.0 F0x004A7AF0 XB1.0 ?.
SPECIALIZATION TESClass::GetSpecialization()
{
    return data.eSpecialization;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00780F70 XB1.2.1 ? PC1.2 F0x0093BAE0 PC1.1 F0x0061B910 PC1.0 F0x00948F80 XB1.0 ?.
ActorValue::Index TESClass::GetPrimaryAttribute()
{
    return data.ePrimaryAttribute;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00422DE0 XB1.2.1 ? PC1.2 F0x008B8BE0 PC1.1 F0x0041FB30 PC1.0 F0x0041FCA0 XB1.0 ?.
ActorValue::Index TESClass::GetSecondaryAttribute()
{
    return data.eSecondaryAttribute;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004A9700 XB1.2.1 ? PC1.2 F0x004A9470 PC1.1 F0x004A1F70 PC1.0 F0x004A20A0 XB1.0 ?.
UInt8 TESClass::GetTrainingSkillLevel()
{
    return data.cTrainingLevel;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051BEC0 XB1.2.1 ? PC1.2 0x0051C120 PC1.1 0x00511150 PC1.0 0x005116E0 XB1.0 ?.
bool TESClass::IsPlayable()
{
    return (data.cClassFlags & 1) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051BED0 XB1.2.1 ? PC1.2 0x0051C130 PC1.1 0x00511160 PC1.0 0x005116F0 XB1.0 ?.
void TESClass::SetPlayable(bool abVal)
{
    if (abVal)
        data.cClassFlags |= 1;
    else
        data.cClassFlags &= ~1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051BEF0 XB1.2.1 ? PC1.2 0x0051C150 PC1.1 0x00511180 PC1.0 0x00511710 XB1.0 ?.
bool TESClass::IsGuard()
{
    return ((SInt8)data.cClassFlags & 2) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051BF00 XB1.2.1 ? PC1.2 0x0051C160 PC1.1 0x00511190 PC1.0 0x00511720 XB1.0 ?.
ActorValue::Index TESClass::GetMajorSkill(SInt32 aiIndex)
{
    return (ActorValue::Index)data.eMajorSkills[aiIndex];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051C360 XB1.2.1 ? PC1.2 0x0051C5C0 PC1.1 0x005112D0 PC1.0 0x00511860 XB1.0 ?.
UInt16 TESClass::GetSaveSize()
{
    UInt16 size = 0;
    size += 0x34;
    size += 1;
    if (GetFullName())
        size += strlen(GetFullName());
    size += 1;
    if (GetTextureName())
        size += strlen(GetTextureName());
    return size;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051C3B0 XB1.2.1 0x8226AFA0 PC1.2 0x0051C610 PC1.1 0x00511320 PC1.0 0x005118B0 XB1.0 ?.
void TESClass::SaveGame()
{
    pSaveLoadGame->SaveGameData(&data, 0x34);
    UInt8 clength = 0;
    if (GetFullName())
        clength = strlen(GetFullName());
    pSaveLoadGame->SaveGameData(&clength, 1);
    if (clength)
        pSaveLoadGame->SaveGameData((void*)GetFullName(), clength);
    clength = 0;
    if (GetTextureName())
        clength = strlen(GetTextureName());
    pSaveLoadGame->SaveGameData(&clength, 1);
    if (clength)
        pSaveLoadGame->SaveGameData((void*)GetTextureName(), clength);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051C490 XB1.2.1 0x8226B0C0 PC1.2 0x0051C6F0 PC1.1 0x00511540 PC1.0 0x00511AD0 XB1.0 ?.
void TESClass::LoadGame()
{
    UInt8 clength;
    pSaveLoadGame->LoadGameData(&data, 0x34);
    pSaveLoadGame->LoadGameData(&clength, 1);
    if (clength)
    {
        char pfullName[260];
        memset(pfullName, 0, sizeof(pfullName));
        pSaveLoadGame->LoadGameData(pfullName, clength);
        SetFullName(pfullName);
    }
    pSaveLoadGame->LoadGameData(&clength, 1);
    if (clength)
    {
        char ptextureName[260];
        memset(ptextureName, 0, sizeof(ptextureName));
        pSaveLoadGame->LoadGameData(ptextureName, clength);
        SetTextureName(ptextureName);
    }
}
