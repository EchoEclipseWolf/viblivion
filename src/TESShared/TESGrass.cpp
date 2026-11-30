// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESGrass.cpp).
#include <malloc.h>
#include <string.h>
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGrass.h"

// FUNCTION PC1.2.1 0x004AF220 XB1.2.1 ? PC1.2 0x004AEF60 PC1.1 0x004A7520 PC1.0 0x004A76A0 XB1.0 ?.
TESGrass::~TESGrass()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004AF0F0 XB1.2.1 0x821DF498 PC1.2 0x004AEE00 PC1.1 0x004A7510 PC1.0 0x004A7690 XB1.0 ?.
// FUNCTION PC1.2.1 0x004AF400 XB1.2.1 0x821DEC58 PC1.2 0x004AF160 PC1.1 0x004A75A0 PC1.0 0x004A7720 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004AECA0 XB1.2.1 0x821DECE8 PC1.2 0x004AE9B0 PC1.1 0x004A6E40 PC1.0 0x004A6FB0 XB1.0 ?.
bool TESGrass::SetDensity(UInt8 acDensity)
{
    if (acDensity <= 100)
    {
        Data.cDensity = acDensity;
        return true;
    }
    return false;
}

// FUNCTION PC1.2.1 0x004AF040 XB1.2.1 ? PC1.2 0x004AED50 PC1.1 0x004A7340 PC1.0 0x004A74D0 XB1.0 ?.
TESGrass::TESGrass()
{
    SetFormType(GRAS_ID);
    InitializeData();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004AECC0 XB1.2.1 0x821DED10 PC1.2 0x004AE9D0 PC1.1 0x004A6E60 PC1.0 0x004A6FD0 XB1.0 ?.
bool TESGrass::SetMinSlopeDegrees(UInt8 acMinSlopeDegrees)
{
    if (acMinSlopeDegrees > 90 || acMinSlopeDegrees > Data.cMaxSlopeDegrees)
        return false;
    Data.cMinSlopeDegrees = acMinSlopeDegrees;
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004AECE0 XB1.2.1 0x821DED40 PC1.2 0x004AE9F0 PC1.1 0x004A6E80 PC1.0 0x004A6FF0 XB1.0 ?.
bool TESGrass::SetMaxSlopeDegrees(UInt8 acMaxSlopeDegrees)
{
    if (acMaxSlopeDegrees > 90 || acMaxSlopeDegrees < Data.cMinSlopeDegrees)
        return false;
    Data.cMaxSlopeDegrees = acMaxSlopeDegrees;
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004AED00 XB1.2.1 0x821DED70 PC1.2 0x004AEA10 PC1.1 0x004A6EA0 PC1.0 0x004A7010 XB1.0 ?.
bool TESGrass::SetPositionRange(float afRange)
{
    if (afRange >= 0.0f && afRange <= 512.0f)
    {
        Data.fPositionRange = afRange;
        return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AF180 XB1.2.1 0x821DF560 PC1.2 0x004AEEB0 PC1.1 0x004A7470 PC1.0 0x004A75F0 XB1.0 ?.
float TESGrass::GetHeightRange() const
{
    return Data.fHeightRange;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004AED30 XB1.2.1 0x821DEDA8 PC1.2 0x004AEA40 PC1.1 0x004A6EE0 PC1.0 0x004A7050 XB1.0 ?.
bool TESGrass::SetHeightRange(float afRange)
{
    if (afRange >= 0.0f && afRange <= 1.0f)
    {
        Data.fHeightRange = afRange;
        return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004AED60 XB1.2.1 0x821DEDE0 PC1.2 0x004AEA70 PC1.1 0x004A6F20 PC1.0 0x004A7090 XB1.0 ?.
bool TESGrass::SetColorRange(float afRange)
{
    if (afRange >= 0.0f && afRange <= 1.0f)
    {
        Data.fColorRange = afRange;
        return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004AED90 XB1.2.1 0x821DEE18 PC1.2 0x004AEAA0 PC1.1 0x004A6F60 PC1.0 0x004A70D0 XB1.0 ?.
bool TESGrass::SetWavePeriod(float afPeriod)
{
    if (afPeriod > 0.0f && afPeriod <= 100.0f)
    {
        Data.fWavePeriod = afPeriod;
        return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AEDC0 XB1.2.1 0x821DEE50 PC1.2 0x004AEAD0 PC1.1 0x004A6FA0 PC1.0 0x004A7110 XB1.0 ?.
void TESGrass::InitializeData()
{
    Data.cDensity = 30;
    Data.cMinSlopeDegrees = 0;
    Data.cMaxSlopeDegrees = 90;
    Data.sDistanceFromWaterLevel = 0;
    Data.eUnderwater = TESGrass::GWS_ABOVE_ONLY_ATLEAST;
    Data.fPositionRange = 32.0f;
    Data.fHeightRange = 0.2f;
    Data.fColorRange = 0.5f;
    Data.fWavePeriod = 10.0f;
    Data.cFlags = 0;
    TESForm::InitializeData();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004AF2A0 XB1.2.1 0x821DEEA8 PC1.2 0x004AF000 PC1.1 0x004A6FF0 PC1.0 0x004A7180 XB1.0 ?.
bool TESGrass::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != GRAS_ID)
        return false;
    // DATA covers density through grassFlags.
    memset(&Data, 0, sizeof(Data));
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'ATAD':
            LoadData(apFile, &Data.cDensity, 0x20);
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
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
// FUNCTION PC1.2.1 0x004AEE00 XB1.2.1 0x821DF078 PC1.2 0x004AEB10 PC1.1 0x004A70F0 PC1.0 0x004A7280 XB1.0 ?.
void TESGrass::Save()
{
    StartForm();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    SaveData(&Data.cDensity, 0x20);
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004AF3B0 XB1.2.1 0x821DF0E0 PC1.2 0x004AF110 PC1.1 0x004A7130 PC1.0 0x004A72C0 XB1.0 ?.
void TESGrass::Copy(TESForm* apCopy)
{
    TESGrass* pcopy = dynamic_cast<TESGrass*>(apCopy);
    if (pcopy)
    {
        CopyAllComponents(pcopy);
        memcpy(GetData(), pcopy->GetData(), sizeof(GRASS_DATA));
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004AEE40 XB1.2.1 0x821DF170 PC1.2 0x004AEB50 PC1.1 0x004A7170 PC1.0 0x004A7300 XB1.0 ?.
bool TESGrass::Compare(TESForm* apCompare)
{
    TESGrass* pcomp = dynamic_cast<TESGrass*>(apCompare);
    if (!pcomp)
        return true;
    else if (CompareAllComponents(pcomp))
        return true;
    else if (GetDensity() != pcomp->GetDensity())
        return true;
    else if (GetMinSlopeDegrees() != pcomp->GetMinSlopeDegrees())
        return true;
    else if (GetMaxSlopeDegrees() != pcomp->GetMaxSlopeDegrees())
        return true;
    else if (GetDistanceFromWaterLevel() != pcomp->GetDistanceFromWaterLevel())
        return true;
    else if (GetUnderwaterState() != pcomp->GetUnderwaterState())
        return true;
    else if (GetPositionRange() != pcomp->GetPositionRange())
        return true;
    else if (GetHeightRange() != pcomp->GetHeightRange())
        return true;
    else if (GetColorRange() != pcomp->GetColorRange())
        return true;
    else if (GetWavePeriod() != pcomp->GetWavePeriod())
        return true;
    else if (GetVertexLighting() != pcomp->GetVertexLighting())
        return true;
    else if (GetUniformScaling() != pcomp->GetUniformScaling())
        return true;
    else
        return GetFitToSlope() != pcomp->GetFitToSlope() ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AF3F0 XB1.2.1 ? PC1.2 0x004AF150 PC1.1 0x004A7590 PC1.0 0x004A7710 XB1.0 ?.
char* TESGrass::GetModel()
{
    return (char*)cModel.c_str();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AF170 XB1.2.1 0x821DF570 PC1.2 F0x004C9B10 PC1.1 0x004A7450 PC1.0 0x004A75D0 XB1.0 ?.
TESGrass::GRASS_WATER_STATE TESGrass::GetUnderwaterState() const
{
    return (TESGrass::GRASS_WATER_STATE)Data.eUnderwater;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629410 XB1.2.1 0x821DF568 PC1.2 0x004AEE90 PC1.1 0x004A7460 PC1.0 0x004A75E0 XB1.0 ?.
void TESGrass::SetUnderwaterState(TESGrass::GRASS_WATER_STATE aeUnderwater)
{
    Data.eUnderwater = aeUnderwater;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004AF1D0 XB1.2.1 0x821DF4E0 PC1.2 0x004AEF10 PC1.1 0x004A74C0 PC1.0 0x004A7640 XB1.0 ?.
void TESGrass::SetUniformScaling(bool abFlag)
{
    if (abFlag)
        Data.cFlags |= kFlag_UniformScaling;
    else
        Data.cFlags &= ~kFlag_UniformScaling;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004AF200 XB1.2.1 0x821DF4A0 PC1.2 0x004AEF40 PC1.1 0x004A74F0 PC1.0 0x004A7670 XB1.0 ?.
void TESGrass::SetFitToSlope(bool abFlag)
{
    if (abFlag)
        Data.cFlags |= kFlag_FitToSlope;
    else
        Data.cFlags &= ~kFlag_FitToSlope;
}

// INIT PC1.2.1 0x009E2190 XB1.2.1 0x829E3D58 PC1.2 0x009E1EB0 PC1.1 0x009AA710 PC1.0 0x009A0B30 XB1.0 ?.
// DEST PC1.2.1 0x00A1B370 XB1.2.1 0x82A19038 PC1.2 0x00A1B090 PC1.1 0x009F1A50 PC1.0 0x009E03D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B080DC XB1.2.1 ? PC1.2 0x00B080DC PC1.1 0x00AF22E8 PC1.0 0x00ADA678 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESGrass::fWaveOffsetRange("fWaveOffsetRange:Grass", 1.75f);

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004A9B70 XB1.2.1 ? PC1.2 0x004AEFE0 PC1.1 F0x004A1E80 PC1.0 F0x004A7160 XB1.0 ?.
void TESGrass::InitItem()
{
    if (!GetInitialized())
        SetInitialized(1);
}
