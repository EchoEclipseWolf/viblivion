// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/PathHigh.h).
#ifndef OBLIVION_PATHHIGH_H
#define OBLIVION_PATHHIGH_H

#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Types.h"
#include "TESShared/PathFindingDef.h"

class NiNode;

struct STAND_POINT;
struct STRAIGHT_PATH;
template <class T> class BSSimpleList;

// Type location src: OR PDB.
// CLASS PathHigh. Name src: EXE
class PathHigh : public PathMiddleHigh
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00684710 XB1.2.1 ? PC1.2 0x006840F0 PC1.1 0x0066F1B0 PC1.0 0x0066F490 XB1.0 ?.
    static void ClearCachedStandPoints();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006844D0 XB1.2.1 ? PC1.2 0x00683EB0 PC1.1 0x0066EF80 PC1.0 0x0066F260 XB1.0 ?.
    static void ClearCachedStraightPaths();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00683BE0 XB1.2.1 ? PC1.2 0x00683570 PC1.1 0x0066DDA0 PC1.0 0x0066E080 XB1.0 ?.
    static void ToggleHighPathLines();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068B3D0 XB1.2.1 ? PC1.2 F0x0068ADA0 PC1.1 F0x0066D7E0 PC1.0 F0x0066DAC0 XB1.0 ?.
    virtual bool IsHighPathTargetListEmpty();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00683AD0 XB1.2.1 ? PC1.2 0x00683460 PC1.1 0x0066D820 PC1.0 0x0066DB00 XB1.0 ?.
    static float GetAngleDelta(float afCurrent, float afTarget, float& afOutDir);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00686F50 XB1.2.1 0x8243E558 PC1.2 0x00686930 PC1.1 0x00670970 PC1.0 0x00670C50 XB1.0 ?.
    static bool CheckActorWaypoint(Actor* apActor, WaypointNode* apWaypoint, WaypointNode& apOut, bool abCheckStandObject, bool abDraw);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00683D80 XB1.2.1 0x8243CEC8 PC1.2 0x00683760 PC1.1 0x0066E780 PC1.0 0x0066EA60 XB1.0 ?.
    static float GetActorAngleDelta(Actor* apActor, float afTargetAngle, float& afOutDir);
protected:
    // GLOBAL PC1.2.1 0x00B3C094 XB1.2.1 ? PC1.2 0x00B3C094 PC1.1 0x00AFEB14 PC1.0 0x00AE5294 XB1.0 ?. Name src: OR PDB
    static BSSimpleList<STAND_POINT*> CachedStandPoints;
    // GLOBAL PC1.2.1 0x00B3C08C XB1.2.1 ? PC1.2 0x00B3C08C PC1.1 0x00AFEAD0 PC1.0 0x00AE5250 XB1.0 ?. Name src: OR PDB
    static BSSimpleList<STRAIGHT_PATH*> CachedStraightPaths;
    // GLOBAL PC1.2.1 0x00B3C080 XB1.2.1 ? PC1.2 0x00B3C080 PC1.1 0x00AFEAA0 PC1.0 0x00AE5220 XB1.0 ?. Name src: OR PDB
    static UInt32 iStraightPathCount;
    // GLOBAL PC1.2.1 0x00B3C084 XB1.2.1 ? PC1.2 0x00B3C084 PC1.1 0x00AFEAA4 PC1.0 0x00AE5224 XB1.0 ?. Name src: OR PDB
    static UInt32 iLastFrame;
public:
    // GLOBAL PC1.2.1 0x00B3C089 XB1.2.1 0x82AF167B PC1.2 0x00B3C089 PC1.1 0x00AFEAA9 PC1.0 0x00AE5229 XB1.0 ?. Name src: OR PDB
    static bool bAllPointsReachable;
protected:
    // GLOBAL PC1.2.1 0x00B3C088 XB1.2.1 ? PC1.2 0x00B3C088 PC1.1 0x00AFEAA8 PC1.0 0x00AE5228 XB1.0 ?. Name src: OR PDB
    static bool bIgnoreCache;
