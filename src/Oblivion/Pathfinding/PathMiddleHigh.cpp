// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/PathMiddleHigh.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Pathfinding/AStarGrid.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/WaypointNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include <stdio.h>
#include "TESShared/GridCell.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESPathGrid.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <hkcollide/castutil/hkWorldRayCaster.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/collector/raycollector/hkClosestRayHitCollector.h>
#include <hkdynamics/world/hkWorld.h>
#include <math.h>
#include "Oblivion/AI/CombatController.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESWorldSpace.h"
#include <xmmintrin.h>
#include "TESShared/GlobalFunc.h"

// FUNCTION PC1.2.1 0x0068B2C0 XB1.2.1 ? PC1.2 0x0068AC90 PC1.1 0x00674980 PC1.0 0x00674CB0 XB1.0 ?.
PathMiddleHigh::PathMiddleHigh()
{
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068B420 XB1.2.1 0x82442FF0 PC1.2 0x0068ADF0 PC1.1 0x00675300 PC1.0 0x00675630 XB1.0 ?.
// FUNCTION PC1.2.1 0x0068B390 XB1.2.1 0x824430C0 PC1.2 0x0068AD60 PC1.1 0x00674A40 PC1.0 0x00674D70 XB1.0 ?.
void PathMiddleHigh::Copy(PathLow* apCopy)
{
    PathMiddleHigh* pcopypath = dynamic_cast<PathMiddleHigh*>(apCopy);
    if (pcopypath)
        HighPathPoints.CopyList(&pcopypath->HighPathPoints);
    PathLow::Copy(apCopy);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068B3E0 XB1.2.1 0x82443168 PC1.2 0x0068ADB0 PC1.1 0x00674A80 PC1.0 0x00674DB0 XB1.0 ?.
void PathMiddleHigh::ClearHighPath()
{
    HighPathPoints.ClearList();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068B440 XB1.2.1 0x82443178 PC1.2 0x0068AE10 PC1.1 0x00674A90 PC1.0 0x00674DC0 XB1.0 ?.
void PathMiddleHigh::BuildPathToPoint(Actor* apActor, const NiPoint3& aDestPoint, bool abForcePath)
{
    HighPathPoints.ClearList();
    if (apActor->GetParentCell())
    {
        AStarGrid astargrid;
        astargrid.SetTempPath(1);
        astargrid.BuildFullPath(apActor->GetLocationOnReference(), aDestPoint, apActor, 0);
        astargrid.BuildWaypointList(&HighPathPoints, apActor);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068BD40 XB1.2.1 0x82443490 PC1.2 0x0068B710 PC1.1 0x00675320 PC1.0 0x00675650 XB1.0 ?.
void PathMiddleHigh::ExtendPathToNewTarget(Actor* apActor, const NiPoint3& aDestPoint)
{
    if (apActor)
    {
        if (GetCurrentLowTargetCoord() != aDestPoint || IsHighPathTargetListEmpty())
        {
            PathLow::ExtendPathToNewTarget(apActor, aDestPoint);
            if (!pPathBuilder->ActorHasPathQueued(apActor))
                BuildPathToPoint(apActor, aDestPoint, false);
        }
    }
}

// Middle high paths reuse the high path waypoint.
typedef WaypointNode PathMiddleHighWaypoint;

// FUNCTION PC1.2.1 0x0068B320 XB1.2.1 0x82443050 PC1.2 0x0068ACF0 PC1.1 0x006749D0 PC1.0 0x00674D00 XB1.0 ?.
PathMiddleHigh::~PathMiddleHigh()
{
    HighPathPoints.ClearList();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068B640 XB1.2.1 0x82443590 PC1.2 0x0068B010 PC1.1 0x00674C80 PC1.0 0x00674FB0 XB1.0 ?.
float PathMiddleHigh::MoveActorTimeDelta(Actor* apActor, float afTimeDelta)
{
    char ptempstring[MAX_PATH];
    if (!apActor || afTimeDelta <= 0.0f || !apActor->CanMove() || (apActor->GetHorse() && !apActor->GetHorse()->CanMove()))
        return 0.0f;
    if (!apActor->GetParentCell())
        return PathLow::MoveActorTimeDelta(apActor, afTimeDelta);
    TESObjectCELL* pnewcell = 0;
    bool bexteriormove = false;
    if (!tes->GetInterior() && apActor->GetWorldSpace() == tes->GetWorldSpace())
        bexteriormove = true;
    float fmoveddistance = 0.0f;
    bool bonpath = false;
    float factorspeed = apActor->GetCurrentSpeed();
    float ftimeleft = afTimeDelta;
    NiPoint3 currloc = apActor->GetLocationOnReference();
    WaypointNode* pnextnode = (WaypointNode*)HighPathPoints.GetFirstNode();
    do
    {
        if (!pnextnode)
            break;
        bonpath = pnextnode->IsPathPoint();
        NiPoint3 nextcoord = pnextnode->GetCoord();
        if (bexteriormove)
        {
            NiPoint3 edge;
            if (tes->LineIntersectsLoadedCells(currloc, nextcoord, edge, 32.0f))
            {
                pnewcell = pDataHandler->GetCellFromWorldCoord(edge.x, edge.y, tes->GetWorldSpace(), 0);
                nextcoord = edge;
            }
        }
        NiPoint3 ptdelta( currloc.x - nextcoord.x, currloc.y - nextcoord.y, currloc.z - nextcoord.z );
        float fdist = ptdelta.Length();
        float ftime = fdist / factorspeed;
        if (ftimeleft >= ftime)
        {
            fmoveddistance += fdist;
            currloc = nextcoord;
            if (pnewcell)
            {
                if (Main::pDebugTextReference == apActor)
                {
                    sprintf(ptempstring, "Actor '%s' placed at edge of world.", apActor->GetFormEditorID());
                    Interface::PrintLine(ptempstring);
                }
                ftimeleft = 0.0f;
                const NiPoint3* point = &pnextnode->GetCoord();
                NiPoint3 movedir( point->x - currloc.x, point->y - currloc.y, point->z - currloc.z );
                apActor->SetHeading(PathHigh::GetZAngleFromVector(movedir));
                break;
            }
            HighPathPoints.RemoveNode(pnextnode);
            pnextnode = (WaypointNode*)HighPathPoints.GetFirstNode();
            ftimeleft = ftimeleft - ftime;
            if (!pnextnode)
            {
                if (Main::pDebugTextReference == apActor)
                {
                    sprintf(ptempstring, "Actor '%s' completed high path.", apActor->GetFormEditorID());
                    Interface::PrintLine(ptempstring);
                }
                AdvanceRoadPath(apActor);
                pnextnode = (WaypointNode*)HighPathPoints.GetFirstNode();
                if (!pnextnode && IsCurrentLowTargetFinalTarget())
                {
                    float frad = GetDestRadius();
                    if (frad > 0.0f)
                    {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                        // 1.2 change: the destination radius was not pulled in by 0.1.
                        frad = frad - 0.1f;
#endif
                        frad = (frad > fdist) ? fdist : frad;
                        ptdelta.Unitize();
                        ptdelta *= frad;
                        currloc.x = ptdelta.x + currloc.x;
                        currloc.y = ptdelta.y + currloc.y;
                        currloc.z = ptdelta.z + currloc.z;
                    }
                }
            }
        }
        else
        {
            if (Main::pDebugTextReference == apActor)
            {
                sprintf(ptempstring, "Actor '%s' placed along segment.", apActor->GetFormEditorID());
                Interface::PrintLine(ptempstring);
            }
            ftime = ftimeleft;
            ftimeleft = 0.0f;
            const NiPoint3* point = &pnextnode->GetCoord();
            NiPoint3 movedir( point->x - currloc.x, point->y - currloc.y, point->z - currloc.z );
            movedir.Unitize();
            NiPoint3 velocity( movedir.x * factorspeed, movedir.y * factorspeed, movedir.z * factorspeed );
            NiPoint3 step( velocity.x * ftime, velocity.y * ftime, velocity.z * ftime );
            movedir = step;
            NiPoint3 newloadedloc( step.x + currloc.x, step.y + currloc.y, step.z + currloc.z );
            currloc = newloadedloc;
            fmoveddistance = sqrt(movedir.x * movedir.x + movedir.y * movedir.y + movedir.z * movedir.z) + fmoveddistance;
            apActor->SetHeading(PathHigh::GetZAngleFromVector(movedir));
            break;
        }
    }
    while (ftimeleft != 0.0f);
    if (Main::pDebugTextReference == apActor)
    {
        sprintf(ptempstring, "Actor '%s' with speed %.2f pathed in MiddleHigh %.2f units in delta %.2f. (%s)", apActor->GetFormEditorID(),
                factorspeed, fmoveddistance, afTimeDelta, HighPathPoints.GetFirstNode() ? "INCOMPLETE" : "COMPLETE");
        Interface::PrintLine(ptempstring);
    }
    apActor->SetLocationOnReference(currloc);
    Actor* phorse = apActor->GetHorse();
    if (phorse)
        phorse->SetLocationOnReference(currloc);
    if (!bonpath || apActor->GetWorldSpace() != tes->GetWorldSpace())
    {
        apActor->SetAngleOnReferenceX(3.402823466e+38f);
        if (phorse)
            phorse->SetAngleOnReferenceX(3.402823466e+38f);
    }
    if (!pnextnode)
        apActor->SetMovementComplete(1);
    TESObjectCELL* cell = pnewcell;
    if (cell != apActor->GetParentCell())
    {
        if (phorse)
            TESObjectREFR::MoveRefToNewSpace(phorse, cell, phorse->GetWorldSpace());
        TESObjectREFR::MoveRefToNewSpace(apActor, cell, apActor->GetWorldSpace());
    }
    return ftimeleft;
}

class GameSettingCollection;
// GLOBAL PC1.2.1 0x00B3A420 XB1.2.1 ? PC1.2 0x00B3A420 PC1.1 0x00AFA218 PC1.0 0x00AE0FF0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPathWaterExitPenalty;
// GLOBAL PC1.2.1 0x00B3A428 XB1.2.1 ? PC1.2 0x00B3A428 PC1.1 0x00AFA27C PC1.0 0x00AE0F90 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPathSpaceExitPenalty;

extern SettingT<GameSettingCollection> fRoadPointReachDistance;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068B4F0 XB1.2.1 0x82443248 PC1.2 0x0068AEC0 PC1.1 0x00674B30 PC1.0 0x00674E60 XB1.0 ?.
bool PathMiddleHigh::AdvanceRoadPath(Actor* apActor)
{
    bool bretval = false;
    if (apActor && IsCurrentLowTargetRoadPoint())
    {
        float fRange = fRoadPointReachDistance.uValue.f;
        if (!tes->IsCoordInLoadedArea(GetCurrentLowTargetCoord()) && tes->IsCoordInLoadedArea(apActor->GetLocationOnReference()))
            fRange = 0.0f;
        if (LengthCheck(&apActor->GetLocationOnReference(), GetCurrentLowTargetCoord(), fRange) < 0)
        {
            bretval = true;
            NiPoint3 nextcoord;
            nextcoord.x = 3.402823466e+38f;
            nextcoord.y = 0.0f;
            nextcoord.z = 0.0f;
            WaypointNode* pfirstnode = (WaypointNode*)HighPathPoints.GetFirstNode();
            if (pfirstnode)
                nextcoord = pfirstnode->GetCoord();
            MoveActorToNextLowPathStep(apActor);
            bool bcleaned = false;
            if (nextcoord.x != 3.402823466e+38F)
                bcleaned = HighPathPoints.RemoveBeforeNode(nextcoord, 5);
            if (!bcleaned)
            {
                WaypointNode* pnext = (WaypointNode*)HighPathPoints.GetFirstNode();
                if (pnext && pnext->GetCoord() == apActor->GetLocationOnReference())
                    HighPathPoints.RemoveNode(pnext, 0);
            }
        }
    }
    return bretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068B3F0 XB1.2.1 ? PC1.2 0x0068ADC0 PC1.1 0x006752D0 PC1.0 0x00675600 XB1.0 ?.
const NiPoint3& PathMiddleHigh::GetCurrentHighTargetCoord()
{
    WaypointList* pList = &HighPathPoints;
    if (pList->GetFirstNode())
        return ((WaypointNode*)pList->GetFirstNode())->GetCoord();
    return NiPoint3::ZERO;
}
