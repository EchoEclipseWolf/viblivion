// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/TESTrapListener.h).
#ifndef TESSHARED_TESTRAPLISTENER_H
#define TESSHARED_TESTRAPLISTENER_H

#include "BSHavok/bhkWorld.h"
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/collector/pointcollector/hkRootCdPoint.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkmath/hkMath.h>
#include "SDK/BSMemory/AlignedNew16.h"
#include "TESShared/TESObjectREFR.h"
#include "Types.h"
#include "BSHavok/bhkCharacterListener.h"

// Trap and trigger list nodes. Names and layout src: OR PDB
// Type location src: OR PDB.
// CLASS TTNode. Name src: OR PDB
class TTNode
{
    friend class TESTrapListener;
    friend class TrapEntry;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TTNode(TESObjectREFR* apRef, const hkCollidable* apCollidable)
    {
        iFlags = 0;
        pNext = 0;
        pCollidable = apCollidable;
        pRef = apRef;
    }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TTNode* QNext() { return pNext; }
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetNext(TTNode* apNext) { pNext = apNext; }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlags(UInt32 auiFlags, bool abSet)
    {
        if (abSet)
            iFlags |= auiFlags;
        else
            iFlags &= ~auiFlags;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFlags(UInt32 auiMask) { return iFlags & auiMask; }
    // Unlinks this node from the list and returns the new head.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00536980 XB1.2.1 ? PC1.2 0x00536870 PC1.1 0x0052B3A0 PC1.0 0x0052B8E0 XB1.0 ?.
    TTNode* RemoveFromList(TTNode* apHead);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* QReference() { return pRef; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkCollidable* QCollidable() { return pCollidable; }
    // Finds the node of a collidable from this one on.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TTNode* GetEntry(const hkCollidable* apCollidable);
    // Name src: OR PDB
    TTNode* GetEntry(TESObjectREFR*);

protected:
    UInt32 iFlags;                      // 00. Name src: OR PDB
    TTNode* pNext;                      // 04. Name src: OR PDB
    const hkCollidable* pCollidable;    // 08. Name src: OR PDB
    TESObjectREFR* pRef;                // 0C. Name src: OR PDB
};

// A target hit by a trap.
// CLASS TargetEntry. Name src: OR PDB
class __declspec(align(16)) TargetEntry : public TTNode
{
public:
    // Enum src: OR PDB
    // Type location src: OR PDB.
    enum TARGET_FLAGS
    {
        TGE_HIT = 1,
    };
    // Name src: OR PDB
    void Run(class TrapEntry* apTrap);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TargetEntry(TESObjectREFR* apRef, const hkCollidable* apCollidable) : TTNode(apRef, apCollidable)
    {
        eMaterialAtHit = MT_INVALID;
        PositionAtHit.setZero4();
        VelocityAtHit.setZero4();
    }
    NEW_DELETE_ALIGNED16

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TargetEntry* QNextEntry() { return static_cast<TargetEntry*>(pNext); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TargetEntry* GetTargetEntry(const hkCollidable* apCollidable)
    {
        return static_cast<TargetEntry*>(GetEntry(apCollidable));
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TargetEntry* GetTargetEntry(TESObjectREFR* apRef)
    {
        TargetEntry* pEntry = this;
        while (pEntry && pEntry->pRef != apRef)
            pEntry = pEntry->QNextEntry();
        return pEntry;
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetHit(bool abHit) { SetFlags(1, abHit); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QHit() { return GetFlags(1) != 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPositionAtHit(const hkVector4& arPosition) { PositionAtHit = arPosition; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetVelocityAtHit(const hkVector4& arVelocity) { VelocityAtHit = arVelocity; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMaterialAtHit(const MATERIAL_TYPE aeMaterial) { eMaterialAtHit = aeMaterial; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkVector4& QPositionAtHit() { return PositionAtHit; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkVector4& QVelocityAtHit() { return VelocityAtHit; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MATERIAL_TYPE QMaterialAtHit() { return eMaterialAtHit; }

protected:
    hkVector4 PositionAtHit;            // 10
    hkVector4 VelocityAtHit;            // 20
    MATERIAL_TYPE eMaterialAtHit;              // 30 MATERIAL_TYPE
};

// A trap and the targets it hits.
// Type location src: FNV PDB.
// CLASS TrapEntry. Name src: OR PDB
class TrapEntry : public TTNode
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum TRAP_FLAGS
    {
        TE_NOTUSED = 0,
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Run();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TrapEntry(TESObjectREFR* apRef, const hkCollidable* apCollidable) : TTNode(apRef, apCollidable)
    {
        pTargets = 0;
    }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~TrapEntry();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveTarget(TESObjectREFR* apTarget) { RemoveTargetEntry(GetTargetEntry(apTarget)); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00536B30 XB1.2.1 ? PC1.2 0x00536A50 PC1.1 0x0052B550 PC1.0 0x0052BAC0 XB1.0 ?.
    TargetEntry* AddTarget(TESObjectREFR* apTarget, const hkCollidable* apCollidable, UInt32 auiFlags);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TrapEntry* QNextEntry() { return static_cast<TrapEntry*>(pNext); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TrapEntry* GetTrapEntry(const hkCollidable* apCollidable)
    {
        return static_cast<TrapEntry*>(GetEntry(apCollidable));
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005369B0 XB1.2.1 ? PC1.2 0x005368A0 PC1.1 0x0052B3D0 PC1.0 0x0052B910 XB1.0 ?.
    TrapEntry* GetTrapEntry(TESObjectREFR* apRef);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TargetEntry* GetTargetEntry(const hkCollidable* apCollidable) { return pTargets->GetTargetEntry(apCollidable); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TargetEntry* GetTargetEntry(TESObjectREFR* apRef) { return pTargets->GetTargetEntry(apRef); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TargetEntry* QTargetEntryList() { return pTargets; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005369D0 XB1.2.1 ? PC1.2 0x005368C0 PC1.1 0x0052B3F0 PC1.0 0x0052B930 XB1.0 ?.
    inline void EmptyList();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00536A10 XB1.2.1 ? PC1.2 0x00536900 PC1.1 0x0052B430 PC1.0 0x0052B970 XB1.0 ?.
    void RemoveTargetEntry(TargetEntry* apTarget);

    TargetEntry* pTargets;              // 10. Name src: OR PDB
};

// A trigger phantom and its reference.
// Type location src: OR PDB.
// CLASS TriggerEntry. Name src: OR PDB
class TriggerEntry : public TTNode
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TriggerEntry(TESObjectREFR* apRef, const hkCollidable* apCollidable) : TTNode(apRef, apCollidable) {}

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TriggerEntry* QNextEntry() { return static_cast<TriggerEntry*>(pNext); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TriggerEntry* GetTrapEntry(TESObjectREFR* apRef)
    {
        TriggerEntry* pEntry = this;
        while (pEntry && pEntry->pRef != apRef)
            pEntry = pEntry->QNextEntry();
        return pEntry;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TriggerEntry* GetTriggerEntry(const hkCollidable* apCollidable)
    {
        return static_cast<TriggerEntry*>(GetEntry(apCollidable));
    }
    // Runs the trap scripts of the references touching the trigger phantom.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00537020 XB1.2.1 0x8228B4F0 PC1.2 0x00536F00 PC1.1 0x0052BB90 PC1.0 0x0052C100 XB1.0 ?.
    bool Update(float afDelta);
};

// Type location src: OR PDB.
// CLASS TESTrapListener. Name src: EXE
class TESTrapListener : public bhkTrapListener
{
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void entityAddedCallback(hkEntity* apEntity);
public:
    // FUNCTION PC1.2.1 0x00536E10 XB1.2.1 ? PC1.2 0x00536CF0 PC1.1 0x0052B7E0 PC1.0 0x0052BD50 XB1.0 ?.
    TESTrapListener();
    // FUNCTION PC1.2.1 0x00537480 XB1.2.1 ? PC1.2 0x00537360 PC1.1 0x0052B940 PC1.0 0x0052BEB0 XB1.0 ?.
    virtual ~TESTrapListener();
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00537580 XB1.2.1 0x8228BE20 PC1.2 0x00537460 PC1.1 0x0052BA30 PC1.0 0x0052BFA0 XB1.0 ?.
    virtual void entityRemovedCallback(hkEntity* apEntity);
public:
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00537630 XB1.2.1 0x8228C250 PC1.2 0x00537510 PC1.1 0x0052C090 PC1.0 0x0052C600 XB1.0 ?.
    virtual void Update(float afDelta);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00536A70 XB1.2.1 0x8228BF70 PC1.2 0x00536960 PC1.1 0x0052B490 PC1.0 0x0052B9D0 XB1.0 ?.
    virtual void phantomAddedCallback(hkPhantom* phantom);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00536D80 XB1.2.1 0x8228BED8 PC1.2 0x00536CA0 PC1.1 0x0052B790 PC1.0 0x0052BD00 XB1.0 ?.
    virtual void phantomRemovedCallback(hkPhantom* phantom);

public:
    // Frees both lists.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00536E50 XB1.2.1 ? PC1.2 0x00536D30 PC1.1 0x0052B820 PC1.0 0x0052BD90 XB1.0 ?.
    void EmptyList();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00536D30 XB1.2.1 0x8228C108 PC1.2 0x00536C50 PC1.1 0x0052B740 PC1.0 0x0052BCB0 XB1.0 ?.
    void RemoveTrapEntry(TrapEntry* entry);
public:
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00536EE0 XB1.2.1 ? PC1.2 0x00536DC0 PC1.1 0x0052B8B0 PC1.0 0x0052BE20 XB1.0 ?.
    void RemoveTargetFromTrap(TrapEntry* apTrap, TESObjectREFR* apTarget);
public:
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00536BC0 XB1.2.1 ? PC1.2 0x00536AE0 PC1.1 0x0052B5E0 PC1.0 0x0052BB50 XB1.0 ?.
    TrapEntry* AddTrap(TESObjectREFR* apTrap, const hkCollidable* apCollidable);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005374F0 XB1.2.1 ? PC1.2 0x005373D0 PC1.1 0x0052B9A0 PC1.0 0x0052BF10 XB1.0 ?.
    void RemoveTarget(TESObjectREFR* ref);

    // Trap listener of the world a reference is in.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00536F20 XB1.2.1 0x8228C1E8 PC1.2 0x00536E00 PC1.1 0x0052B8F0 PC1.0 0x0052BE60 XB1.0 ?.
    static TESTrapListener* GetListener(TESObjectREFR* apTrap);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00536C30 XB1.2.1 0x8228BB80 PC1.2 0x00536B50 PC1.1 0x0052B650 PC1.0 0x0052BBC0 XB1.0 ?.
    TrapEntry* AddTrapTargetPair(const hkRootCdPoint& arPoint, TESObjectREFR* apTrap, TESObjectREFR* apTarget, UInt32 aiFlags);
    // Whether the trap already touches the target.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005375F0 XB1.2.1 ? PC1.2 0x005374D0 PC1.1 0x0052BAA0 PC1.0 0x0052C010 XB1.0 ?.
    bool RemoveTargetFromTrap(const hkCollidable* apTrap, TESObjectREFR* apTarget);
    // Whether a reference currently touches a trap of this listener.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00536AE0 XB1.2.1 ? PC1.2 0x005369D0 PC1.1 0x0052B500 PC1.0 0x0052BA40 XB1.0 ?.
    bool IsCurrentTrigger(TESObjectREFR* apRef);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005376E0 XB1.2.1 0x8228C008 PC1.2 0x005375C0 PC1.1 0x0052C000 PC1.0 0x0052C570 XB1.0 ?.
    static bool TrapAddedCallback(const hkRootCdPoint& arPoint, HKTRAP_ACTION aeAction);
public:
    // Installs TrapAddedCallback as the trap collision callback.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00537760 XB1.2.1 ? PC1.2 0x00537640 PC1.1 0x0052C080 PC1.0 0x0052C5F0 XB1.0 ?.
    static void InitCallback();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TrapEntry* QTrapEntryList() { return pTraps; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TrapEntry* FindTrap(TESObjectREFR* apTrap) { return pTraps->GetTrapEntry(apTrap); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TrapEntry* GetTrapEntry(TESObjectREFR* apTrap) { return FindTrap(apTrap); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TargetEntry* GetTargetList(TESObjectREFR* apTrap)
    {
        TrapEntry* pEntry = FindTrap(apTrap);
        return pEntry ? pEntry->QTargetEntryList() : 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void RemoveTrap(TESObjectREFR* apTrap)
    {
        RemoveTrapEntry(FindTrap(apTrap));
        RemoveTarget(apTrap);
    }

protected:
    TrapEntry* pTraps;                  // 18. Name src: OR PDB
    TriggerEntry* pTriggers;            // 1C. Name src: OR PDB
};

// Finds the node of a collidable from this one on.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TTNode* TTNode::GetEntry(const hkCollidable* apCollidable)
{
    TTNode* pn = this;
    while (pn && pn->pCollidable != apCollidable)
        pn = pn->pNext;
    return pn;
}

#endif
