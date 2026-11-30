// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkConvexPieceShape.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/shape/Capsule/hkCapsuleShape.h>
#include <hkcollide/shape/convexpiecemesh/hkConvexPieceShape.h>
#include <hkcollide/shape/hkRayShapeCollectionFilter.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <new>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00950D50 XB1.2.1 ? PC1.2 F0x0074C110 PC1.1 F0x0079F5B0 PC1.0 F0x008427E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00950C30 XB1.2.1 ? PC1.2 0x007A8FC0 PC1.1 0x008427F0 PC1.0 0x008426C0 XB1.0 ?.
hkConvexPieceShape::hkConvexPieceShape(float radius) : hkConvexShape(radius)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00950C50 XB1.2.1 ? PC1.2 0x007A8FE0 PC1.1 0x00842810 PC1.0 0x008426E0 XB1.0 ?.
void hkConvexPieceShape::getFirstVertex(hkVector4& vertex) const
{
    vertex = m_vertices[0];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00950C60 XB1.2.1 ? PC1.2 0x007A8FF0 PC1.1 0x00842820 PC1.0 0x008426F0 XB1.0 ?.
const hkSphere* hkConvexPieceShape::getCollisionSpheres(hkSphere* sphereBuffer) const
{
    hkSphere* out = sphereBuffer;
    for (int i = 0; i < m_numVertices; ++i)
    {
        out->setPositionAndRadius(m_vertices[i]);
        out->m_pos(3) = m_radius;
        ++out;
    }
    return sphereBuffer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00950D80 XB1.2.1 0x8287ECB0 PC1.2 0x007A90E0 PC1.1 0x00842910 PC1.0 0x00842810 XB1.0 ?.
void hkConvexPieceShape::getAabb(const hkTransform& localToWorld, hkReal tolerance, hkAabb& out) const
{
    out.m_min.setAll(HK_REAL_MAX);
    out.m_max.setAll(-HK_REAL_MAX);
    for (int i = 0; i < m_numVertices; i++)
    {
        hkVector4 transformed;
        transformed._setTransformedPos(localToWorld, m_vertices[i]);
        out.m_min.setMin4(out.m_min, transformed);
        out.m_max.setMax4(out.m_max, transformed);
    }
    hkVector4 extent; extent.setAll(tolerance + m_radius);
    out.m_min.sub4(extent);
    out.m_max.add4(extent);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00950CA0 XB1.2.1 0x8287EC20 PC1.2 0x007A9030 PC1.1 0x00842860 PC1.0 0x00842730 XB1.0 ?.
void hkConvexPieceShape::convertVertexIdsToVertices(const hkUint16* ids, int numIds, hkCdVertex* verticesOut) const
{
    hkShapeCollection::ShapeBuffer buffer;
    for (int i = numIds - 1; i >= 0; i--)
    {
        const int id = *ids;
        const int corner = id % 3;
        const hkVector4* triangle = (const hkVector4*)m_container->getChildShape(m_keys[id / 3], buffer);
        verticesOut->getQuad() = triangle[corner + 1].getQuad();
        ((int*)verticesOut)[3] = id | 0x3f000000;
        verticesOut++;
        ids++;
    }
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00950E50 XB1.2.1 0x8287EDA8 PC1.2 0x007A91B0 PC1.1 0x008429E0 PC1.0 0x008428E0 XB1.0 ?.
void hkConvexPieceShape::getSupportingVertex(const hkVector4& direction, hkCdVertex& supportingVertexOut) const
{
    float maxDot = -HK_REAL_MAX;
    int id = 0;
    for (int i = 0; i < m_numKeys; i++)
    {
        hkShapeCollection::ShapeBuffer buffer;
        const hkConvexShape* child = (const hkConvexShape*)m_container->getChildShape(m_keys[i], buffer);
        hkCdVertex vertex;
        child->getSupportingVertex(direction, vertex);
        const float dot = vertex.dot3(direction);
        if (dot > maxDot)
        {
            maxDot = dot;
            supportingVertexOut = vertex;
            id = vertex.getInt24W() / 16 + i * 3;
        }
    }
    ((int*)&supportingVertexOut)[3] = id | 0x3f000000;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00950F60 XB1.2.1 0x8287EE98 PC1.2 0x007A92C0 PC1.1 0x00842AF0 PC1.0 0x008429F0 XB1.0 ?.
hkBool hkConvexPieceShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& results) const
{
    HK_TIMER_BEGIN("rcConvxPiece", HK_NULL);
    int best = -1;
    hkShapeRayCastOutput output;
    output.m_hitFraction = 1.0f;
    float bestFraction = HK_REAL_MAX;
    for (int i = 0; i < m_numKeys; i++)
    {
        if (input.m_rayShapeCollectionFilter && !input.m_rayShapeCollectionFilter->isCollisionEnabled(input, *m_container, m_keys[i]))
        {
            continue;
        }
        hkShapeCollection::ShapeBuffer buffer;
        const hkShape* child = m_container->getChildShape(m_keys[i], buffer);
        if (child->castRay(input, output))
        {
            if (output.m_hitFraction < bestFraction)
            {
                best = i;
                bestFraction = output.m_hitFraction;
                results.m_normal = output.m_normal;
                results.m_shapeKey = output.m_shapeKey;
                results.m_hitFraction = output.m_hitFraction;
            }
        }
    }
    HK_TIMER_END();
    return best != -1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00950C20 XB1.2.1 ? PC1.2 0x007A8FB0 PC1.1 0x008427E0 PC1.0 0x008426B0 XB1.0 ?.
void hkConvexPieceShape::getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo& info) const
{
    info.m_numSpheres = m_numVertices;
    info.m_useBuffer = true;
}

// FUNCTION PC1.2.1 0x00950D50 XB1.2.1 ? PC1.2 0x0074C110 PC1.1 0x0079F5B0 PC1.0 0x008427E0 XB1.0 ?.
inline hkCapsuleShape::hkCapsuleShape(hkFinishLoadedObjectFlag f) : hkConvexShape(f)
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00950C10 XB1.2.1 ? PC1.2 F0x0076A300 PC1.1 F0x008427D0 PC1.0 F0x00803DE0 XB1.0 ?.
hkShapeType hkConvexPieceShape::getType() const
{
    return HK_SHAPE_CONVEX_PIECE;
}
