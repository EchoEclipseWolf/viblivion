// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/triangle/hktriangleshape.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/shape/hkCdVertex.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/shape/Triangle/hkTriangleShape.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/linear/hkRotation.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4.h>
#include <new>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008CE050 XB1.2.1 ? PC1.2 F0x00726320 PC1.1 0x00806700 PC1.0 F0x0079F430 XB1.0 ?.
void hkTriangleShape::getFirstVertex(hkVector4& vertexOut) const
{
    vertexOut.getQuad() = m_vertexA.getQuad();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009148E0 XB1.2.1 0x82838D28 PC1.2 0x0076CC00 PC1.1 0x00806710 PC1.0 0x008065E0 XB1.0 ?.
void hkTriangleShape::getAabb(const hkTransform& localToWorld, float tolerance, hkAabb& out) const
{
    float expansion = tolerance + m_radius;
    hkVector4 expansion4; expansion4.setAll(expansion);
    hkVector4 v0, v1, v2;
    v0.setTransformedPos(localToWorld, m_vertexA);
    v1.setTransformedPos(localToWorld, m_vertexB);
    v2.setTransformedPos(localToWorld, m_vertexC);
    out.m_min.setMin4(v0, v1); out.m_min.setMin4(out.m_min, v2);
    out.m_max.setMax4(v0, v1); out.m_max.setMax4(out.m_max, v2);
    out.m_min.setSub4(out.m_min, expansion4);
    out.m_max.add4(expansion4);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00914980 XB1.2.1 0x82838DE8 PC1.2 0x0076CCA0 PC1.1 0x008067B0 PC1.0 0x00806680 XB1.0 ?.
const hkSphere* hkTriangleShape::getCollisionSpheres(hkSphere* sphereBuffer) const
{
    hkSphere* sphere = sphereBuffer;
    sphere->setPosition(m_vertexA);
    sphere->setRadius(m_radius);
    ++sphere;
    sphere->setPosition(m_vertexB);
    sphere->setRadius(m_radius);
    ++sphere;
    sphere->setPosition(m_vertexC);
    sphere->setRadius(m_radius);
    return sphereBuffer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009148A0 XB1.2.1 0x82838C98 PC1.2 0x0076CBC0 PC1.1 0x00806680 PC1.0 0x00806560 XB1.0 ?.
void hkTriangleShape::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject("TriangleShp", hkStatisticsCollector::MEMORY_SHARED, this);
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00914880 XB1.2.1 0x82838C80 PC1.2 0x0076CBA0 PC1.1 0x00806660 PC1.0 0x00806540 XB1.0 ?.
void hkTriangleShape::getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo& info) const
{
    info.m_numSpheres = 3;
    info.m_useBuffer = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008F3560 XB1.2.1 0x8280B538 PC1.2 F0x0074B790 PC1.1 0x008066C0 PC1.0 0x008065A0 XB1.0 ?.
// Vertex IDs are byte displacements into m_vertices. Name src: TDU PDB.
void hkTriangleShape::convertVertexIdsToVertices(
    const hkUint16* ids, int count, hkCdVertex* verticesOut) const
{
    for (int i = count - 1; i >= 0; i--)
    {
        verticesOut->getQuad() =
            *(const __m128*)((const char*)&m_vertexA + *ids);
        verticesOut->setInt24W(*ids);
        ++verticesOut;
        ++ids;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00914E00 XB1.2.1 0x82839190 PC1.2 0x0076D120 PC1.1 0x00806C30 PC1.0 0x00806B00 XB1.0 ?.
void hkTriangleShape::getSupportingVertex(const hkVector4& direction, hkCdVertex& supportingVertex) const
{
    hkVector4 dots;
    dots._setRotatedInverseDir(reinterpret_cast<const hkRotation&>(m_vertexA), direction);
    int vertexId;
    hkReal best;
    if (dots(2) > dots(1))
    {
        best = dots(2);
        vertexId = 2 * sizeof(hkVector4);
    }
    else
    {
        best = dots(1);
        vertexId = sizeof(hkVector4);
    }
    if (dots(0) > best)
    {
        vertexId = 0;
    }
    supportingVertex.getQuad() = reinterpret_cast<const hkVector4*>(reinterpret_cast<const char*>(&m_vertexA) + vertexId)->getQuad();
    supportingVertex.setInt24W(vertexId);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009149C0 XB1.2.1 0x82838E38 PC1.2 0x0076CCE0 PC1.1 0x008067F0 PC1.0 0x008066C0 XB1.0 ?.
hkBool hkTriangleShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const
{
    HK_TIMER_BEGIN("rcTriangle", HK_NULL);
    hkVector4 a; a = m_vertexA;
    hkVector4 b; b = m_vertexB;
    hkVector4 c; c = m_vertexC;
    hkVector4 edgeAB; edgeAB.setSub4(b, a);
    hkVector4 edgeAC; edgeAC.setSub4(c, a);
    hkVector4 normal; normal.setCross(edgeAB, edgeAC);
    const hkReal planeOffset = a.dot3(normal);
    const hkReal fromDistance = normal.dot3(input.m_from) - planeOffset;
    const hkReal toDistance = normal.dot3(input.m_to) - planeOffset;
    if (fromDistance * toDistance >= 0.0f && (fromDistance != 0.0f || toDistance == 0.0f))
    {
        HK_TIMER_END();
        return false;
    }
    const hkReal hitFraction = fromDistance / (fromDistance - toDistance);
    if (hitFraction < output.m_hitFraction)
    {
        const hkReal edgeTolerance = normal.dot3(normal) * -0.0001f;
        hkVector4 hitPoint; hitPoint.setInterpolate4(input.m_from, input.m_to, hitFraction);
        hkVector4 fromA; fromA.setSub4(a, hitPoint);
        hkVector4 fromB; fromB.setSub4(b, hitPoint);
        hkVector4 crossAB; crossAB.setCross(fromA, fromB);
        if (crossAB.dot3(normal) >= edgeTolerance)
        {
            hkVector4 fromC; fromC.setSub4(c, hitPoint);
            hkVector4 crossBC; crossBC.setCross(fromB, fromC);
            if (crossBC.dot3(normal) >= edgeTolerance)
            {
                hkVector4 crossCA; crossCA.setCross(fromC, fromA);
                if (crossCA.dot3(normal) >= edgeTolerance)
                {
                    output.m_hitFraction = hitFraction;
                    if (!(fromDistance > 0.0f))
                    {
                        output.m_normal.setNeg4(normal);
                    }
                    else
                    {
                        output.m_normal = normal;
                    }
                    output.m_normal.normalize3();
                    output.m_shapeKey = 0xffffffffu;
                    HK_TIMER_END();
                    return true;
                }
            }
        }
    }
    HK_TIMER_END();
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkTriangleShape::hkTriangleShape(hkFinishLoadedObjectFlag f) : hkConvexShape(f)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092B530 XB1.2.1 ? PC1.2 F0x00780880 PC1.1 F0x0081E460 PC1.0 F0x00632E30 XB1.0 ?.
int hkTriangleShape::getNumVertices() const
{
    return 3;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00911780 XB1.2.1 ? PC1.2 F0x0076CB90 PC1.1 F0x00417FB0 PC1.0 F0x00803500 XB1.0 ?.
hkShapeType hkTriangleShape::getType() const
{
    return HK_SHAPE_TRIANGLE;
}
