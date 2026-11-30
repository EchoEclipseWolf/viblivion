// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionDataMap.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include <malloc.h>
#include <math.h>
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataGrass.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionDataWeather.h"
#include "TESShared/RegionSystem/TESRegionGrassObject.h"
#include "TESShared/RegionSystem/TESRegionGrassObjectList.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGrass.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESObjectCELL.h"


// FUNCTION PC1.2.1 0x004A4AF0 XB1.2.1 ? PC1.2 0x004A4920 PC1.1 0x0049D720 PC1.0 0x0049D810 XB1.0 ?.
TESRegionDataMap::~TESRegionDataMap()
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A4A60 XB1.2.1 0x821D3A98 PC1.2 0x004A4890 PC1.1 0x0049D590 PC1.0 0x0049D680 XB1.0 ?.
void TESRegionDataMap::GetMapName(BSStringT<char>& aMapName) const
{
    aMapName = MapName;
}

// FUNCTION PC1.2.1 0x004A4E30 XB1.2.1 0x821D38A0 PC1.2 0x004A4C60 PC1.1 0x0049DA20 PC1.0 0x0049DB10 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A4BF0 XB1.2.1 0x821D3BE8 PC1.2 0x004A4A20 PC1.1 0x0049D810 PC1.0 0x0049D900 XB1.0 ?.
void TESRegionDataMap::BlendInto(const TESRegionData* apRegionData, UInt32 aiTotalBlending)
{
    if (!apRegionData || apRegionData->GetID() != REGION_DATA_MAP_ID || !aiTotalBlending)
        return;
    const TESRegionDataMap* pdataIn = static_cast<const TESRegionDataMap*>(apRegionData);
    if (GetIgnore())
    {
        SetOverride(pdataIn->GetOverride());
        SetPriority(pdataIn->GetPriority());
        SetMapName(pdataIn->GetMapName());
        return;
    }
    if (pdataIn->GetIgnore())
        return;
    if (GetOverride())
    {
        if (pdataIn->GetOverride() && pdataIn->GetPriority() > GetPriority())
        {
            SetOverride(pdataIn->GetOverride());
            SetPriority(pdataIn->GetPriority());
            SetMapName(pdataIn->GetMapName());
        }
    }
    else if (pdataIn->GetOverride())
    {
        SetOverride(pdataIn->GetOverride());
        SetPriority(pdataIn->GetPriority());
        SetMapName(pdataIn->GetMapName());
    }
    else
    {
    if (pdataIn->GetPriority() > GetPriority())
        SetMapName(pdataIn->GetMapName());
    UInt32 thisPriority = cPriority;
    UInt32 otherPriority = pdataIn->cPriority;
    float fnewPriority = (float)(SInt32)((100 - thisPriority) * otherPriority + thisPriority * thisPriority);
    fnewPriority += (SInt32)((100 - otherPriority) * thisPriority + otherPriority * otherPriority);
    fnewPriority = fnewPriority * 0.005f;
    SetPriority((UInt8)(SInt32)FloorF(fnewPriority));
    }
}

// FUNCTION PC1.2.1 0x004A4A80 XB1.2.1 ? PC1.2 0x004A48B0 PC1.1 0x0049D600 PC1.0 0x0049D6F0 XB1.0 ?.
TESRegionDataMap::TESRegionDataMap()
{
    MapName.Set("Default Region Name", 0);
}

// FUNCTION PC1.2.1 0x004A4EA0 XB1.2.1 0x825EE7F0 PC1.2 0x004A4CD0 PC1.1 0x0049D660 PC1.0 0x0049D750 XB1.0 ?.
TESRegionDataMap::TESRegionDataMap(const TESRegionData& aData) : TESRegionData(aData)
{
    TESRegionDataMap::SetMapName(static_cast<const TESRegionDataMap&>(aData).GetMapName());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A4BC0 XB1.2.1 0x821D3A50 PC1.2 0x004A49F0 PC1.1 0x0049D780 PC1.0 0x0049D870 XB1.0 ?.
BSStringT<char> TESRegionDataMap::GetMapName() const
{
    return MapName;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A4B60 XB1.2.1 0x821D3920 PC1.2 0x004A4990 PC1.1 0x0049D4E0 PC1.0 0x0049D5D0 XB1.0 ?.
void TESRegionDataMap::Save()
{
    TESRegionData::Save();
    if (MapName.Length())
        TESForm::AddChunk(RDMP_ID, this->MapName.m_data, strlen(this->MapName.m_data) + 1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A49F0 XB1.2.1 0x821D39C0 PC1.2 0x004A4820 PC1.1 0x0049D530 PC1.0 0x0049D620 XB1.0 ?.
bool TESRegionDataMap::LoadRegionDataMap(TESFile* apFile)
{
    if (apFile && apFile->GetTESChunk() == 'PMDR')
    {
        char* pMessage = (char*)_alloca(apFile->GetChunkSize());
        apFile->GetChunkData(pMessage, 0);
        MapName.Set(pMessage, 0);
        return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A4E50 XB1.2.1 0x821D3AB0 PC1.2 0x004A4C80 PC1.1 0x0049D5B0 PC1.0 0x0049D6A0 XB1.0 ?.
bool TESRegionDataMap::SetMapName(const BSStringT<char>& aMapName)
{
    if (MapName.Compare(aMapName, true))
    {
        MapName = aMapName.String();
        return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A4F70 XB1.2.1 0x821D3B18 PC1.2 0x004A4DA0 PC1.1 0x0049D7B0 PC1.0 0x0049D8A0 XB1.0 ?.
TESRegionData* TESRegionDataMap::Copy() const
{
    return new TESRegionDataMap(static_cast<const TESRegionData&>(*this));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x004A5000 XB1.2.1 ? PC1.2 F0x004A55A0 PC1.1 F0x0049C540 PC1.0 F0x0049DB70 XB1.0 ?.
TESRegionData* TESRegionDataMap::Blend(const TESRegionData* apRegionData) const
{
    TESRegionData* pdata = Copy();
    pdata->BlendInto(apRegionData, 2);
    return pdata;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool TESRegionDataMap::Validate(void) const
{
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0073DAA0 XB1.2.1 ? PC1.2 F0x00909940 PC1.1 F0x00418600 PC1.0 F0x008A6780 XB1.0 ?.
REGION_DATA_ID TESRegionDataMap::GetID() const
{
    return REGION_DATA_MAP_ID;
}