public:
    // FUNCTION PC1.2.1 0x00685FC0 XB1.2.1 ? PC1.2 0x006859A0 PC1.1 0x0066FD60 PC1.0 0x00670040 XB1.0 ?.
    PathHigh();
    // FUNCTION PC1.2.1 0x00684930 XB1.2.1 ? PC1.2 0x00684310 PC1.1 0x0066F340 PC1.0 0x0066F620 XB1.0 ?.
    virtual ~PathHigh();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void InitProgressiveData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00683A30 XB1.2.1 0x8243A178 PC1.2 0x006833C0 PC1.1 0x0066D6D0 PC1.0 0x0066D9B0 XB1.0 ?.
    virtual bool GetPathingFailed();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00683A40 XB1.2.1 0x8243A188 PC1.2 0x006833D0 PC1.1 0x0066D6E0 PC1.0 0x0066D9C0 XB1.0 ?.
    virtual void SetPathingFailed(bool abFailed);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00683B50 XB1.2.1 0x8243D7B0 PC1.2 0x006834E0 PC1.1 0x0066D890 PC1.0 0x0066DB70 XB1.0 ?.
    virtual float CalcCurrentLowPathStepLength(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00685790 XB1.2.1 0x8243D2F8 PC1.2 0x00685170 PC1.1 0x0066E9F0 PC1.0 0x0066ECD0 XB1.0 ?.
    virtual bool IsActorAtCurrentLowTarget(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00689300 XB1.2.1 0x8243AA20 PC1.2 0x00688CE0 PC1.1 0x00672AA0 PC1.0 0x00672D80 XB1.0 ?.
    virtual void BuildPathToPoint(Actor* apActor, const NiPoint3& arPos, bool abFlag);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00685140 XB1.2.1 0x8243C920 PC1.2 0x00684B20 PC1.1 0x0066E3D0 PC1.0 0x0066E6B0 XB1.0 ?.
    virtual float MoveActorTimeDelta(Actor* apActor, float afTimeDelta);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006895D0 XB1.2.1 0x8243B1A8 PC1.2 0x00688FB0 PC1.1 0x00672D60 PC1.0 0x00673040 XB1.0 ?.
    virtual void ExtendPathToNewTarget(Actor* apActor, const NiPoint3& aDestPoint);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00688120 XB1.2.1 0x8243B810 PC1.2 0x00687B00 PC1.1 0x00671980 PC1.0 0x00671C60 XB1.0 ?.
    virtual void MoveActor(Actor* apActor);

    // Whether the path must be rebuilt.
    // Whether the first high waypoint has no data.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00683AA0 XB1.2.1 ? PC1.2 0x00683430 PC1.1 0x0066D7F0 PC1.0 0x0066DAD0 XB1.0 ?.
    bool IsHighPathTargetOnly();
    // Path follow helpers. Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00683C20 XB1.2.1 0x8243A388 PC1.2 0x00683600 PC1.1 0x0066DE00 PC1.0 0x0066E0E0 XB1.0 ?.
    void ClearBadConnections();
    // Releases the debug draw node.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00684830 XB1.2.1 0x82440D30 PC1.2 0x00684210 PC1.1 0x0066F2B0 PC1.0 0x0066F590 XB1.0 ?.
    void ClearDrawnHighPath();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00683DB0 XB1.2.1 ? PC1.2 0x00683790 PC1.1 0x0066EAE0 PC1.0 0x0066EDC0 XB1.0 ?.
    bool IsHandlingFail();
    // Whether a bad connection between two points is known.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00683C70 XB1.2.1 0x8243A420 PC1.2 0x00683650 PC1.1 0x0066DE50 PC1.0 0x0066E130 XB1.0 ?.
    bool IsBadConnection(TESPathGridPoint* apPoint1, TESPathGridPoint* apPoint2);
    // Whether the avoider is active.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00684780 XB1.2.1 ? PC1.2 0x00684160 PC1.1 0x0066F210 PC1.0 0x0066F4F0 XB1.0 ?.
    bool GetAvoiding();
    // Folded member getters (used by Main::DisplayDebugText). Names inferred from the members.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A9720 XB1.2.1 ? PC1.2 F0x0065A6E0 PC1.1 F0x00646110 PC1.0 F0x004A20D0 XB1.0 ?.
    float GetFailureTime();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00629420 XB1.2.1 ? PC1.2 F0x00629200 PC1.1 F0x0061BA90 PC1.0 F0x0061BD10 XB1.0 ?.
    PATHFAIL_STATE GetFailState();
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x00780DE0 XB1.2.1 ? PC1.2 F0x008F64A0 PC1.1 F0x0061B940 PC1.0 F0x0061BBC0 XB1.0 ?.
    class PathAvoider* GetAvoider();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00683DF0 XB1.2.1 0x8243D570 PC1.2 0x006837D0 PC1.1 0x0066EB20 PC1.0 0x0066EE00 XB1.0 ?.
    void AdvanceFailState(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006849F0 XB1.2.1 0x8243A1B8 PC1.2 0x006843D0 PC1.1 0x0066F3F0 PC1.0 0x0066F6D0 XB1.0 ?.
    bool AddBadConnection(const NiPoint3& aCoord, Actor* apActor);
    // Speed while avoiding, or the default.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00683B90 XB1.2.1 ? PC1.2 0x00683520 PC1.1 0x0066DD50 PC1.0 0x0066E030 XB1.0 ?.
    float GetAvoidanceAngle(Actor* apActor, float afDefault);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00685880 XB1.2.1 ? PC1.2 0x00685260 PC1.1 0x0066F800 PC1.0 0x0066FAE0 XB1.0 ?.
    bool CheckProgress(float afDistance);
    // Rebuilds the high path from the current waypoint.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00684F40 XB1.2.1 0x8243AF80 PC1.2 0x00684920 PC1.1 0x0066E1E0 PC1.0 0x0066E4C0 XB1.0 ?.
    void ExpandHighPathForNewCells(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00686060 XB1.2.1 0x8243ADC0 PC1.2 0x00685A40 PC1.1 0x0066F5B0 PC1.0 0x0066F890 XB1.0 ?.
    void CheckForCellExpansion(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00686150 XB1.2.1 0x8243CCF0 PC1.2 0x00685B30 PC1.1 0x0066F6B0 PC1.0 0x0066F990 XB1.0 ?.
    void MoveActorRotate(Actor* apActor);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00686300 XB1.2.1 0x8243DD80 PC1.2 0x00685CE0 PC1.1 0x0066FE40 PC1.0 0x00670120 XB1.0 ?.
    void TryRemoveFirstPoints(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00684000 XB1.2.1 0x8243D8E8 PC1.2 0x006839E0 PC1.1 0x0066D8C0 PC1.0 0x0066DBA0 XB1.0 ?.
    void QuickSmoothPath(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void StopAvoidance();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006847B0 XB1.2.1 0x82440B20 PC1.2 0x00684190 PC1.1 0x0066F240 PC1.0 0x0066F520 XB1.0 ?.
    void StartAvoidance();
    // Whether a straight path to the point is enough.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00689230 XB1.2.1 0x8243E438 PC1.2 0x00688C10 PC1.1 0x006729D0 PC1.0 0x00672CB0 XB1.0 ?.
    static bool CheckForStraightPath(Actor* apActor, const NiPoint3& aStartPoint, const NiPoint3& aDestPoint);
    // Whether the actor can reach the second point from the first, using waypoints.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00687AA0 XB1.2.1 0x8243E188 PC1.2 0x00687480 PC1.1 0x00671330 PC1.0 0x00671610 XB1.0 ?.
    static bool CheckPointReachableFast(Actor* apActor, const NiPoint3& arStartPoint, const NiPoint3& arDestPoint);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00686A40 XB1.2.1 0x8243EDC0 PC1.2 0x00686420 PC1.1 0x00670510 PC1.0 0x006707F0 XB1.0 ?.
    static NiPoint3 GetNextBestPointForStraightTestBetweenNodes(Actor* apActor, const NiPoint3& aStartPoint, const NiPoint3& aDestPoint);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00683A60 XB1.2.1 ? PC1.2 0x006833F0 PC1.1 0x0066D700 PC1.0 0x0066D9E0 XB1.0 ?.
    bool GetTurning();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTurning(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00683A70 XB1.2.1 ? PC1.2 0x00683400 PC1.1 0x0066D710 PC1.0 0x0066D9F0 XB1.0 ?.
    bool GetBadPath();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00683A80 XB1.2.1 ? PC1.2 0x00683410 PC1.1 0x0066D720 PC1.0 0x0066DA00 XB1.0 ?.
    void SetBadPath(bool abVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00684EC0 XB1.2.1 0x8243A970 PC1.2 0x006848A0 PC1.1 0x0066F530 PC1.0 0x0066F810 XB1.0 ?.
    void InitHighPathData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00685EA0 XB1.2.1 0x82440BC8 PC1.2 0x00685880 PC1.1 0x0066FC50 PC1.0 0x0066FF30 XB1.0 ?.
    void DrawHighPath(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006862C0 XB1.2.1 0x8243D870 PC1.2 0x00685CA0 PC1.1 0x0066FE00 PC1.0 0x006700E0 XB1.0 ?.
    void ForceOnePointPath(const NiPoint3& aPoint);

    // GLOBAL PC1.2.1 0x00B3C08A XB1.2.1 0x82AF1682 PC1.2 0x00B3C08A PC1.1 0x00AFEAAA PC1.0 0x00AE522A XB1.0 ?. Name src: OR PDB
    static bool bDrawPaths;

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class PathAvoider* GetPathAvoider();

protected:
    float fLastDistance;            // 1C. Name src: OR PDB
    float fFailureTime;             // 20. Name src: OR PDB
    float fError;                   // 24. Name src: OR PDB
    NiPointer<NiNode> spDrawNode;   // 28. Name src: OR PDB
    union
    {
        UInt8 cFlags;               // 2C. Name src: OR PDB
        struct
        {
            UInt8 cFlagBit0 : 1;  // Name src: inferred
            UInt8 cFlagBit1 : 1;  // Name src: inferred
            UInt8 cFlagBit2 : 1;  // Name src: inferred
            UInt8 bPathingFailed : 1;  // Name src: inferred
            UInt8 cFlagBit4 : 1;  // Name src: inferred
            UInt8 cFlagBit5 : 1;  // Name src: inferred
            UInt8 cFlagBit6 : 1;  // Name src: inferred
            UInt8 bBadPath : 1;  // Name src: inferred
        };
    };
public:
    UInt8 pad2D[3];                 // 2D. Name src: inferred
protected:
    class PathAvoider* pAvoider;    // 30. Name src: OR PDB
    BSSimpleList<struct BAD_CONNECTION*> BadConnections; // 34. Name src: OR PDB
    NiPoint3 LastWaypoint;          // 3C. Name src: OR PDB
    PATHFAIL_STATE eFailState;              // 48. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008CF6B0 XB1.2.1 ? PC1.2 F0x008D4DD0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
    virtual PATH_LEVEL GetPathLevel() { return PATH_HIGH; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00686450 XB1.2.1 0x8243E6E8 PC1.2 0x00685E30 PC1.1 0x0066FF80 PC1.0 0x00670260 XB1.0 ?.
    static bool CheckActorStandpoint(Actor* apActor, const NiPoint3& aCoord, WaypointNode& aOutNode, bool abCheckStandObject, bool abDraw);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00685530 XB1.2.1 0x8243CF98 PC1.2 0x00684F10 PC1.1 0x0066E7B0 PC1.0 0x0066EA90 XB1.0 ?.
    static void RotateActor(Actor* apActor, float afTargetAngle, bool abForceTurn);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00687DA0 XB1.2.1 0x8243F6A8 PC1.2 0x00687780 PC1.1 0x00671610 PC1.0 0x006718F0 XB1.0 ?.
    static bool CanActorMoveBetweenPointsClose(Actor* apActor, const NiPoint3& aStartPoint, NiPoint3& aDestPoint, bool abDraw);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006859A0 XB1.2.1 0x8243DF48 PC1.2 0x00685380 PC1.1 0x0066F8F0 PC1.0 0x0066FBD0 XB1.0 ?.
    static bool CheckPointVisible(const NiPoint3& aStartPoint, const NiPoint3& aDestPoint);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00688DC0 XB1.2.1 0x8243F180 PC1.2 0x006887A0 PC1.1 0x00672590 PC1.0 0x00672870 XB1.0 ?.
    static bool CanActorMoveBetweenPointsFar(Actor* apActor, const NiPoint3& aStartPoint, const NiPoint3& aDestPoint, bool abDraw);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00683CB0 XB1.2.1 0x8243A490 PC1.2 0x00683690 PC1.1 0x0066D740 PC1.0 0x0066DA20 XB1.0 ?.
    static float GetZAngleFromVector(const NiPoint3& aDirection);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00684B30 XB1.2.1 0x8243A560 PC1.2 0x00684510 PC1.1 0x0066DE90 PC1.0 0x0066E170 XB1.0 ?.
    static bool IsActorAtPoint(Actor* apActor, const NiPoint3& aPoint, float afRadius, bool abExpandRadius);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00687060 XB1.2.1 0x8243F9D0 PC1.2 0x00686A40 PC1.1 0x00670A80 PC1.0 0x00670D60 XB1.0 ?.
    static bool CastSmoothingPicks(Actor* apActor, const NiPoint3& aOrigin, const NiPoint3& aDest, bool abDrawFailure);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00687C30 XB1.2.1 0x8243E2F8 PC1.2 0x00687610 PC1.1 0x006714B0 PC1.0 0x00671790 XB1.0 ?.
    static bool CheckPathPointReachableFast(Actor* apActor, const NiPoint3& arStartPoint, const NiPoint3& arPathPoint);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00684CB0 XB1.2.1 0x8243A708 PC1.2 0x00684690 PC1.1 0x0066DFE0 PC1.0 0x0066E2C0 XB1.0 ?.
    static bool CheckCanRotate(Actor* apActor, bool& abOutLeftSafe, bool& abOutRightSafe);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00685D60 XB1.2.1 0x82440690 PC1.2 0x00685740 PC1.1 0x0066FB30 PC1.0 0x0066FE10 XB1.0 ?.
    static bool FindCachedStandPoint(Actor* apActor, const NiPoint3& aPoint, WaypointNode& aOutNode, bool& abOutSuccess);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00684530 XB1.2.1 0x82440878 PC1.2 0x00683F10 PC1.1 0x0066EFE0 PC1.0 0x0066F2C0 XB1.0 ?.
    static void AddCachedStandPoint(Actor* apActor, WaypointNode* apStandNode, bool abSuccess);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006843C0 XB1.2.1 0x82440240 PC1.2 0x00683DA0 PC1.1 0x0066ED00 PC1.0 0x0066EFE0 XB1.0 ?.
    static bool FindCachedStraightPath(Actor* apActor, const NiPoint3& aStart, const NiPoint3& aEnd, bool& abOutSuccess);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00685BE0 XB1.2.1 0x824403F0 PC1.2 0x006855C0 PC1.1 0x0066EE10 PC1.0 0x0066F0F0 XB1.0 ?.
    static void AddCachedStraightPath(Actor* apActor, const NiPoint3& aStart, const NiPoint3& aEnd, bool abSuccess);
};

#endif
