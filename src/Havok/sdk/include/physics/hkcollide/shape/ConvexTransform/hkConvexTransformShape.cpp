// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkConvexTransformShape.obj).

#include <string.h>
#include <hkmath/linear/hkVector4Util.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkcollide/shape/ConvexTransform/hkConvexTransformShape.h>
#include <hkcollide/shape/hkCdVertex.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/linear/hkTransform.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009178F0 XB1.2.1 ? PC1.2 0x0076FC10 PC1.1 F0x00809690 PC1.0 F0x00809560 XB1.0 ?.
hkShapeType hkConvexTransformShape::getType() const { return HK_SHAPE_CONVEX_TRANSFORM; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00917900 XB1.2.1 0x8283C1D8 PC1.2 0x0076FC40 PC1.1 0x008096A0 PC1.0 0x00809570 XB1.0 ?.
void hkConvexTransformShape::calcStatistics(
    hkStatisticsCollector* collector) const
{
    collector->beginObject(
        "CvxTransform", hkStatisticsCollector::MEMORY_SHARED, this);
    collector->addChildObject(
        "Child", hkStatisticsCollector::MEMORY_SHARED, m_childShape);
    collector->endObject();
}

// FUNCTION PC1.2.1 0x00917940 XB1.2.1 ? PC1.2 0x0076FC80 PC1.1 0x008096E0 PC1.0 0x008095B0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009179B0 XB1.2.1 ? PC1.2 0x0076FCF0 PC1.1 0x00809750 PC1.0 0x00809620 XB1.0 ?.
hkConvexTransformShape::hkConvexTransformShape(const hkConvexShape* childShape, const hkTransform& transform)
    : hkConvexShape(childShape->getRadius()), m_childShape(childShape), m_transform(transform)
{
    m_childShape->addReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00917A10 XB1.2.1 0x8283C3F0 PC1.2 0x0076FD50 PC1.1 0x008097B0 PC1.0 0x00809680 XB1.0 ?.
void hkConvexTransformShape::getAabb(
    const hkTransform& localToWorld, float tolerance, hkAabb& out) const
{
    hkTransform childToWorld;
    childToWorld.setMul(localToWorld, m_transform);
    m_childShape->getAabb(childToWorld, tolerance, out);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00917A50 XB1.2.1 0x8283C460 PC1.2 0x0076FD90 PC1.1 0x008097F0 PC1.0 0x008096C0 XB1.0 ?.
float hkConvexTransformShape::getMaximumProjection(const hkVector4& direction) const
{
    hkVector4 local;
    local._setRotatedInverseDir(m_transform.getRotation(), direction);
    const float projection = m_childShape->getMaximumProjection(local);
    hkVector4 point;
    point.setMul4(projection, local);
    hkVector4 transformed;
    transformed._setTransformedPos(m_transform, point);
    return transformed.dot3(direction);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00917B50 XB1.2.1 0x8283C558 PC1.2 0x0076FE90 PC1.1 0x008098F0 PC1.0 0x008097C0 XB1.0 ?.
hkBool hkConvexTransformShape::castRay(
    const hkShapeRayCastInput& input,
    hkShapeRayCastOutput& output) const
{
    HK_TIMER_BEGIN("rcConvTransl", HK_NULL);
    hkShapeRayCastInput childInput;
    memcpy(&childInput, &input, sizeof(childInput));
    childInput.m_from._setTransformedInversePos(m_transform, input.m_from);
    childInput.m_to._setTransformedInversePos(m_transform, input.m_to);
    const hkBool result = m_childShape->castRay(childInput, output);
    if (result)
    {
        hkVector4 childNormal;
        memcpy(&childNormal, &output.m_normal, sizeof(childNormal));
        output.m_normal.setRotatedDir(m_transform.getRotation(), childNormal);
    }
    HK_TIMER_END();
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00917D30 XB1.2.1 0x8283C760 PC1.2 0x00770070 PC1.1 0x00809AD0 PC1.0 0x008099A0 XB1.0 ?.
void hkConvexTransformShape::getSupportingVertex(const hkVector4& direction, hkCdVertex& vertex) const
{
    hkVector4 childDirection;
    childDirection._setRotatedInverseDir(m_transform.getRotation(), direction);
    hkCdVertex childVertex;
    m_childShape->getSupportingVertex(childDirection, childVertex);
    const hkUint32 vertexId = reinterpret_cast<const hkUint32*>(&childVertex)[3];
    vertex._setTransformedPos(m_transform, childVertex);
    reinterpret_cast<hkUint32*>(&vertex)[3] = vertexId;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00917E10 XB1.2.1 0x8283C848 PC1.2 0x00770150 PC1.1 0x00809BB0 PC1.0 0x00809A80 XB1.0 ?.
void hkConvexTransformShape::convertVertexIdsToVertices(
    const hkUint16* ids, int count, hkCdVertex* vertices) const
{
    m_childShape->convertVertexIdsToVertices(ids, count, vertices);
    hkVector4Util::transformSpheres(m_transform, vertices, count, vertices);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00917EA0 XB1.2.1 0x8283C8D8 PC1.2 0x007701E0 PC1.1 0x00809C40 PC1.0 0x00809B10 XB1.0 ?.
void hkConvexTransformShape::getFirstVertex(hkVector4& vertex) const
{
    hkVector4 childVertex;
    m_childShape->getFirstVertex(childVertex);
    vertex._setTransformedPos(m_transform, childVertex);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00917F10 XB1.2.1 0x8283C970 PC1.2 0x00770250 PC1.1 0x00809CB0 PC1.0 0x00809B80 XB1.0 ?.
const hkSphere* hkConvexTransformShape::getCollisionSpheres(hkSphere* buffer) const
{
    const hkSphere* childSpheres = m_childShape->getCollisionSpheres(buffer);
    hkSphereRepShape::hkCollisionSpheresInfo info;
    m_childShape->getCollisionSpheresInfo(info);
    int remaining = info.m_numSpheres;
    const __m128 r0 = m_transform.getRotation().getColumn(0).getQuad();
    const __m128 r1 = m_transform.getRotation().getColumn(1).getQuad();
    const __m128 r2 = m_transform.getRotation().getColumn(2).getQuad();
    const __m128 t = m_transform.getTranslation().getQuad();
    const hkSphere* in = childSpheres;
    hkSphere* out = buffer;
    do
    {
        const float radius = in->m_pos(3);
        out->getPositionAndRadius().getQuad() = (_mm_add_ps(
        _mm_add_ps(_mm_mul_ps(r0, _mm_shuffle_ps(in->getPositionAndRadius().getQuad(), in->getPositionAndRadius().getQuad(), 0)),
                   _mm_mul_ps(r1, _mm_shuffle_ps(in->getPositionAndRadius().getQuad(), in->getPositionAndRadius().getQuad(), 0x55))),
        _mm_add_ps(_mm_mul_ps(r2, _mm_shuffle_ps(in->getPositionAndRadius().getQuad(), in->getPositionAndRadius().getQuad(), 0xaa)), t)));
        out->m_pos(3) = radius;
        ++in;
        ++out;
    }
    while (--remaining > 0);
    return buffer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092A6B0 XB1.2.1 ? PC1.2 0x0076FC20 PC1.1 F0x008171F0 PC1.0 F0x008171A0 XB1.0 ?.
void hkConvexTransformShape::getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo& info) const
{
    m_childShape->getCollisionSpheresInfo(info);
    info.m_useBuffer = true;
}
