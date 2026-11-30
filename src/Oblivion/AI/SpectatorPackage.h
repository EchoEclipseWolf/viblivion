// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/SpectatorPackage.h).
#ifndef OBLIVION_SPECTATORPACKAGE_H
#define OBLIVION_SPECTATORPACKAGE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/Package.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Oblivion/AI/LipSyncBackgroundManager.h"
#include "TESShared/Magic/MagicSystem.h"
#include "Types.h"
#include "Oblivion/AI/ReferenceProcessList.h"

// Member returned by SpectatorEvent::IsActorInEvent.
// Type location src: inferred.
// CLASS SpectatorEventActor. Name src: OR PDB
struct SpectatorEventActor
{
    Actor* pActor; // 00 Actor. Name src: OR PDB
    bool bBadGuy;       // 04. Name src: OR PDB
    UInt8 pad05[3];     // 05. Name src: inferred
    SInt32 iTeam;       // 08. Name src: OR PDB
};

// Group of the lists returned by AllSpectatorEvents::IsEventinSpectatorList.
// Type location src: OR PDB.
// CLASS SpectatorEvent. Name src: OR PDB
class SpectatorEvent
{
    friend class Character;
    friend class ProcessLists;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLookAtActor(Actor* a) { pLookatActor = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Actor* GetLookAtActor() { return pLookatActor; }
    // FUNCTION PC1.2.1 0x0067CBC0 XB1.2.1 0x82430450 PC1.2 0x0067C5A0 PC1.1 0x006659A0 PC1.0 0x00665AB0 XB1.0 ?.
    SpectatorEvent();
    void AddActorToEvent(Actor* apActor, bool abBadGuy, char aiTeam);
    void RemoveActorforEvent(Actor* apActor);
    // Removes every actor of the event.
    ~SpectatorEvent();
    SInt32 GetActorCount();
    // Name src: OR PDB
    SInt32 GetActorCount(char);
    // Name src: OR PDB
    SInt32 GetActorCount(bool);
    // Finds the actor; also gives how many actors on its side come before it.
    SpectatorEventActor* IsActorInEvent(Actor* apActor, SInt32* aiPos);

    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0067BA90 XB1.2.1 0x82430E60 PC1.2 0x0067B470 PC1.1 0x00665EA0 PC1.0 0x00665FB0 XB1.0 ?.
    void LoadGame();

    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0067B840 XB1.2.1 0x82430BF0 PC1.2 0x0067B220 PC1.1 0x00665C50 PC1.0 0x00665D60 XB1.0 ?.
    void SaveGame();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067B730 XB1.2.1 0x82430A98 PC1.2 0x0067B110 PC1.1 0x00665B60 PC1.0 0x00665C70 XB1.0 ?.
    UInt16 GetSaveSize();
    // Whether the watched event is still running.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067CC60 XB1.2.1 0x82430638 PC1.2 0x0067C640 PC1.1 0x00666D90 PC1.0 0x00666EA0 XB1.0 ?.
    bool IsEventStillActive();
    // True unless at least two actors take part. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsActorListEmpty();

    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0067BDD0 XB1.2.1 0x82431190 PC1.2 0x0067B7B0 PC1.1 0x006661A0 PC1.0 0x006662B0 XB1.0 ?.
    void InitLoadGame();

protected:
    BSSimpleList<SpectatorEventActor*>* pActorList; // 00. Name src: OR PDB
    Actor* pLookatActor;                // 04. Name src: OR PDB
    SpectatorPackage* pSpecPackage;             // 08. Name src: OR PDB
public:
    PTYPE eEventType;                    // 0C. Name src: OR PDB
    float fEventRadius;                   // 10. Name src: OR PDB
    NiPoint3 EventCenter;              // 14. Name src: OR PDB
    float fCommentTimer;                   // 20. Name src: OR PDB
    BSSimpleList<SpectatorEventActor*>* GetActorList();
};

// Member of ProcessLists at 0xB0 that groups actors.
// Type location src: OR PDB.
// CLASS AllSpectatorEvents. Name src: OR PDB
class AllSpectatorEvents
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00666290 PC1.0 0x006663A0 XB1.0 ?.
    AllSpectatorEvents() : pEvents(new BSSimpleList<SpectatorEvent*>) {}
    // FUNCTION PC1.2.1 0x0067BEC0 XB1.2.1 ? PC1.2 0x0067B8A0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~AllSpectatorEvents();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067CF00 XB1.2.1 0x82431320 PC1.2 0x0067C8E0 PC1.1 0x00667040 PC1.0 0x00667150 XB1.0 ?.
    void RemoveAllSpectatorEvents();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0067C000 XB1.2.1 0x82431610 PC1.2 0x0067B9E0 PC1.1 0x00666380 PC1.0 0x00666490 XB1.0 ?.
    UInt16 GetSaveSize();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0067C0D0 XB1.2.1 0x824316F8 PC1.2 0x0067BAB0 PC1.1 0x00666440 PC1.0 0x00666550 XB1.0 ?.
    void SaveGame();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0067D040 XB1.2.1 0x82431878 PC1.2 0x0067CA20 PC1.1 0x006665B0 PC1.0 0x006666C0 XB1.0 ?.
    void LoadGame();
    // Resolves the events after a load.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0067C230 XB1.2.1 ? PC1.2 0x0067BC10 PC1.1 0x00666860 PC1.0 0x00666970 XB1.0 ?.
    void InitLoadGame();

