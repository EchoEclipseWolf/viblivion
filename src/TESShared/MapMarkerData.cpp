// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/MapMarkerData.cpp).
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include <intrin.h>
#include "Oblivion/Pathfinding/AStarNode.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <hkcollide/castutil/hkWorldRayCaster.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/collector/raycollector/hkClosestRayHitCollector.h>
#include <hkdynamics/world/hkWorld.h>
#include <math.h>
#include "Oblivion/AI/CombatController.h"
#include <stdio.h>
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include <xmmintrin.h>

// FUNCTION PC1.2.1 0x0042B3F0 XB1.2.1 ? PC1.2 0x0042B200 PC1.1 0x00429B80 PC1.0 0x00429C70 XB1.0 ?.
MapMarkerData::MapMarkerData()
{
    cFlags = 0;
    sType = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042B380 XB1.2.1 ? PC1.2 0x0042B190 PC1.1 0x00429AF0 PC1.0 0x00429C00 XB1.0 ?.
void MapMarkerData::Save()
{
    TESForm::AddChunk(FNAM_ID, &cFlags, 1);
    TESForm::AddChunk(FULL_ID, LocationName.GetFullName(), LocationName.GetFullNameLength() + 1);
    TESForm::AddChunk(TNAM_ID, &sType, 2);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042B200 XB1.2.1 0x82140F98 PC1.2 0x0042B010 PC1.1 0x00429970 PC1.0 0x00429A80 XB1.0 ?.
bool MapMarkerData::Load(TESFile* apFile)
{
    if (apFile && apFile->GetTESChunk() == 'KRMX' && apFile->NextChunk())
    {
        if (apFile->GetTESChunk() == 'MANF')
        {
            apFile->GetChunkData(&cFlags, 1);
            if (!apFile->NextChunk())
                return false;
        }
        if (apFile->GetTESChunk() == 'LLUF')
        {
            TESFullName::LoadFullNameChunk(&LocationName, apFile);
            if (apFile->NextChunk() && apFile->GetTESChunk() == 'MANT')
            {
                apFile->GetChunkData(sType);
                return true;
            }
        }
    }
    return false;
}

// FUNCTION PC1.2.1 F0x005A6A20 XB1.2.1 ? PC1.2 F0x005A68F0 PC1.1 0x00429B60 PC1.0 F0x0050D630 XB1.0 ?.
MapMarkerData::~MapMarkerData()
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042B2A0 XB1.2.1 ? PC1.2 0x0042B0B0 PC1.1 0x00429A10 PC1.0 0x00429B20 XB1.0 ?.
void MapMarkerData::Copy(MapMarkerData* apCopy)
{
    LocationName.CopyComponent(&apCopy->LocationName);
    cFlags = apCopy->cFlags;
    sType = apCopy->sType;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042B2D0 XB1.2.1 ? PC1.2 0x0042B0E0 PC1.1 - PC1.0 - XB1.0 ?.
bool MapMarkerData::Compare(MapMarkerData* apCompare)
{
    if (LocationName.CompareComponent(&apCompare->LocationName))
        return true;
    if (cFlags != apCompare->cFlags)
        return true;
    bool result = sType != apCompare->sType;
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042B310 XB1.2.1 ? PC1.2 0x0042B120 PC1.1 0x00429A80 PC1.0 0x00429B90 XB1.0 ?.
bool MapMarkerData::GetVisible()
{
    UInt8 value = cFlags & 1;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067ECC0 XB1.2.1 ? PC1.2 0x0067E6A0 PC1.1 0x00668A20 PC1.0 0x00668B70 XB1.0 ?.
bool AStarNode::IsOpen()
{
    return bOpen;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042B320 XB1.2.1 ? PC1.2 0x0042B130 PC1.1 0x00429A90 PC1.0 0x00429BA0 XB1.0 ?.
void MapMarkerData::SetVisible(bool abVal)
{
    if (abVal)
        cFlags |= 1;
    else
        this->cFlags &= ~1;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067ECD0 XB1.2.1 ? PC1.2 0x0067E6B0 PC1.1 0x00668A30 PC1.0 0x00668B80 XB1.0 ?.
void AStarNode::SetOpen(bool abVal)
{
    if (abVal)
        cAstarFlags |= 0x01;
    else
        cAstarFlags &= ~0x01;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042B340 XB1.2.1 ? PC1.2 0x0042B150 PC1.1 0x00429AB0 PC1.0 0x00429BC0 XB1.0 ?.
bool MapMarkerData::GetTravelLoc()
{
    UInt8 value = (cFlags >> 1) & 1;
    return value;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042B350 XB1.2.1 ? PC1.2 0x0042B160 PC1.1 0x00429AC0 PC1.0 0x00429BD0 XB1.0 ?.
void MapMarkerData::SetTravelLoc(bool abVal)
{
    if (abVal)
        cFlags |= 2;
    else
        this->cFlags &= ~2;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067ECA0 XB1.2.1 ? PC1.2 0x0067E680 PC1.1 0x00668A00 PC1.0 0x00668B50 XB1.0 ?.
void AStarNode::SetClosed(bool abVal)
{
    if (abVal)
        cAstarFlags |= 0x02;
    else
        cAstarFlags &= ~0x02;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042B370 XB1.2.1 ? PC1.2 0x0042B180 PC1.1 0x00429AE0 PC1.0 0x00429BF0 XB1.0 ?.
MARKER_TYPE MapMarkerData::GetMarkerType()
{
    return (MARKER_TYPE)sType;
}
