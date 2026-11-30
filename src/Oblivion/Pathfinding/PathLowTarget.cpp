// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/PathLowTarget.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include <math.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include <stdio.h>
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TES.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESRoad.h"
#include "TESShared/TESWorldSpace.h"

// FUNCTION PC1.2.1 0x0068B0C0 XB1.2.1 ? PC1.2 0x0068AA90 PC1.1 0x00674780 PC1.0 0x00674AB0 XB1.0 ?.
PathLowTarget::PathLowTarget()
{
    pTargetRef = 0;
    cType = -1;
}

// FUNCTION PC1.2.1 0x0068B1C0 XB1.2.1 0x82441090 PC1.2 0x0068AB90 PC1.1 0x006748C0 PC1.0 0x00674BF0 XB1.0 ?.
PathLowTarget::~PathLowTarget()
{
    if (IsCoord())
        delete (NiPoint3*)pTargetRef;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068B240 XB1.2.1 0x82442D10 PC1.2 0x0068AC10 PC1.1 0x00674900 PC1.0 0x00674C30 XB1.0 ?.
void PathLowTarget::Copy(PathLowTarget* apCopy)
{
    if (!apCopy)
        return;
    SInt32 eType = apCopy->cType;
    if ((SInt32)cType != eType)
    {
        if (IsCoord())
            delete (NiPoint3*)pTargetRef;
        this->pTargetRef = 0;
        cType = (char)eType;
    }
    switch (apCopy->cType)
    {
    case 0:
    {
        TESObjectREFR* pRef = apCopy->cType == 0 ? apCopy->pTargetRef : 0;
        if (cType == 0)
            pTargetRef = pRef;
        break;
    }
    case 1:
        SetCoord(apCopy->GetCoord());
        break;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068B0D0 XB1.2.1 ? PC1.2 0x0068AAA0 PC1.1 0x00674790 PC1.0 0x00674AC0 XB1.0 ?.
PATH_LOW_TARGET_TYPE PathLowTarget::GetTargetType()
{
    return (PATH_LOW_TARGET_TYPE)cType;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068B1D0 XB1.2.1 0x82442DB0 PC1.2 0x0068ABA0 PC1.1 0x006748D0 PC1.0 0x00674C00 XB1.0 ?.
void PathLowTarget::SetTargetType(PATH_LOW_TARGET_TYPE aeType)
{
    if (cType != aeType)
    {
        if (IsCoord())
            delete (NiPoint3*)pTargetRef;
        this->pTargetRef = 0;
        cType = (char)aeType;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068B0E0 XB1.2.1 ? PC1.2 0x0068AAB0 PC1.1 0x006747A0 PC1.0 0x00674AD0 XB1.0 ?.
bool PathLowTarget::IsReference()
{
    return cType ? false : true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068B0F0 XB1.2.1 ? PC1.2 0x0068AAC0 PC1.1 0x006747B0 PC1.0 0x00674AE0 XB1.0 ?.
TESObjectREFR* PathLowTarget::GetReference()
{
    if (cType == 0)
        return (TESObjectREFR*)pTargetRef;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068B100 XB1.2.1 ? PC1.2 0x0068AAD0 PC1.1 0x006747C0 PC1.0 0x00674AF0 XB1.0 ?.
void PathLowTarget::SetReference(TESObjectREFR* apRef)
{
    if (cType == 0)
        pTargetRef = apRef;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068B200 XB1.2.1 0x82442E30 PC1.2 0x0068ABD0 PC1.1 0x006747D0 PC1.0 0x00674B00 XB1.0 ?.
void PathLowTarget::SetCoord(const NiPoint3& aCoord)
{
    if (IsCoord())
    {
        if (!pTargetRef)
            this->pTargetRef = (TESObjectREFR*)new NiPoint3;
        *(NiPoint3*)pTargetRef = aCoord;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068B110 XB1.2.1 0x82442EC0 PC1.2 0x0068AAE0 PC1.1 0x00674810 PC1.0 0x00674B40 XB1.0 ?.
const NiPoint3& PathLowTarget::GetTargetCoord()
{
    switch (cType)
    {
    case 0:
        if (GetReference())
        {
            if (GetReference()->GetTeleport())
                return GetReference()->GetLinkedDoorTeleportPosition();
            return GetReference()->GetLocationOnReference();
        }
        break;
    case 1:
        return GetCoord();
    }
    return NiPoint3::ZERO;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068B180 XB1.2.1 ? PC1.2 0x0068AB50 PC1.1 0x00674880 PC1.0 0x00674BB0 XB1.0 ?.
TESObjectCELL* PathLowTarget::GetTargetCell()
{
    if (IsReference() && GetReference())
        return GetReference()->GetParentCell();
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068B1A0 XB1.2.1 ? PC1.2 0x0068AB70 PC1.1 0x006748A0 PC1.0 0x00674BD0 XB1.0 ?.
TESWorldSpace* PathLowTarget::GetTargetWorld()
{
    if (IsReference() && GetReference())
        return GetReference()->GetWorldSpace();
    return 0;
}
