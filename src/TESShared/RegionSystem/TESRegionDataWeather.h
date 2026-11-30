// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionDataWeather.h).
#ifndef TESSHARED_TESREGIONDATAWEATHER_H
#define TESSHARED_TESREGIONDATAWEATHER_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESTexture.h"

class TESFile;

class TESForm;

// Type location src: OR PDB.
// CLASS TESRegionDataWeather. Name src: EXE
class TESRegionDataWeather : public TESRegionData
{
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A5000 XB1.2.1 ? PC1.2 0x004A55A0 PC1.1 F0x0049C540 PC1.0 F0x0049DB70 XB1.0 ?.
    virtual TESRegionData* Blend(const TESRegionData* apRegionData) const;
    // FUNCTION PC1.2.1 0x004A5610 XB1.2.1 ? PC1.2 0x004A5420 PC1.1 0x0049E020 PC1.0 0x0049E130 XB1.0 ?.
    TESRegionDataWeather();
    // FUNCTION PC1.2.1 0x004A5670 XB1.2.1 ? PC1.2 0x004A5480 PC1.1 0x0049E0F0 PC1.0 0x0049E200 XB1.0 ?.
    TESRegionDataWeather(const TESRegionData& aData);
    // FUNCTION PC1.2.1 0x004A5780 XB1.2.1 ? PC1.2 0x004A55C0 PC1.1 0x0049E090 PC1.0 0x0049E1A0 XB1.0 ?.
    virtual ~TESRegionDataWeather();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A56F0 XB1.2.1 0x821D46B0 PC1.2 0x004A5500 PC1.1 0x0049E160 PC1.0 0x0049E270 XB1.0 ?.
    virtual void Save();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0073FD50 XB1.2.1 ? PC1.2 F0x004A5520 PC1.1 0x0081E460 PC1.0 0x00632E30 XB1.0 ?.
    virtual REGION_DATA_ID GetID() const;                                     // 03
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A5710 XB1.2.1 0x821D4738 PC1.2 0x004A5530 PC1.1 0x0049E180 PC1.0 0x0049E290 XB1.0 ?.
    virtual TESRegionData* Copy() const;                                      // 04
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A5800 XB1.2.1 0x821D4838 PC1.2 0x004A5640 PC1.1 0x0049E1E0 PC1.0 0x0049E2F0 XB1.0 ?.
    virtual void BlendInto(const TESRegionData* apRegionData, UInt32 aiTotalBlending);           // 06
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A5930 XB1.2.1 0x821D4A00 PC1.2 0x004A5770 PC1.1 0x0049E360 PC1.0 0x0049E470 XB1.0 ?.
    virtual bool Validate() const;                                              // 07
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A5960 XB1.2.1 0x821D46F0 PC1.2 0x004A57A0 PC1.1 0x0049E300 PC1.0 0x0049E410 XB1.0 ?.
    virtual void LoadRegionDataWeather(TESFile* file, TESRegion* region); // 08
    // Inlined; no PC body.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESWeather* GetRandomWeather() { return weatherList.GetRandomWeather(); }

protected:
    TESWeatherList weatherList;    // 08. Name src: OR PDB
};

#endif
