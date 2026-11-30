// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionDataManager.cpp).
#include <string.h>
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataGrass.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataObjects.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionDataWeather.h"
#include "TESShared/TESFile.h"

// Region data being loaded.
// GLOBAL PC1.2.1 0x00B3541C XB1.2.1 0x82AF3914 PC1.2 0x00B3541C PC1.1 0x00AF1204 PC1.0 0x00AD9C54 XB1.0 ?. Name src: inferred
TESRegionData* pRegData;

// FUNCTION PC1.2.1 0x004A45F0 XB1.2.1 ? PC1.2 0x004A4420 PC1.1 0x0049D0F0 PC1.0 0x0049D1E0 XB1.0 ?.
TESRegionDataManager::TESRegionDataManager()
{
    pLastLoadedRegion = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A4600 XB1.2.1 0x821D31F8 PC1.2 0x004A4430 PC1.1 0x0049D100 PC1.0 0x0049D1F0 XB1.0 ?.
TESRegionData* TESRegionDataManager::ConstructRegionData(REGION_DATA_ID aType) const
{
    TESRegionData* pdata = 0;
    switch (aType)
    {
    case REGION_DATA_WEATHER_ID:
        pdata = new TESRegionDataWeather();
        break;
    case REGION_DATA_MAP_ID:
        pdata = new TESRegionDataMap();
        break;
    case REGION_DATA_LANDSCAPE_ID:
        pdata = new TESRegionDataLandscape();
        break;
    case REGION_DATA_GRASS_ID:
        pdata = new TESRegionDataGrass();
        break;
    case REGION_DATA_SOUND_ID:
        pdata = new TESRegionDataSound();
        break;
    }
    return pdata;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A4770 XB1.2.1 0x821D3488 PC1.2 0x004A45A0 PC1.1 0x0049D260 PC1.0 0x0049D350 XB1.0 ?.
TESRegionDataObjects* TESRegionDataManager::IsRegionDataObjects(TESRegionData* apData) const
{
    return apData && apData->GetID() == REGION_DATA_OBJECTS_ID ? (TESRegionDataObjects*)apData : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A47A0 XB1.2.1 0x821D34E0 PC1.2 0x004A45D0 PC1.1 0x0049D290 PC1.0 0x0049D380 XB1.0 ?.
TESRegionDataWeather* TESRegionDataManager::IsRegionDataWeather(TESRegionData* apData) const
{
    return apData && apData->GetID() == REGION_DATA_WEATHER_ID ? (TESRegionDataWeather*)apData : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A47D0 XB1.2.1 0x821D3538 PC1.2 0x004A4600 PC1.1 0x0049D2C0 PC1.0 0x0049D3B0 XB1.0 ?.
TESRegionDataMap* TESRegionDataManager::IsRegionDataMap(TESRegionData* apData) const
{
    return apData && apData->GetID() == REGION_DATA_MAP_ID ? (TESRegionDataMap*)apData : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A4800 XB1.2.1 0x821D3590 PC1.2 0x004A4630 PC1.1 0x0049D2F0 PC1.0 0x0049D3E0 XB1.0 ?.
TESRegionDataLandscape* TESRegionDataManager::IsRegionDataLandscape(TESRegionData* apData) const
{
    return apData && apData->GetID() == REGION_DATA_LANDSCAPE_ID ? (TESRegionDataLandscape*)apData : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A4830 XB1.2.1 0x821D35E8 PC1.2 0x004A4660 PC1.1 0x0049D320 PC1.0 0x0049D410 XB1.0 ?.
TESRegionDataGrass* TESRegionDataManager::IsRegionDataGrass(TESRegionData* apData) const
{
    return apData && apData->GetID() == REGION_DATA_GRASS_ID ? (TESRegionDataGrass*)apData : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A4860 XB1.2.1 0x821D3640 PC1.2 0x004A4690 PC1.1 0x0049D350 PC1.0 0x0049D440 XB1.0 ?.
TESRegionDataSound* TESRegionDataManager::IsRegionDataSound(TESRegionData* apData) const
{
    return apData && apData->GetID() == REGION_DATA_SOUND_ID ? (TESRegionDataSound*)apData : 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A4890 XB1.2.1 0x821D3698 PC1.2 0x004A46C0 PC1.1 0x0049D380 PC1.0 0x0049D470 XB1.0 ?.
bool TESRegionDataManager::LoadRegionData(TESFile* apFile, TESRegion* apRegion)
{
    if (!apFile || !apRegion)
        return false;
    pLastLoadedRegion = apRegion;
    switch ((SInt32)apFile->GetTESChunk())
    {
    case 'TADR':
    {
        REGION_DATA_BASE data;
        memset(&data, 0, sizeof(data));
        apFile->GetChunkData(&data, sizeof(data));
        pRegData = ConstructRegionData((REGION_DATA_ID)data.iDataTypeID);
        if (pRegData)
        {
            pRegData->LoadRegionData(&data);
            apRegion->GetRegionDataList()->AddHead(pRegData);
        }
        break;
    }
    case 'TWDR':
        if (TESRegionDataWeather* pRegDataWea = IsRegionDataWeather(pRegData))
        {
            pRegDataWea->LoadRegionDataWeather(apFile, apRegion);
            return true;
        }
        break;
    case 'PMDR':
        if (TESRegionDataMap* pRegDataMap = IsRegionDataMap(pRegData))
            pRegDataMap->LoadRegionDataMap(apFile);
        break;
    case 'NLDR':
    case 'NOCI':
        if (TESRegionDataLandscape* pRegDataLandscape = IsRegionDataLandscape(pRegData))
            pRegDataLandscape->LoadRegionDataLandscape(apFile);
        break;
    case 'SGDR':
        if (TESRegionDataGrass* pRegDataGrass = IsRegionDataGrass(pRegData))
            pRegDataGrass->LoadRegionDataGrass(apFile);
        break;
    case 'DMDR':
    case 'DSDR':
        if (TESRegionDataSound* pRegDataSound = IsRegionDataSound(pRegData))
            pRegDataSound->LoadRegionDataSound(apFile);
        break;
    }
    return true;
}
