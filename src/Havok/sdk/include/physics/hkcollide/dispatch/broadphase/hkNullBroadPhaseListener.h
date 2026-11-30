// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkNullBroadPhaseListener.obj).
// The do-nothing listener the typed dispatcher puts in every table slot. Name src: Havok 4.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_DISPATCH_BROADPHASE_HKNULLBROADPHASELISTENER_H
#define HK_SDK_PHYSICS_HKCOLLIDE_DISPATCH_BROADPHASE_HKNULLBROADPHASELISTENER_H
#include <hkbase/hkBase.h>
#include <hkcollide/dispatch/broadphase/hkBroadPhaseListener.h>

// Type location src: TDU PDB.
class hkNullBroadPhaseListener : public hkBroadPhaseListener
{
public:
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void addCollisionPair(hkTypedBroadPhaseHandlePair& pair) {}
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void removeCollisionPair(hkTypedBroadPhaseHandlePair& pair) {}
};

#endif
