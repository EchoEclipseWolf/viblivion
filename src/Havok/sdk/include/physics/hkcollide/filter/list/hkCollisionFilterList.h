// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkCollisionFilterList.obj).
// A hkCollisionFilter holding an array of child filters; the four predicates AND the children together.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_FILTER_LIST_HKCOLLISIONFILTERLIST_H
#define HK_SDK_PHYSICS_HKCOLLIDE_FILTER_LIST_HKCOLLISIONFILTERLIST_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/filter/hkCollisionFilter.h>

// Type location src: TDU PDB.
class hkCollisionFilterList : public hkCollisionFilter
{
public:
    // Name src: OR PDB
    HK_DECLARE_REFLECTION();
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    hkCollisionFilterList();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCollisionFilterList(hkFinishLoadedObjectFlag f) : hkCollisionFilter(f), m_collisionFilters(f) {}
    // FUNCTION PC1.2.1 0x0092B110 XB1.2.1 0x8285C690 PC1.2 0x00783440 PC1.1 0x00817C40 PC1.0 0x00817BF0 XB1.0 ?.
    virtual ~hkCollisionFilterList();
    // overload group reversed: vtable order as in hkCollisionFilter
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092AF40 XB1.2.1 ? PC1.2 0x00783270 PC1.1 0x00817A70 PC1.0 0x00817A20 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkCollidable&, const hkCollidable&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092AF90 XB1.2.1 ? PC1.2 0x007832C0 PC1.1 0x00817AC0 PC1.0 0x00817A70 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkCollisionInput&, const hkCdBody&, const hkCdBody&, const hkShapeCollection&, unsigned int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092AFF0 XB1.2.1 ? PC1.2 0x00783320 PC1.1 0x00817B20 PC1.0 0x00817AD0 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkShapeRayCastInput&, const hkShapeCollection&, unsigned int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092B050 XB1.2.1 ? PC1.2 0x00783380 PC1.1 0x00817B80 PC1.0 0x00817B30 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkWorldRayCastInput&, const hkCollidable&) const;
    hkArray<const hkCollisionFilter*> m_collisionFilters;  // +0x18. Name src: inferred
};

#endif
