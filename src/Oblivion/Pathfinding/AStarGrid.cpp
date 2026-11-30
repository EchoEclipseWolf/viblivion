// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/AStarGrid.cpp).
#include "BSShared/BSAssert.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/Pathfinding/AStarGrid.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/WaypointNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "TESShared/TES.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESWorldSpace.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <hkcollide/castutil/hkWorldRayCaster.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/collector/raycollector/hkClosestRayHitCollector.h>
#include <hkdynamics/world/hkWorld.h>
#include <math.h>
#include <stdio.h>
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include <xmmintrin.h>
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Pathfinding/PathAvoider.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "TESShared/Animation.h"
#include "TESShared/GridCell.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Package.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESWaterForm.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "TESShared/GlobalFunc.h"

// GLOBAL PC1.2.1 0x00A32048 XB1.2.1 0x82082DBC PC1.2 0x00A32070 PC1.1 0x00A0BE80 PC1.0 0x009FB12C XB1.0 ?. Name src: inferred
extern const float g_fFloatMax = 3.402823466e+38f;

class GameSettingCollection;
// GLOBAL PC1.2.1 0x00B3A420 XB1.2.1 ? PC1.2 0x00B3A420 PC1.1 0x00AFA218 PC1.0 0x00AE0FF0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPathWaterExitPenalty;
// GLOBAL PC1.2.1 0x00B3A428 XB1.2.1 ? PC1.2 0x00B3A428 PC1.1 0x00AFA27C PC1.0 0x00AE0F90 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPathSpaceExitPenalty;

// GLOBAL PC1.2.1 0x00B15450 XB1.2.1 0x82A750EC PC1.2 0x00B15450 PC1.1 0x00AD5B80 PC1.0 0x00AC0590 XB1.0 ?. Name src: OR PDB
NiPoint3 AStarGrid::InitPoint = NiPoint3(FLT_MAX, FLT_MAX, FLT_MAX);

