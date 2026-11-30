// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/ExtraDataCell.cpp).
#include "TESShared/MessageHandler.h"
#include "TESShared/Renderer.h"
#include "TESShared/Havok/CellMopp.h"
#include "BSHavok/bhkWorld.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Oblivion/Misc/SeenData.h"
#include "TESShared/ExtraDataCell.h"
#include "TESShared/TESClimate.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/ExtraDataList.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESObjectCELL.h"

// FUNCTION PC1.2.1 0x0041D7F0 XB1.2.1 ? PC1.2 0x0041D610 PC1.1 0x0041C400 PC1.0 0x0041C590 XB1.0 ?.
ExtraCell3D::ExtraCell3D() : BSExtraData(EXTRA_CELL3D)
{
    spCellNode = 0;
}

// FUNCTION PC1.2.1 0x0041D870 XB1.2.1 ? PC1.2 0x0041D690 PC1.1 0x0041C480 PC1.0 0x0041C610 XB1.0 ?.
ExtraCell3D::~ExtraCell3D()
{
    spCellNode = 0;
}

// Folded no-op debug hook taking a level.

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0041D920 XB1.2.1 ? PC1.2 0x0041D740 PC1.1 0x0041C140 PC1.0 0x0041C2D0 XB1.0 ?.
ExtraWaterHeight::ExtraWaterHeight(float afWaterHeight) : BSExtraData(EXTRA_WATERHEIGHT)
{
    this->fWaterHeight = afWaterHeight;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041D690 XB1.2.1 0x82131C88 PC1.2 0x0041D4B0 PC1.1 0x0041C160 PC1.0 0x0041C2F0 XB1.0 ?.
bool ExtraWaterHeight::Compare(BSExtraData* apCompare)
{
    const ExtraWaterHeight* pComp = dynamic_cast<const ExtraWaterHeight*>(apCompare);
    if (!pComp)
        return true;
    if (BSExtraData::Compare(apCompare))
        return true;
    return pComp->fWaterHeight != fWaterHeight ? true : false;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0041D940 XB1.2.1 ? PC1.2 0x0041D760 PC1.1 0x0041C1C0 PC1.0 0x0041C350 XB1.0 ?.
ExtraRegionList::ExtraRegionList(TESRegionList* apList) : BSExtraData(EXTRA_REGIONLIST)
{
    pList = apList;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0041D960 XB1.2.1 ? PC1.2 0x0041D780 PC1.1 0x0041C1E0 PC1.0 0x0041C370 XB1.0 ?.
ExtraCellMusicType::ExtraCellMusicType(CELL_MUSIC_TYPE aType) : BSExtraData(EXTRA_CELLMUSICTYPE)
{
    cType = aType;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041D6F0 XB1.2.1 0x82131E50 PC1.2 0x0041D510 PC1.1 0x0041C200 PC1.0 0x0041C390 XB1.0 ?.
bool ExtraCellMusicType::Compare(BSExtraData* apCompare)
{
    const ExtraCellMusicType* pComp = dynamic_cast<const ExtraCellMusicType*>(apCompare);
    if (!pComp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else
        return pComp->cType != cType ? true : false;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0041D980 XB1.2.1 ? PC1.2 0x0041D7A0 PC1.1 0x0041C250 PC1.0 0x0041C3E0 XB1.0 ?.
ExtraCellClimate::ExtraCellClimate(TESClimate* apClimate) : BSExtraData(EXTRA_CLIMATE)
{
    pClimate = apClimate;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041D740 XB1.2.1 0x82131F60 PC1.2 0x0041D560 PC1.1 0x0041C270 PC1.0 0x0041C400 XB1.0 ?.
bool ExtraCellClimate::Compare(BSExtraData* apCompare)
{
    const ExtraCellClimate* pComp = dynamic_cast<const ExtraCellClimate*>(apCompare);
    if (!pComp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else
        return pComp->pClimate != pClimate ? true : false;
}

// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0041D9A0 XB1.2.1 ? PC1.2 0x0041D7C0 PC1.1 0x0041C2C0 PC1.0 0x0041C450 XB1.0 ?.
ExtraCellWaterType::ExtraCellWaterType() : BSExtraData(EXTRA_WATERTYPE)
{
    pWater = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041D790 XB1.2.1 0x82132010 PC1.2 0x0041D5B0 PC1.1 0x0041C2E0 PC1.0 0x0041C470 XB1.0 ?.
bool ExtraCellWaterType::Compare(BSExtraData* apCompare)
{
    const ExtraCellWaterType* pComp = dynamic_cast<const ExtraCellWaterType*>(apCompare);
    if (!pComp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else
        return pComp->pWater != pWater ? true : false;
}

// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0041D9C0 XB1.2.1 ? PC1.2 0x0041D7E0 PC1.1 0x0041C330 PC1.0 0x0041C4C0 XB1.0 ?.
ExtraProcessMiddleLow::ExtraProcessMiddleLow() : BSExtraData(EXTRA_CELL_MID_LOW_PROCESS)
{
    iRefCount = 0;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0041DC80 XB1.2.1 ? PC1.2 0x0041DAA0 PC1.1 0x0041C6C0 PC1.0 0x0041C850 XB1.0 ?.
ExtraCellCanopyShadowMask::ExtraCellCanopyShadowMask(ExtraCellCanopyShadowMask::CELL_STATE aeState, NiRenderedTexture* apTex) : BSExtraData(EXTRA_CELL_CANOPYSHADOW_MASK)
{
    eState = aeState;
    spMask = apTex;
    Rect.pBits = 0;
}

// FUNCTION PC1.2.1 0x0041DD30 XB1.2.1 0x82132120 PC1.2 0x0041DB50 PC1.1 0x0041C760 PC1.0 0x0041C8F0 XB1.0 ?.
ExtraCellCanopyShadowMask::~ExtraCellCanopyShadowMask()
{
    eState = ExtraCellCanopyShadowMask::CS_NONE;
    SetDeviceThreadMode(3);
    spMask = 0;
    SetDeviceThreadMode(2);
    Rect.pBits = 0;
}

// FUNCTION PC1.2.1 0x0041D9E0 XB1.2.1 ? PC1.2 0x0041D800 PC1.1 0x0041C350 PC1.0 0x0041C4E0 XB1.0 ?.
ExtraSeenData::ExtraSeenData() : BSExtraData(EXTRA_SEENDATA)
{
    pSeenData = 0;
}

// FUNCTION PC1.2.1 0x0041DA00 XB1.2.1 ? PC1.2 0x0041D820 PC1.1 0x0041C370 PC1.0 0x0041C500 XB1.0 ?.
ExtraSeenData::~ExtraSeenData()
{
    if (pSeenData)
        delete this->pSeenData;
}

// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0041DA60 XB1.2.1 ? PC1.2 0x0041D880 PC1.1 0x0041C3C0 PC1.0 0x0041C550 XB1.0 ?.
ExtraNorthRotation::ExtraNorthRotation() : BSExtraData(EXTRA_NORTHROTATION)
{
    fNorthRot = 0.0f;
}

// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0041DA80 XB1.2.1 ? PC1.2 0x0041D8A0 PC1.1 0x0041C3E0 PC1.0 0x0041C570 XB1.0 ?.
ExtraDetachTime::ExtraDetachTime() : BSExtraData(EXTRA_CELLDETACHTIME)
{
    iTime = 0;
}

// FUNCTION PC1.2.1 0x0041DB90 XB1.2.1 ? PC1.2 0x0041D9B0 PC1.1 0x0041C5E0 PC1.0 0x0041C770 XB1.0 ?.
ExtraHavok::~ExtraHavok()
{
    spCellMopp = 0;
    spWorld = 0;
}

// FUNCTION PC1.2.1 ? XB1.2.1 ? PC1.2 F0x00430BE0 PC1.1 0x0041C830 PC1.0 F0x004291C0 XB1.0 ? ExtraWaterHeight::`scalar deleting destructor'.
// FUNCTION PC1.2.1 0x0041DAA0 XB1.2.1 0x82131BF0 PC1.2 0x0041D8C0 PC1.1 0x0041C850 PC1.0 0x0041C9C0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0041DE30 XB1.2.1 0x821320C0 PC1.2 0x0041DC50 PC1.1 0x0041C890 PC1.0 0x0041CA00 XB1.0 ?.

// FUNCTION PC1.2.1 0x0041DE10 XB1.2.1 0x82131DB0 PC1.2 0x0041DC30 PC1.1 0x0041C870 PC1.0 0x0041C9E0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0041DDF0 XB1.2.1 0x82132238 PC1.2 0x0041DC10 PC1.1 0x0041C810 PC1.0 0x0041C9A0 XB1.0 ?.

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0041DAC0 XB1.2.1 0x82131D38 PC1.2 0x0041D8E0 PC1.1 0x0041C520 PC1.0 0x0041C6B0 XB1.0 ?.
ExtraHavok::ExtraHavok(bhkWorld* apWorld) : BSExtraData(EXTRA_HAVOK)
{
    spWorld = apWorld;
    spCellMopp = 0;
}
