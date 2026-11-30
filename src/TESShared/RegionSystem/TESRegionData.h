// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionData.h).
#ifndef TESSHARED_TESREGIONDATA_H
#define TESSHARED_TESREGIONDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/RegionSystem/TESRegionGrassObjectList.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESTexture.h"
#include "TESShared/RegionSystem/TESRegionDataDef.h"

class TESWeather;
class TESRegionGrassObject;

class TESRegionDataLandscape;

class TESRegionDataGrass;


// RDAT subrecord.
// Type location src: FNV PDB.
// CLASS REGION_DATA_BASE. Name src: OR PDB
struct REGION_DATA_BASE
{
    REGION_DATA_ID iDataTypeID;                 // 00 REGION_DATA_ID. Name src: OR PDB
    bool bOverride;                     // 04. Name src: OR PDB
    UInt8 cPriority;                    // 05. Name src: OR PDB
};

class TESRegionGrassObjectList;

#include "TESShared/TESWeatherList.h"

// One kind of data of a region (objects, weather, map, landscape, grass, sound).
// Set while loading, so warnings are counted instead of shown. Names unknown.
// Rounds a float through a CRT call.
// Name src: inferred.
// FUNCTION PC1.2.1 0x004842F0 XB1.2.1 ? PC1.2 0x00484100 PC1.1 0x0047D110 PC1.0 0x0047D2A0 XB1.0 ?.
float FloorF(float value);

// Type location src: OR PDB.
// CLASS TESRegionData. Name src: EXE
class TESRegionData
{

public:
    // FUNCTION PC1.2.1 0x004A34C0 XB1.2.1 ? PC1.2 0x004A32F0 PC1.1 0x0049C160 PC1.0 0x0049C270 XB1.0 ?.
    TESRegionData();
    // Copies the header of another entry.
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A34E0 XB1.2.1 ? PC1.2 0x004A3310 PC1.1 0x0049C180 PC1.0 0x0049C290 XB1.0 ?.
    TESRegionData(const TESRegionData& aData);
    // FUNCTION PC1.2.1 0x004A3540 XB1.2.1 0x821D1FF0 PC1.2 0x004A3370 PC1.1 0x0049C220 PC1.0 0x0049C330 XB1.0 ?.
    virtual ~TESRegionData();                                           // 00
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A3560 XB1.2.1 0x821D2048 PC1.2 0x004A3390 PC1.1 0x0049C1C0 PC1.0 0x0049C2D0 XB1.0 ?.
    virtual void Save();                           // 01
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A35B0 XB1.2.1 0x821D20B8 PC1.2 0x004A33E0 PC1.1 0x0049C240 PC1.0 0x0049C350 XB1.0 ?.
    virtual bool LoadRegionData(REGION_DATA_BASE* header);              // 02
    virtual REGION_DATA_ID GetID() const = 0;                                 // 03
    virtual TESRegionData* Copy() const = 0;                                  // 04
    virtual TESRegionData* Blend(const TESRegionData* other) const = 0;                 // 05
    virtual void BlendInto(const TESRegionData* other, UInt32 arg) = 0;       // 06
    virtual bool Validate() const = 0;                                          // 07

    // Sets the priority; fails above 100.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A3520 XB1.2.1 ? PC1.2 0x004A3350 PC1.1 0x0049C200 PC1.0 0x0049C310 XB1.0 ?.
    bool SetPriority(UInt8 value);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetPriority() const { return cPriority; }

protected:
    bool bOverride;     // 04. Name src: OR PDB
    bool bIgnore;       // 05. Name src: OR PDB
    UInt8 cPriority;    // 06. Name src: OR PDB
public:
    UInt8 pad07;        // 07. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetOverride() const { return bOverride; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetIgnore() const { return bIgnore; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetOverride(bool abOverride) { bOverride = abOverride; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIgnore(bool aIgnore) { bIgnore = aIgnore; }
};


#include "TESShared/RegionSystem/TESRegionPoint.h"

class TESWorldSpace;

class TESRegion;
class NiPoint3;

class TESFile;
class TESRegion;

#endif
