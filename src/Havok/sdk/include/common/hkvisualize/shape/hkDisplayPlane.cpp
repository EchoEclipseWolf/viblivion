// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplayPlane.obj).

#include <hkbase/htl/hkArray.h>
#include <hkmath/basetypes/hkGeometry.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/shape/hkDisplayPlane.h>

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x008F4050 XB1.2.1 ? PC1.2 F0x007B0950 PC1.1 F0x00840AD0 PC1.0 F0x0080AFF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0094D600 XB1.2.1 0x8287A938 PC1.2 0x007A59A0 PC1.1 0x00840630 PC1.0 0x00840530 XB1.0 ?.
void hkDisplayPlane::createPlanePoints(hkVector4* points)
{
    hkVector4 otherDir;
    otherDir.setCross(m_normal, m_perpToNormal);

    for (int i = 0; i < 4; i++)
    {
        points[i] = m_center;
    }

    hkVector4 offset1;
    hkVector4 offset2;
    offset1.setMul4(m_extent, otherDir);
    offset2.setMul4(m_extent, m_perpToNormal);

    points[0].add4(offset1);
    points[0].add4(offset2);
    points[1].add4(offset1);
    points[1].sub4(offset2);
    points[2].sub4(offset1);
    points[2].add4(offset2);
    points[3].sub4(offset1);
    points[3].sub4(offset2);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0094D6D0 XB1.2.1 ? PC1.2 0x007A5A70 PC1.1 0x00840700 PC1.0 0x00840600 XB1.0 ?.
void hkDisplayPlane::setParameters(const hkVector4& normal,
    const hkVector4& perpToNormal, const hkVector4& center,
    const hkVector4& extent)
{
    m_normal = normal;
    m_center = center;
    m_perpToNormal = perpToNormal;
    m_extent = extent;
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x0094D7F0 XB1.2.1 0x8287ABB8 PC1.2 0x007A5B90 PC1.1 0x00840820 PC1.0 0x00840720 XB1.0 ?.
void hkDisplayPlane::getWireframeGeometry(hkArray<hkVector4>& lines)
{
    lines.setSize(12);
    hkVector4 points[4];
    createPlanePoints(points);
    lines[0] = points[0];
    lines[1] = points[1];
    lines[2] = points[1];
    lines[3] = points[2];
    lines[4] = points[2];
    lines[5] = points[3];
    lines[6] = points[3];
    lines[7] = points[0];
    lines[8] = points[0];
    lines[9] = points[2];
    lines[10] = points[1];
    lines[11] = points[3];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094D8B0 XB1.2.1 0x8287AD18 PC1.2 0x007A5C50 PC1.1 0x008408E0 PC1.0 0x008407E0 XB1.0 ?.
void hkDisplayPlane::buildGeometry()
{
    m_geometry = new hkGeometry;
    m_geometry->m_vertices.setSize(5);
    m_geometry->m_vertices[4] = m_center;
    createPlanePoints(&m_geometry->m_vertices[0]);
    m_geometry->m_triangles.expandBy(1)->set(2,4,3);
    m_geometry->m_triangles.expandBy(1)->set(0,4,2);
    m_geometry->m_triangles.expandBy(1)->set(1,4,0);
    m_geometry->m_triangles.expandBy(1)->set(3,4,1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094D5D0 XB1.2.1 ? PC1.2 0x007A5970 PC1.1 INLINEE PC1.0 0x00840500 XB1.0 ?.
hkVector4& hkDisplayPlane::getNormal()
{
    return m_normal;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094D5E0 XB1.2.1 ? PC1.2 0x007A5980 PC1.1 0x00840610 PC1.0 0x00840510 XB1.0 ?.
hkVector4& hkDisplayPlane::getPerpToNormal()
{
    return m_perpToNormal;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094D5F0 XB1.2.1 ? PC1.2 0x007A5990 PC1.1 0x00840620 PC1.0 0x00840520 XB1.0 ?.
hkVector4& hkDisplayPlane::getExtents()
{
    return m_extent;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0094D710 XB1.2.1 0x8287AA38 PC1.2 0x007A5AB0 PC1.1 0x00840740 PC1.0 0x00840640 XB1.0 ?.
hkDisplayPlane::hkDisplayPlane(const hkVector4& normal, const hkVector4& perpToNormal, const hkVector4& center, const hkVector4& extent)
    : hkDisplayGeometry(HK_DISPLAY_PLANE)
{
    m_normal = normal;
    m_center = center;
    m_perpToNormal = perpToNormal;
    m_extent = extent;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094D790 XB1.2.1 0x8287AAF0 PC1.2 0x007A5B30 PC1.1 0x008407C0 PC1.0 0x008406C0 XB1.0 ?.
hkDisplayPlane::hkDisplayPlane() : hkDisplayGeometry(HK_DISPLAY_PLANE)
{
    m_extent.setZero4();
    m_normal.setZero4();
    m_center.setZero4();
    m_perpToNormal.setZero4();
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x009492D0 XB1.2.1 ? PC1.2 F0x007A1670 PC1.1 F0x0083C310 PC1.0 F0x00753440 XB1.0 ?.
hkVector4& hkDisplayPlane::getCenter()
{
    return m_center;
}
