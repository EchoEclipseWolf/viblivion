// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionGrassObjectList.cpp).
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

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A5FD0 XB1.2.1 ? PC1.2 0x004A5E10 PC1.1 0x0049E930 PC1.0 0x0049EA50 XB1.0 ?.
TESRegionGrassObjectList::TESRegionGrassObjectList(bool abOwnsTESRegionGrassObjectMemory)
{
    bOwnsTESRegionGrassObjectMemory = abOwnsTESRegionGrassObjectMemory;
    iCount = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A60E0 XB1.2.1 0x821D5190 PC1.2 0x004A5F20 PC1.1 0x0049EA30 PC1.0 0x0049EB50 XB1.0 ?.
bool TESRegionGrassObjectList::Add(TESRegionGrassObject* apObject)
{
    if (apObject && !IsInList(apObject))
    {
        AddTailSimple(apObject);
        return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A5FF0 XB1.2.1 0x821D5208 PC1.2 0x004A5E30 PC1.1 0x0049E950 PC1.0 0x0049EA70 XB1.0 ?.
void TESRegionGrassObjectList::AddTailSimple(TESRegionGrassObject* apObject)
{
    Append(apObject);
    ++iCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A6010 XB1.2.1 0x821D52C8 PC1.2 0x004A5E50 PC1.1 0x0049E970 PC1.0 0x0049EA90 XB1.0 ?.
void TESRegionGrassObjectList::Clear()
{
    TESRegionGrassObject* premove;
    while (premove = m_item)
    {
        BSSimpleList<TESRegionGrassObject*>* node = m_pkNext;
        if (node)
        {
            m_pkNext = node->m_pkNext;
            m_item = node->m_item;
            delete node;
        }
        else
        {
            m_item = 0;
        }
        if (bOwnsTESRegionGrassObjectMemory && premove)
            delete premove;
    }
    iCount = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A6070 XB1.2.1 0x821D5378 PC1.2 0x004A5EB0 PC1.1 0x0049E9C0 PC1.0 0x0049EAE0 XB1.0 ?.
TESRegionGrassObject* TESRegionGrassObjectList::Find(UInt32 aiFind, SInt32 aiParentFind)
{
    BSSimpleList<TESRegionGrassObject*>* pcurrent = this;
    TESRegionGrassObject* pResult = 0;
    for (; pcurrent; pcurrent = pcurrent->m_pkNext)
    {
        TESRegionGrassObject* pobj = pcurrent->m_item;
        if (!pobj)
            break;
        if (pobj->GetObject()->GetFormID() == aiFind)
        {
            TESLandTexture* pParent = pobj->GetParentTexture();
            if ((aiParentFind >= 0 && pParent && ((TESForm*)pobj->GetParentTexture())->GetFormID() == aiParentFind) ||
                (aiParentFind < 0 && !pParent))
            {
                pResult = pobj;
                break;
            }
        }
    }
    return pResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A6120 XB1.2.1 0x821D5448 PC1.2 0x004A5F60 PC1.1 0x0049EA70 PC1.0 0x0049EB90 XB1.0 ?.
TESRegionGrassObjectList* TESRegionGrassObjectList::Copy(TESRegionGrassObjectList* apCopyInto)
{
    BSSimpleList<TESRegionGrassObject*>* pcurrent = this;
    TESRegionGrassObjectList* pcopy = apCopyInto;
    if (!pcopy)
        pcopy = new TESRegionGrassObjectList(bOwnsTESRegionGrassObjectMemory);
    for (; pcurrent; pcurrent = pcurrent->m_pkNext)
    {
        TESRegionGrassObject* object = pcurrent->m_item;
        if (!object)
            break;
        if (pcopy->bOwnsTESRegionGrassObjectMemory)
        {
            TESRegionGrassObject* pobjCopy = object->Copy(0);
            if (pobjCopy && !pcopy->Add(pobjCopy))
                delete pobjCopy;
        }
        else
            pcopy->Add(object);
    }
    return pcopy;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A61E0 XB1.2.1 0x821D5560 PC1.2 0x004A6020 PC1.1 0x0049EB30 PC1.0 0x0049EC50 XB1.0 ?.
void TESRegionGrassObjectList::MergeLists(float afPriority, TESRegionGrassObjectList* apOtherList, float afOtherPriority)
{
    afPriority = afPriority > 1.0f ? afPriority / 100.0 : afPriority;
    afOtherPriority = afOtherPriority > 1.0f ? afOtherPriority / 100.0 : afOtherPriority;
    if (!apOtherList)
        return;
    if (afPriority < 0.0f || afPriority > 1.0f)
        return;
    if (!(afOtherPriority < 0.0f) && !(afOtherPriority > 1.0f))
    {
        for (BSSimpleList<TESRegionGrassObject*>* pcurrent = apOtherList; pcurrent && pcurrent->m_item; pcurrent = pcurrent->m_pkNext)
        {
            if (pcurrent->m_item->GetObject())
                Add(pcurrent->m_item->Copy(0));
        }
    }
}

// FUNCTION PC1.2.1 0x004A62A0 XB1.2.1 0x821D5128 PC1.2 0x004A60E0 PC1.1 0x0049EC00 PC1.0 0x0049ED20 XB1.0 ?.

// Name src: inferred.
// FUNCTION PC1.2.1 F0x00780D10 XB1.2.1 ? PC1.2 F0x00810390 PC1.1 F0x00669FC0 PC1.0 F0x0049EA40 XB1.0 ?.
UInt32 TESRegionGrassObjectList::GetCount()
{
    return iCount;
}
