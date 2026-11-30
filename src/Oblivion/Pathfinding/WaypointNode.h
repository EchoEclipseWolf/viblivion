// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/WaypointNode.h).
#ifndef OBLIVION_WAYPOINTNODE_H
#define OBLIVION_WAYPOINTNODE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Types.h"

class Actor;

// One waypoint of a high level path.
// Type location src: OR PDB.
// CLASS WaypointNode. Name src: OR PDB
class WaypointNode
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum WAYPOINT_FLAGS
    {
        WPF_PATHPOINT = 1,
        WPF_PREFERRED = 2,
        WPF_WADEPOINT = 4,
        WPF_SWIMPOINT = 8,
        WPF_DANGEROUS = 16,
        WPF_DATASET = 32,
    };
    // FUNCTION PC1.2.1 0x0068CB30 XB1.2.1 ? PC1.2 0x0068C510 PC1.1 0x00675F60 PC1.0 0x006762A0 XB1.0 ?.
    WaypointNode();
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    ~WaypointNode();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068CAE0 XB1.2.1 ? PC1.2 0x0068C4C0 PC1.1 0x00676040 PC1.0 0x00676360 XB1.0 ?.
    bool IsDangerousPoint();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068CAB0 XB1.2.1 ? PC1.2 0x0068C490 PC1.1 0x00676010 PC1.0 0x00676330 XB1.0 ?.
    bool IsSwimPoint();
    // Flag accessors. Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068CA80 XB1.2.1 ? PC1.2 0x0068C460 PC1.1 0x00675FE0 PC1.0 0x00676300 XB1.0 ?.
    bool IsWadePoint();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068CA30 XB1.2.1 ? PC1.2 0x0068C410 PC1.1 0x00675F90 PC1.0 0x006762B0 XB1.0 ?.
    void SetPathPoint(bool abVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068CA60 XB1.2.1 ? PC1.2 0x0068C440 PC1.1 0x00675FC0 PC1.0 0x006762E0 XB1.0 ?.
    void SetPreferred(bool abVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068CB10 XB1.2.1 ? PC1.2 0x0068C4F0 PC1.1 0x00676070 PC1.0 0x00676390 XB1.0 ?.
    void SetDataSet(bool abVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068CA90 XB1.2.1 ? PC1.2 0x0068C470 PC1.1 0x00675FF0 PC1.0 0x00676310 XB1.0 ?.
    void SetWadePoint(bool abVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068CAC0 XB1.2.1 ? PC1.2 0x0068C4A0 PC1.1 0x00676020 PC1.0 0x00676340 XB1.0 ?.
    void SetSwimPoint(bool abVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068CAF0 XB1.2.1 ? PC1.2 0x0068C4D0 PC1.1 0x00676050 PC1.0 0x00676370 XB1.0 ?.
    void SetDangerousPoint(bool abVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068CA50 XB1.2.1 ? PC1.2 0x0068C430 PC1.1 0x00675FB0 PC1.0 0x006762D0 XB1.0 ?.
    bool IsPreferred();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068CA20 XB1.2.1 ? PC1.2 0x0068C400 PC1.1 0x0051FF60 PC1.0 0x005203C0 XB1.0 ?.
    bool IsPathPoint();
    // Folded with DoorTeleportData::GetTeleportPosition.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetCoord();
    // Folded with DoorTeleportData::SetTeleportPosition.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068CA00 XB1.2.1 ? PC1.2 F0x0068C3D0 PC1.1 0x00675F70 PC1.0 F0x00429D20 XB1.0 ?.
    void SetCoord(const NiPoint3& arCoord);
    // Fills the flags of the waypoint for an actor.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068CB40 XB1.2.1 0x82444428 PC1.2 0x0068C520 PC1.1 0x00676090 PC1.0 0x006763B0 XB1.0 ?.
    void CalculateAndSetData(Actor* apActor);
    // Folded with NonActorMagicCaster::vfunc_C_0F.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A2FD0 XB1.2.1 ? PC1.2 F0x0068C3F0 PC1.1 F0x0068B360 PC1.0 F0x0066AD30 XB1.0 ?.
    void SetNext(WaypointNode* apNext);
    // Folded with NiDX92DBufferData::GetSurfaceData.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00780D10 XB1.2.1 ? PC1.2 F0x00810390 PC1.1 F0x00669FC0 PC1.0 F0x0049EA40 XB1.0 ?.
    WaypointNode* GetNext();

private:
    char cFlags;                   // 00. Name src: OR PDB
    NiPoint3 Coord;                 // 04. Name src: OR PDB
    WaypointNode* pNextNode;        // 10. Name src: OR PDB
};

#endif
