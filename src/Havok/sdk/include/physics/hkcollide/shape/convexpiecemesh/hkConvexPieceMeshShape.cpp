// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkConvexPieceMeshShape.obj).

#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/shape/convexpiecemesh/hkConvexPieceMeshShape.h>
#include <hkcollide/shape/convexpiecemesh/hkConvexPieceShape.h>
#include <hkcollide/shape/Triangle/hkTriangleShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092AA60 XB1.2.1 ? PC1.2 F0x007414F0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
hkShapeType hkConvexPieceMeshShape::getType() const { return HK_SHAPE_COLLECTION; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092A380 XB1.2.1 ? PC1.2 F0x00725C70 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
hkShapeKey hkConvexPieceMeshShape::getFirstKey() const { return 0; }

// Union of the child AABBs, starting from an empty box.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092ADC0 XB1.2.1 0x8285C0C0 PC1.2 0x007830F0 PC1.1 0x008178F0 PC1.0 0x008178A0 XB1.0 ?.
void hkConvexPieceMeshShape::getAabb(const hkTransform& localToWorld, hkReal tolerance, hkAabb& out) const
{
	out.m_min.set(HK_REAL_MAX, HK_REAL_MAX, HK_REAL_MAX, 0.0f);
	out.m_max.set(-HK_REAL_MAX, -HK_REAL_MAX, -HK_REAL_MAX, 0.0f);
	ShapeBuffer buffer;
	hkAabb childAabb;
	for (hkShapeKey key = getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = getNextKey(key))
	{
		const hkShape* child = getChildShape(key, buffer);
		child->getAabb(localToWorld, tolerance, childAabb);
		out.m_min.setMin4(out.m_min, childAabb.m_min);
		out.m_max.setMax4(out.m_max, childAabb.m_max);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092AE80 XB1.2.1 0x8285C240 PC1.2 0x007831B0 PC1.1 0x008179B0 PC1.0 0x00817960 XB1.0 ?.
void hkConvexPieceMeshShape::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject("CvxPieceMesh", hkStatisticsCollector::MEMORY_SHARED, this);
    collector->addArray("Stream", hkStatisticsCollector::MEMORY_SHARED, m_convexPieceStream->m_convexPieceOffsets);
    collector->addArray("Stream", hkStatisticsCollector::MEMORY_SHARED, m_convexPieceStream->m_convexPieceSingleTriangles);
    collector->addArray("Stream", hkStatisticsCollector::MEMORY_SHARED, m_convexPieceStream->m_convexPieceStream);
    collector->addChildObject("DisplayMesh", hkStatisticsCollector::MEMORY_SHARED, m_displayMesh);
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092AAE0 XB1.2.1 ? PC1.2 0x00782E10 PC1.1 0x00817610 PC1.0 0x008175C0 XB1.0 ?.
hkShapeKey hkConvexPieceMeshShape::getNextKey(hkShapeKey oldKey) const
{
    int next = (int)oldKey + 1;
    if (next >= (int)(m_convexPieceStream->m_convexPieceSingleTriangles.m_size + m_convexPieceStream->m_convexPieceOffsets.m_size))
    {
        next = -1;
    }
    return (hkShapeKey)next;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092AD10 XB1.2.1 ? PC1.2 0x00783040 PC1.1 0x00817840 PC1.0 0x008177F0 XB1.0 ?.
unsigned int hkConvexPieceMeshShape::getCollisionFilterInfo(unsigned int key) const
{
    unsigned int info;
    const hkConvexPieceStreamData* stream = m_convexPieceStream;
    if (key < (unsigned int)stream->m_convexPieceOffsets.m_size)
    {
        info = stream->m_convexPieceStream.m_data[stream->m_convexPieceOffsets.m_data[key] + 1];
    }
    else
    {
        info = m_convexPieceStream->m_convexPieceSingleTriangles.m_data[key - m_convexPieceStream->m_convexPieceOffsets.m_size];
    }
    return m_displayMesh->getCollisionFilterInfo(info);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x0092AB00 XB1.2.1 0x8285BE70 PC1.2 0x00782E30 PC1.1 0x00817630 PC1.0 0x008175E0 XB1.0 ?.
const hkShape* hkConvexPieceMeshShape::getChildShape(hkShapeKey key, hkShapeCollection::ShapeBuffer& buffer) const
{
    hkConvexPieceShape* piece = new (&buffer) hkConvexPieceShape(m_radius);
    piece->m_container = m_displayMesh;
    const hkConvexPieceStreamData* streamData = m_convexPieceStream;
    if (key < (hkUint32)streamData->m_convexPieceOffsets.m_size)
    {
        const hkUint32 streamOffset = streamData->m_convexPieceOffsets.m_data[key];
        const hkUint32* stream = streamData->m_convexPieceStream.m_data + streamOffset;
        piece->m_numKeys = stream[0];
        piece->m_keys = (const int*)(stream + 1);
        hkVector4* vertices = (hkVector4*)(((hkUlong)&buffer + sizeof(hkConvexPieceShape) + 15) & ~(hkUlong)15);
        piece->m_vertices = vertices;
        piece->m_numVertices = 0;
        for (int t = 0; t < piece->m_numKeys; ++t)
        {
            hkShapeCollection::ShapeBuffer triangleBuffer;
            const hkShapeKey triangleKey = piece->m_keys[t];
            const hkTriangleShape* triangle = (const hkTriangleShape*)m_displayMesh->getChildShape(triangleKey, triangleBuffer);
            for (int c = 0; c < 3; ++c)
            {
                unsigned int vid = t * 3 + c;
                if (stream[1 + stream[0] + vid / 31] & (1u << (vid % 31)))
                {
                    *vertices = (&triangle->getVertex(0))[c];
                    vertices++;
                    piece->m_numVertices++;
                }
            }
        }
    }
    else
    {
        piece->m_numKeys = 1;
        const hkShapeKey* keys = (const hkShapeKey*)m_convexPieceStream->m_convexPieceSingleTriangles.m_data + (key - m_convexPieceStream->m_convexPieceOffsets.m_size);
        piece->m_keys = (const int*)keys;
        hkVector4* vertices = (hkVector4*)(((hkUlong)&buffer + sizeof(hkConvexPieceShape) + 15) & ~(hkUlong)15);
        piece->m_vertices = vertices;
        piece->m_numVertices = 3;
        hkShapeCollection::ShapeBuffer triangleBuffer;
        const hkShapeKey triangleKey = piece->m_keys[0];
        const hkTriangleShape* triangle = (const hkTriangleShape*)m_displayMesh->getChildShape(triangleKey, triangleBuffer);
        vertices[0] = triangle->getVertex(0);
        vertices[1] = triangle->getVertex(1);
        vertices[2] = triangle->getVertex(2);
    }
    return piece;
}
