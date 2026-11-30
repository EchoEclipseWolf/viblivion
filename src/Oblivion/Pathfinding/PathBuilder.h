// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/PathBuilder.h).
#ifndef OBLIVION_PATHBUILDER_H
#define OBLIVION_PATHBUILDER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "TESShared/BackgroundLoader.h"
#include "Types.h"

class Actor;
struct PathingData;

template <> NiTPointerMap<Actor*, PathingData*>::~NiTPointerMap();
class NiPoint3;
class TESObjectCELL;
class TESWorldSpace;
class ThreadLock;

// Type location src: OR PDB.
// CLASS PathBuilder. Name src: EXE
class PathBuilder : public BackgroundLoader
{
protected:
    // GLOBAL PC1.2.1 0x00B3C000 XB1.2.1 0x82AF3680 PC1.2 0x00B3C000 PC1.1 0x00AFEA00 PC1.0 0x00AE5180 XB1.0 ?. Name src: OR PDB
    static ThreadLock PathBuilderThreadLock;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void PathBuildLockEnter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void PathBuildLockLeave();
public:
    // FUNCTION PC1.2.1 0x00683980 XB1.2.1 ? PC1.2 0x00683310 PC1.1 0x0066D570 PC1.0 0x0066D850 XB1.0 ?.
    virtual ~PathBuilder();
    // FUNCTION PC1.2.1 0x00682EF0 XB1.2.1 ? PC1.2 0x00682880 PC1.1 0x0066D450 PC1.0 0x0066D730 XB1.0 ?.
    PathBuilder();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006824F0 XB1.2.1 0x82439E78 PC1.2 0x00681E80 PC1.1 0x0066C0E0 PC1.0 0x0066C470 XB1.0 ?.
    virtual void BackgroundLoad();
public:
    // Creates the path builder singleton if it does not exist.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00683030 XB1.2.1 ? PC1.2 0x006829C0 PC1.1 0x0066D5F0 PC1.0 0x0066D8D0 XB1.0 ?.
    static void Initialize();
    // Deletes the path builder singleton.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00682430 XB1.2.1 ? PC1.2 0x00681DC0 PC1.1 0x0066C020 PC1.0 0x0066C3B0 XB1.0 ?.
    static void Release();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00682450 XB1.2.1 0x824399C0 PC1.2 0x00681DE0 PC1.1 0x0066C040 PC1.0 0x0066C3D0 XB1.0 ?.
    void BuildThePath(PathingData* apPath);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006826D0 XB1.2.1 0x82439878 PC1.2 0x00682060 PC1.1 0x0066C610 PC1.0 0x0066C8F0 XB1.0 ?.
    void RemovePathForActor(Actor* apActor);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00682500 XB1.2.1 0x82439E90 PC1.2 0x00681E90 PC1.1 0x0066C0F0 PC1.0 0x0066C480 XB1.0 ?.
    void BackgroundBuildBegin(PathingData* apPath);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BackgroundLoader::LoadStatus BackgroundBuildPoll();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void BackgroundBuildFinish();
public:
    // Flushed before saving.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00683490 XB1.2.1 0x82439CA8 PC1.2 0x00682E20 PC1.1 0x0066C8E0 PC1.0 0x0066CBC0 XB1.0 ?.
    void FinishCurrentPath();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00683420 XB1.2.1 ? PC1.2 0x00682DB0 PC1.1 0x0066D3C0 PC1.0 0x0066D6A0 XB1.0 ?.
    void UpdateBackgroundPathing();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006829C0 XB1.2.1 ? PC1.2 0x00682350 PC1.1 0x0066C950 PC1.0 0x0066CC30 XB1.0 ?.
    void StartNextPath();
    // Moves a finished path to the result map.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00682950 XB1.2.1 0x82439C20 PC1.2 0x006822E0 PC1.1 0x0066C870 PC1.0 0x0066CB50 XB1.0 ?.
    void HandlePathCompletion(PathingData* apData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006825C0 XB1.2.1 0x82438F78 PC1.2 0x00681F50 PC1.1 0x0066C1D0 PC1.0 0x0066C4B0 XB1.0 ?.
    bool ActorHasPathQueued(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00682640 XB1.2.1 ? PC1.2 0x00681FD0 PC1.1 0x0066C580 PC1.0 0x0066C860 XB1.0 ?.
    void AdjustFinalCoord(Actor* apActor, const NiPoint3& aCoord);
protected:
    // Clears the queued paths.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00683500 XB1.2.1 0x82438CD0 PC1.2 0x00682E90 PC1.1 0x0066CF20 PC1.0 0x0066D200 XB1.0 ?.
    void ClearData();
    friend class TESSaveLoadGame;
public:
    // Clones an actor reference.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006830B0 XB1.2.1 0x82439040 PC1.2 0x00682A40 PC1.1 0x0066C250 PC1.0 0x0066C530 XB1.0 ?.
    Actor* CreateLocalActorCopy(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006836E0 XB1.2.1 0x82439420 PC1.2 0x00683070 PC1.1 0x0066D120 PC1.0 0x0066D400 XB1.0 ?.
    void BuildPathForActor(Actor* apActor, TESObjectCELL* apDestInt, TESWorldSpace* apDestWorld, NiPoint3 aDestCoord, bool abImmediately);
    // Draws the pathing queues as debug text.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00682A90 XB1.2.1 ? PC1.2 0x00682420 PC1.1 0x0066CA40 PC1.0 0x0066CD20 XB1.0 ?.
    void DisplayBackgroundBuildDebugText(SInt32 aiLineHeight, SInt32* apLeftY, SInt32* apRightY);
    // Takes the result of the actor's queued path.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00682820 XB1.2.1 0x82439A90 PC1.2 0x006821B0 PC1.1 0x0066C750 PC1.0 0x0066CA30 XB1.0 ?.
    bool CheckPathForActor(Actor* apActor, bool& abOutSuccess);

protected:
    NiTPointerMap<Actor*, PathingData*> HighPathMap;      // 10. Name src: OR PDB
    NiTPointerMap<Actor*, PathingData*> PathMap;          // 20. Name src: OR PDB
    NiTPointerMap<Actor*, PathingData*> CompletedPathMap; // 30. Name src: OR PDB
    PathingData* pCurrentPath;          // 40. Name src: OR PDB
    PathingData* pDataBuilding;                // 44. Name src: OR PDB
};

#include "TESShared/ThreadLock.h"

// GLOBAL PC1.2.1 0x00B3BF80 XB1.2.1 0x82AF1688 PC1.2 0x00B3BF80 PC1.1 0x00AFE980 PC1.0 0x00AE5100 XB1.0 ?. Name src: OR PDB
extern PathBuilder* pPathBuilder;

#endif
