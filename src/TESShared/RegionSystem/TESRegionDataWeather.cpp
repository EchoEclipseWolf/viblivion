// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionDataWeather.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include <malloc.h>
#include <math.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/MessageHandler.h"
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

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A56F0 XB1.2.1 0x821D46B0 PC1.2 0x004A5500 PC1.1 0x0049E160 PC1.0 0x0049E270 XB1.0 ?.
void TESRegionDataWeather::Save()
{
    TESRegionData::Save();
    weatherList.Save(RDWT_ID);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A5710 XB1.2.1 0x821D4738 PC1.2 0x004A5530 PC1.1 0x0049E180 PC1.0 0x0049E290 XB1.0 ?.
TESRegionData* TESRegionDataWeather::Copy() const
{
    return new TESRegionDataWeather(static_cast<const TESRegionData&>(*this));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A5800 XB1.2.1 0x821D4838 PC1.2 0x004A5640 PC1.1 0x0049E1E0 PC1.0 0x0049E2F0 XB1.0 ?.
void TESRegionDataWeather::BlendInto(const TESRegionData* apRegionData, UInt32 aiTotalBlending)
{
    if (!apRegionData || apRegionData->GetID() != REGION_DATA_WEATHER_ID || !aiTotalBlending)
        return;

    const TESRegionDataWeather* pdataIn = static_cast<const TESRegionDataWeather*>(apRegionData);
    if (bIgnore)
    {
        bOverride = pdataIn->bOverride;
        SetPriority(pdataIn->cPriority);
        weatherList.CopyComponent(&pdataIn->weatherList, 0);
        return;
    }
    if (pdataIn->bIgnore)
        return;

    if (bOverride)
    {
        if (!pdataIn->bOverride)
            return;
        if (pdataIn->cPriority <= cPriority)
            return;
        bOverride = pdataIn->bOverride;
        SetPriority(pdataIn->cPriority);
        this->weatherList.CopyComponent(&pdataIn->weatherList, 0);
        return;
    }
    if (pdataIn->bOverride)
    {
        bOverride = pdataIn->bOverride;
        SetPriority(pdataIn->cPriority);
        weatherList.CopyComponent(&pdataIn->weatherList, 0);
        return;
    }
    weatherList.CopyComponent(&pdataIn->weatherList, 1);
    UInt32 thisPriority = cPriority;
    UInt32 otherPriority = pdataIn->cPriority;
    float fnewPriority = (float)(SInt32)((100 - thisPriority) * otherPriority + thisPriority * thisPriority);
    fnewPriority += (SInt32)((100 - otherPriority) * thisPriority + otherPriority * otherPriority);
    fnewPriority = fnewPriority * 0.005f;
    SetPriority((UInt8)(SInt32)FloorF(fnewPriority));
}

// FUNCTION PC1.2.1 0x004A57E0 XB1.2.1 0x821D4A38 PC1.2 0x004A5620 PC1.1 0x0049E070 PC1.0 0x0049E180 XB1.0 ?.

// FUNCTION PC1.2.1 0x004A59C0 XB1.2.1 0x821D4AB0 PC1.2 0x004A5800 PC1.1 0x0049E880 PC1.0 0x0049E990 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A5930 XB1.2.1 0x821D4A00 PC1.2 0x004A5770 PC1.1 0x0049E360 PC1.0 0x0049E470 XB1.0 ?.
bool TESRegionDataWeather::Validate() const
{
    return !weatherList.IsEmpty();
}

// FUNCTION PC1.2.1 0x004A5610 XB1.2.1 ? PC1.2 0x004A5420 PC1.1 0x0049E020 PC1.0 0x0049E130 XB1.0 ?.
TESRegionDataWeather::TESRegionDataWeather()
{
}

// FUNCTION PC1.2.1 0x004A5670 XB1.2.1 ? PC1.2 0x004A5480 PC1.1 0x0049E0F0 PC1.0 0x0049E200 XB1.0 ?.
TESRegionDataWeather::TESRegionDataWeather(const TESRegionData& aData)
    : TESRegionData(aData), weatherList()
{
    weatherList.CopyComponent(&static_cast<const TESRegionDataWeather&>(aData).weatherList, false);
}

// FUNCTION PC1.2.1 0x004A5780 XB1.2.1 ? PC1.2 0x004A55C0 PC1.1 0x0049E090 PC1.0 0x0049E1A0 XB1.0 ?.
TESRegionDataWeather::~TESRegionDataWeather()
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A5960 XB1.2.1 0x821D46F0 PC1.2 0x004A57A0 PC1.1 0x0049E300 PC1.0 0x0049E410 XB1.0 ?.
void TESRegionDataWeather::LoadRegionDataWeather(TESFile* apFile, TESRegion* apRegion)
{
    bool saved = MessageHandler::QDisableWarningMessageBox();
    SInt32 icount = MessageHandler::QWarningCount();
    MessageHandler::SetDisableWarningMessageBox(true);
    TESWeatherList::LoadWeatherListChunk(&weatherList, apFile, apRegion);
    MessageHandler::SetDisableWarningMessageBox(saved);
    if (MessageHandler::QWarningCount() > icount && apRegion)
        Warning("Warnings were encountered while loading weather list chunk from region %s", apRegion->GetFormEditorID());
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x004A5000 XB1.2.1 ? PC1.2 0x004A55A0 PC1.1 F0x0049C540 PC1.0 F0x0049DB70 XB1.0 ?.
TESRegionData* TESRegionDataWeather::Blend(const TESRegionData* apRegionData) const
{
    TESRegionData* pdata = Copy();
    pdata->BlendInto(apRegionData, 2);
    return pdata;
}
