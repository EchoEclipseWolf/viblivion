// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionGrassObject.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include <malloc.h>
#include <math.h>
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/TESLandTexture.h"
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
#include "TESShared/RegionSystem/TESRegionObject.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGrass.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESObjectCELL.h"

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A59E0 XB1.2.1 0x821D4B08 PC1.2 0x004A5820 PC1.1 0x0049E390 PC1.0 0x0049E4A0 XB1.0 ?.
TESRegionGrassObject::TESRegionGrassObject(REGION_GRASS_OBJECT_FILE_DATA* apObjectData)
{
    TESForm* pform;
    TESForm* pformParent;
    TESRegionDataManager* manager;
    if (pDataHandler && (manager = pDataHandler->GetRegionDataManager()) != 0
        && manager->GetLastLoadedRegion())
    {
        TESRegion* pregion = pDataHandler->GetRegionDataManager()->GetLastLoadedRegion();
        UInt32 itemp = apObjectData->iFormID;
        TESFile* pregionFile = pregion->GetFile(-1);
        TESForm::AddCompileIndex(itemp, pregionFile);
        pform = TESForm::GetFormByNumericID(itemp);
        itemp = apObjectData->iParentFormID;
        TESForm::AddCompileIndex(itemp, pregionFile);
        pformParent = TESForm::GetFormByNumericID(itemp);
    }
    else
    {
        pform = TESForm::GetFormByNumericID(apObjectData->iFormID);
        pformParent = TESForm::GetFormByNumericID(apObjectData->iParentFormID);
    }
    pObject = 0;
    if (pform)
    {
        if (pform->GetFormType() == GRAS_ID)
        {
            pObject = (TESGrass*)pform;
        }
        else if (pDataHandler->GetRegionDataManager()->GetLastLoadedRegion())
        {
            const char* name;
            if (pDataHandler->GetRegionDataManager()->GetLastLoadedRegion()->GetFormEditorIDLength())
                name = pDataHandler->GetRegionDataManager()->GetLastLoadedRegion()->GetFormEditorID();
            else
                name = "";
            Warning("Instantiating a Grass region object for region %s (%d) with a non-Grass object.",
                name, pDataHandler->GetRegionDataManager()->GetLastLoadedRegion()->GetFormID());
        }
        else
        {
            Warning("Instantiating a Grass region object with a non-Grass object.");
        }
    }
    else if (pDataHandler->GetRegionDataManager()->GetLastLoadedRegion())
    {
        const char* name;
        if (pDataHandler->GetRegionDataManager()->GetLastLoadedRegion()->GetFormEditorIDLength())
            name = pDataHandler->GetRegionDataManager()->GetLastLoadedRegion()->GetFormEditorID();
        else
            name = "";
        Warning("Instantiating a Grass region object for region %s (%d) without an object.",
            name, pDataHandler->GetRegionDataManager()->GetLastLoadedRegion()->GetFormID());
    }
    else
    {
        Warning("Instantiating a Grass region object without an object.");
    }
    pParent = 0;
    if (pObject && pformParent)
    {
        if (pformParent->GetFormType() == LTEX_ID)
            pParent = (TESLandTexture*)pformParent;
        else
            Warning("Instantiating a Grass region object with a parent that isn't a land texture.");
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A5C00 XB1.2.1 0x821D4CB0 PC1.2 0x004A5A40 PC1.1 0x0049E8A0 PC1.0 0x0049E9B0 XB1.0 ?.
TESRegionGrassObject* TESRegionGrassObject::Copy(TESRegionGrassObject* apCopyInto) const
{
    TESRegionGrassObject* pcopy = apCopyInto;
    if (!pcopy)
        pcopy = new TESRegionGrassObject((TESGrass*)GetObject(), GetParentTexture());
    return pcopy;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A5CA0 XB1.2.1 0x821D4D50 PC1.2 0x004A5AE0 PC1.1 0x0049E5C0 PC1.0 0x0049E6D0 XB1.0 ?.
float TESRegionGrassObject::GetGenerateChance(NiPoint3 aWorldLoc, TESWorldSpace* apWorldSpace, bool abRegionTest)
{
    TESRegionPoint locAsPt;
    TESGrass* pgrass = pObject;
    if (!pgrass)
        return 0.0f;
    TESObjectCELL* pcell = pDataHandler->GetCellFromWorldCoord(aWorldLoc.x, aWorldLoc.y, apWorldSpace, 0);
    if (!pcell || pcell->GetInterior())
        return 0.0f;
    float fchance = pgrass->GetDensity() / 100.0f;
    locAsPt.Point.x = aWorldLoc.x;
    locAsPt.Point.y = aWorldLoc.y;
    if (GetParentTexture())
    {
        TESLandTexture* ptexTest = pcell->GetLand()->GetMainTexture(aWorldLoc);
        if (!ptexTest)
            return 0.0f;
        UInt32 regionID = ptexTest->GetFormID();
        if (regionID != ((TESForm*)GetParentTexture())->GetFormID())
            return 0.0f;
    }
    {
        float fwaterdist = (pObject)->GetDistanceFromWaterLevel();
        float fwaterheight = pcell->GetWaterHeight();
        float flandheight;
        pcell->GetLand()->GetLandHeight(aWorldLoc, flandheight);
        switch ((pObject)->GetUnderwaterState())
        {
        case TESGrass::GWS_ABOVE_ONLY_ATLEAST:
            if (flandheight < fwaterheight + fwaterdist)
                return 0.0f;
            break;
        case TESGrass::GWS_ABOVE_ONLY_ATMOST:
            if (flandheight < fwaterheight || flandheight > fwaterheight + fwaterdist)
                return 0.0f;
            break;
        case TESGrass::GWS_BELOW_ONLY_ATLEAST:
            if (flandheight > fwaterheight - fwaterdist)
                return 0.0f;
            break;
        case TESGrass::GWS_BELOW_ONLY_ATMOST:
            if (flandheight > fwaterheight || flandheight < fwaterheight - fwaterdist)
                return 0.0f;
            break;
        case TESGrass::GWS_BOTH_ATLEAST:
            if (fabs(fwaterheight - flandheight) < fwaterdist)
                return 0.0f;
            break;
        case TESGrass::GWS_BOTH_ATMOST:
            if (fabs(fwaterheight - flandheight) > fwaterdist)
                return 0.0f;
            break;
        case TESGrass::GWS_BOTH_ATMOST_ABOVE:
            if (flandheight > fwaterheight + fwaterdist)
                return 0.0f;
            break;
        case TESGrass::GWS_BOTH_ATMOST_BELOW:
            if (flandheight < fwaterheight - fwaterdist)
                return 0.0f;
            break;
        default:
            return 0.0f;
        }
    }
    NiPoint3 normal;
    NiPoint3 facenormal;
    if (pcell->GetLand()->GetLandNormal(aWorldLoc, normal, facenormal))
    {
        float fangle = TESRegionObject::ConvertNormalToAngle(normal);
        if (fangle > (pObject)->GetMaxSlope())
            return 0.0f;
        if (fangle < (pObject)->GetMinSlope())
            return 0.0f;
    }
    if (abRegionTest)
        fchance *= pcell->GetScaleBasedOnLocation(&locAsPt, REGION_DATA_GRASS_ID, this);
    return fchance;
}
