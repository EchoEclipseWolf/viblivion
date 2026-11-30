// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/AStarGrid.h).
#ifndef OBLIVION_ASTARGRID_H
#define OBLIVION_ASTARGRID_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Types.h"

class Actor;
class TESPathGridPoint;
class WaypointList;
class TESConnectedPoint;

// A* path search over the path grid and the road network.
// Type location src: OR PDB.
// CLASS AStarGrid. Name src: OR PDB
class AStarGrid
{
public:
    // FUNCTION PC1.2.1 0x0067D760 XB1.2.1 ? PC1.2 0x0067D140 PC1.1 0x00667EA0 PC1.0 0x00667FC0 XB1.0 ?.
    AStarGrid();
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    ~AStarGrid();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067EB60 XB1.2.1 0x82432C18 PC1.2 0x0067E540 PC1.1 0x006688E0 PC1.0 0x00668A00 XB1.0 ?.
    bool BuildFullPath(const NiPoint3& aStartCoord, const NiPoint3& aDestCoord, Actor* apActor, bool abForcePath);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067E3D0 XB1.2.1 0x82433E78 PC1.2 0x0067DDB0 PC1.1 0x00668150 PC1.0 0x00668270 XB1.0 ?.
    void BuildWaypointList(WaypointList* apWaypointList, Actor* apActor);
    // Appends the found path to a list.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067E090 XB1.2.1 ? PC1.2 0x0067DA70 PC1.1 0x00667D50 PC1.0 0x00667E70 XB1.0 ?.
    void ExtendWaypointList(WaypointList* apWaypointList);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067E000 XB1.2.1 0x82434328 PC1.2 0x0067D9E0 PC1.1 0x00667CC0 PC1.0 0x00667DE0 XB1.0 ?.
    void ExpandWaypointList(WaypointList* apWaypointList);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067DE90 XB1.2.1 0x82434188 PC1.2 0x0067D870 PC1.1 0x00667B50 PC1.0 0x00667C60 XB1.0 ?.
    void CreateCellLoadSegment(WaypointList* apWaypointList);
    // Finds a road path between two road points.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0067E610 XB1.2.1 0x82433B90 PC1.2 0x0067DFF0 PC1.1 0x00668410 PC1.0 0x00668530 XB1.0 ?.
    bool BuildRoadPath(class TESConnectedPoint* apStartNode, class TESConnectedPoint* apDestNode, WaypointList* apOutList);
    // A* search over the road points from unk1C to unk20.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067E8D0 XB1.2.1 0x824337B0 PC1.2 0x0067E2B0 PC1.1 0x00668690 PC1.0 0x006687B0 XB1.0 ?.
    bool BuildNodePath(Actor* apActor);
    // Resets the path grid nodes of every loaded cell.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067D7B0 XB1.2.1 ? PC1.2 0x0067D190 PC1.1 0x006674E0 PC1.0 0x006675F0 XB1.0 ?.
    void ClearNodes();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067D650 XB1.2.1 0x82434420 PC1.2 0x0067D030 PC1.1 0x00667DA0 PC1.0 0x00667EC0 XB1.0 ?.
    bool CheckEndPoints(Actor* apActor);
    // Looks up the start/end road points and decides whether a road path is needed.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0067E160 XB1.2.1 0x82432DC8 PC1.2 0x0067DB40 PC1.1 0x00667EF0 PC1.0 0x00668010 XB1.0 ?.
    bool SetStartAndDestNodes(Actor* apActor, bool abForcePath);

private:
    NiPoint3 StartCoord;                // 00. Name src: OR PDB
    NiPoint3 DestCoord;                  // 0C. Name src: OR PDB

    bool bTempPath;                   // 18. Name src: OR PDB
    TESPathGridPoint* pStartNode;                   // 1C. Name src: OR PDB
    TESPathGridPoint* pDestNode;                   // 20. Name src: OR PDB
    TESPathGridPoint* pBestNode;                   // 24. Name src: OR PDB
    Actor* pActor;                   // 28. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void InitializeData();
private:
    // GLOBAL PC1.2.1 0x00B15450 XB1.2.1 0x82A750EC PC1.2 0x00B15450 PC1.1 0x00AD5B80 PC1.0 0x00AC0590 XB1.0 ?. Name src: OR PDB
    static NiPoint3 InitPoint;
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0067DD70 XB1.2.1 0x82433658 PC1.2 0x0067D750 PC1.1 0x00667A30 PC1.0 0x00667B40 XB1.0 ?.
    static TESPathGridPoint* GetRandomLoadedPoint(const NiPoint3& aNearPoint, Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067D820 XB1.2.1 0x824330F8 PC1.2 0x0067D200 PC1.1 0x00667550 PC1.0 0x00667660 XB1.0 ?.
    static TESPathGridPoint* GetLowestCostLoadedPoint(const NiPoint3& arCoord, Actor* apActor, bool abOnlyReachable, BSSimpleList<TESPathGridPoint*>* apExcludePoints);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsTempPath() { return bTempPath; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTempPath(bool aTempPath) { bTempPath = aTempPath; }
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void AStarGrid::InitializeData()
{
    StartCoord = AStarGrid::InitPoint;
    DestCoord = AStarGrid::InitPoint;
    pStartNode = 0;
    pDestNode = 0;
    pBestNode = 0;
    pActor = 0;
}

#endif
