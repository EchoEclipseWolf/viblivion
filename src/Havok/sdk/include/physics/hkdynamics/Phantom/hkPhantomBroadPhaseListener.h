// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkPhantomBroadPhaseListener.obj).
// Forwards broadphase pair add/remove events to the overlapping-collidable bookkeeping of any phantom in the pair.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_UTIL_BROADPHASE_HKPHANTOMBROADPHASELISTENER_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_UTIL_BROADPHASE_HKPHANTOMBROADPHASELISTENER_H
#include <hkbase/hkBase.h>
#include <hkcollide/dispatch/broadphase/hkBroadPhaseListener.h>

// Type location src: TDU PDB.
class hkPhantomBroadPhaseListener : public hkBroadPhaseListener
{
public:
    hkPhantomBroadPhaseListener();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D94E0 XB1.2.1 0x827F0430 PC1.2 0x00731720 PC1.1 0x007C29B0 PC1.0 0x007C2930 XB1.0 ?.
    virtual void addCollisionPair(hkTypedBroadPhaseHandlePair& pair);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D9540 XB1.2.1 0x827F04E0 PC1.2 0x00731780 PC1.1 0x007C2A10 PC1.0 0x007C2990 XB1.0 ?.
    virtual void removeCollisionPair(hkTypedBroadPhaseHandlePair& pair);
};

#endif
