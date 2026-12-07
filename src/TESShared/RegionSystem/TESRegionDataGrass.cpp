// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionDataGrass.cpp).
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

// FUNCTION PC1.2.1 0x004A3660 XB1.2.1 0x821D5448 PC1.2 0x004A3490 PC1.1 0x0049C2F0 PC1.0 0x0049C400 XB1.0 ?.
TESRegionDataGrass::TESRegionDataGrass(const TESRegionData& aData)
    : TESRegionData(aData)
{
    pObjects = static_cast<const TESRegionDataGrass&>(aData).pObjects->Copy(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A37D0 XB1.2.1 0x821D21A8 PC1.2 0x004A3600 PC1.1 0x0049C740 PC1.0 0x0049C830 XB1.0 ?.
void TESRegionDataGrass::Save()
{
    TESRegionGrassObject::REGION_GRASS_OBJECT_FILE_DATA* pobjectArray = 0;
    UInt32 icount = GetObjectList()->GetCount();
    TESRegionData::Save();
    if (icount)
    {
        TESRegionGrassObjectList* grassList = GetObjectList();
        BSSimpleList<TESRegionGrassObject*>* pList = grassList ? grassList : 0;
        pobjectArray = new TESRegionGrassObject::REGION_GRASS_OBJECT_FILE_DATA[icount];
        if (pList)
        {
            TESRegionGrassObject::REGION_GRASS_OBJECT_FILE_DATA* entry = pobjectArray;
            do
            {
                TESRegionGrassObject* pitem = pList->m_item;
                if (pitem)
                {
                    entry->iFormID = pitem->GetObject()->GetFormIDForSave();
                    entry->iParentFormID = pitem->GetParentTexture() ? ((TESForm*)pitem->GetParentTexture())->GetFormIDForSave() : 0;
                    entry++;
                }
                pList = pList->m_pkNext;
            } while (pList);
        }
    }
    TESForm::AddChunk(RDGS_ID, pobjectArray, icount * sizeof(TESRegionGrassObject::REGION_GRASS_OBJECT_FILE_DATA));
    if (icount)
        delete pobjectArray;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A38A0 XB1.2.1 0x821D22F8 PC1.2 0x004A36D0 PC1.1 0x0049C3B0 PC1.0 0x0049C4C0 XB1.0 ?.
bool TESRegionDataGrass::LoadRegionDataGrass(TESFile* apFile)
{
    if (apFile && apFile->GetTESChunk() == RDGS_ID)
    {
        UInt32 isize = apFile->GetChunkSize();
        UInt32 icount = isize / sizeof(TESRegionGrassObject::REGION_GRASS_OBJECT_FILE_DATA);
        if (isize % sizeof(TESRegionGrassObject::REGION_GRASS_OBJECT_FILE_DATA))
        {
            Warning("Invalid Region Grass Object Data in file \"%s\".", apFile->GetFilename());
            return false;
        }
        if (icount)
        {
            TESRegionGrassObject::REGION_GRASS_OBJECT_FILE_DATA* pdataArray = new TESRegionGrassObject::REGION_GRASS_OBJECT_FILE_DATA[icount];
            apFile->GetChunkData(pdataArray, isize);
            for (UInt32 i = 0; i < icount; i++)
            {
                TESRegionGrassObject* pobj = new TESRegionGrassObject(&pdataArray[i]);
                if (pobj)
                {
                    if (pobj->GetObject())
                        GetObjectList()->AddTailSimple(pobj);
                    else
                        delete pobj;
                }
            }
            delete pdataArray;
        }
        return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A3740 XB1.2.1 0x821D2468 PC1.2 0x004A3570 PC1.1 0x0049C4E0 PC1.0 0x0049C5F0 XB1.0 ?.
TESRegionData* TESRegionDataGrass::Copy() const
{
    return new TESRegionDataGrass(static_cast<const TESRegionData&>(*this));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A39D0 XB1.2.1 0x821D2508 PC1.2 0x004A3800 PC1.1 0x0049C560 PC1.0 0x0049C650 XB1.0 ?.
void TESRegionDataGrass::BlendInto(const TESRegionData* apRegionData, UInt32 aiTotalBlending)
{
    if (!apRegionData || apRegionData->GetID() != REGION_DATA_GRASS_ID || !aiTotalBlending)
        return;

    const TESRegionDataGrass* pdataIn = static_cast<const TESRegionDataGrass*>(apRegionData);
    if (bIgnore)
    {
        bOverride = pdataIn->bOverride;
        SetPriority(pdataIn->GetPriority());
        GetObjectList()->Clear();
        const_cast<TESRegionDataGrass*>(pdataIn)->GetObjectList()->Copy(GetObjectList());
        return;
    }

    if (pdataIn->bIgnore)
        return;
    if (bOverride)
    {
        if (pdataIn->bOverride && pdataIn->GetPriority() > GetPriority())
        {
            bOverride = pdataIn->bOverride;
            SetPriority(pdataIn->GetPriority());
            GetObjectList()->Clear();
            const_cast<TESRegionDataGrass*>(pdataIn)->GetObjectList()->Copy(GetObjectList());
        }
    }
    else if (pdataIn->bOverride)
    {
        bOverride = pdataIn->bOverride;
        SetPriority(pdataIn->GetPriority());
        GetObjectList()->Clear();
        const_cast<TESRegionDataGrass*>(pdataIn)->GetObjectList()->Copy(GetObjectList());
    }
    else
    {
        UInt8 sourcePriority = pdataIn->cPriority;
        UInt8 ownPriority = cPriority;
        GetObjectList()->MergeLists(ownPriority, const_cast<TESRegionDataGrass*>(pdataIn)->GetObjectList(), sourcePriority);
        int part1 = (int)cPriority * (int)cPriority + (100 - (int)cPriority) * (int)pdataIn->cPriority;
        float fnewPriority = (float)part1 + (float)((100 - (int)pdataIn->cPriority) * (int)cPriority + (int)pdataIn->cPriority * (int)pdataIn->cPriority);
        SetPriority((UInt8)(SInt32)FloorF(fnewPriority * 0.005f));
    }
}

// FUNCTION PC1.2.1 0x004A36D0 XB1.2.1 0x821D2148 PC1.2 0x004A3500 PC1.1 0x0049C350 PC1.0 0x0049C460 XB1.0 ?.
TESRegionDataGrass::~TESRegionDataGrass()
{
    if (pObjects)
        delete this->pObjects;
}

// FUNCTION PC1.2.1 0x004A37B0 XB1.2.1 0x821D20E8 PC1.2 0x004A35E0 PC1.1 0x0049C720 PC1.0 0x0049C810 XB1.0 ?.

// FUNCTION PC1.2.1 0x004A35E0 XB1.2.1 ? PC1.2 0x004A3410 PC1.1 0x0049C270 PC1.0 0x0049C380 XB1.0 ?.
TESRegionDataGrass::TESRegionDataGrass()
{
    pObjects = new TESRegionGrassObjectList(1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x004A5000 XB1.2.1 ? PC1.2 F0x004A55A0 PC1.1 0x0049C540 PC1.0 F0x0049DB70 XB1.0 ?.
TESRegionData* TESRegionDataGrass::Blend(const TESRegionData* apRegionData) const
{
    TESRegionData* pdata = Copy();
    pdata->BlendInto(apRegionData, 2);
    return pdata;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool TESRegionDataGrass::Validate(void) const
{
    return true;
}
