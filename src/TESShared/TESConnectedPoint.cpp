// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESConnectedPoint.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include <malloc.h>
#include <stdlib.h>
#include "TESShared/TESChildCell.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESRoad.h"
#include "TESShared/TESWorldSpace.h"
#include <time.h>

// FUNCTION PC1.2.1 0x004BEF70 XB1.2.1 ? PC1.2 0x004BEEB0 PC1.1 0x004B5C30 PC1.0 0x004B5D50 XB1.0 ?.
TESConnectedPoint::TESConnectedPoint()
{
    PointCoord = NiPoint3::ZERO;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BEF40 XB1.2.1 ? PC1.2 0x004E7C30 PC1.1 0x004B5C10 PC1.0 0x004DDE10 XB1.0 ?.
const NiPoint3& TESConnectedPoint::GetCoord()
{
    return PointCoord;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E7DE0 XB1.2.1 ? PC1.2 0x006D06E0 PC1.1 0x004B5C20 PC1.0 0x004DDE20 XB1.0 ?.
BSSimpleList<TESConnectedPoint*>* TESConnectedPoint::GetConnections()
{
    return &ConnectList;
}

// FUNCTION PC1.2.1 0x004BEFA0 XB1.2.1 ? PC1.2 0x004BEEE0 PC1.1 0x004B5C70 PC1.0 0x004B5D90 XB1.0 ?.
TESConnectedPoint::~TESConnectedPoint()
{
    ConnectList.RemoveAll();
}

// Links both points to each other.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BEFE0 XB1.2.1 0x821F3320 PC1.2 0x004BEF20 PC1.1 0x004B5C90 PC1.0 0x004B5DB0 XB1.0 ?.
void TESConnectedPoint::AddConnection(TESConnectedPoint* apPoint)
{
    if (!apPoint || apPoint == this)
        return;
    if (ConnectList.IsInList(apPoint))
        return;
    this->ConnectList.AddHead(apPoint);
    apPoint->AddConnection(this);
}

