// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkGskCache.obj).
// 12-byte GJK warm-start cache.
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_GJK_HKGSKCACHE_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_GJK_HKGSKCACHE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

class hkConvexShape;
class hkTransform;

// Type location src: TDU PDB.
class hkGskCache
{
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO, hkGskCache)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0093EE40 XB1.2.1 0x828689B8 PC1.2 0x00797160 PC1.1 0x00831D70 PC1.0 0x00831CF0 XB1.0 ?.
    void init(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& btoa);
    void initTriangle(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& btoa);  // 0x0093EF30
    hkUint16 m_vertices[4];  // Name src: inferred
    hkInt8 m_dimA;  // Name src: inferred
    hkInt8 m_dimB;  // Name src: inferred
    hkUint8 m_maxDimA;  // Name src: inferred
    hkUint8 m_maxDimB;  // Name src: inferred
};


#endif
