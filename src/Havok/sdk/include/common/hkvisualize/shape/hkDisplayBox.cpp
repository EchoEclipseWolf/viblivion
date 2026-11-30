// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplayBox.obj).

#include <hkbase/htl/hkArray.h>
#include <hkmath/basetypes/hkGeometry.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/shape/hkDisplayBox.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x008F4050 XB1.2.1 ? PC1.2 F0x007B0950 PC1.1 F0x00840AD0 PC1.0 F0x0080AFF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00949D90 XB1.2.1 0x82876BF0 PC1.2 0x007A2130 PC1.1 0x0083CDD0 PC1.0 0x0083CCB0 XB1.0 ?.
void hkDisplayBox::getWireframeGeometry(hkArray<hkVector4>& lines)
{
    lines.setSize(24);

    hkVector4 points[8];

    // points
    {
        for (int i = 0; i < 8; i++)
        {
            hkVector4 v = m_halfExtents;
            if (i & 1) v(0) *= -1.0f;
            if (i & 2) v(1) *= -1.0f;
            if (i & 4) v(2) *= -1.0f;
            points[i].setTransformedPos(m_transform, v);
        }
    }

    // edges
    {
        int k = 0;
        for (int i = 0; i < 8; i++)
        {
            for (int bit = 1; bit < 8; bit <<= 1)
            {
                int j = i ^ bit;

                if (i < j)
                {
                    lines[k++] = points[i];
                    lines[k++] = points[j];
                }
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00949D00 XB1.2.1 0x8283F508 PC1.2 0x007A20A0 PC1.1 0x0083CD40 PC1.0 0x0083CC20 XB1.0 ?.
hkDisplayBox::hkDisplayBox() : hkDisplayGeometry(HK_DISPLAY_BOX)
{
    m_halfExtents.setZero4();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00949D50 XB1.2.1 ? PC1.2 0x007A20F0 PC1.1 0x0083CD90 PC1.0 0x0083CC70 XB1.0 ?.
void hkDisplayBox::setParameters(const hkVector4& halfExtents, const hkTransform& t)
{
    m_halfExtents = halfExtents;
    m_transform = t;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00949CA0 XB1.2.1 ? PC1.2 0x007A2040 PC1.1 0x0083CCE0 PC1.0 0x0083CBC0 XB1.0 ?.
hkDisplayBox::hkDisplayBox(const hkVector4& halfExtents) : hkDisplayGeometry(HK_DISPLAY_BOX), m_halfExtents(halfExtents)
{
    m_halfExtents = halfExtents;
}

// Name src: TDU PDB; body from Havok donor hkDisplayBox.cpp.
// FUNCTION PC1.2.1 0x00949EC0 XB1.2.1 0x82876D40 PC1.2 0x007A2260 PC1.1 0x0083CF00 PC1.0 0x0083CDE0 XB1.0 ?.
void hkDisplayBox::buildGeometry()
{
    m_geometry = new hkGeometry;

    m_geometry->m_vertices.expandBy(1)->set(-m_halfExtents(0), m_halfExtents(1), m_halfExtents(2));
    m_geometry->m_vertices.expandBy(1)->set(m_halfExtents(0), m_halfExtents(1), m_halfExtents(2));
    m_geometry->m_vertices.expandBy(1)->set(m_halfExtents(0), -m_halfExtents(1), m_halfExtents(2));
    m_geometry->m_vertices.expandBy(1)->set(-m_halfExtents(0), -m_halfExtents(1), m_halfExtents(2));
    m_geometry->m_vertices.expandBy(1)->set(-m_halfExtents(0), m_halfExtents(1), -m_halfExtents(2));
    m_geometry->m_vertices.expandBy(1)->set(m_halfExtents(0), m_halfExtents(1), -m_halfExtents(2));
    m_geometry->m_vertices.expandBy(1)->set(m_halfExtents(0), -m_halfExtents(1), -m_halfExtents(2));
    m_geometry->m_vertices.expandBy(1)->set(-m_halfExtents(0), -m_halfExtents(1), -m_halfExtents(2));

    for (int i = 0; i < m_geometry->m_vertices.getSize(); i++)
    {
        m_geometry->m_vertices[i].setTransformedPos(m_transform, m_geometry->m_vertices[i]);
    }

    m_geometry->m_triangles.expandBy(1)->set(3, 2, 1);
    m_geometry->m_triangles.expandBy(1)->set(3, 1, 0);
    m_geometry->m_triangles.expandBy(1)->set(6, 7, 4);
    m_geometry->m_triangles.expandBy(1)->set(6, 4, 5);
    m_geometry->m_triangles.expandBy(1)->set(4, 7, 3);
    m_geometry->m_triangles.expandBy(1)->set(4, 3, 0);
    m_geometry->m_triangles.expandBy(1)->set(2, 6, 5);
    m_geometry->m_triangles.expandBy(1)->set(2, 5, 1);
    m_geometry->m_triangles.expandBy(1)->set(7, 6, 2);
    m_geometry->m_triangles.expandBy(1)->set(7, 2, 3);
    m_geometry->m_triangles.expandBy(1)->set(1, 5, 4);
    m_geometry->m_triangles.expandBy(1)->set(1, 4, 0);
}
