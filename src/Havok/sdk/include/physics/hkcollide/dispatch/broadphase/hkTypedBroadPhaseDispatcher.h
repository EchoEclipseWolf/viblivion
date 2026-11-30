// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkTypedBroadPhaseDispatcher.obj).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_DISPATCH_BROADPHASE_HKTYPEDBROADPHASEDISPATCHER_H
#define HK_SDK_PHYSICS_HKCOLLIDE_DISPATCH_BROADPHASE_HKTYPEDBROADPHASEDISPATCHER_H
#include <hkbase/hkBase.h>
#include <hkinternal/collide/broadphase/hkBroadPhaseHandlePair.h>
class hkCollidableCollidableFilter;

class hkTypedBroadPhaseHandle;
class hkBroadPhaseListener;

// Type location src: inferred.
class hkTypedBroadPhaseHandlePair : public hkBroadPhaseHandlePair
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkTypedBroadPhaseHandle* getElementA() const { return reinterpret_cast<hkTypedBroadPhaseHandle*>(m_a); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkTypedBroadPhaseHandle* getElementB() const { return reinterpret_cast<hkTypedBroadPhaseHandle*>(m_b); }
};

// Type location src: TDU PDB.
class hkTypedBroadPhaseDispatcher
{
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO, hkTypedBroadPhaseDispatcher)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D8450 XB1.2.1 0x827EF198 PC1.2 0x00730690 PC1.1 0x007C1920 PC1.0 0x007C18A0 XB1.0 ?.
    hkTypedBroadPhaseDispatcher();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D8350 XB1.2.1 ? PC1.2 0x007305C0 PC1.1 0x007C1850 PC1.0 0x007C17D0 XB1.0 ?.
    ~hkTypedBroadPhaseDispatcher();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D8370 XB1.2.1 0x827EF060 PC1.2 0x007305E0 PC1.1 0x007C1870 PC1.0 0x007C17F0 XB1.0 ?.
    void addPairs(hkTypedBroadPhaseHandlePair* newPairs, int numNewPairs, const hkCollidableCollidableFilter* filter) const;
    static void removeDuplicates(hkArray<hkTypedBroadPhaseHandlePair>& a, hkArray<hkTypedBroadPhaseHandlePair>& b);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D83E0 XB1.2.1 0x827EF128 PC1.2 0x00730650 PC1.1 0x007C18E0 PC1.0 0x007C1860 XB1.0 ?.
    void removePairs(hkTypedBroadPhaseHandlePair* deletedPairs, int numDeletedPairs) const;
    // Name src: TDU PDB; body: 5.1 hkpTypedBroadPhaseDispatcher.inl.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setBroadPhaseListener(hkBroadPhaseListener* listener, int typeA, int typeB) { m_broadPhaseListeners[typeA][typeB] = listener; }
    hkBroadPhaseListener* m_broadPhaseListeners[8][8];  // +0x0. Name src: inferred
    hkBroadPhaseListener* m_nullBroadPhaseListener;  // +0x100 (owned; default for every table slot). Name src: inferred
};

#endif
