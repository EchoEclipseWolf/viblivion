// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionDataList.cpp).
#include <malloc.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataList.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESWorldSpace.h"

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A43E0 XB1.2.1 ? PC1.2 0x004A4210 PC1.1 0x0049CEE0 PC1.0 0x0049CFD0 XB1.0 ?.
TESRegionDataList::TESRegionDataList(bool abOwnsDataMemory)
{
    this->bOwnsDataMemory = abOwnsDataMemory;
}

// Adds an entry unless one of its type is already listed.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x821D2F80 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESRegionDataList::Add(TESRegionData* apData)
{
    if (!apData || Find(apData->GetID()))
        return false;
    AddHead(apData);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A4400 XB1.2.1 0x821D3000 PC1.2 0x004A4230 PC1.1 0x0049CF00 PC1.0 0x0049CFF0 XB1.0 ?.
void TESRegionDataList::Clear()
{
    while (ItemsInList())
    {
        TESRegionData* pdelete = m_item;
        RemoveHead();
        if (bOwnsDataMemory && pdelete)
            delete pdelete;
    }
}

// FUNCTION PC1.2.1 0x004A44C0 XB1.2.1 ? PC1.2 0x004A42F0 PC1.1 0x0049CFC0 PC1.0 0x0049D0B0 XB1.0 ?.
TESRegionDataList::~TESRegionDataList()
{
    Clear();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A44D0 XB1.2.1 0x821D30A0 PC1.2 0x004A4300 PC1.1 0x0049CFD0 PC1.0 0x0049D0C0 XB1.0 ?.
TESRegionDataList* TESRegionDataList::Copy(TESRegionDataList* apCopyIntoList)
{
    BSSimpleList<TESRegionData*>* pcurrent = this;
    TESRegionDataList* pcopy = apCopyIntoList ? apCopyIntoList : new TESRegionDataList(bOwnsDataMemory);
    TESRegionData* pdataCopy = 0;
    while (pcurrent)
    {
        if (pcopy->bOwnsDataMemory)
        {
            pdataCopy = pcurrent->GetItem()->Copy();
            if (!pcopy->Add(pdataCopy))
                delete pdataCopy;
        }
        else
            pcopy->Add(pcurrent->GetItem());
        pcurrent = pcurrent->m_pkNext;
    }
    return pcopy;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A4460 XB1.2.1 0x821D3190 PC1.2 0x004A4290 PC1.1 0x0049CF60 PC1.0 0x0049D050 XB1.0 ?.
TESRegionData* TESRegionDataList::Find(REGION_DATA_ID aFind)
{
    for (BSSimpleList<TESRegionData*>* pcurrent = this; pcurrent; pcurrent = pcurrent->m_pkNext)
    {
        TESRegionData* pcheck = pcurrent->m_item;
        if (pcheck && pcheck->GetID() == aFind)
            return pcheck;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A44A0 XB1.2.1 ? PC1.2 0x004A42D0 PC1.1 0x0049CFA0 PC1.0 0x0049D090 XB1.0 ?.
bool TESRegionDataList::Validate()
{
    // The original never advances past the head entry.
    for (BSSimpleList<TESRegionData*>* node = this; node && node->m_item; )
    {
        if (!node->m_item->Validate())
            return false;
    }
    return true;
}
