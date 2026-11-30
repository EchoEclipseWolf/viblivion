// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkFastMeshShape.obj).

#include <hkcollide/shape/fastmesh/hkFastMeshShape.h>
#include <hkcollide/shape/Triangle/hkTriangleShape.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x0092A2B0 XB1.2.1 ? PC1.2 F0x00782960 PC1.1 F0x00816DF0 PC1.0 F0x00816DB0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0092A590 XB1.2.1 ? PC1.2 0x007828C0 PC1.1 0x008170C0 PC1.0 0x00817080 XB1.0 ?.
const hkShape* hkFastMeshShape::getChildShape(hkShapeKey key, hkShapeCollection::ShapeBuffer& buffer) const
{
    const Subpart& part = m_subparts.m_data[0];
    const float* vertexBase = part.m_vertexBase;
    const hkUint16* indices = reinterpret_cast<const hkUint16*>(reinterpret_cast<const char*>(part.m_indexBase) + key * part.m_indexStriding);
    const hkVector4* a = reinterpret_cast<const hkVector4*>(reinterpret_cast<const char*>(vertexBase) + indices[0] * part.m_vertexStriding);
    const hkVector4* b = reinterpret_cast<const hkVector4*>(reinterpret_cast<const char*>(vertexBase) + indices[1] * part.m_vertexStriding);
    const hkVector4* c = reinterpret_cast<const hkVector4*>(reinterpret_cast<const char*>(vertexBase) + indices[2] * part.m_vertexStriding);

    hkTriangleShape* triangle = new (&buffer) hkTriangleShape(m_radius);
    triangle->getVertex(0).setMul4(*a, m_scaling);
    triangle->getVertex(1).setMul4(*b, m_scaling);
    triangle->getVertex(2).setMul4(*c, m_scaling);
    return triangle;
}
