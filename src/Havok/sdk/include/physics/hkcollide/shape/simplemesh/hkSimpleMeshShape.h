// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkSimpleMeshShape.obj).
// Flat triangle list.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_COMPOUND_COLLECTION_SIMPLEMESH_HKSIMPLEMESHSHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_COMPOUND_COLLECTION_SIMPLEMESH_HKSIMPLEMESHSHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkmath/linear/hkVector4.h>

// FUNCTION PC1.2.1 0x00929870 XB1.2.1 0x8285A5A0 PC1.2 0x00781BD0 PC1.1 0x008163C0 PC1.0 0x00816390 XB1.0 ?.
// Type location src: TDU PDB.
class hkSimpleMeshShape : public hkShapeCollection
{
public:
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x00929B80 XB1.2.1 ? PC1.2 F0x00781EF0 PC1.1 F0x00417FD0 PC1.0 F0x00807960 XB1.0 ?.
    virtual hkShapeType getType() const;
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    // Type location src: inferred.
    struct Triangle
    {
        int m_a;  // Name src: OR PDB
        int m_b;  // Name src: OR PDB
        int m_c;  // Name src: OR PDB
    };
    hkSimpleMeshShape(hkReal radius);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkSimpleMeshShape(hkFinishLoadedObjectFlag f) : hkShapeCollection(f), m_vertices(f), m_triangles(f), m_materialIndices(f) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00929610 XB1.2.1 ? PC1.2 0x0077F760 PC1.1 F0x00771C90 PC1.0 F0x0049F7A0 XB1.0 ?.
    virtual int getNumChildShapes() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092A380 XB1.2.1 ? PC1.2 F0x00725C70 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual hkShapeKey getFirstKey() const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00929620 XB1.2.1 ? PC1.2 0x00781980 PC1.1 0x00816170 PC1.0 0x00816140 XB1.0 ?.
    virtual const hkShape* getChildShape(hkShapeKey key, hkShapeCollection::ShapeBuffer& buffer) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009296A0 XB1.2.1 ? PC1.2 0x00781A00 PC1.1 0x008161F0 PC1.0 0x008161C0 XB1.0 ?.
    virtual hkShapeKey getNextKey(hkShapeKey oldKey) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009296C0 XB1.2.1 0x8285A2B0 PC1.2 0x00781A20 PC1.1 0x00816210 PC1.0 0x008161E0 XB1.0 ?.
    virtual void getAabb(const hkTransform& localToWorld, float tolerance, hkAabb& out) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00929780 XB1.2.1 0x8285A480 PC1.2 0x00781AE0 PC1.1 0x008162D0 PC1.0 0x008162A0 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector* collector) const;
    hkArray<hkVector4> m_vertices;       // +0x10. Name src: inferred
    hkArray<Triangle> m_triangles;       // +0x1C. Name src: inferred
    hkArray<hkUint8> m_materialIndices;  // +0x28. Name src: inferred
    hkReal m_radius;                     // +0x34. Name src: inferred
};


#endif
