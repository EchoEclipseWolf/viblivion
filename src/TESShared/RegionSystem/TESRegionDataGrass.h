// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionDataGrass.h).
#ifndef TESSHARED_TESREGIONDATAGRASS_H
#define TESSHARED_TESREGIONDATAGRASS_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionGrassObjectList.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESTexture.h"

class TESRegionGrassObjectList;

class TESFile;

// Type location src: OR PDB.
// CLASS TESRegionDataGrass. Name src: EXE
class TESRegionDataGrass : public TESRegionData
{
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A5000 XB1.2.1 ? PC1.2 F0x004A55A0 PC1.1 0x0049C540 PC1.0 F0x0049DB70 XB1.0 ?.
    virtual TESRegionData* Blend(const TESRegionData* apRegionData) const;
    // FUNCTION PC1.2.1 0x004A35E0 XB1.2.1 ? PC1.2 0x004A3410 PC1.1 0x0049C270 PC1.0 0x0049C380 XB1.0 ?.
    TESRegionDataGrass();
    // FUNCTION PC1.2.1 0x004A3660 XB1.2.1 0x821D5448 PC1.2 0x004A3490 PC1.1 0x0049C2F0 PC1.0 0x0049C400 XB1.0 ?.
    TESRegionDataGrass(const TESRegionData& aData);
    // FUNCTION PC1.2.1 0x004A36D0 XB1.2.1 0x821D2148 PC1.2 0x004A3500 PC1.1 0x0049C350 PC1.0 0x0049C460 XB1.0 ?.
    virtual ~TESRegionDataGrass();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A37D0 XB1.2.1 0x821D21A8 PC1.2 0x004A3600 PC1.1 0x0049C740 PC1.0 0x0049C830 XB1.0 ?.
    virtual void Save();                                                // 01
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007AFE90 XB1.2.1 0x827E52C8 PC1.2 F0x007BEA10 PC1.1 0x00417FB0 PC1.0 0x00803500 XB1.0 ?.
    virtual REGION_DATA_ID GetID() const;                                     // 03
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A3740 XB1.2.1 0x821D2468 PC1.2 0x004A3570 PC1.1 0x0049C4E0 PC1.0 0x0049C5F0 XB1.0 ?.
    virtual TESRegionData* Copy() const;                                      // 04
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A39D0 XB1.2.1 0x821D2508 PC1.2 0x004A3800 PC1.1 0x0049C560 PC1.0 0x0049C650 XB1.0 ?.
    virtual void BlendInto(const TESRegionData* apRegionData, UInt32 aiTotalBlending);           // 06
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool Validate() const;                                              // 07
    // Reads the RDGS grass list.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A38A0 XB1.2.1 0x821D22F8 PC1.2 0x004A36D0 PC1.1 0x0049C3B0 PC1.0 0x0049C4C0 XB1.0 ?.
    virtual bool LoadRegionDataGrass(TESFile* file);                    // 08
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    virtual TESRegionGrassObjectList* GetObjectList() { return pObjects; } // 09

protected:
    TESRegionGrassObjectList* pObjects;    // 08. Name src: OR PDB
};

#endif
