// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkSimpleMeshShape.obj).

#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/shape/simplemesh/hkSimpleMeshShape.h>
#include <hkcollide/shape/Triangle/hkTriangleShape.h>
#include <hkmath/basetypes/hkAabb.h>
#include <new>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092A380 XB1.2.1 ? PC1.2 F0x00725C70 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
hkShapeKey hkSimpleMeshShape::getFirstKey() const
{
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00929610 XB1.2.1 ? PC1.2 0x0077F760 PC1.1 F0x00771C90 PC1.0 F0x0049F7A0 XB1.0 ?.
int hkSimpleMeshShape::getNumChildShapes() const
{
    return m_triangles.getSize();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009296A0 XB1.2.1 ? PC1.2 0x00781A00 PC1.1 0x008161F0 PC1.0 0x008161C0 XB1.0 ?.
hkShapeKey hkSimpleMeshShape::getNextKey(hkShapeKey oldKey) const
{
    return static_cast<int>(++oldKey) < m_triangles.getSize() ? oldKey : 0xffffffffU;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009296C0 XB1.2.1 0x8285A2B0 PC1.2 0x00781A20 PC1.1 0x00816210 PC1.0 0x008161E0 XB1.0 ?.
void hkSimpleMeshShape::getAabb(const hkTransform& localToWorld, float tolerance, hkAabb& out) const
{
    out.m_min.set(3.402823466e+38F, 3.402823466e+38F, 3.402823466e+38F, 0.0f);
    out.m_max.set(-3.402823466e+38F, -3.402823466e+38F, -3.402823466e+38F, 0.0f);
    for (int i = 0; i < m_vertices.getSize(); ++i)
    {
        hkVector4 transformed;
        transformed.setTransformedPos(localToWorld, m_vertices.begin()[i]);
        out.m_min.setMin4(out.m_min, transformed);
        out.m_max.setMax4(out.m_max, transformed);
    }
    hkVector4 expansion; expansion.setAll(tolerance + m_radius);
    out.m_min.sub4(expansion);
    out.m_max.add4(expansion);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00929780 XB1.2.1 0x8285A480 PC1.2 0x00781AE0 PC1.1 0x008162D0 PC1.0 0x008162A0 XB1.0 ?.
void hkSimpleMeshShape::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject("StorageMesh", hkStatisticsCollector::MEMORY_SHARED, this);
    if ((m_vertices.m_capacityAndFlags & 0x80000000) == 0)
    {
        collector->addChunk("Vertices", hkStatisticsCollector::MEMORY_SHARED, m_vertices.m_data, m_vertices.m_size * sizeof(hkVector4), (m_vertices.m_capacityAndFlags & 0x3fffffff) * sizeof(hkVector4));
    }
    if ((m_triangles.m_capacityAndFlags & 0x80000000) == 0)
    {
        collector->addChunk("Triangles", hkStatisticsCollector::MEMORY_SHARED, m_triangles.m_data, m_triangles.m_size * sizeof(Triangle), (m_triangles.m_capacityAndFlags & 0x3fffffff) * sizeof(Triangle));
    }
    if ((m_materialIndices.m_capacityAndFlags & 0x80000000) == 0)
    {
        collector->addChunk("MaterialIds", hkStatisticsCollector::MEMORY_SHARED, m_materialIndices.m_data, m_materialIndices.m_size, m_materialIndices.m_capacityAndFlags & 0x3fffffff);
    }
    collector->endObject();
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00929620 XB1.2.1 ? PC1.2 0x00781980 PC1.1 0x00816170 PC1.0 0x00816140 XB1.0 ?.
const hkShape* hkSimpleMeshShape::getChildShape(hkShapeKey key, hkShapeCollection::ShapeBuffer& buffer) const
{
	hkTriangleShape* t = new (buffer) hkTriangleShape(m_radius);
	t->setVertex(0, m_vertices[m_triangles[key].m_a]);
	t->setVertex(1, m_vertices[m_triangles[key].m_b]);
	t->setVertex(2, m_vertices[m_triangles[key].m_c]);
	return t;
}

// FUNCTION PC1.2.1 0x00929840 XB1.2.1 0x8285A6B0 PC1.2 0x00781BA0 PC1.1 0x00816390 PC1.0 0x00816360 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 F0x00929B80 XB1.2.1 ? PC1.2 F0x00781EF0 PC1.1 F0x00417FD0 PC1.0 F0x00807960 XB1.0 ?.
hkShapeType hkSimpleMeshShape::getType() const
{
    return HK_SHAPE_TRIANGLE_COLLECTION;
}
