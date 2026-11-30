// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkinternal/collide/broadphase/hkBroadPhaseCastCollector.h).
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_BROADPHASE_HKBROADPHASECASTCOLLECTOR_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_BROADPHASE_HKBROADPHASECASTCOLLECTOR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkBroadPhaseHandle;

// Type location src: TDU PDB.
// CLASS hkBroadPhaseCastCollector. Name src: TDU PDB
class hkBroadPhaseCastCollector
{
public:
    // FUNCTION PC1.2.1 F0x00683BF0 XB1.2.1 ? PC1.2 F0x006835E0 PC1.1 F0x0066D6B0 PC1.0 F0x0066D990 XB1.0 ?.
    // FUNCTION PC1.2.1 F0x00683BF0 XB1.2.1 ? PC1.2 F0x006835E0 PC1.1 F0x0066D6B0 PC1.0 F0x0066D990 XB1.0 ?.
    virtual ~hkBroadPhaseCastCollector() {}
    virtual float addBroadPhaseHandle(const hkBroadPhaseHandle*, int) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBroadPhaseCastCollector() {}
};


// FUNCTION PC1.2.1 0x00683C10 XB1.2.1 ? PC1.2 0x006835D0 PC1.1 0x0066D6A0 PC1.0 0x0066D980 XB1.0 ?.
// FUNCTION PC1.2.1 0x00683BF0 XB1.2.1 0x82440E40 PC1.2 0x006835E0 PC1.1 F0x0066D6B0 PC1.0 F0x0066D990 XB1.0 ?.

#endif
