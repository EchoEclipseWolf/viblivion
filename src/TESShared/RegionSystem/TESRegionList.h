// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionList.h).
#ifndef TESSHARED_TESREGIONLIST_H
#define TESSHARED_TESREGIONLIST_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionGrassObjectList.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESTexture.h"

class TESWorldSpace;

class TESRegion;

class NiPoint3;

// CLASS TESRegionList. Name src: EXE
class TESRegionData;
// Type location src: OR PDB.
class TESRegionList : public BSSimpleList<TESRegion*>
{
public:
    // A cached region data and list.
    // Type location src: inferred.
    // CLASS TESRegionList::CachedData. Name src: OR PDB
    struct CachedData
    {
        TESRegionData* pData;   // 00. Name src: OR PDB
        TESRegionList* pList;   // 04. Name src: OR PDB
    };

private:
    // GLOBAL PC1.2.1 0x00B35460 XB1.2.1 ? PC1.2 0x00B35460 PC1.1 0x00AF14B0 PC1.0 0x00AD9C98 XB1.0 ?. Name src: OR PDB
    static UInt32 iOwnLists;
    // GLOBAL PC1.2.1 0x00B35420 XB1.2.1 ? PC1.2 0x00B35420 PC1.1 0x00AF1470 PC1.0 0x00AD9C58 XB1.0 ?. Name src: OR PDB
    static CachedData pCachedData[8];
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A62D0 XB1.2.1 0x821D5648 PC1.2 0x004A6110 PC1.1 0x0049EC30 PC1.0 0x0049ED50 XB1.0 ?.
    TESRegionList(bool owns);
    // FUNCTION PC1.2.1 0x004A6750 XB1.2.1 0x821D5770 PC1.2 0x004A6590 PC1.1 0x0049F090 PC1.0 0x0049F1B0 XB1.0 ?.
    virtual ~TESRegionList();
    // Pops every region, deleting it when owned.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6380 XB1.2.1 0x821D58A8 PC1.2 0x004A61C0 PC1.1 0x0049ECE0 PC1.0 0x0049EE00 XB1.0 ?.
    void Clear();
    // Adds a region unless already present.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6350 XB1.2.1 0x821D5828 PC1.2 0x004A6190 PC1.1 0x0049ECB0 PC1.0 0x0049EDD0 XB1.0 ?.
    bool Add(TESRegion* region);
    // Whether both lists hold the same regions in the same order.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004A6410 XB1.2.1 ? PC1.2 0x004A6250 PC1.1 0x0049ED70 PC1.0 0x0049EE90 XB1.0 ?.
    bool Compare(TESRegionList* apOther);
    // Region with a form ID.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A63E0 XB1.2.1 ? PC1.2 0x004A6220 PC1.1 0x0049ED40 PC1.0 0x0049EE60 XB1.0 ?.
    TESRegion* Find(UInt32 apName);
    // Name src: OR PDB
    TESRegion* Find(const char*);
    // Name src: OR PDB
    TESRegion* Find(BSStringT<char>*);
    // Highest-priority region data of a type covering a position.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A67B0 XB1.2.1 ? PC1.2 0x004A65F0 PC1.1 0x0049F0F0 PC1.0 0x0049F210 XB1.0 ?.
    TESRegionData* GetDerivedData(REGION_DATA_ID aeFind, NiPoint3 pos, TESWorldSpace* world);
    // Name src: OR PDB
    TESRegionData* GetDerivedData(REGION_DATA_ID, NiPoint2, TESWorldSpace*);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6460 XB1.2.1 0x821D5940 PC1.2 0x004A62A0 PC1.1 0x0049EDC0 PC1.0 0x0049EEE0 XB1.0 ?.
    TESRegionData* GetDerivedData(REGION_DATA_ID aeFind, TESRegionPoint* point, TESWorldSpace* world);

private:
    bool bOwnsRegionMemory;               // 0C. Name src: OR PDB
private:
    // Name src: OR PDB
    TESRegionList(const TESRegionList&);
    void operator=(const TESRegionList&);
};

#endif
