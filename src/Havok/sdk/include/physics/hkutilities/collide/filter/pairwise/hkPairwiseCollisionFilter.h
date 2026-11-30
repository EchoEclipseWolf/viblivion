// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkPairwiseCollisionFilter.obj).
// hkCollisionFilter (0x18) plus a hkEntityListener subobject at +0x18; m_disabledPairs is the array at +0x1C, size
// 0x28. Name src: OR PDB.
#ifndef HK_SDK_PHYSICS_HKUTILITIES_COLLIDE_FILTER_PAIRWISE_HKPAIRWISECOLLISIONFILTER_H
#define HK_SDK_PHYSICS_HKUTILITIES_COLLIDE_FILTER_PAIRWISE_HKPAIRWISECOLLISIONFILTER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/htl/hkArray.h>
#include <hkcollide/filter/hkCollisionFilter.h>
#include <hkdynamics/entity/hkEntityListener.h>
class hkEntity;
class hkFinishLoadedObjectFlag;
extern const hkClass hkPairwiseCollisionFilterClass;

// Type location src: TDU PDB.
// CLASS hkPairwiseCollisionFilter. Name src: OR PDB
class hkPairwiseCollisionFilter : public hkCollisionFilter, private hkEntityListener
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    // FUNCTION PC1.2.1 0x00927430 XB1.2.1 ? PC1.2 0x0077F770 PC1.1 0x00813FE0 PC1.0 0x00813F40 XB1.0 ?.
    hkPairwiseCollisionFilter(hkFinishLoadedObjectFlag);
    // FUNCTION PC1.2.1 0x00927540 XB1.2.1 ? PC1.2 0x0077F880 PC1.1 0x008140F0 PC1.0 0x00814050 XB1.0 ?.
    virtual ~hkPairwiseCollisionFilter();
    // overload group reversed: vtable order as in hkCollisionFilter
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00927370 XB1.2.1 ? PC1.2 0x0077F6A0 PC1.1 0x00813F20 PC1.0 0x00813E80 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkCollidable&, const hkCollidable&) const;
    // The other three accept everything.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkCollisionInput&, const hkCdBody&, const hkCdBody&, const hkShapeCollection&, unsigned int) const { return true; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkShapeRayCastInput&, const hkShapeCollection&, unsigned int) const { return true; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkWorldRayCastInput&, const hkCollidable&) const { return true; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009273D0 XB1.2.1 ? PC1.2 0x0077F700 PC1.1 0x00813F80 PC1.0 0x00813EE0 XB1.0 ?.
    virtual void entityRemovedCallback(hkEntity*);

    // Type location src: inferred.
    struct CollisionPair
    {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO, hkPairwiseCollisionFilter::CollisionPair);
        /* the pair is stored ordered by address (the larger pointer first) so (a,b) and (b,a) compare equal */
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE CollisionPair(hkEntity* a, hkEntity* b)
        {
            if (a > b) { m_a = a; m_b = b; }
            else { m_a = b; m_b = a; }
        }
        hkEntity* m_a;  // Name src: inferred
        hkEntity* m_b;  // Name src: inferred
    };
    hkArray<CollisionPair> m_disabledPairs;  // +0x1C. Name src: inferred
public:
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void entityDeletedCallback(hkEntity* entity);
};

/* a free operator in Havok (??8@YA?AVhkBool@@ABUCollisionPair@hkPairwiseCollisionFilter@@0@Z), used by hkArray::indexOf */
// Name src: TDU PDB. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkBool operator==(const hkPairwiseCollisionFilter::CollisionPair& A, const hkPairwiseCollisionFilter::CollisionPair& B)
{
    return A.m_a == B.m_a && A.m_b == B.m_b;
}


#endif
