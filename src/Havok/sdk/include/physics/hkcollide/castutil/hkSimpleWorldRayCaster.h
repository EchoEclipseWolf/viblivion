// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkCollide/castutil/hkSimpleWorldRayCaster.h).
#ifndef HK_SDK_HKCOLLIDE_CASTUTIL_HKSIMPLEWORLDRAYCASTER_H
#define HK_SDK_HKCOLLIDE_CASTUTIL_HKSIMPLEWORLDRAYCASTER_H
#include <hkbase/hkBase.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkinternal/collide/broadphase/hkBroadPhaseCastCollector.h>
#include <hkmath/hkMath.h>
class hkBroadPhase;
class hkBroadPhaseHandle;
class hkCollisionFilter;
class hkRayCollidableFilter;
struct hkWorldRayCastInput;
struct hkWorldRayCastOutput;

// Type location src: TDU PDB.
class hkSimpleWorldRayCaster : public hkBroadPhaseCastCollector
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkSimpleWorldRayCaster() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D95A0 XB1.2.1 0x827F0590 PC1.2 0x007317E0 PC1.1 0x007C2A70 PC1.0 0x007C29F0 XB1.0 ?.
    void castRay(hkBroadPhase&,const hkWorldRayCastInput&,const hkCollisionFilter*,char*,hkWorldRayCastOutput&);
    void castRay(hkBroadPhase&,const hkWorldRayCastInput&,const hkCollisionFilter*,hkWorldRayCastOutput&);
    // FUNCTION PC1.2.1 F0x00898850 XB1.2.1 ? PC1.2 F0x006F0CB0 PC1.1 F0x0066D680 PC1.0 F0x0066D960 XB1.0 ?.
    virtual ~hkSimpleWorldRayCaster() {}
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D96B0 XB1.2.1 0x827F0708 PC1.2 0x007318F0 PC1.1 0x007C2B80 PC1.0 0x007C2B00 XB1.0 ?.
    virtual float addBroadPhaseHandle(const hkBroadPhaseHandle*,int);
    const hkWorldRayCastInput* m_input;  // +0x4. Name src: OR PDB
    const hkRayCollidableFilter* m_filter;  // +0x8. Name src: OR PDB
    hkWorldRayCastOutput* m_result;  // +0xC. Name src: OR PDB
    hkShapeRayCastInput m_shapeInput;  // +0x10. Name src: OR PDB
};

#endif