// FUNCTION PC1.2.1 0x0067D760 XB1.2.1 ? PC1.2 0x0067D140 PC1.1 0x00667EA0 PC1.0 0x00667FC0 XB1.0 ?.
AStarGrid::AStarGrid()
{
    InitializeData();
    bTempPath = 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067D7B0 XB1.2.1 ? PC1.2 0x0067D190 PC1.1 0x006674E0 PC1.0 0x006675F0 XB1.0 ?.
void AStarGrid::ClearNodes()
{
    TESObjectCELL* pInterior = tes->GetInterior();
    if (pInterior)
    {
        TESPathGrid* pGrid = pInterior->GetPathGrid();
        if (pGrid)
            pGrid->ClearAStarNodeData();
        return;
    }
    UInt32 n = uGridsToLoad.uValue.u;
    UInt32 i = 0;
    while (i >= 0 && i < n)
    {
        UInt32 j = 0;
        while (j >= 0 && j < n)
        {
            TESObjectCELL* pCell = tes->GetGridCell(i, j)->pCell;
            if (pCell)
            {
                TESPathGrid* pGrid = pCell->GetPathGrid();
                if (pGrid)
                    pGrid->ClearAStarNodeData();
            }
            n = uGridsToLoad.uValue.u;
            j++;
        }
        i++;
    }
}

// Sets the start and end points and runs the road search between them unless they are the same point; true when
// there is nothing to search or the search found a path.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067EB60 XB1.2.1 0x82432C18 PC1.2 0x0067E540 PC1.1 0x006688E0 PC1.0 0x00668A00 XB1.0 ?.
bool AStarGrid::BuildFullPath(const NiPoint3& aStartCoord, const NiPoint3& aDestCoord, Actor* apActor, bool abForcePath)
{
    InitializeData();
    ClearNodes();
    StartCoord = aStartCoord;
    DestCoord = aDestCoord;
    bool bResult = true;
    if (this->StartCoord != this->DestCoord)
    {
        if (SetStartAndDestNodes(apActor, abForcePath))
            bResult = BuildNodePath(apActor);
    }
    return bResult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067E160 XB1.2.1 0x82432DC8 PC1.2 0x0067DB40 PC1.1 0x00667EF0 PC1.0 0x00668010 XB1.0 ?.
bool AStarGrid::SetStartAndDestNodes(Actor* apActor, bool abForcePath)
{
    if (StartCoord != AStarGrid::InitPoint && DestCoord != AStarGrid::InitPoint)
    {
        if (apActor)
        {
            if (!(!apActor->GetInterior() && !tes->IsCoordInLoadedArea(this->StartCoord) && !tes->IsCoordInLoadedArea(this->DestCoord)))
            {
                pStartNode = (TESPathGridPoint*)AStarGrid::GetLowestCostLoadedPoint(StartCoord, apActor, !IsTempPath(), 0);
                pDestNode = (TESPathGridPoint*)AStarGrid::GetLowestCostLoadedPoint(DestCoord, apActor, !IsTempPath(), 0);
                pActor = apActor;
                if (!(!this->pStartNode || !this->pDestNode || this->pStartNode == this->pDestNode))
                {
                    float fstartdist = (StartCoord - ((TESConnectedPoint*)this->pStartNode)->GetCoord()).SqrLength();
                    float fdestdist = (DestCoord - ((TESConnectedPoint*)this->pDestNode)->GetCoord()).SqrLength();
                    float fstraightdist = (StartCoord - DestCoord).SqrLength();
                    if ((abForcePath && fstartdist < 4194304.0f && fdestdist < 4194304.0f) || (fstartdist < 250000.0f && fdestdist < 250000.0f)
                        || fstartdist + fdestdist < fstraightdist)
                        return true;
                    if (!(((AStarNode*)this->pStartNode)->IsWadeNode() == ((AStarNode*)this->pDestNode)->IsWadeNode()))
                        return true;
                    if (fstraightdist < 1000000.0f)
                    {
                        float fhalfheight = apActor->GetHeight() * 0.5f;
                        NiPoint3 start = StartCoord;
                        start.z += fhalfheight;
                        NiPoint3 dest = DestCoord;
                        dest.z += fhalfheight;
                        if (!PathHigh::CheckPointVisible(start, dest))
                            return true;
                    }
                }
            }
            this->pStartNode = 0;
            this->pDestNode = 0;
            this->pActor = 0;
            return false;
        }
    }
    return false;
}

// Path grid point closest to a position.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067D820 XB1.2.1 0x824330F8 PC1.2 0x0067D200 PC1.1 0x00667550 PC1.0 0x00667660 XB1.0 ?.
TESPathGridPoint* AStarGrid::GetLowestCostLoadedPoint(const NiPoint3& aCoord, Actor* apActor, bool abOnlyReachable, BSSimpleList<TESPathGridPoint*>* apExcludePoints)
{
    TESPathGridPoint* pretpoint = 0;
    if (apActor)
    {
        if (!apActor->GetInterior() && apActor->GetWorldSpace() != tes->GetWorldSpace())
            return 0;
        if (apActor->GetInterior())
        {
            if (apActor->GetParentCell())
            {
                TESPathGrid* pgrid = apActor->GetParentCell()->GetPathGrid();
                if (pgrid)
                {
                    TESPathGridPoint temptestpoint;
                    temptestpoint.SetCoord(aCoord);
                    if (aCoord.z < apActor->GetParentCell()->GetWaterHeight())
                        temptestpoint.SetWadeNode(true);
                    if (apActor->GetParentCell()->GetSubSpaceForPoint((NiPoint3&)aCoord))
                        temptestpoint.SetSpaceNode(true);
                    bool breachable = false;
                    pretpoint = pgrid->GetLowestCostPoint(&temptestpoint, apActor, abOnlyReachable, apExcludePoints, &breachable);
                }
            }
        }
        else if (tes->GetWorldSpace())
        {
            if (tes->IsCoordInLoadedArea((NiPoint3&)aCoord))
            {
                TESWorldSpace* pworld = tes->GetWorldSpace();
                TESObjectCELL* pcell = pworld->GetCellFromWorldCoord(aCoord);
                TESPathGridPoint temptestpoint;
                temptestpoint.SetCoord(aCoord);
                if (pcell)
                {
                    if (aCoord.z < pcell->GetWaterHeight())
                        temptestpoint.SetWadeNode(true);
                    if (pworld->GetSubSpaceForPoint((NiPoint3&)aCoord))
                        temptestpoint.SetSpaceNode(true);
                }
                TESObjectCELL* pcells[4] = { 0 };
                pcells[0] = pcell;
                SInt32 icellx = FastFloatToInt(aCoord.x) >> 12;
                SInt32 icelly = FastFloatToInt(aCoord.y) >> 12;
                NiPoint2 cellmin((float)(icellx << 12), (float)(icelly << 12));
                NiPoint2 cellmax(cellmin.x + 4096.0f, cellmin.y + 4096.0f);
                SInt32 ixshift = 0;
                SInt32 iyshift = 0;
                if (!(cellmin.x < aCoord.x - 512.0f))
                    ixshift = -1;
                else if (cellmax.x <= aCoord.x + 512.0f)
                    ixshift = 1;
                if (!(cellmin.y < aCoord.y - 512.0f))
                    iyshift = -1;
                else if (cellmax.y <= aCoord.y + 512.0f)
                    iyshift = 1;
                SInt32 iindex = 1;
                if (ixshift)
                {
                    pcells[1] = pworld->GetCellFromCellCoord(icellx + ixshift, icelly);
                    iindex = 2;
                }
                if (iyshift)
                    pcells[iindex++] = pworld->GetCellFromCellCoord(icellx, icelly + iyshift);
                if (ixshift && iyshift)
                    pcells[iindex] = pworld->GetCellFromCellCoord(icellx + ixshift, icelly + iyshift);
                float fbest = 3.402823466e+38F;
                TESPathGridPoint* ppoint = 0;
                bool breachable;
                for (SInt32 i = 0; i < 4; i++)
                {
                    TESObjectCELL* ppointcell = pcells[i];
                    if (!ppointcell)
                        continue;
                    breachable = false;
                    TESPathGrid* pgrid = ppointcell->GetPathGrid();
                    if (pgrid)
                        ppoint = pgrid->GetLowestCostPoint(&temptestpoint, apActor, abOnlyReachable, apExcludePoints, &breachable);
                    if (!ppoint)
                        continue;
                    bool bpref = ppoint->IsPreferredPoint();
                    ppoint->SetPreferredPoint(false);
                    float fcost = AStarNode::CalcCost(&temptestpoint, ppoint, apActor);
                    ppoint->SetPreferredPoint(bpref);
                    if (!breachable)
                        fcost = fcost * 100.0f;
                    if (fbest > fcost)
                    {
                        fbest = fcost;
                        pretpoint = ppoint;
                    }
                }
            }
            else
            {
            float fbest = 3.402823466e+38F;
            for (UInt32 ix = 0; ix < uGridsToLoad.UInt(); ix++)
            {
                for (UInt32 iy = 0; iy < uGridsToLoad.UInt(); iy++)
                {
                    TESObjectCELL* pcell = tes->GetGridCell(ix, iy)->pCell;
                    if (pretpoint && (!pcell || !(pcell->GetDistanceFromPoint(aCoord) < fbest)))
                        continue;
                    if (!pcell)
                        continue;
                    TESPathGrid* pgrid = pcell->GetPathGrid();
                    if (!pgrid)
                        continue;
                    TESPathGridPoint* temptestpoint = pgrid->GetClosestInterGridConnection(aCoord);
                    if (!temptestpoint)
                        continue;
                    const NiPoint3* coord = &temptestpoint->GetCoord();
                    NiPoint3 delta;
                    delta.x = coord->x - aCoord.x;
                    delta.y = coord->y - aCoord.y;
                    delta.z = coord->z - aCoord.z;
                    float fcost = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
                    if (fbest > fcost)
                    {
                        fbest = fcost;
                        pretpoint = temptestpoint;
                    }
                }
            }
            }
        }
    }
    return (TESPathGridPoint*)(TESConnectedPoint*)pretpoint;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067DD70 XB1.2.1 0x82433658 PC1.2 0x0067D750 PC1.1 0x00667A30 PC1.0 0x00667B40 XB1.0 ?.
TESPathGridPoint* AStarGrid::GetRandomLoadedPoint(const NiPoint3& aNearPoint, Actor* apActor)
{
    TESPathGridPoint* pretpoint = 0;
    TESPathGrid* pgrid;
    if (apActor)
    {
        if (apActor->GetInterior())
        {
            pgrid = apActor->GetParentCell()->GetPathGrid();
            if (pgrid)
                return pgrid->GetRandomPoint();
        }
        else if (tes->IsCoordInLoadedArea(aNearPoint))
        {
            int ix = FastFloatToInt(aNearPoint.x);
            int iy = FastFloatToInt(aNearPoint.y);
            int icellx = ix >> 12;
            int icelly = iy >> 12;
            TESObjectCELL* pcell = tes->GetGridCellCell(icellx, icelly);
            if (pcell && (pgrid = pcell->GetPathGrid()) != 0 && (pretpoint = pgrid->GetRandomPoint()) != 0)
                return pretpoint;
            for (int idx = -1; idx < 2; idx++)
            {
                for (int idy = -1; idy < 2; idy++)
                {
                    if (idx || idy)
                    {
                        pcell = tes->GetGridCellCell(icellx + idx, icelly + idy);
                        if (pcell && (pgrid = pcell->GetPathGrid()) != 0)
                            pretpoint = pgrid->GetRandomPoint();
                    }
                    if (pretpoint)
                        return pretpoint;
                }
            }
            return pretpoint;
        }
    }
    return pretpoint;
}

// A* search between two connected points; marks the waypoints of the found path.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067E610 XB1.2.1 0x82433B90 PC1.2 0x0067DFF0 PC1.1 0x00668410 PC1.0 0x00668530 XB1.0 ?.
bool AStarGrid::BuildRoadPath(TESConnectedPoint* apStartNode, TESConnectedPoint* apDestNode, WaypointList* apOutList)
{
    bool bsuccess = false;
    if (apStartNode && apDestNode && apOutList)
    {
        AStarNodeList pointlist;
        AStarNode* pbestnode = 0;
        ((AStarNode*)apStartNode)->SetGoal(0.0f);
        ((AStarNode*)apStartNode)->SetHeuristic(AStarNode::CalcHeuristicRoad(apStartNode, apDestNode));
        ((AStarNode*)apStartNode)->SetFitness();
        ((AStarNode*)apStartNode)->SetParentNode(0);
        ((AStarNode*)apStartNode)->SetOpen(true);
        pointlist.AddHead((AStarNode*)apStartNode);
        AStarNode* pcurrentnode = pointlist.PopBestFitness();
        while (pcurrentnode && !bsuccess)
        {
            if (pcurrentnode == (AStarNode*)apDestNode)
            {
                bsuccess = true;
                pbestnode = (AStarNode*)apDestNode;
            }
            BSSimpleList<TESConnectedPoint*>* pconnlist = ((TESConnectedPoint*)pcurrentnode)->GetConnections();
            if (pconnlist)
            {
                while (pconnlist)
                {
                    if (pconnlist->IsEmpty() || bsuccess)
                        break;
                    TESConnectedPoint* pchild = pconnlist->m_item;
                    AStarNode* pnode = (AStarNode*)pchild;
                    if (pchild == apDestNode)
                    {
                        bsuccess = true;
                        ((AStarNode*)apDestNode)->SetParentNode(pcurrentnode);
                        pbestnode = (AStarNode*)apDestNode;
                    }
                    else
                    {
                        float fnewgoal = AStarNode::CalcCostRoad((TESConnectedPoint*)pcurrentnode, pchild) + pcurrentnode->GetGoal();
                        if ((!pnode->IsOpen() && !pnode->IsClosed()) || !(fnewgoal >= pnode->GetGoal()))
                        {
                            if (!pnode->IsOpen())
                            {
                                pnode->SetOpen(true);
                                pointlist.AddHead(pnode);
                            }
                            pnode->SetGoal(fnewgoal);
                            pnode->SetHeuristic(AStarNode::CalcHeuristicRoad(pchild, apDestNode));
                            pnode->SetFitness();
                            pnode->SetParentNode(pcurrentnode);
                            if (!pbestnode || pnode->GetFitness() < pbestnode->GetFitness())
                                pbestnode = pnode;
                        }
                        pconnlist = pconnlist->m_pkNext;
                    }
                }
            }
            pcurrentnode->SetClosed(true);
            pcurrentnode = pointlist.PopBestFitness();
        }
        for (AStarNode* pnode = pbestnode; pnode; pnode = pnode->GetParentNode())
        {
            WaypointNode* pnewwaypoint = (WaypointNode*)apOutList->InsertNodeAfter(((TESConnectedPoint*)pnode)->GetCoord(), 0);
            if (pnewwaypoint)
            {
                pnewwaypoint->SetPathPoint(true);
                pnewwaypoint->SetPreferred(true);
                pnewwaypoint->SetWadePoint(false);
                pnewwaypoint->SetSwimPoint(false);
                pnewwaypoint->SetDataSet(true);
            }
        }
    }
    return bsuccess;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067E8D0 XB1.2.1 0x824337B0 PC1.2 0x0067E2B0 PC1.1 0x00668690 PC1.0 0x006687B0 XB1.0 ?.
bool AStarGrid::BuildNodePath(Actor* apActor)
{
    bool bFound = false;
    if (pStartNode && pDestNode)
    {
    AStarNodeList kOpen;
    ((AStarNode*)this->pStartNode)->SetGoal(0.0f);
    ((AStarNode*)this->pStartNode)->SetHeuristic(AStarNode::CalcHeuristic((TESPathGridPoint*)this->pStartNode, (TESPathGridPoint*)this->pDestNode));
    ((AStarNode*)this->pStartNode)->SetFitness();
    ((AStarNode*)this->pStartNode)->SetParentNode(0);
    ((AStarNode*)this->pStartNode)->SetOpen(true);
    kOpen.AddHead((AStarNode*)this->pStartNode);
    AStarNode* pCur = kOpen.PopBestFitness();
    while (pCur && !bFound)
    {
        if (pCur == (AStarNode*)this->pDestNode)
        {
            bFound = true;
            pBestNode = this->pDestNode;
        }
        BSSimpleList<TESPathGridPoint*>* pIter = ((TESPathGridPoint*)pCur)->GetConnections();
        if (pIter)
        {
            while (pIter)
            {
                if (pIter->IsEmpty() || bFound)
                    break;
                TESPathGridPoint* pNext = pIter->m_item;
                AStarNode* pNode = (AStarNode*)pNext;
                if (pNode->IsDisabled() || apActor->IsBadConnection((TESPathGridPoint*)pCur, pNext))
                {
                    pIter = pIter->m_pkNext;
                }
                else if (pNext == (TESPathGridPoint*)this->pDestNode)
                {
                    bFound = true;
                    ((AStarNode*)this->pDestNode)->SetParentNode(pCur);
                    this->pBestNode = this->pDestNode;
                }
                else
                {
                    float fGoal = AStarNode::CalcCost((TESPathGridPoint*)pCur, pNext, apActor) + pCur->GetGoal();
                    if ((!pNode->IsOpen() && !pNode->IsClosed()) || !(fGoal >= pNode->GetGoal()))
                    {
                        if (!pNode->IsOpen())
                        {
                            pNode->SetOpen(true);
                            kOpen.AddHead(pNode);
                        }
                        pNode->SetGoal(fGoal);
                        pNode->SetHeuristic(AStarNode::CalcHeuristic(pNext, (TESPathGridPoint*)this->pDestNode));
                        pNode->SetFitness();
                        pNode->SetParentNode(pCur);
                        if (!this->pBestNode || pNode->GetFitness() < ((AStarNode*)this->pBestNode)->GetFitness())
                            this->pBestNode = (TESPathGridPoint*)pNext;
                    }
                    pIter = pIter->m_pkNext;
                }
            }
        }
        pCur->SetClosed(true);
        pCur = kOpen.PopBestFitness();
    }
    }
    return bFound;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067E3D0 XB1.2.1 0x82433E78 PC1.2 0x0067DDB0 PC1.1 0x00668150 PC1.0 0x00668270 XB1.0 ?.
void AStarGrid::BuildWaypointList(WaypointList* apWaypointList, Actor* apActor)
{
    if (!apWaypointList)
        return;
    apWaypointList->ClearList();
    NiPoint3* pEnd = &DestCoord;
    if (StartCoord != *pEnd && StartCoord != AStarGrid::InitPoint && *pEnd != AStarGrid::InitPoint)
    {
        WaypointNode* pfinalnode = (WaypointNode*)apWaypointList->InsertNodeAfter(*pEnd, 0);
        pfinalnode->CalculateAndSetData(apActor);
        NiPoint3 destprevpt;
        if (pStartNode && pBestNode)
        {
            for (TESPathGridPoint* pnode = (TESPathGridPoint*)this->pBestNode; pnode; pnode = (TESPathGridPoint*)pnode->GetParentNode())
            {
                WaypointNode* pnewwaypoint = (WaypointNode*)apWaypointList->InsertNodeAfter(pnode->GetCoord(), 0);
                if (pnewwaypoint)
                {
                    pnewwaypoint->SetPathPoint(true);
                    if (!pActor || !((Actor*)pActor)->IsCreature())
                        pnewwaypoint->SetPreferred(pnode->IsPreferredPoint());
                    pnewwaypoint->SetWadePoint(pnode->IsWadeNode());
                    pnewwaypoint->SetSwimPoint(pnode->IsSwimNode());
                    pnewwaypoint->SetDataSet(true);
                }
            }
            destprevpt = ((TESPathGridPoint*)this->pBestNode)->GetCoord();
        }
        else
            destprevpt = this->StartCoord;
        apWaypointList->InsertNodeAfter(StartCoord, 0);
        if (tes->GetInterior())
            return;
        NiPoint3 intersect;
        TESObjectCELL* pedgecell = tes->LineIntersectsLoadedCells(destprevpt, *pEnd, intersect, 1.0f);
        if (pedgecell)
        {
            NiPoint3 segmentend;
            {
            NiPoint3 diff;
            diff.x = pEnd->x - destprevpt.x;
            diff.y = pEnd->y - destprevpt.y;
            diff.z = 0.0f;
            diff.Unitize();
            segmentend = diff * 10.0f;
            }
            intersect.z = destprevpt.z;
            {
            NiPoint3 segmentstart = intersect - segmentend;
            apWaypointList->InsertSegmentBefore(segmentstart, (intersect + segmentend), apWaypointList->ItemsInList());
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067DE90 XB1.2.1 0x82434188 PC1.2 0x0067D870 PC1.1 0x00667B50 PC1.0 0x00667C60 XB1.0 ?.
void AStarGrid::CreateCellLoadSegment(WaypointList* apWaypointList)
{
    if (!apWaypointList)
        return;
    if (!apWaypointList->GetFirstNode())
        return;
    if (tes->GetInterior())
        return;
    NiPoint3 destprevpt;
    if (!pBestNode)
    {
        WaypointNode* pprevnode = 0;
        if (apWaypointList->FindNode(apWaypointList->ItemsInList(), pprevnode) && pprevnode)
            destprevpt = pprevnode->GetCoord();
        else
        {
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\Oblivion\\Pathfinding\\AStarGrid.cpp", 729);
            destprevpt = ((WaypointNode*)apWaypointList->GetFirstNode())->GetCoord();
        }
    }
    else
        destprevpt = ((TESPathGridPoint*)this->pBestNode)->GetCoord();
    NiPoint3 intersect;
    if (tes->LineIntersectsLoadedCells(destprevpt, DestCoord, intersect, 1.0f))
    {
        NiPoint3 diff = this->DestCoord - destprevpt;
        diff.Unitize();
        intersect.z = destprevpt.z;
        NiPoint3 end = intersect + diff;
        NiPoint3 start = intersect - diff;
        apWaypointList->InsertSegmentBefore(start, end, apWaypointList->ItemsInList());
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067E000 XB1.2.1 0x82434328 PC1.2 0x0067D9E0 PC1.1 0x00667CC0 PC1.0 0x00667DE0 XB1.0 ?.
void AStarGrid::ExpandWaypointList(WaypointList* apWaypointList)
{
    if (!apWaypointList)
        return;
    if (pBestNode)
    {
        if (apWaypointList->ItemsInList())
        {
            if (apWaypointList->ItemsInList()->GetCoord() == ((TESPathGridPoint*)this->pBestNode)->GetCoord())
                this->pBestNode = (TESPathGridPoint*)((TESPathGridPoint*)this->pBestNode)->GetParentNode();
        }
        apWaypointList->InsertPathPointsBefore((TESPathGridPoint*)this->pBestNode, apWaypointList->ItemsInList(),
                                               (pActor && ((Actor*)pActor)->IsCreature()) ? true : false);
    }
    CreateCellLoadSegment(apWaypointList);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067E090 XB1.2.1 ? PC1.2 0x0067DA70 PC1.1 0x00667D50 PC1.0 0x00667E70 XB1.0 ?.
void AStarGrid::ExtendWaypointList(WaypointList* apWaypointList)
{
    if (apWaypointList)
    {
        if (pBestNode)
        {
            apWaypointList->InsertPathPointsBefore((TESPathGridPoint*)this->pBestNode, 0, pActor && ((Actor*)pActor)->IsCreature());
        }
        apWaypointList->AddNode(DestCoord);
        CreateCellLoadSegment(apWaypointList);
    }
}

// Tests whether the request can skip the road network.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067D650 XB1.2.1 0x82434420 PC1.2 0x0067D030 PC1.1 0x00667DA0 PC1.0 0x00667EC0 XB1.0 ?.
bool AStarGrid::CheckEndPoints(Actor* apActor)
{
    bool bResult = false;
    if (apActor)
    {
        if (pStartNode && pBestNode)
        {
            if (LengthCheck(&DestCoord, ((TESConnectedPoint*)this->pBestNode)->GetCoord(), 500.0f) < 0
                && PathHigh::CheckPathPointReachableFast(apActor, ((TESConnectedPoint*)this->pBestNode)->GetCoord(), this->DestCoord)
                && LengthCheck(&StartCoord, ((TESConnectedPoint*)this->pStartNode)->GetCoord(), 500.0f) < 0
                && PathHigh::CheckPathPointReachableFast(apActor, this->StartCoord, ((TESConnectedPoint*)this->pStartNode)->GetCoord()))
                bResult = true;
            if (!bResult && LengthCheck(&StartCoord, DestCoord, 500.0f) < 0)
                bResult = PathHigh::CheckPointReachableFast(apActor, StartCoord, DestCoord);
        }
        else if (LengthCheck(&StartCoord, DestCoord, 500.0f) < 0)
                bResult = PathHigh::CheckPointReachableFast(apActor, StartCoord, DestCoord);
    }
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0067EF50 XB1.2.1 ? PC1.2 F0x0067E8A0 PC1.1 F0x00668BF0 PC1.0 F0x00668DA0 XB1.0 ?.
float AStarNode::CalcCostRoad(TESConnectedPoint* apStartPoint, TESConnectedPoint* apDestPoint)
{
    float fh = 3.402823466e+38f;
    if (apStartPoint && apDestPoint)
    {
        NiPoint3 kDelta = apStartPoint->GetCoord() - apDestPoint->GetCoord();
        fh = kDelta.Length();
    }
    return fh;
}

// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
AStarGrid::~AStarGrid()
{
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00667E70 PC1.0 0x00667F90 XB1.0 ?.
