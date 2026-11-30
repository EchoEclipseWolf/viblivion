// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/bhkCharacterListenerArrow.h).
#ifndef OBLIVION_BHKCHARACTERLISTENERARROW_H
#define OBLIVION_BHKCHARACTERLISTENERARROW_H

#include "BSHavok/bhkCharacterController.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"

// CLASS bhkCharacterListenerArrow. Name src: EXE
class ArrowProjectile;
class hkCollidable;
class hkVector4;
class TESObjectREFR;
// Type location src: OR PDB.
class bhkCharacterListenerArrow : public bhkCharacterController
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822197B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static TESObjectREFR* GetObjectREFR(const hkCollidable* apCollidable);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D950 XB1.2.1 0x8239E820 PC1.2 0x0060D760 PC1.1 0x005FD4E0 PC1.0 0x005FD5F0 XB1.0 ?.
    static void ProcessCollision(ArrowProjectile* apProjectile, const hkCollidable* apCollidee, const hkVector4& aContactPoint, const hkVector4& aContactNormal);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void* operator new(size_t uiSize)
    {
        char* pRaw = (char*)g_formHeap.AllocateMemory(uiSize + 0x10, 1);
        UInt8 ucPad = 0x10 - ((UInt8)(uintptr_t)pRaw & 0xF);
        pRaw += ucPad;
        pRaw[-1] = ucPad;
        return pRaw;
    }
    // Name src: inferred. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline void operator delete(void* Ptr)
    {
        if (Ptr)
            g_formHeap.FreeIfNotNull((UInt8*)Ptr - ((UInt8*)Ptr)[-1]);
    }

    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D8B0 XB1.2.1 ? PC1.2 0x0060D6F0 PC1.1 0x005FD480 PC1.0 0x005FD550 XB1.0 ?.
    bhkCharacterListenerArrow(bhkCharacterControllerCinfo* arInfo, ArrowProjectile* apProjectile);
    // Hands the contact event to ProcessCollision when the owner object is not flagged.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060DBB0 XB1.2.1 0x8239EBF8 PC1.2 0x0060D9C0 PC1.1 0x005FD730 PC1.0 0x005FD840 XB1.0 ?.
    virtual void contactPointAddedCallback(const hkRootCdPoint& point);
    // Listener overrides (vtable at +1F0). The constraint pass is the one bhkCharacterListenerSpell shares; the
    // contact-removed and interaction callbacks are the shared empty stubs.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060DBF0 XB1.2.1 0x82447940 PC1.2 0x0068EE90 PC1.1 0x006788F0 PC1.0 0x00678B30 XB1.0 ?.
    virtual void processConstraintsCallback(const hkArray<hkRootCdPoint>& arManifold, hkSimplexSolverInput& arInput);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void contactPointRemovedCallback(const hkRootCdPoint& arPoint);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void characterInteractionCallback(hkCharacterProxy* apProxy, hkCharacterProxy* apOtherProxy, const hkContactPoint& arContact);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void objectInteractionCallback(hkCharacterProxy* apProxy, const hkCharacterObjectInteractionEvent& arEvent, hkCharacterObjectInteractionResult& arResult);
private:
    ArrowProjectile* pProj; // 3D0. Name src: OR PDB
};

#endif