    // Return new lists, which the caller deletes.
    BSSimpleList<SpectatorEventActor*>* GetActorsOnTeam(Actor* apActor, PROCESS_TYPE aeProcessType);
    BSSimpleList<SpectatorEvent*>* IsEventinSpectatorList(PTYPE aetype, Actor* apActor);
    bool IsActorBadGuy(Actor* apActor);
    // Ends a spectator event.
    void RemoveEvent(SpectatorEvent* apevent);
    void AddEvent(SpectatorEvent* apevent);
    // Removes the actor's spectator events.
    void RemoveActor(Actor* apActor);

private:
    BSSimpleList<SpectatorEvent*>* pEvents; // 00. Name src: OR PDB
};

class SpectatorEvent;

class TESForm;

// Package of an actor watching a fight.
// Type location src: OR PDB.
// CLASS SpectatorPackage. Name src: EXE
class SpectatorPackage : public TESPackage
{
    friend class HighProcess;
    friend class ProcessLists;
public:
    // FUNCTION PC1.2.1 0x0067C260 XB1.2.1 ? PC1.2 0x0067BC40 PC1.1 0x006654F0 PC1.0 0x00665600 XB1.0 ?.
    SpectatorPackage(SpectatorEvent* apData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067B560 XB1.2.1 0x82432218 PC1.2 0x0067AF40 PC1.1 0x00665910 PC1.0 0x00665A20 XB1.0 ?.
    virtual void SaveGame();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067B5A0 XB1.2.1 0x82432290 PC1.2 0x0067AF80 PC1.1 0x00665950 PC1.0 0x00665A60 XB1.0 ?.
    virtual void LoadGame();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067B520 XB1.2.1 0x82431C38 PC1.2 0x0067AF00 PC1.1 0x00665580 PC1.0 0x00665690 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067B550 XB1.2.1 0x824321E8 PC1.2 0x0067AF30 PC1.1 0x00665900 PC1.0 0x00665A10 XB1.0 ?.
    virtual UInt16 GetSaveSize();                           // 37
    virtual ~SpectatorPackage() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067B5E0 XB1.2.1 0x82432300 PC1.2 0x0067AFC0 PC1.1 0x00665990 PC1.0 0x00665AA0 XB1.0 ?.
    virtual void InitLoadGame();                            // 3A

    // The x86 ABI exposes the return-value storage as this output pointer.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067C830 XB1.2.1 0x82432170 PC1.2 0x0067C210 PC1.1 0x00666A10 PC1.0 0x00666B20 XB1.0 ?.
    NiPoint3 GetEventCenter();
private:
    // Refreshes the watched position.
    void ComputeCenterPoint();
public:
    // Position to watch the event from.
    NiPoint3 GetMoveAwayPoint(Actor* apActor, bool abPathFailed);
    NiPoint3 GetDestinationPoint(Actor* apActor);
    void LookAtCombatant(Actor* apActor, bool arg);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067C6E0 XB1.2.1 0x82431FA8 PC1.2 0x0067C0C0 PC1.1 0x006657D0 PC1.0 0x006658E0 XB1.0 ?.
    void MakeCombatComment(Actor* apActor, bool bflag);

private:
    SpectatorEvent* pSpecEvent;           // 3C. Name src: OR PDB
    float fTimer;                   // 40. Name src: OR PDB
    NiPoint3 DestLoc;                // 44. Name src: OR PDB
    float fConversationTimer;                    // 50. Name src: OR PDB
};

#endif
