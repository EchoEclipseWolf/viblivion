// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplaySerializeOStream.obj).

#include <hkbase/htl/hkArray.h>
#include <hkbase/stream/hkStreamWriter.h>
#include <hkbase/stream/impl/hkBufferedStreamWriter.h>
#include <hkbase/stream/hkOArchive.h>
#include <hkvisualize/serialize/hkDisplaySerializeOStream.h>
#include <hkvisualize/shape/hkDisplayAABB.h>
#include <hkvisualize/shape/hkDisplayBox.h>
#include <hkvisualize/shape/hkDisplayCapsule.h>
#include <hkvisualize/shape/hkDisplayCone.h>
#include <hkvisualize/shape/hkDisplayPlane.h>
#include <hkvisualize/shape/hkDisplaySemiCircle.h>
#include <hkvisualize/shape/hkDisplaySphere.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00948750 XB1.2.1 0x82874C08 PC1.2 0x007A0B00 PC1.1 0x0083B7A0 PC1.0 0x0083B690 XB1.0 ?.
hkDisplaySerializeOStream::hkDisplaySerializeOStream(hkArray<char>& buffer)
    : hkOArchive(buffer)
{
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00948770 XB1.2.1 0x82874CB0 PC1.2 0x007A0B20 PC1.1 0x0083B7C0 PC1.0 0x0083B6B0 XB1.0 ?.
hkDisplaySerializeOStream::hkDisplaySerializeOStream(hkStreamWriter* writer)
    : hkOArchive(new hkBufferedStreamWriter(writer, 8192))
{
    m_writer->removeReference();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00948800 XB1.2.1 0x82874DE8 PC1.2 0x007A0BB0 PC1.1 0x0083B850 PC1.0 0x0083B740 XB1.0 ?.
void hkDisplaySerializeOStream::writeQuadVector4(const hkVector4& v)
{
    writeArrayFloat32(&v(0), 3);
}

// Name src: TDU PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00948810 XB1.2.1 0x82874DF0 PC1.2 0x007A0BC0 PC1.1 0x0083B860 PC1.0 0x0083B750 XB1.0 ?.
void hkDisplaySerializeOStream::writeTransform(const hkTransform& t)
{
    hkVector4 position = t.getTranslation();
    hkRotation rotation = t.getRotation();
    hkQuaternion orientation(rotation);

    writeArrayFloat32(&position(0), 3);
    writeArrayFloat32(&orientation(0), 4);
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00948880 XB1.2.1 0x82874E80 PC1.2 0x007A0C30 PC1.1 0x0083B8D0 PC1.0 0x0083B7C0 XB1.0 ?.
void hkDisplaySerializeOStream::writeGeometry(const hkGeometry& g)
{
    const int vertexCount = g.m_vertices.getSize();
    write32(vertexCount);
    for (int i = 0; i < vertexCount; ++i)
    {
        writeArrayFloat32(&g.m_vertices[i](0), 3);
    }

    const int triangleCount = g.m_triangles.getSize();
    write32(triangleCount);
    for (int i = 0; i < triangleCount; ++i)
    {
        writeTriangle(g.m_triangles[i]);
    }
}

/* Writes the type byte and the per-type parameters (the byte counts mirror computeBytesRequired). */
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00948910 XB1.2.1 0x82874F10 PC1.2 0x007A0CC0 PC1.1 0x0083B960 PC1.0 0x0083B850 XB1.0 ?.
void hkDisplaySerializeOStream::writeDisplayGeometry(hkDisplayGeometry* dg)
{
    hkDisplayGeometry* geometry = const_cast<hkDisplayGeometry*>(dg);
    const hkDisplayGeometryType type = geometry->getType();
    write8(static_cast<hkInt8>(type));
    switch (type)
    {
    case HK_DISPLAY_CONVEX:
        writeTransform(geometry->getTransform());
        writeGeometry(*geometry->getGeometry());
        return;
    case HK_DISPLAY_SPHERE:
    {
        hkDisplaySphere* s = static_cast<hkDisplaySphere*>(geometry);
        writeTransform(s->getTransform());
        writeFloat32(s->getSphere().getRadius());
        writeQuadVector4(s->getSphere().getPosition());
        write32(s->getXRes());
        write32(s->getYRes());
        return;
    }
    case HK_DISPLAY_CAPSULE:
    case HK_DISPLAY_CYLINDER:
    {
        hkDisplayCapsule* c = static_cast<hkDisplayCapsule*>(geometry);
        writeTransform(c->getTransform());
        writeFloat32(c->m_radius);
        writeQuadVector4(c->m_top);
        writeQuadVector4(c->m_bottom);
        write32(c->m_numSides);
        write32(c->m_numHeightSegments);
        return;
    }
    case HK_DISPLAY_BOX:
    {
        hkDisplayBox* b = static_cast<hkDisplayBox*>(geometry);
        writeTransform(b->getTransform());
        writeQuadVector4(b->getHalfExtents());
        return;
    }
    case HK_DISPLAY_AABB:
    {
        hkDisplayAABB* a = static_cast<hkDisplayAABB*>(geometry);
        writeQuadVector4(a->getMinExtent());
        writeQuadVector4(a->getMaxExtent());
        return;
    }
    case HK_DISPLAY_CONE:
    {
        hkDisplayCone* c = static_cast<hkDisplayCone*>(geometry);
        writeQuadVector4(c->getPosition());
        writeQuadVector4(c->getAxis());
        writeFloat32(c->getAngle());
        writeFloat32(c->getHeight());
        write32(c->getNumSegments());
        return;
    }
    case HK_DISPLAY_SEMICIRCLE:
    {
        hkDisplaySemiCircle* c = static_cast<hkDisplaySemiCircle*>(geometry);
        writeQuadVector4(c->getCenter());
        writeQuadVector4(c->getNormal());
        writeQuadVector4(c->getPerp());
        writeFloat32(c->getRadius());
        writeFloat32(c->getThetaMin());
        writeFloat32(c->getThetaMax());
        write32(c->getNumSegments());
        return;
    }
    case HK_DISPLAY_PLANE:
    {
        hkDisplayPlane* p = static_cast<hkDisplayPlane*>(geometry);
        writeQuadVector4(p->getCenter());
        writeQuadVector4(p->getNormal());
        writeQuadVector4(p->getPerpToNormal());
        writeFloat32(p->getExtents()(0));
        break;
    }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00948BC0 XB1.2.1 ? PC1.2 0x007A0F70 PC1.1 0x0083BC10 PC1.0 0x0083BB00 XB1.0 ?.
int hkDisplaySerializeOStream::computeBytesRequired(
    hkDisplayGeometry* geometry)
{
    const hkDisplayGeometryType type = geometry->getType();
    int bytes = 1;
    switch (type)
    {
    case HK_DISPLAY_CONVEX:
        bytes += 7 * 4;
        bytes += computeBytesRequired(*geometry->getGeometry());
        break;
    case HK_DISPLAY_SPHERE:
    case HK_DISPLAY_SEMICIRCLE:
        bytes += 7 * 4;
        bytes += 3 * 4 + 3 * 4;
        break;
    case HK_DISPLAY_CAPSULE:
    case HK_DISPLAY_CYLINDER:
        bytes += 7 * 4;
        bytes += 3 * 4 + 2 * 3 * 4;
        break;
    case HK_DISPLAY_BOX:
        bytes += 7 * 4;
        bytes += 3 * 4;
        break;
    case HK_DISPLAY_AABB:
        bytes += 2 * 3 * 4;
        break;
    case HK_DISPLAY_CONE:
        bytes += 2 * 3 * 4 + 3 * 4;
        break;
    case HK_DISPLAY_PLANE:
        bytes += 3 * 3 * 4 + 4;
        break;
    }
    return bytes;
}

/* compiler-generated scalar deleting destructor (the base archive destructor stays a call) */
// FUNCTION PC1.2.1 0x009487D0 XB1.2.1 0x82874D80 PC1.2 0x007A0B80 PC1.1 0x0083B820 PC1.0 0x0083B710 XB1.0 ?.
