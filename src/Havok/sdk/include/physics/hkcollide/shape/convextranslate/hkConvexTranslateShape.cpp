// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkConvexTranslateShape.obj).

#include <string.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/shape/convextranslate/hkConvexTranslateShape.h>
#include <hkcollide/shape/hkCdVertex.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/linear/hkTransform.h>

// FUNCTION PC1.2.1 0x0092A9A0 XB1.2.1 0x8285BC68 PC1.2 0x00782CE0 PC1.1 0x008174E0 PC1.0 0x00817490 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092A6B0 XB1.2.1 0x8283C190 PC1.2 F0x0076FC20 PC1.1 0x008171F0 PC1.0 0x008171A0 XB1.0 ?.
void hkConvexTranslateShape::getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo& info) const
{
    m_childShape->getCollisionSpheresInfo(info);
    info.m_useBuffer = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092A6D0 XB1.2.1 0x8285B7E0 PC1.2 0x00782A10 PC1.1 0x00817210 PC1.0 0x008171C0 XB1.0 ?.
void hkConvexTranslateShape::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject("CvxTranslate", hkStatisticsCollector::MEMORY_SHARED, this);
    collector->addChildObject("Child", hkStatisticsCollector::MEMORY_SHARED, m_childShape);
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092A730 XB1.2.1 0x8285B908 PC1.2 0x00782A70 PC1.1 0x00817270 PC1.0 0x00817220 XB1.0 ?.
float hkConvexTranslateShape::getMaximumProjection(const hkVector4& direction) const
{
    const float childProjection = m_childShape->getMaximumProjection(direction);
    return childProjection + direction.dot3(m_translation);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092A780 XB1.2.1 0x8285B970 PC1.2 0x00782AC0 PC1.1 0x008172C0 PC1.0 0x00817270 XB1.0 ?.
hkBool hkConvexTranslateShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const
{
    HK_TIMER_BEGIN("rcConvTransl", HK_NULL);
    hkShapeRayCastInput translatedInput;
    memcpy(&translatedInput, &input, sizeof(translatedInput));
    translatedInput.m_from.setSub4(input.m_from, m_translation);
    translatedInput.m_to.setSub4(input.m_to, m_translation);
    const hkBool result = m_childShape->castRay(translatedInput, output);
    HK_TIMER_END();
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092A880 XB1.2.1 0x8285BAC0 PC1.2 0x00782BC0 PC1.1 0x008173C0 PC1.0 0x00817370 XB1.0 ?.
void hkConvexTranslateShape::getSupportingVertex(const hkVector4& direction, hkCdVertex& vertex) const
{
    m_childShape->getSupportingVertex(direction, vertex);
    vertex.add4(m_translation);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092A8C0 XB1.2.1 0x8285BB20 PC1.2 0x00782C00 PC1.1 0x00817400 PC1.0 0x008173B0 XB1.0 ?.
void hkConvexTranslateShape::convertVertexIdsToVertices(const hkUint16* ids, int count, hkCdVertex* vertices) const
{
    m_childShape->convertVertexIdsToVertices(ids, count, vertices);
    for (int i = 0; i < count; ++i)
        vertices[i].add4(m_translation);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092A910 XB1.2.1 0x8285BB80 PC1.2 0x00782C50 PC1.1 0x00817450 PC1.0 0x00817400 XB1.0 ?.
void hkConvexTranslateShape::getFirstVertex(hkVector4& vertex) const
{
    m_childShape->getFirstVertex(vertex);
    vertex.add4(m_translation);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092A940 XB1.2.1 0x8285BBE0 PC1.2 0x00782C80 PC1.1 0x00817480 PC1.0 0x00817430 XB1.0 ?.
const hkSphere* hkConvexTranslateShape::getCollisionSpheres(hkSphere* buffer) const
{
    hkSphere* out = buffer;
    const hkSphere* spheres = m_childShape->getCollisionSpheres(out);
    hkSphereRepShape::hkCollisionSpheresInfo info;
    m_childShape->getCollisionSpheresInfo(info);
    for (int n = info.m_numSpheres; n > 0; --n)
    {
        out->getPositionAndRadius().setAdd4(spheres->getPositionAndRadius(), m_translation);
        spheres++;
        out++;
    }
    return buffer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092A9F0 XB1.2.1 0x8285BCD0 PC1.2 0x00782D30 PC1.1 0x00817530 PC1.0 0x008174E0 XB1.0 ?.
void hkConvexTranslateShape::getAabb(const hkTransform& localToWorld, float tolerance, hkAabb& out) const
{
    m_childShape->getAabb(localToWorld, tolerance, out);
    hkVector4 rotated;
    rotated._setRotatedDir(localToWorld.getRotation(), m_translation);
    out.m_min.add4(rotated);
    out.m_max.add4(rotated);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00928450 XB1.2.1 ? PC1.2 F0x00780790 PC1.1 F0x008171E0 PC1.0 F0x00814F30 XB1.0 ?.
hkShapeType hkConvexTranslateShape::getType() const
{
    return HK_SHAPE_CONVEX_TRANSLATE;
}
