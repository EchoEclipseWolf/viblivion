// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/castutil/hkWorldRayCaster.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_CASTUTIL_HKWORLDRAYCASTER_H
#define HK_SDK_PHYSICS_HKCOLLIDE_CASTUTIL_HKWORLDRAYCASTER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkinternal/collide/broadphase/hkBroadPhaseCastCollector.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
class hkBroadPhase;
class hkBroadPhaseHandle;
class hkCollisionFilter;
class hkRayCollidableFilter;
class hkRayHitCollector;
struct hkWorldRayCastInput;

// Type location src: OR PDB.
// CLASS hkWorldRayCaster. Name src: TDU PDB
class hkWorldRayCaster : public hkBroadPhaseCastCollector
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkWorldRayCaster() {}
    // Name & args src: EXE.
    // FUNCTION PC1.2.1 F0x00683BF0 XB1.2.1 ? PC1.2 F0x006835E0 PC1.1 0x0066D6B0 PC1.0 0x0066D990 XB1.0 ?.
    virtual ~hkWorldRayCaster() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BA1B0 XB1.2.1 0x827CA120 PC1.2 0x00712540 PC1.1 0x0076FFB0 PC1.0 0x00770270 XB1.0 ?.
    void castRay(hkBroadPhase&, const hkWorldRayCastInput&, const hkCollisionFilter*, char*, hkRayHitCollector&);
    void castRay(hkBroadPhase&, const hkWorldRayCastInput&, const hkCollisionFilter*, hkRayHitCollector&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BA2C0 XB1.2.1 0x827CA2A8 PC1.2 0x00712650 PC1.1 0x007700C0 PC1.0 0x00770380 XB1.0 ?.
    void castRayGroup(hkBroadPhase&, const hkWorldRayCastInput*, int, const hkCollisionFilter*, hkRayHitCollector*, int);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BA470 XB1.2.1 0x827CA4F0 PC1.2 0x00712800 PC1.1 0x00770270 PC1.0 0x00770530 XB1.0 ?.
    virtual float addBroadPhaseHandle(const hkBroadPhaseHandle*, int);
    const hkWorldRayCastInput* m_input;  // +0x4. Name src: OR PDB
    const hkRayCollidableFilter* m_filter;  // +0x8. Name src: OR PDB
    hkRayHitCollector* m_collectorBase;  // +0xC. Name src: OR PDB
    int m_collectorStriding;  // +0x10. Name src: OR PDB
    hkShapeRayCastInput m_shapeInput;  // +0x20. Name src: OR PDB
};


#endif
