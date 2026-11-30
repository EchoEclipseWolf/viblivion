// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionDataManager.h).
#ifndef TESSHARED_TESREGIONDATAMANAGER_H
#define TESSHARED_TESREGIONDATAMANAGER_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataGrass.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionDataWeather.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESTexture.h"

class TESRegionDataMap;

class TESRegionDataSound;

class TESRegionDataWeather;

class TESRegionDataGrass;

class TESRegion;

class TESFile;

class TESRegionDataLandscape;

// Creates and filters region data entries by type.
// CLASS TESRegionDataManager. Name src: EXE
class TESRegionDataObjects;
// Type location src: OR PDB.
class TESRegionDataManager
{
public:
    // FUNCTION PC1.2.1 0x004A45F0 XB1.2.1 ? PC1.2 0x004A4420 PC1.1 0x0049D0F0 PC1.0 0x0049D1E0 XB1.0 ?.
    TESRegionDataManager();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004B2460 XB1.2.1 ? PC1.2 F0x0046C940 PC1.1 F0x0077DD90 PC1.0 F0x007FF000 XB1.0 ?.
    virtual TESRegion* GetLastLoadedRegion() const { return pLastLoadedRegion; } // 00
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A4600 XB1.2.1 0x821D31F8 PC1.2 0x004A4430 PC1.1 0x0049D100 PC1.0 0x0049D1F0 XB1.0 ?.
    virtual TESRegionData* ConstructRegionData(REGION_DATA_ID type) const;            // 01
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A4770 XB1.2.1 0x821D3488 PC1.2 0x004A45A0 PC1.1 0x0049D260 PC1.0 0x0049D350 XB1.0 ?.
    virtual TESRegionDataObjects* IsRegionDataObjects(TESRegionData* data) const;    // 02
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A47A0 XB1.2.1 0x821D34E0 PC1.2 0x004A45D0 PC1.1 0x0049D290 PC1.0 0x0049D380 XB1.0 ?.
    virtual TESRegionDataWeather* IsRegionDataWeather(TESRegionData* data) const; // 03
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A47D0 XB1.2.1 0x821D3538 PC1.2 0x004A4600 PC1.1 0x0049D2C0 PC1.0 0x0049D3B0 XB1.0 ?.
    virtual TESRegionDataMap* IsRegionDataMap(TESRegionData* data) const;     // 04
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A4800 XB1.2.1 0x821D3590 PC1.2 0x004A4630 PC1.1 0x0049D2F0 PC1.0 0x0049D3E0 XB1.0 ?.
    virtual TESRegionDataLandscape* IsRegionDataLandscape(TESRegionData* data) const; // 05
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A4830 XB1.2.1 0x821D35E8 PC1.2 0x004A4660 PC1.1 0x0049D320 PC1.0 0x0049D410 XB1.0 ?.
    virtual TESRegionDataGrass* IsRegionDataGrass(TESRegionData* data) const; // 06
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A4860 XB1.2.1 0x821D3640 PC1.2 0x004A4690 PC1.1 0x0049D350 PC1.0 0x0049D440 XB1.0 ?.
    virtual TESRegionDataSound* IsRegionDataSound(TESRegionData* data) const; // 07
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A4890 XB1.2.1 0x821D3698 PC1.2 0x004A46C0 PC1.1 0x0049D380 PC1.0 0x0049D470 XB1.0 ?.
    virtual bool LoadRegionData(TESFile* file, TESRegion* region);      // 08

protected:
    TESRegion* pLastLoadedRegion;                                       // 04. Name src: OR PDB
};

#endif
