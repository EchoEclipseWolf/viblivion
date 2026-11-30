// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/PathMiddleHigh.h).
#ifndef OBLIVION_PATHMIDDLEHIGH_H
#define OBLIVION_PATHMIDDLEHIGH_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/Pathfinding/AStarGrid.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "Types.h"

class WaypointNode;
class TESPathGridPoint;

#include "Oblivion/Pathfinding/WaypointList.h"

// Type location src: OR PDB.
// CLASS PathMiddleHigh. Name src: EXE
class PathMiddleHigh : public PathLow
{
public:
    // FUNCTION PC1.2.1 0x0068B2C0 XB1.2.1 ? PC1.2 0x0068AC90 PC1.1 0x00674980 PC1.0 0x00674CB0 XB1.0 ?.
    PathMiddleHigh();
    // FUNCTION PC1.2.1 0x0068B320 XB1.2.1 0x82443050 PC1.2 0x0068ACF0 PC1.1 0x006749D0 PC1.0 0x00674D00 XB1.0 ?.
    virtual ~PathMiddleHigh();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068B420 XB1.2.1 0x82442FF0 PC1.2 0x0068ADF0 PC1.1 0x00675300 PC1.0 0x00675630 XB1.0 ?.
    virtual void Copy(PathLow* apSource);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068B3D0 XB1.2.1 0x82443150 PC1.2 0x0068ADA0 PC1.1 0x0066D7E0 PC1.0 0x0066DAC0 XB1.0 ?.
    virtual bool IsHighPathTargetListEmpty();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068B3E0 XB1.2.1 0x82443168 PC1.2 0x0068ADB0 PC1.1 0x00674A80 PC1.0 0x00674DB0 XB1.0 ?.
    virtual void ClearHighPath();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068BD40 XB1.2.1 0x82443490 PC1.2 0x0068B710 PC1.1 0x00675320 PC1.0 0x00675650 XB1.0 ?.
    virtual void ExtendPathToNewTarget(Actor* apActor, const NiPoint3& arPos);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068B440 XB1.2.1 0x82443178 PC1.2 0x0068AE10 PC1.1 0x00674A90 PC1.0 0x00674DC0 XB1.0 ?.
    virtual void BuildPathToPoint(Actor* apActor, const NiPoint3& arPos, bool abFlag);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068B640 XB1.2.1 0x82443590 PC1.2 0x0068B010 PC1.1 0x00674C80 PC1.0 0x00674FB0 XB1.0 ?.
    virtual float MoveActorTimeDelta(Actor* apActor, float afTimeDelta);
    // Extends the high path when it runs out.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068B4F0 XB1.2.1 0x82443248 PC1.2 0x0068AEC0 PC1.1 0x00674B30 PC1.0 0x00674E60 XB1.0 ?.
    bool AdvanceRoadPath(Actor* apActor);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068B3F0 XB1.2.1 ? PC1.2 0x0068ADC0 PC1.1 0x006752D0 PC1.0 0x00675600 XB1.0 ?.
    const NiPoint3& GetCurrentHighTargetCoord();


protected:
    WaypointList HighPathPoints;    // 14. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0091FEA0 XB1.2.1 ? PC1.2 F0x0060E1E0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
    virtual PATH_LEVEL GetPathLevel() { return PATH_MIDDLE_HIGH; }
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline WaypointNode* WaypointList::GetRootNode()
{
    return pRootNode;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline WaypointNode* WaypointList::GetTailNode()
{
    return pTailNode;
}

#endif
