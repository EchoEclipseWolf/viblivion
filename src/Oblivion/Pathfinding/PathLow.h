// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/PathLow.h).
#ifndef OBLIVION_PATHLOW_H
#define OBLIVION_PATHLOW_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "TESShared/BSSimpleList.h"
#include "Types.h"
#include "TESShared/PathFindingDef.h"

// Enum src: OR PDB
// Type location src: inferred.
enum PATH_LOW_TARGET_TYPE
{
    PATHLOWTARGET_NONE = -1,
    PATHLOWTARGET_REFERENCE = 0,
    PATHLOWTARGET_COORD = 1,
};

class NiPoint3;
class Actor;
class TESObjectCELL;
class TESWorldSpace;
class TESObjectREFR;
class TESForm;

#include "Oblivion/Pathfinding/PathLowTarget.h"

// Type location src: OR PDB.
// CLASS PathLow. Name src: EXE
class PathLow
{
    friend class HighProcess;
    friend class LowProcess;
    friend class MiddleHighProcess;
public:
    // FUNCTION PC1.2.1 0x0068B000 XB1.2.1 0x82440E98 PC1.2 0x0068A9D0 PC1.1 0x006746C0 PC1.0 0x006749F0 XB1.0 ?.
    PathLow();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00689A00 XB1.2.1 0x82441008 PC1.2 0x006893D0 PC1.1 0x006731B0 PC1.0 0x00673490 XB1.0 ?.
    void ClearLowPathTargets();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<PathLowTarget*>* GetLowPathTargetList();
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068A760 XB1.2.1 0x824429B8 PC1.2 0x0068A130 PC1.1 0x00673EE0 PC1.0 0x00674200 XB1.0 ?.
    float PathLow::CalcTotalLowPathLength(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00689DC0 XB1.2.1 0x82441A80 PC1.2 0x00689790 PC1.1 0x00673570 PC1.0 0x00673890 XB1.0 ?.
    void AddRoadsToLowPath(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068B030 XB1.2.1 0x82441200 PC1.2 0x0068AA00 PC1.1 0x006746F0 PC1.0 0x00674A20 XB1.0 ?.
    bool BuildLowPathForActor(Actor* apActor, const NiPoint3& aDestPt, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld);
    // Defined in PathLow.cpp, next to the scalar deleting destructor.
    // FUNCTION PC1.2.1 0x0068AA10 XB1.2.1 ? PC1.2 0x0068A3E0 PC1.1 0x00674120 PC1.0 0x00674450 XB1.0 ?.
    virtual ~PathLow();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual PATH_LEVEL GetPathLevel(void) { return PATH_LOW; } // 01
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068AA20 XB1.2.1 0x82440F00 PC1.2 0x0068A3F0 PC1.1 0x00674130 PC1.0 0x00674460 XB1.0 ?.
    virtual void Copy(PathLow* apSource);                            // 02
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsHighPathTargetListEmpty();                        // 03
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ClearHighPath();                                    // 04
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void BuildPathToPoint(Actor* apActor, const NiPoint3& arPos, bool abFlag); // 05
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068AE80 XB1.2.1 0x82442148 PC1.2 0x0068A850 PC1.1 0x00674550 PC1.0 0x00674880 XB1.0 ?.
    virtual void MoveActor(Actor* apActor);                          // 06
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068A300 XB1.2.1 0x82442340 PC1.2 0x00689CD0 PC1.1 0x00673AD0 PC1.0 0x00673DF0 XB1.0 ?.
    virtual float MoveActorTimeDelta(Actor* apActor, float afTimeDelta); // 07
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068A6E0 XB1.2.1 0x824427C8 PC1.2 0x0068A0B0 PC1.1 0x00673E70 PC1.0 0x00674190 XB1.0 ?.
    virtual bool IsActorAtCurrentLowTarget(Actor* apActor);          // 08
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068AFB0 XB1.2.1 0x82442850 PC1.2 0x0068A980 PC1.1 0x00674670 PC1.0 0x006749A0 XB1.0 ?.
    virtual void ExtendPathToNewTarget(Actor* apActor, const NiPoint3& arPos); // 09
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068A720 XB1.2.1 0x82442938 PC1.2 0x0068A0F0 PC1.1 0x00673EB0 PC1.0 0x006741D0 XB1.0 ?.
    virtual float CalcCurrentLowPathStepLength(Actor* apActor);      // 0A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetPathingFailed(void) { return false; } // 0B
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetPathingFailed(bool abVal) // 0C
    {
    }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006899E0 XB1.2.1 ? PC1.2 0x006893B0 PC1.1 0x00673190 PC1.0 0x00673470 XB1.0 ?.
    bool IsLowPathTargetListEmpty();
    BSSimpleList<PathLowTarget*>* GetTargetList();
    // Destination radius.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006899D0 XB1.2.1 ? PC1.2 0x006893A0 PC1.1 0x00673130 PC1.0 0x00673410 XB1.0 ?.
    float GetDestRadius();
    // Whether the low path is down to its final target.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068A140 XB1.2.1 0x82441EB0 PC1.2 0x00689B10 PC1.1 0x00673910 PC1.0 0x00673C30 XB1.0 ?.
    bool IsCurrentLowTargetFinalTarget();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068A280 XB1.2.1 0x824420D0 PC1.2 0x00689C50 PC1.1 0x00673A50 PC1.0 0x00673D70 XB1.0 ?.
    void AddLowPathFinalTarget(const NiPoint3& aPoint);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068A160 XB1.2.1 ? PC1.2 0x00689B30 PC1.1 0x00673930 PC1.0 0x00673C50 XB1.0 ?.
    const NiPoint3& GetCurrentLowTargetCoord();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068A250 XB1.2.1 ? PC1.2 0x00689C20 PC1.1 0x00673A20 PC1.0 0x00673D40 XB1.0 ?.
    const NiPoint3& GetFinalLowTargetCoord();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068A190 XB1.2.1 0x82441ED8 PC1.2 0x00689B60 PC1.1 0x00673960 PC1.0 0x00673C80 XB1.0 ?.
    TESObjectCELL* GetCurrentLowTargetCell();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068A1A0 XB1.2.1 0x82441F40 PC1.2 0x00689B70 PC1.1 0x00673970 PC1.0 0x00673C90 XB1.0 ?.
    TESWorldSpace* GetCurrentLowTargetWorld();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068A110 XB1.2.1 ? PC1.2 0x00689AE0 PC1.1 0x006738E0 PC1.0 0x00673C00 XB1.0 ?.
    bool IsCurrentLowTargetRoadPoint();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068A1B0 XB1.2.1 ? PC1.2 0x00689B80 PC1.1 0x00673980 PC1.0 0x00673CA0 XB1.0 ?.
    TESObjectREFR* GetFirstReference();
    // Path space past the last door target of the low path.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068A1F0 XB1.2.1 ? PC1.2 0x00689BC0 PC1.1 0x006739C0 PC1.0 0x00673CE0 XB1.0 ?.
    TESForm* GetFinalLowTargetSpace();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068A180 XB1.2.1 ? PC1.2 0x00689B50 PC1.1 0x00673950 PC1.0 0x00673C70 XB1.0 ?.
    TESObjectREFR* GetCurrentLowTargetReference();
    // Sets the destination radius, using the default if negative.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068A9D0 XB1.2.1 ? PC1.2 0x0068A3A0 PC1.1 0x00673140 PC1.0 0x00673420 XB1.0 ?.
    void SetDestRadius(float afVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00689C10 XB1.2.1 0x82441370 PC1.2 0x006895E0 PC1.1 0x006733C0 PC1.0 0x006736A0 XB1.0 ?.
    void AdvanceLowPath();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068AE20 XB1.2.1 0x82442058 PC1.2 0x0068A7F0 PC1.1 0x006744F0 PC1.0 0x00674820 XB1.0 ?.
    void AdjustLowPathFinalTarget(const NiPoint3& aPoint);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068AB20 XB1.2.1 ? PC1.2 0x0068A4F0 PC1.1 0x00674220 PC1.0 0x00674550 XB1.0 ?.
    bool BuildLowPath(TESForm* apStartSpace, const NiPoint3& aStartCoord, TESForm* apEndSpace, const NiPoint3& aEndCoord, Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00689A60 XB1.2.1 0x82441108 PC1.2 0x00689430 PC1.1 0x00673210 PC1.0 0x006734F0 XB1.0 ?.
    void FillLowPathTargetsFromReferenceList(BSSimpleList<TESObjectREFR*>* apDoors);
    // Collects the reference of every reference-type low target into apRefs.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00689BB0 XB1.2.1 ? PC1.2 0x00689580 PC1.1 0x00673360 PC1.0 0x00673640 XB1.0 ?.
    void FillReferenceListFromLowPathTargets(BSSimpleList<TESObjectREFR*>* apRefList);
    // Cleans up the low path after it was built.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00689C60 XB1.2.1 0x82441770 PC1.2 0x00689630 PC1.1 0x00673410 PC1.0 0x006736F0 XB1.0 ?.
    void RemoveRedundantSpaceChanges();
    // Finds a reference low target (or the linked door of one) in apWorld or its child worlds.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068A890 XB1.2.1 0x82442B68 PC1.2 0x0068A260 PC1.1 0x00673FE0 PC1.0 0x00674310 XB1.0 ?.
    TESObjectREFR* FindWorldSpaceDoor(TESWorldSpace* apWorld, bool abNearestTarget);
    // Whether the actor reached the current low target.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068ABA0 XB1.2.1 0x82441428 PC1.2 0x0068A570 PC1.1 0x006742A0 PC1.0 0x006745D0 XB1.0 ?.
    bool MoveActorToNextLowPathStep(Actor* apActor);
    // Builds a debug node showing the low path.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00689F00 XB1.2.1 0x82441C60 PC1.2 0x006898D0 PC1.1 0x006736B0 PC1.0 0x006739D0 XB1.0 ?.
    class NiNode* DrawCurrentLowPath(Actor* apActor);

    // Default destination radius.

protected:
    BSSimpleList<PathLowTarget*> LowPathTargets; // 04. Name src: OR PDB
    float fDestRadius;              // 0C. Name src: OR PDB
    bool bTempPath;                 // 10. Name src: OR PDB
    bool bFailedPathfinding;        // 11. Name src: OR PDB
public:
    UInt16 pad12;                   // 12. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsTempPath() { return bTempPath; }
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline BSSimpleList<PathLowTarget*>* PathLow::GetLowPathTargetList()
{
    return &LowPathTargets;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& PathLowTarget::GetCoord()
{
    if (IsCoord() && pTargetRef)
        return *(NiPoint3*)this->pTargetRef;
    return NiPoint3::ZERO;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool PathLowTarget::IsCoord()
{
    return cType == 1;
}

#endif
