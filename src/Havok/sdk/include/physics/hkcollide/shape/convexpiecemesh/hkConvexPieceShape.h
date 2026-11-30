// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkConvexPieceShape.obj).
// A convex shape over a plain vertex array: vertices at +0x10, count at +0x14.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_CONVEXPIECEMESH_HKCONVEXPIECESHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_CONVEXPIECEMESH_HKCONVEXPIECESHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkmath/linear/hkVector4.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/hkCdVertex.h>
struct hkShapeRayCastInput;
struct hkShapeRayCastOutput;

// Type location src: TDU PDB.
class hkConvexPieceShape : public hkConvexShape
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x00950C10 XB1.2.1 ? PC1.2 F0x0076A300 PC1.1 F0x008427D0 PC1.0 F0x00803DE0 XB1.0 ?.
    virtual hkShapeType getType() const;
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00950D50 XB1.2.1 ? PC1.2 F0x0074C110 PC1.1 F0x0079F5B0 PC1.0 F0x008427E0 XB1.0 ?.
    hkConvexPieceShape(float radius);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00950C50 XB1.2.1 ? PC1.2 0x007A8FE0 PC1.1 0x00842810 PC1.0 0x008426E0 XB1.0 ?.
    virtual void getFirstVertex(hkVector4& vertex) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00950C20 XB1.2.1 ? PC1.2 0x007A8FB0 PC1.1 0x008427E0 PC1.0 0x008426B0 XB1.0 ?.
    virtual void getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo& info) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00950C60 XB1.2.1 ? PC1.2 0x007A8FF0 PC1.1 0x00842820 PC1.0 0x008426F0 XB1.0 ?.
    virtual const hkSphere* getCollisionSpheres(hkSphere* sphereBuffer) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00950D80 XB1.2.1 0x8287ECB0 PC1.2 0x007A90E0 PC1.1 0x00842910 PC1.0 0x00842810 XB1.0 ?.
    virtual void getAabb(const hkTransform& localToWorld, hkReal tolerance, hkAabb& out) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00950E50 XB1.2.1 0x8287EDA8 PC1.2 0x007A91B0 PC1.1 0x008429E0 PC1.0 0x008428E0 XB1.0 ?.
    virtual void getSupportingVertex(const hkVector4& direction, hkCdVertex& supportingVertexOut) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00950CA0 XB1.2.1 0x8287EC20 PC1.2 0x007A9030 PC1.1 0x00842860 PC1.0 0x00842730 XB1.0 ?.
    virtual void convertVertexIdsToVertices(const hkUint16* ids, int numIds, hkCdVertex* verticesOut) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00950F60 XB1.2.1 0x8287EE98 PC1.2 0x007A92C0 PC1.1 0x00842AF0 PC1.0 0x008429F0 XB1.0 ?.
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& results) const;
    hkVector4* m_vertices;  // +0x10. Name src: inferred
    int m_numVertices;      // +0x14. Name src: inferred
    const hkShapeCollection* m_container;  // +0x18 (the triangle collection the piece was cut from). Name src: inferred
    const int* m_keys;                     // +0x1C (child key per triangle of the piece). Name src: inferred
    int m_numKeys;                         // +0x20. Name src: inferred
};

#endif
