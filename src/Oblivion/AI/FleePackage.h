// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/FleePackage.h).
#ifndef OBLIVION_FLEEPACKAGE_H
#define OBLIVION_FLEEPACKAGE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/Package.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"

class TESObjectREFR;
class NiPoint3;

class TESForm;

class Actor;

// Package of an actor fleeing combat.
// Type location src: OR PDB.
// CLASS FleePackage. Name src: EXE
class FleePackage : public TESPackage
{
    friend class Actor;
    friend class HighProcess;
    friend class MiddleHighProcess;
    friend class ProcessLists;
public:
    // Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00627490 XB1.2.1 0x823BE838 PC1.2 0x00627220 PC1.1 0x00616980 PC1.0 0x00616B20 XB1.0 ?.
    FleePackage(Actor* apActor, TESObjectCELL* apCell, TESObjectREFR* apRef);
    // FUNCTION PC1.2.1 0x00626C50 XB1.2.1 ? PC1.2 0x006269E0 PC1.1 0x00615810 PC1.0 0x006159B0 XB1.0 ?.
    virtual ~FleePackage();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00626C90 XB1.2.1 ? PC1.2 0x00626A20 PC1.1 0x00615F20 PC1.0 0x006160C0 XB1.0 ?.
    void AddPursuingActor(Actor* apActor);
    // Drops the pursuers that stopped chasing.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00626CC0 XB1.2.1 0x823BF998 PC1.2 0x00626A50 PC1.1 0x00615700 PC1.0 0x006158A0 XB1.0 ?.
    static bool EvaluateReferenceforTeleportDoor(TESObjectREFR* apRef, intptr_t aiFilterData);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00626DE0 XB1.2.1 0x823BFBA8 PC1.2 0x00626B70 PC1.1 0x00616220 PC1.0 0x006163C0 XB1.0 ?.
    void CheckForCombatStatusofList();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00627FF0 XB1.2.1 0x823BFB10 PC1.2 0x00627D80 PC1.1 0x006161C0 PC1.0 0x00616360 XB1.0 ?.
    void FindGuardFriend(Actor* apActor);
    // Whether the actor should stop fleeing.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00626E60 XB1.2.1 ? PC1.2 0x00626BF0 PC1.1 0x006162A0 PC1.0 0x00616440 XB1.0 ?.
    bool ShouldShutDown();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00627680 XB1.2.1 0x823BEAC8 PC1.2 0x00627410 PC1.1 0x00615830 PC1.0 0x006159D0 XB1.0 ?.
    NiPoint3 CalculateFleePointInterior(Actor* apActor, Actor* aptarget, bool abusedoor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006279A0 XB1.2.1 0x823BEF58 PC1.2 0x00627730 PC1.1 0x00615B40 PC1.0 0x00615CE0 XB1.0 ?.
    NiPoint3 CalculateFleePointExterior(Actor* apActor, Actor* aptarget, bool abusedoor);
    // Return the actor to flee from.
    // Actors that are disabled or dead are removed from the list.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00628140 XB1.2.1 0x823BF490 PC1.2 0x00627ED0 PC1.1 0x00616B70 PC1.0 0x00616D10 XB1.0 ?.
    Actor* GetClosesActor(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00627D60 XB1.2.1 0x823BF598 PC1.2 0x00627AF0 PC1.1 0x00615F50 PC1.0 0x006160F0 XB1.0 ?.
    void RemovePursingActor(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00626EA0 XB1.2.1 0x823BFC90 PC1.2 0x00626C30 PC1.1 0x006162E0 PC1.0 0x00616480 XB1.0 ?.
    virtual UInt16 GetSaveSize();                           // 37
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00626F70 XB1.2.1 0x823BFD60 PC1.2 0x00626D00 PC1.1 0x006163B0 PC1.0 0x00616550 XB1.0 ?.
    virtual void SaveGame();                                // 38
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00627190 XB1.2.1 0x823BFFC0 PC1.2 0x00626F20 PC1.1 0x006165D0 PC1.0 0x00616770 XB1.0 ?.
    virtual void LoadGame();                                // 39
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00628050 XB1.2.1 0x823C0200 PC1.2 0x00627DE0 PC1.1 0x00616890 PC1.0 0x00616A30 XB1.0 ?.
    virtual void InitLoadGame();                            // 3A

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3 GetFleePoint() { return pFleePoint; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ModFleeTimer(float afDelta) { fFleeTimer += afDelta; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsFleeListEmpty() { return pActorList.IsEmpty(); }

    bool bevaluatepoint;                    // 3C. Name src: OR PDB
private:
    bool bcombat;                    // 3D. Name src: OR PDB
public:
    UInt16 pad3E;                   // 3E. Name src: inferred
private:
    NiPoint3 pFleePoint;                 // 40 destination. Name src: OR PDB
    float fFleeTimer;                    // 4C. Name src: OR PDB
    bool bFleeSucceeded;                    // 50. Name src: OR PDB
public:
    UInt8 pad51;                    // 51. Name src: inferred
    UInt16 pad52;                   // 52. Name src: inferred
private:
    BSSimpleList<Actor*> pActorList;   // 54 actors, form IDs until resolved. Name src: OR PDB
    TESObjectREFR* pTeleportDoor;                 // 5C reference. Name src: OR PDB
    Actor* pActorRunTo;                 // 60 actor. Name src: OR PDB
    bool bknowstarget;                    // 64. Name src: OR PDB
    bool busehorse;                    // 65. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00627DD0 XB1.2.1 0x823BF680 PC1.2 0x00627B60 PC1.1 0x00615FC0 PC1.0 0x00616160 XB1.0 ?.
    static bool EvaluateReferenceforGuardorFriend(TESObjectREFR* apRef, intptr_t aiFilterData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00626C10 XB1.2.1 ? PC1.2 0x006269A0 PC1.1 0x006156C0 PC1.0 0x00615860 XB1.0 ?.
    void PickRandomFleePoint(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* GetTeleportDoor();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetFleeTimer() { return fFleeTimer; }
    bool GetFleeSucceeded();
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetKnowsTarget() { return bknowstarget; }
};

#endif
