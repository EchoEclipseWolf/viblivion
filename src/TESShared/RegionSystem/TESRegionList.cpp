// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionList.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include <malloc.h>
#include <math.h>
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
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

// FUNCTION PC1.2.1 0x004A67F0 XB1.2.1 0x821D5710 PC1.2 0x004A6630 PC1.1 0x0049F130 PC1.0 0x0049F250 XB1.0 ?.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A67B0 XB1.2.1 ? PC1.2 0x004A65F0 PC1.1 0x0049F0F0 PC1.0 0x0049F210 XB1.0 ?.
TESRegionData* TESRegionList::GetDerivedData(REGION_DATA_ID aeFind, NiPoint3 aPoint, TESWorldSpace* apWorldSpace)
{
    TESRegionPoint testpt;
    testpt.SetX(aPoint.x);
    testpt.Point.y = aPoint.y;
    return GetDerivedData(aeFind, &testpt, apWorldSpace);
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A62D0 XB1.2.1 0x821D5648 PC1.2 0x004A6110 PC1.1 0x0049EC30 PC1.0 0x0049ED50 XB1.0 ?.
TESRegionList::TESRegionList(bool abOwnsRegionMemory)
    : bOwnsRegionMemory(abOwnsRegionMemory)
{
    if (abOwnsRegionMemory)
    {
        if (TESRegionList::iOwnLists == 0)
        {
            for (UInt32 i = 0; i < 8; i++)
            {
                TESRegionData* pdataDelete = TESRegionList::pCachedData[i].pData;
                if (pdataDelete)
                {
                    TESRegionList::pCachedData[i].pData = 0;
                    delete pdataDelete;
                }
                TESRegionList* plistDelete = TESRegionList::pCachedData[i].pList;
                if (plistDelete)
                {
                    TESRegionList::pCachedData[i].pList = 0;
                    delete plistDelete;
                }
            }
        }
        ++TESRegionList::iOwnLists;
    }
}

// FUNCTION PC1.2.1 0x004A6750 XB1.2.1 0x821D5770 PC1.2 0x004A6590 PC1.1 0x0049F090 PC1.0 0x0049F1B0 XB1.0 ?.
TESRegionList::~TESRegionList()
{
    Clear();
    if (bOwnsRegionMemory && --TESRegionList::iOwnLists == 0)
    {
        for (UInt32 i = 0; i < 8; i++)
        {
            TESRegionData* pData = TESRegionList::pCachedData[i].pData;
            if (pData)
            {
                TESRegionList::pCachedData[i].pData = 0;
                delete pData;
            }
            TESRegionList* pList = TESRegionList::pCachedData[i].pList;
            if (pList)
            {
                TESRegionList::pCachedData[i].pList = 0;
                delete pList;
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A6350 XB1.2.1 0x821D5828 PC1.2 0x004A6190 PC1.1 0x0049ECB0 PC1.0 0x0049EDD0 XB1.0 ?.
bool TESRegionList::Add(TESRegion* apRegion)
{
    if (!apRegion)
        return false;
    if (IsInList(apRegion))
        return true;
    AddHead(apRegion);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A6380 XB1.2.1 0x821D58A8 PC1.2 0x004A61C0 PC1.1 0x0049ECE0 PC1.0 0x0049EE00 XB1.0 ?.
void TESRegionList::Clear()
{
    TESRegion* premove = m_item;
    while (premove)
    {
        RemoveHead();
        if (bOwnsRegionMemory && premove)
            delete premove;
        premove = m_item;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A63E0 XB1.2.1 ? PC1.2 0x004A6220 PC1.1 0x0049ED40 PC1.0 0x0049EE60 XB1.0 ?.
TESRegion* TESRegionList::Find(UInt32 aiID)
{
    if (this)
    {
        for (BSSimpleList<TESRegion*>* pcurrent = this; pcurrent; pcurrent = pcurrent->m_pkNext)
        {
            if (pcurrent->m_item && pcurrent->m_item->GetFormID() == aiID)
                return pcurrent->m_item;
        }
    }
    return 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004A6410 XB1.2.1 ? PC1.2 0x004A6250 PC1.1 0x0049ED70 PC1.0 0x0049EE90 XB1.0 ?.
bool TESRegionList::Compare(TESRegionList* apList)
{
    BSSimpleList<TESRegion*>* a = this;
    BSSimpleList<TESRegion*>* b = apList;
    if (a && b)
    {
    }
    else
        return false;
    do
    {
        if (a->m_item != b->m_item)
            return false;
        a = a->m_pkNext;
        b = b->m_pkNext;
        if (!a)
        {
            if (b)
                break;
            return true;
        }
    } while (b);
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A6460 XB1.2.1 0x821D5940 PC1.2 0x004A62A0 PC1.1 0x0049EDC0 PC1.0 0x0049EEE0 XB1.0 ?.
TESRegionData* TESRegionList::GetDerivedData(REGION_DATA_ID aeFind, TESRegionPoint* apPoint, TESWorldSpace* apWorldSpace)
{
    bool bfoundOverride = false;
    UInt16 shighestOverride = 0;
    TESRegionData* phighestOverride = 0;
    TESRegionData* pfound = 0;
    BSSimpleList<TESRegion*>* pcurrent = this ? (BSSimpleList<TESRegion*>*)this : 0;
    TESRegionList* pRegionsWithData = new TESRegionList(false);
    while (pcurrent && pcurrent->m_item)
    {
        TESRegion* pregion = pcurrent->m_item;
        if (!(pregion->GetDelete()) && (!apWorldSpace || apWorldSpace == pregion->GetWorldSpace()))
        {
            TESRegionData* pderived = pregion->GetRegionDataList()->Find(aeFind);
            if (pderived && !pderived->GetIgnore())
            {
                if (apPoint)
                {
                    BSSimpleList<TESRegionPointList*>* ppoints = pregion->GetRegionPointLists();
                    while (ppoints && ppoints->m_item)
                    {
                        if (ppoints->m_item->IsInsideRegion(apPoint))
                        {
                            pRegionsWithData->Add(pregion);
                            break;
                        }
                        ppoints = ppoints->m_pkNext;
                    }
                }
                else if (!pRegionsWithData->IsInList(pregion))
                    pRegionsWithData->AddHead(pregion);
            }
        }
        pcurrent = pcurrent->m_pkNext;
    }
    if (pCachedData[aeFind].pData && pCachedData[aeFind].pList && pCachedData[aeFind].pList->Compare(pRegionsWithData))
    {
        pRegionsWithData->RemoveAll();
        delete pRegionsWithData;
        return pCachedData[aeFind].pData;
    }
    else
    {
        TESRegionList* plistDelete = 0;
        TESRegionData* pdataDelete = 0;
        pdataDelete = pCachedData[aeFind].pData;
        if (pdataDelete)
        {
            pCachedData[aeFind].pData = 0;
            delete pdataDelete;
        }
        plistDelete = pCachedData[aeFind].pList;
        if (plistDelete)
        {
            pCachedData[aeFind].pList = 0;
            delete plistDelete;
        }
    }
    pcurrent = pRegionsWithData ? (BSSimpleList<TESRegion*>*)pRegionsWithData : 0;
    while (pcurrent && pcurrent->m_item)
    {
        TESRegionData* pderived = pcurrent->m_item->GetRegionDataList()->Find(aeFind);
        if (pderived)
        {
            if (pderived->GetOverride())
            {
                bfoundOverride = true;
                if (pfound)
                {
                    delete pfound;
                    pfound = 0;
                }
                if (pderived->GetPriority() > shighestOverride)
                {
                    phighestOverride = pderived;
                    shighestOverride = pderived->GetPriority();
                }
            }
            else if (!bfoundOverride)
            {
                if (pfound)
                    pfound->BlendInto(pderived, pRegionsWithData->ItemsInList());
                else
                    pfound = pderived->Copy();
            }
        }
        pcurrent = pcurrent->m_pkNext;
    }
    if (bfoundOverride)
        pfound = phighestOverride->Copy();
    if (pfound)
    {
        if (pCachedData[aeFind].pData)
            delete pCachedData[aeFind].pData;
        pCachedData[aeFind].pData = pfound;
        if (pCachedData[aeFind].pList)
        {
            pCachedData[aeFind].pList->RemoveAll();
            delete pCachedData[aeFind].pList;
        }
        pCachedData[aeFind].pList = pRegionsWithData;
        pRegionsWithData = 0;
    }
    if (pRegionsWithData)
    {
        pRegionsWithData->RemoveAll();
        delete pRegionsWithData;
    }
    return pfound;
}

// GLOBAL PC1.2.1 0x00B35420 XB1.2.1 ? PC1.2 0x00B35420 PC1.1 0x00AF1470 PC1.0 0x00AD9C58 XB1.0 ?. Name src: OR PDB
TESRegionList::CachedData TESRegionList::pCachedData[8];

// Number of owning region lists alive.
// GLOBAL PC1.2.1 0x00B35460 XB1.2.1 ? PC1.2 0x00B35460 PC1.1 0x00AF14B0 PC1.0 0x00AD9C98 XB1.0 ?. Name src: OR PDB
UInt32 TESRegionList::iOwnLists;
