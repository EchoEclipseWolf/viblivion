// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionDataList.h).
#ifndef TESSHARED_TESREGIONDATALIST_H
#define TESSHARED_TESREGIONDATALIST_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/TESForm.h"

class TESRegionData;

// Region data entries of a region.
// Type location src: OR PDB.
// CLASS TESRegionDataList. Name src: OR PDB
class TESRegionDataList : public BSSimpleList<TESRegionData*>
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A43E0 XB1.2.1 ? PC1.2 0x004A4210 PC1.1 0x0049CEE0 PC1.0 0x0049CFD0 XB1.0 ?.
    TESRegionDataList(bool ownsEntries);
    // FUNCTION PC1.2.1 0x004A44C0 XB1.2.1 ? PC1.2 0x004A42F0 PC1.1 0x0049CFC0 PC1.0 0x0049D0B0 XB1.0 ?.
    ~TESRegionDataList();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A4400 XB1.2.1 0x821D3000 PC1.2 0x004A4230 PC1.1 0x0049CF00 PC1.0 0x0049CFF0 XB1.0 ?.
    void Clear();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A44A0 XB1.2.1 ? PC1.2 0x004A42D0 PC1.1 0x0049CFA0 PC1.0 0x0049D090 XB1.0 ?.
    bool Validate();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A44D0 XB1.2.1 0x821D30A0 PC1.2 0x004A4300 PC1.1 0x0049CFD0 PC1.0 0x0049D0C0 XB1.0 ?.
    TESRegionDataList* Copy(TESRegionDataList* apCopyIntoList);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool Add(TESRegionData* apData);
    // Finds the entry of a type.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A4460 XB1.2.1 0x821D3190 PC1.2 0x004A4290 PC1.1 0x0049CF60 PC1.0 0x0049D050 XB1.0 ?.
    TESRegionData* Find(REGION_DATA_ID aeType);

protected:
    bool bOwnsDataMemory;               // 08. Name src: OR PDB
};

#endif
