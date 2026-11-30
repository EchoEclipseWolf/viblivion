// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionDataObjects.h).
#ifndef TESSHARED_TESREGIONDATAOBJECTS_H
#define TESSHARED_TESREGIONDATAOBJECTS_H

#include "TESShared/RegionSystem/TESRegionData.h"

class TESRegionObjectList;
class TESFile;

// Objects region data (RDOT).
// Type location src: FNV PDB.
// CLASS TESRegionDataObjects. Name src: OR PDB
class TESRegionDataObjects : public TESRegionData
{
public:
    virtual ~TESRegionDataObjects();
    virtual void Save();                                                // 01
    virtual REGION_DATA_ID GetID() const;                                     // 03
    virtual TESRegionData* Copy() const;                                      // 04
    virtual TESRegionData* Blend(const TESRegionData* other) const;                 // 05
    virtual void BlendInto(const TESRegionData* apRegionData, UInt32 aiTotalBlending); // 06
    virtual bool Validate() const;                                            // 07
    virtual bool LoadRegionDataObjectsOld(TESFile* apFile);             // 08
    virtual bool LoadRegionDataObjects(TESFile* apFile);                // 09
    virtual TESRegionObjectList* GetObjectList();                       // 0A
    virtual bool GetGeneratedObjects();                                 // 0B
    virtual void SetGeneratedObjects(bool abGenerated);                 // 0C

protected:
    TESRegionObjectList* pObjects;  // 08. Name src: OR PDB
    bool bGeneratedObjects;         // 0C. Name src: OR PDB
public:
    UInt8 pad0D[3];                 // 0D. Name src: inferred
};

#endif
