// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/dispatch/broadphase/hkBroadPhaseListener.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_DISPATCH_BROADPHASE_HKBROADPHASELISTENER_H
#define HK_SDK_PHYSICS_HKCOLLIDE_DISPATCH_BROADPHASE_HKBROADPHASELISTENER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkTypedBroadPhaseHandlePair;

// Type location src: TDU PDB.
// CLASS hkBroadPhaseListener. Name src: TDU PDB
class hkBroadPhaseListener : public hkReferencedObject
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_BROAD_PHASE)
    virtual ~hkBroadPhaseListener() {}
    virtual void addCollisionPair(hkTypedBroadPhaseHandlePair&) = 0;
    virtual void removeCollisionPair(hkTypedBroadPhaseHandlePair&) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBroadPhaseListener() {}
};


#endif
