// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/WaypointList.h).
#ifndef OBLIVION_PATHFINDING_WAYPOINTLIST_H
#define OBLIVION_PATHFINDING_WAYPOINTLIST_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/Pathfinding/AStarGrid.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS WaypointList. Name src: OR PDB
class WaypointList
{
public:
    // FUNCTION PC1.2.1 0x0068C040 XB1.2.1 ? PC1.2 0x0068BA10 PC1.1 0x006756A0 PC1.0 0x006759E0 XB1.0 ?.
    WaypointList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068C9B0 XB1.2.1 ? PC1.2 0x0068C380 PC1.1 0x00675F10 PC1.0 0x00676250 XB1.0 ?.
    ~WaypointList();
    // Appends a waypoint at a position.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068BED0 XB1.2.1 0x82443FC8 PC1.2 0x0068B8A0 PC1.1 0x006754B0 PC1.0 0x006757F0 XB1.0 ?.
    WaypointNode* AddNode(const NiPoint3& aCoord);
    // Length of the current step for an actor.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068C610 XB1.2.1 ? PC1.2 0x0068BFE0 PC1.1 0x006755E0 PC1.0 0x00675920 XB1.0 ?.
    float CalcLength(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068C6F0 XB1.2.1 ? PC1.2 0x0068C0C0 PC1.1 0x00675EC0 PC1.0 0x00676200 XB1.0 ?.
    void CopyList(WaypointList* apCopy);
    // Returns the first waypoint.
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x0042B410 XB1.2.1 ? PC1.2 F0x0042B220 PC1.1 F0x007FF180 PC1.0 F0x006756B0 XB1.0 ?.
    void* GetFirstNode();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068C6E0 XB1.2.1 ? PC1.2 0x0068C0B0 PC1.1 0x00675EB0 PC1.0 0x006761F0 XB1.0 ?.
    void ClearList();
    // Builds a debug line node of the waypoints.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068C740 XB1.2.1 ? PC1.2 0x0068C110 PC1.1 0x00675C50 PC1.0 0x00675F90 XB1.0 ?.
    NiNode* DrawWaypointList();
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x004B2460 XB1.2.1 ? PC1.2 F0x0046C940 PC1.1 F0x0077DD90 PC1.0 F0x007FF000 XB1.0 ?.
    WaypointNode* ItemsInList();
    // Removes a waypoint found in the list.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068C170 XB1.2.1 ? PC1.2 0x0068BB40 PC1.1 0x006757D0 PC1.0 0x00675B10 XB1.0 ?.
    void RemoveNode(WaypointNode* apNode);
    // Name src: OR PDB
    void RemoveNode(const NiPoint3&);
    // Smooths the waypoints: cuts the loop between a waypoint and the last one at the same spot.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068C1B0 XB1.2.1 0x82443EE8 PC1.2 0x0068BB80 PC1.1 0x00675810 PC1.0 0x00675B50 XB1.0 ?.
    void RemoveRedundantNodes();
    // Deletes the waypoints from one waypoint to the end.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068C0F0 XB1.2.1 0x82443C40 PC1.2 0x0068BAC0 PC1.1 0x00675750 PC1.0 0x00675A90 XB1.0 ?.
    void ClearNodeAndAfter(WaypointNode* apNode);
    // Whether the list has fewer waypoints than a count.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068C010 XB1.2.1 ? PC1.2 0x0068B9E0 PC1.1 0x00675670 PC1.0 0x006759B0 XB1.0 ?.
    bool CheckNodeCount(UInt32 aiMaxCount);
    // Cuts the path up to the waypoint at a point, looking at most a count of waypoints ahead.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068BE10 XB1.2.1 0x82443D58 PC1.2 0x0068B7E0 PC1.1 0x006753F0 PC1.0 0x00675730 XB1.0 ?.
    bool RemoveBeforeNode(const NiPoint3& aCoord, UInt32 aiCheckDepth);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068BE80 XB1.2.1 ? PC1.2 0x0068B850 PC1.1 0x00675460 PC1.0 0x006757A0 XB1.0 ?.
    void RemoveNode(WaypointNode* apWaypoint, WaypointNode* apPrevious);
    // Inserts a waypoint at a position.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068C280 XB1.2.1 0x82444068 PC1.2 0x0068BC50 PC1.1 0x006758E0 PC1.0 0x00675C20 XB1.0 ?.
    WaypointNode* InsertNodeAfter(const NiPoint3& aCoord, WaypointNode* apAfterNode);
    // Name src: OR PDB
    WaypointNode* InsertNodeAfter(const NiPoint3&, const NiPoint3&);
    // Deletes the waypoints from one waypoint to another.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068BDA0 XB1.2.1 0x82443CD0 PC1.2 0x0068B770 PC1.1 0x00675380 PC1.0 0x006756C0 XB1.0 ?.
    void ClearNodesBetweenNodes(WaypointNode* apFirst, WaypointNode* apLast);
    // Splits off the first waypoint and the one after it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068BFB0 XB1.2.1 ? PC1.2 0x0068B980 PC1.1 0x00675580 PC1.0 0x006758C0 XB1.0 ?.
    bool FindNextToLastSegment(WaypointNode*& apOutSegStart, WaypointNode*& apOutSegEnd);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068BF60 XB1.2.1 ? PC1.2 0x0068B930 PC1.1 0x00675530 PC1.0 0x00675870 XB1.0 ?.
    bool FindNode(WaypointNode* apNode, WaypointNode*& apOutPrevNode);
    // Name src: OR PDB
    bool FindNode(const NiPoint3&, WaypointNode*&, WaypointNode*&);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068C4E0 XB1.2.1 0x82444268 PC1.2 0x0068BEB0 PC1.1 0x00675B20 PC1.0 0x00675E60 XB1.0 ?.
    void InsertPathPointsBefore(TESPathGridPoint* apPathPoint, WaypointNode* apBeforeNode, bool abNoPreferred);
    // Adds the waypoints along a segment.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068C3A0 XB1.2.1 0x82444108 PC1.2 0x0068BD70 PC1.1 0x006759F0 PC1.0 0x00675D30 XB1.0 ?.
    void InsertSegmentBefore(const NiPoint3& aStartCoord, const NiPoint3& aEndCoord, WaypointNode* apBeforeNode);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    WaypointNode* GetRootNode();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    WaypointNode* GetTailNode();

private:
    WaypointNode* pRootNode;    // 00 Name src: OR PDB. Name src: OR PDB
    WaypointNode* pTailNode;    // 04 Name src: OR PDB. Name src: OR PDB
};

#endif // OBLIVION_PATHFINDING_WAYPOINTLIST_H
