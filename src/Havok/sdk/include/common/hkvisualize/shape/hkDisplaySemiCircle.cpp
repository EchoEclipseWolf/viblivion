// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplaySemiCircle.obj).

#include <hkbase/htl/hkArray.h>
#include <hkmath/basetypes/hkGeometry.h>
#include <hkmath/linear/hkRotation.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/shape/hkDisplaySemiCircle.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x008F4050 XB1.2.1 ? PC1.2 F0x007B0950 PC1.1 F0x00840AD0 PC1.0 F0x0080AFF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0094D2E0 XB1.2.1 0x8287A580 PC1.2 0x007A5680 PC1.1 0x00840320 PC1.0 0x00840210 XB1.0 ?.
void hkDisplaySemiCircle::generatePoints(hkArray<hkVector4>& points)
{
    hkReal thetaIncr = (m_thetaMax - m_thetaMin) / m_numSegments;

    hkRotation rot;
    rot.setAxisAngle(m_normal, m_thetaMin);

    hkVector4 startPos;
    startPos.setMul4(m_radius, m_perp);
    startPos.setRotatedDir(rot, startPos);
    startPos.add4(m_center);

    rot.setAxisAngle(m_normal, thetaIncr);

    points.setSize(m_numSegments + 2);
    points[0] = startPos;

    for (int i = 0; i <= m_numSegments; i++)
    {
        hkVector4 next;
        next = startPos;
        next.sub4(m_center);
        next.setRotatedDir(rot, next);
        next.add4(m_center);
        points[i + 1] = next;
        startPos = next;
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0094D430 XB1.2.1 0x8287A710 PC1.2 0x007A57D0 PC1.1 0x00840470 PC1.0 0x00840360 XB1.0 ?.
void hkDisplaySemiCircle::getWireframeGeometry(hkArray<hkVector4>& lines)
{
    hkArray<hkVector4> points;
    generatePoints(points);

    lines.setSize(2 * m_numSegments);
    int k = 0;

    for (int i = 0; i < m_numSegments; i++)
    {
        lines[k] = points[i];
        lines[++k] = points[i + 1];
        k++;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0094DAD0 XB1.2.1 ? PC1.2 F0x007A5E70 PC1.1 INLINEE PC1.0 0x00840170 XB1.0 ?.
hkVector4 hkDisplaySemiCircle::getPerp()
{
    return m_perp;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0094D1F0 XB1.2.1 ? PC1.2 0x007A5590 PC1.1 0x00840230 PC1.0 0x00840110 XB1.0 ?.
void hkDisplaySemiCircle::setParameters(const hkReal radius, const hkReal thetaMin, const hkReal thetaMax, const int numSegments, const hkVector4& center, const hkVector4& normal, const hkVector4& startPerp)
{
    m_center = center;
    m_normal = normal;
    m_perp = startPerp;
    m_thetaMin = thetaMin;
    m_thetaMax = thetaMax;
    m_radius = radius;
    m_numSegments = numSegments;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094D270 XB1.2.1 0x8287A4B0 PC1.2 0x007A5610 PC1.1 0x008402B0 PC1.0 0x008401A0 XB1.0 ?.
hkDisplaySemiCircle::hkDisplaySemiCircle() : hkDisplayGeometry(HK_DISPLAY_SEMICIRCLE)
{
    m_thetaMin = 0;
    m_thetaMax = 0;
    m_radius = 0;
    m_numSegments = 0;
    m_normal.setZero4();
    m_center.setZero4();
    m_perp.setZero4();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094D510 XB1.2.1 0x8287A820 PC1.2 0x007A58B0 PC1.1 0x00840550 PC1.0 0x00840440 XB1.0 ?.
void hkDisplaySemiCircle::buildGeometry()
{
    m_geometry = new hkGeometry;

    generatePoints(m_geometry->m_vertices);
    m_geometry->m_vertices.pushBack(m_center);

    int lastIndex = m_geometry->m_vertices.getSize() - 1;

    for (int i = 0; i < m_numSegments; i++)
    {
        m_geometry->m_triangles[i].set(lastIndex, i + 1, i);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094D1D0 XB1.2.1 ? PC1.2 0x007A5570 PC1.1 0x00840210 PC1.0 0x008400F0 XB1.0 ?.
hkReal hkDisplaySemiCircle::getRadius()
{
    return m_radius;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094D1E0 XB1.2.1 ? PC1.2 0x007A5580 PC1.1 0x00840220 PC1.0 0x00840100 XB1.0 ?.
int hkDisplaySemiCircle::getNumSegments()
{
    return m_numSegments;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094D240 XB1.2.1 ? PC1.2 0x007A55E0 PC1.1 0x00840280 PC1.0 0x00840160 XB1.0 ?.
hkVector4 hkDisplaySemiCircle::getNormal()
{
    return m_normal;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094D250 XB1.2.1 ? PC1.2 0x007A55F0 PC1.1 0x00840290 PC1.0 0x00840180 XB1.0 ?.
hkVector4 hkDisplaySemiCircle::getCenter()
{
    return m_center;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0094D1B0 XB1.2.1 ? PC1.2 F0x007A5550 PC1.1 F0x008401F0 PC1.0 F0x008400D0 XB1.0 ?.
hkReal hkDisplaySemiCircle::getThetaMin()
{
    return m_thetaMin;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0094D1C0 XB1.2.1 ? PC1.2 F0x007A5560 PC1.1 F0x00840200 PC1.0 F0x008400E0 XB1.0 ?.
hkReal hkDisplaySemiCircle::getThetaMax()
{
    return m_thetaMax;
}
