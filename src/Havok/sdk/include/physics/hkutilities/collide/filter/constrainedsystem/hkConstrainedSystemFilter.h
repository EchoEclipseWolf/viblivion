// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkConstrainedSystemFilter.obj).
// hkCollisionFilter that disables collisions between bodies joined by a constraint, delegating everything else to
// m_otherFilter.
#ifndef HK_SDK_PHYSICS_HKUTILITIES_COLLIDE_FILTER_CONSTRAINEDSYSTEM_HKCONSTRAINEDSYSTEMFILTER_H
#define HK_SDK_PHYSICS_HKUTILITIES_COLLIDE_FILTER_CONSTRAINEDSYSTEM_HKCONSTRAINEDSYSTEMFILTER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/filter/hkCollisionFilter.h>

// Type location src: TDU PDB.
class hkConstrainedSystemFilter : public hkCollisionFilter
{
public:
    // Name src: OR PDB
    HK_DECLARE_REFLECTION();
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    hkConstrainedSystemFilter(const hkCollisionFilter* otherFilter);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkConstrainedSystemFilter(hkFinishLoadedObjectFlag f) : hkCollisionFilter(f) {}
    // FUNCTION PC1.2.1 0x00927D80 XB1.2.1 ? PC1.2 0x007800C0 PC1.1 0x008148D0 PC1.0 0x00814860 XB1.0 ?.
    virtual ~hkConstrainedSystemFilter();
    // overload group reversed: vtable order as in hkCollisionFilter
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00927F00 XB1.2.1 ? PC1.2 0x00780240 PC1.1 0x00814A50 PC1.0 0x008149E0 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkCollidable&, const hkCollidable&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00927DE0 XB1.2.1 ? PC1.2 0x00780120 PC1.1 0x00814930 PC1.0 0x008148C0 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkCollisionInput&, const hkCdBody&, const hkCdBody&, const hkShapeCollection&, unsigned int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00927E30 XB1.2.1 ? PC1.2 0x00780170 PC1.1 0x00814980 PC1.0 0x00814910 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkShapeRayCastInput&, const hkShapeCollection&, unsigned int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00927E70 XB1.2.1 ? PC1.2 0x007801B0 PC1.1 0x008149C0 PC1.0 0x00814950 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkWorldRayCastInput&, const hkCollidable&) const;
    const hkCollisionFilter* m_otherFilter;  // +0x18. Name src: inferred
};

#endif
