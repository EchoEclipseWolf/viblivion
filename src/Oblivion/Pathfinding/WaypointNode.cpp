// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/WaypointNode.cpp).
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkConvert.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include <hkcollide/castutil/hkWorldRayCaster.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkdynamics/world/hkWorld.h>
#include <math.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Pathfinding/PathAvoider.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/WaypointNode.h"
#include <stdio.h>
#include "TESShared/Animation.h"
#include "TESShared/GridCell.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Package.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWorldSpace.h"
#include "Types.h"
#include <xmmintrin.h>

// Three float vector built from its components.
// Type location src: inferred.
struct PathVec : public NiPoint3
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    PathVec(float afX, float afY, float afZ)
    {
        x = afX;
        y = afY;
        z = afZ;
    }
};

// FUNCTION PC1.2.1 0x0068CB30 XB1.2.1 ? PC1.2 0x0068C510 PC1.1 0x00675F60 PC1.0 0x006762A0 XB1.0 ?.
WaypointNode::WaypointNode()
{
    cFlags = 0;
    pNextNode = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068CA00 XB1.2.1 ? PC1.2 F0x0068C3D0 PC1.1 0x00675F70 PC1.0 F0x00429D20 XB1.0 ?.
void WaypointNode::SetCoord(const NiPoint3& aCoord)
{
    Coord = aCoord;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068CA30 XB1.2.1 ? PC1.2 0x0068C410 PC1.1 0x00675F90 PC1.0 0x006762B0 XB1.0 ?.
void WaypointNode::SetPathPoint(bool abVal)
{
    if (abVal)
        cFlags |= WaypointNode::WPF_PATHPOINT;
    else
        cFlags &= ~WaypointNode::WPF_PATHPOINT;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const NiPoint3& WaypointNode::GetCoord()
{
    return Coord;
}

// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
WaypointNode::~WaypointNode()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00780D10 XB1.2.1 ? PC1.2 F0x00810390 PC1.1 F0x00669FC0 PC1.0 F0x0049EA40 XB1.0 ?.
WaypointNode* WaypointNode::GetNext()
{
    return pNextNode;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006A2FD0 XB1.2.1 ? PC1.2 F0x0068C3F0 PC1.1 F0x0068B360 PC1.0 F0x0066AD30 XB1.0 ?.
void WaypointNode::SetNext(WaypointNode* apNext)
{
    pNextNode = apNext;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068CA50 XB1.2.1 ? PC1.2 0x0068C430 PC1.1 0x00675FB0 PC1.0 0x006762D0 XB1.0 ?.
bool WaypointNode::IsPreferred()
{
    return ((SInt8)cFlags & WaypointNode::WPF_PREFERRED) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068CA60 XB1.2.1 ? PC1.2 0x0068C440 PC1.1 0x00675FC0 PC1.0 0x006762E0 XB1.0 ?.
void WaypointNode::SetPreferred(bool abVal)
{
    if (abVal)
        cFlags |= WaypointNode::WPF_PREFERRED;
    else
        cFlags &= ~WaypointNode::WPF_PREFERRED;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068CA80 XB1.2.1 ? PC1.2 0x0068C460 PC1.1 0x00675FE0 PC1.0 0x00676300 XB1.0 ?.
bool WaypointNode::IsWadePoint()
{
    return ((SInt8)cFlags & WaypointNode::WPF_WADEPOINT) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068CA90 XB1.2.1 ? PC1.2 0x0068C470 PC1.1 0x00675FF0 PC1.0 0x00676310 XB1.0 ?.
void WaypointNode::SetWadePoint(bool abVal)
{
    if (abVal)
        cFlags |= WaypointNode::WPF_WADEPOINT;
    else
        cFlags &= ~WaypointNode::WPF_WADEPOINT;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068CAB0 XB1.2.1 ? PC1.2 0x0068C490 PC1.1 0x00676010 PC1.0 0x00676330 XB1.0 ?.
bool WaypointNode::IsSwimPoint()
{
    return ((SInt8)cFlags & WaypointNode::WPF_SWIMPOINT) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068CAC0 XB1.2.1 ? PC1.2 0x0068C4A0 PC1.1 0x00676020 PC1.0 0x00676340 XB1.0 ?.
void WaypointNode::SetSwimPoint(bool abVal)
{
    if (abVal)
        cFlags |= WaypointNode::WPF_SWIMPOINT;
    else
        cFlags &= ~WaypointNode::WPF_SWIMPOINT;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068CAE0 XB1.2.1 ? PC1.2 0x0068C4C0 PC1.1 0x00676040 PC1.0 0x00676360 XB1.0 ?.
bool WaypointNode::IsDangerousPoint()
{
    return ((SInt8)cFlags & WaypointNode::WPF_DANGEROUS) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068CAF0 XB1.2.1 ? PC1.2 0x0068C4D0 PC1.1 0x00676050 PC1.0 0x00676370 XB1.0 ?.
void WaypointNode::SetDangerousPoint(bool abVal)
{
    if (abVal)
        cFlags |= WaypointNode::WPF_DANGEROUS;
    else
        cFlags &= ~WaypointNode::WPF_DANGEROUS;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068CB10 XB1.2.1 ? PC1.2 0x0068C4F0 PC1.1 0x00676070 PC1.0 0x00676390 XB1.0 ?.
void WaypointNode::SetDataSet(bool abVal)
{
    if (abVal)
        cFlags |= WaypointNode::WPF_DATASET;
    else
        cFlags &= ~WaypointNode::WPF_DATASET;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068CB40 XB1.2.1 0x82444428 PC1.2 0x0068C520 PC1.1 0x00676090 PC1.0 0x006763B0 XB1.0 ?.
void WaypointNode::CalculateAndSetData(Actor* apActor)
{
    if (((SInt8)cFlags & WaypointNode::WPF_DATASET) ? true : false)
        return;
    cFlags &= ~WaypointNode::WPF_PATHPOINT;
    TESObjectCELL* pcell = tes->GetInterior();
    if (!pcell)
    {
        if (!tes->GetWorldSpace())
        {
            cFlags |= WaypointNode::WPF_DATASET;
            return;
        }
        pcell = pDataHandler->GetCellFromWorldCoord(Coord.x, Coord.y, tes->GetWorldSpace(), 0);
        if (!pcell)
        {
            cFlags |= WaypointNode::WPF_DATASET;
            return;
        }
    }
    if (Coord.z < pcell->GetWaterHeight())
    {
        cFlags |= WaypointNode::WPF_WADEPOINT;
        TESWaterForm* pwater = pcell->GetWaterType();
        if (pwater && pwater->GetDangerous() && apActor->GetActorValue(ActorValue::RESIST_WATER_DAMAGE) <= 0)
            cFlags |= WaypointNode::WPF_DANGEROUS;
        else
            cFlags &= ~WaypointNode::WPF_DANGEROUS;
        if (apActor->IsPointDeepUnderwater(Coord, pcell, 0.875f))
            cFlags |= WaypointNode::WPF_SWIMPOINT;
        else
            cFlags &= ~WaypointNode::WPF_SWIMPOINT;
    }
    else
        cFlags &= ~0x1C;
    cFlags |= WaypointNode::WPF_DATASET;
}
