// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkEntityEntityBroadPhaseListener.obj).
// Creates / removes the narrow-phase agent of an entity-entity broadphase pair. Name src: TDU PDB.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_UTIL_BROADPHASE_HKENTITYENTITYBROADPHASELISTENER_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_UTIL_BROADPHASE_HKENTITYENTITYBROADPHASELISTENER_H
#include <hkbase/hkBase.h>
#include <hkcollide/dispatch/broadphase/hkBroadPhaseListener.h>

class hkWorld;

// Type location src: TDU PDB.
// CLASS hkEntityEntityBroadPhaseListener. Name src: TDU PDB
class hkEntityEntityBroadPhaseListener : public hkBroadPhaseListener
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008D8420 XB1.2.1 ? PC1.2 F0x00738C10 PC1.1 F0x0074C660 PC1.0 F0x007C8D60 XB1.0 ?.
    hkEntityEntityBroadPhaseListener(hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E09A0 XB1.2.1 0x827F9160 PC1.2 0x00738C40 PC1.1 0x007C8DA0 PC1.0 0x007C8D90 XB1.0 ?.
    virtual void addCollisionPair(hkTypedBroadPhaseHandlePair& pair);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E0A00 XB1.2.1 0x827F91C8 PC1.2 0x00738CA0 PC1.1 0x007C8E00 PC1.0 0x007C8DF0 XB1.0 ?.
    virtual void removeCollisionPair(hkTypedBroadPhaseHandlePair& pair);
    hkWorld* m_world;  // +0x8. Name src: inferred
};

#endif
