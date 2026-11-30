// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionObjectList.h).
#ifndef TESSHARED_REGIONSYSTEM_TESREGIONOBJECTLIST_H
#define TESSHARED_REGIONSYSTEM_TESREGIONOBJECTLIST_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "TESShared/BSSimpleList.h"
#include "Types.h"
#include "TESShared/RegionSystem/TESRegionDataDef.h"

// List of region objects; land texture objects hold nested lists.
// Type location src: OR PDB.
// CLASS TESRegionObjectList. Name src: OR PDB
class TESRegionObjectList
{
public:
    // vtable at 00 (CS RTTI); the game never constructs a list.
    virtual ~TESRegionObjectList();
    BSSimpleList<TESRegionObject*> kItems;  // 04. Name src: inferred
private:
    bool bOwnsTESRegionObjectMemory;        // 0C CS ctor 0x4C47A0 stores its bool param. Name src: OR PDB
public:
    UInt8 pad0D[3];                         // 0D. Name src: inferred
private:
    UInt32 iCount;                          // 10 CS ctor 0x4C47A0 zeroes it. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6860 XB1.2.1 0x821D5D48 PC1.2 0x004A66A0 PC1.1 0x0049F190 PC1.0 0x0049F2B0 XB1.0 ?.
    bool IsInListTOL(TESRegionObject* apItem, bool abRecurse, bool abCheckChild);
private:
    // Name src: OR PDB
    TESRegionObjectList(const TESRegionObjectList&);
    void operator=(const TESRegionObjectList&);
};

#endif // TESSHARED_REGIONSYSTEM_TESREGIONOBJECTLIST_H
