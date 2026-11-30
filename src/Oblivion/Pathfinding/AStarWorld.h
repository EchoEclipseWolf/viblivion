// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/AStarWorld.h).
#ifndef TESSHARED_ASTARWORLD_H
#define TESSHARED_ASTARWORLD_H

#include "Types.h"

class TESObjectREFR;
class TESForm;
class NiPoint3;
class Actor;
template <class T> class BSSimpleList;template <class T> class NiTList;
class AStarWorldNode;
class AStarWorldNodeList;
template <class Key, class Value> class NiTPointerMap;
class BSCriticalSection;

// Pathing world: the map of load doors used for cross-cell paths.
// Type location src: OR PDB.
// CLASS AStarWorld. Name src: OR PDB
class AStarWorld
{
protected:
    // GLOBAL PC1.2.1 0x00B1545C XB1.2.1 ? PC1.2 0x00B1545C PC1.1 0x00AD5B8C PC1.0 0x00AC059C XB1.0 ?. Name src: OR PDB
    static float fBestVal;
private:
    // GLOBAL PC1.2.1 0x00B3BE80 XB1.2.1 0x82AF3600 PC1.2 0x00B3BE80 PC1.1 0x00AFE780 PC1.0 0x00AE4F80 XB1.0 ?. Name src: OR PDB
    static BSCriticalSection LowPathCritSection;
protected:
    // GLOBAL PC1.2.1 0x00B3BE2C XB1.2.1 ? PC1.2 0x00B3BE2C PC1.1 0x00AFE800 PC1.0 0x00AE4F18 XB1.0 ?. Name src: OR PDB
    static NiPoint3 EndCoord;
protected:
    // GLOBAL PC1.2.1 0x00B3BE20 XB1.2.1 ? PC1.2 0x00B3BE20 PC1.1 0x00AFE82C PC1.0 0x00AE5000 XB1.0 ?. Name src: OR PDB
    static NiPoint3 StartCoord;
protected:
    // GLOBAL PC1.2.1 0x00B3BE10 XB1.2.1 ? PC1.2 0x00B3BE10 PC1.1 0x00AFE710 PC1.0 0x00AE4F10 XB1.0 ?. Name src: OR PDB
    static TESForm* pEndSpace;
protected:
    // GLOBAL PC1.2.1 0x00B3BE0C XB1.2.1 ? PC1.2 0x00B3BE0C PC1.1 0x00AFE70C PC1.0 0x00AE4F0C XB1.0 ?. Name src: OR PDB
    static TESForm* pStartSpace;
protected:
    // GLOBAL PC1.2.1 0x00B3BE08 XB1.2.1 ? PC1.2 0x00B3BE08 PC1.1 0x00AFE708 PC1.0 0x00AE4F08 XB1.0 ?. Name src: OR PDB
    static Actor* pActor;
    // GLOBAL PC1.2.1 0x00B3BE04 XB1.2.1 ? PC1.2 0x00B3BE04 PC1.1 0x00AFE704 PC1.0 0x00AE4F04 XB1.0 ?. Name src: OR PDB
    static AStarWorldNode* pBestNode;
    // GLOBAL PC1.2.1 0x00B3BE00 XB1.2.1 0x82AF1664 PC1.2 0x00B3BE00 PC1.1 0x00AFE700 PC1.0 0x00AE4F00 XB1.0 ?. Name src: OR PDB
    static NiTPointerMap<TESForm*, NiTPointerMap<TESForm*, BSSimpleList<AStarWorldNode*>*>*>* pSpaceMap;
protected:
    // GLOBAL PC1.2.1 0x00B3BE18 XB1.2.1 0x82AF35B0 PC1.2 0x00B3BE18 PC1.1 0x00AFE718 PC1.0 0x00A312E0 XB1.0 ?. Name src: OR PDB
    static BSSimpleList<AStarWorldNode*> NodeList;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067F5D0 XB1.2.1 0x82435380 PC1.2 0x0067EF60 PC1.1 0x00669270 PC1.0 0x006693F0 XB1.0 ?.
    static bool IsDoorInMap(TESObjectREFR* ref);
    // GLOBAL PC1.2.1 0x00B3BE16 XB1.2.1 ? PC1.2 0x00B3BE16 PC1.1 0x00AFE716 PC1.0 0x00AE4F16 XB1.0 ?. Name src: OR PDB
    static bool bAllowDisabledDoors;
    // GLOBAL PC1.2.1 0x00B3BE15 XB1.2.1 ? PC1.2 0x00B3BE15 PC1.1 0x00AFE715 PC1.0 0x00AE4F15 XB1.0 ?. Name src: OR PDB
    static bool bIgnoreMinimalUse;
    // GLOBAL PC1.2.1 0x00B3BE14 XB1.2.1 ? PC1.2 0x00B3BE14 PC1.1 0x00AFE714 PC1.0 0x00AE4F14 XB1.0 ?. Name src: OR PDB
    static bool bIgnoreLocks;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067F0A0 XB1.2.1 ? PC1.2 0x0067EA80 PC1.1 0x00668D90 PC1.0 0x00668EE0 XB1.0 ?.
    static bool GetIgnoringLocks();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067F0B0 XB1.2.1 ? PC1.2 0x0067EA90 PC1.1 0x00668DA0 PC1.0 0x00668EF0 XB1.0 ?.
    static void SetIgnoringLocks(bool abVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067F0C0 XB1.2.1 ? PC1.2 0x0067EAA0 PC1.1 0x00668DB0 PC1.0 0x00668F00 XB1.0 ?.
    static bool GetIgnoreMinimalUse();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067F0D0 XB1.2.1 ? PC1.2 0x0067EAB0 PC1.1 0x00668DC0 PC1.0 0x00668F10 XB1.0 ?.
    static void SetIgnoreMinimalUse(bool abVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067F0E0 XB1.2.1 ? PC1.2 0x0067EAC0 PC1.1 0x00668DD0 PC1.0 0x00668F20 XB1.0 ?.
    static bool GetAllowDisabledDoors();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067F0F0 XB1.2.1 ? PC1.2 0x0067EAD0 PC1.1 0x00668DE0 PC1.0 0x00668F30 XB1.0 ?.
    static void SetAllowDisabledDoors(bool abVal);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0067F340 XB1.2.1 0x82434FB0 PC1.2 0x0067ECD0 PC1.1 0x00668FE0 PC1.0 0x00669150 XB1.0 ?.
    static void RemoveDoorFromMap(TESObjectREFR* apDoor);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067FD70 XB1.2.1 0x82434D28 PC1.2 0x0067F720 PC1.1 0x006699D0 PC1.0 0x00669BC0 XB1.0 ?.
    static void AddNodeToMap(AStarWorldNode* apNode);
public:
    // Creates the load door map on first use.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067FCF0 XB1.2.1 0x82434848 PC1.2 0x0067F6A0 PC1.1 0x00669960 PC1.0 0x00669B50 XB1.0 ?.
    static void Initialize();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void InitAStarData(TESForm* apStartSpace, const NiPoint3& aStartCoord, TESForm* apEndSpace, const NiPoint3& aEndCoord, Actor* apActor);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00680110 XB1.2.1 0x824354C8 PC1.2 0x0067FAA0 PC1.1 0x00669D60 PC1.0 0x00669EF0 XB1.0 ?.
    static bool BuildFullPath(TESForm* apStartSpace, const NiPoint3& aStartCoord, TESForm* apEndSpace, const NiPoint3& aEndCoord, BSSimpleList<TESObjectREFR*>* apOutList, Actor* apActor);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067F690 XB1.2.1 0x824357D8 PC1.2 0x0067F020 PC1.1 0x00669330 PC1.0 0x006694B0 XB1.0 ?.
    static void EvaluateNodesForStartSpace(AStarWorldNodeList* apOutList);
    // Opens the neighbours of a node reached through a teleport.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067F830 XB1.2.1 0x82435B08 PC1.2 0x0067F1C0 PC1.1 0x006694C0 PC1.0 0x00669640 XB1.0 ?.
    static void EvaluateNodesForSpace(TESForm* apSpace, AStarWorldNode* apParent, AStarWorldNodeList* apOpenList);
public:
    // Adds an entry for a linked load door.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00680090 XB1.2.1 0x82434C60 PC1.2 0x0067FA20 PC1.1 0x00669CE0 PC1.0 0x00669E60 XB1.0 ?.
    static void AddDoorToMap(TESObjectREFR* apDoor);
    // Frees the load door map and every list in it.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067F180 XB1.2.1 0x824348F0 PC1.2 0x0067EB10 PC1.1 0x00668E20 PC1.0 0x00668F90 XB1.0 ?.
    static void Release();
};

#endif
