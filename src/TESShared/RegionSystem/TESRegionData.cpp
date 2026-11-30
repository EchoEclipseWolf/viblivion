// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionData.cpp).
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include "TESShared/RegionSystem/TESRegionData.h"
#include <time.h>

// FUNCTION PC1.2.1 0x004A34C0 XB1.2.1 ? PC1.2 0x004A32F0 PC1.1 0x0049C160 PC1.0 0x0049C270 XB1.0 ?.
TESRegionData::TESRegionData()
{
    bOverride = 0;
    cPriority = 50;
    bIgnore = 0;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A34E0 XB1.2.1 ? PC1.2 0x004A3310 PC1.1 0x0049C180 PC1.0 0x0049C290 XB1.0 ?.
TESRegionData::TESRegionData(const TESRegionData& aData)
{
    bOverride = aData.bOverride;
    cPriority = aData.cPriority;
    this->bIgnore = aData.bIgnore;
}

// FUNCTION PC1.2.1 0x004A3540 XB1.2.1 0x821D1FF0 PC1.2 0x004A3370 PC1.1 0x0049C220 PC1.0 0x0049C330 XB1.0 ?.
// FUNCTION PC1.2.1 0x004A3510 XB1.2.1 ? PC1.2 0x004A3340 PC1.1 0x0049C1B0 PC1.0 0x0049C2C0 XB1.0 ?.
TESRegionData::~TESRegionData()
{
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A3560 XB1.2.1 0x821D2048 PC1.2 0x004A3390 PC1.1 0x0049C1C0 PC1.0 0x0049C2D0 XB1.0 ?.
void TESRegionData::Save()
{
    REGION_DATA_BASE data;
    memset(&data, 0, sizeof(data));
    data.iDataTypeID = GetID();
    data.bOverride = bOverride;
    data.cPriority = cPriority;
    TESForm::AddChunk(RDAT_ID, &data, sizeof(data));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A35B0 XB1.2.1 0x821D20B8 PC1.2 0x004A33E0 PC1.1 0x0049C240 PC1.0 0x0049C350 XB1.0 ?.
bool TESRegionData::LoadRegionData(REGION_DATA_BASE* apData)
{
    if (!apData)
        return false;
    bOverride = apData->bOverride;
    if (apData->cPriority <= 100)
        cPriority = apData->cPriority;
    return true;
}

// Not emitted: nothing in this file references the abstract base vtable.
// FUNCTION PC1.2.1 0x004A3540 XB1.2.1 0x821D1FF0 PC1.2 0x004A3370 PC1.1 0x0049C220 PC1.0 0x0049C330 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A3520 XB1.2.1 ? PC1.2 0x004A3350 PC1.1 0x0049C200 PC1.0 0x0049C310 XB1.0 ?.
bool TESRegionData::SetPriority(UInt8 acPriority)
{
    if (acPriority <= 100)
    {
        cPriority = acPriority;
        return true;
    }
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float RegionAbsDiff(float afA, float afB)
{
    if (afA >= afB)
        return afA - afB;
    return afB - afA;
}
