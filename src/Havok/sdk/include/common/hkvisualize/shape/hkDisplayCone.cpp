// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplayCone.obj).

#include <hkbase/htl/hkArray.h>
#include <hkmath/basetypes/hkGeometry.h>
#include <hkmath/linear/hkQuaternion.h>
#include <hkmath/linear/hkVector4.h>
#include <hkmath/linear/hkVector4Util.h>
#include <hkvisualize/shape/hkDisplayCone.h>

// Name src: TDU PDB; body from Havok 5.1 donor. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0094DB40 XB1.2.1 0x8287B0B8 PC1.2 0x007A5EE0 PC1.1 0x00840B60 PC1.0 0x00840A40 XB1.0 ?.
void hkDisplayCone::generateConeVertices(hkArray<hkVector4>& conePoints)
{
    conePoints.setSize(m_numSegments);

    hkVector4 perpVector;
    hkVector4Util::calculatePerpendicularVector(m_coneAxis, perpVector);
    perpVector.normalize3();

    hkQuaternion rotationFromNormal(perpVector, m_coneAngle);
    hkQuaternion rotationAboutAxis(m_coneAxis, 6.28318548f / m_numSegments);

    hkVector4 offsetDirection;
    offsetDirection.setRotatedDir(rotationFromNormal, m_coneAxis);

    for (int i = 0; i < m_numSegments; i++)
    {
        conePoints[i] = m_startPos;
        conePoints[i].addMul4(m_coneHeight, offsetDirection);
        offsetDirection.setRotatedDir(rotationAboutAxis, offsetDirection);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094DAE0 XB1.2.1 ? PC1.2 0x007A5E80 PC1.1 0x00840B00 PC1.0 0x008409E0 XB1.0 ?.
hkDisplayCone::hkDisplayCone()
    : hkDisplayGeometry(HK_DISPLAY_CONE), m_numSegments(0), m_coneAngle(0), m_coneHeight(0)
{
    m_startPos.setZero4();
    m_coneAxis.setZero4();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0094DE80 XB1.2.1 0x8287B3F0 PC1.2 0x007A6220 PC1.1 0x00840EA0 PC1.0 0x00840D80 XB1.0 ?.
void hkDisplayCone::getWireframeGeometry(hkArray<hkVector4>& lines)
{
    hkArray<hkVector4> conePoints;
    generateConeVertices(conePoints);
    lines.setSize(4 * m_numSegments);
    int k = 0;
    for (int j = 0; j < m_numSegments; )
    {
        lines[k] = m_startPos;
        lines[++k] = conePoints[j];
        lines[++k] = conePoints[j];
        int next_point_index = (++j) % m_numSegments;
        lines[++k] = conePoints[next_point_index];
        k++;
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0094DA90 XB1.2.1 ? PC1.2 0x007A5E30 PC1.1 0x00840A90 PC1.0 0x008409A0 XB1.0 ?.
void hkDisplayCone::setParameters(const hkReal coneAngle, const hkReal coneHeight, const int numSegments, const hkVector4& coneAxis, const hkVector4& startPos)
{
    m_coneAngle = coneAngle;
    m_startPos = startPos;
    m_coneAxis = coneAxis;
    m_coneHeight = coneHeight;
    m_numSegments = numSegments;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094DFA0 XB1.2.1 0x8287B548 PC1.2 0x007A6340 PC1.1 0x00840FC0 PC1.0 0x00840EA0 XB1.0 ?.
void hkDisplayCone::buildGeometry()
{
    m_geometry = new hkGeometry;
    generateConeVertices(m_geometry->m_vertices);
    m_geometry->m_vertices.pushBack(m_startPos);
    m_geometry->m_triangles.setSize(m_numSegments);
    int i;
    for (i = 0; i < m_numSegments - 1; i++)
        m_geometry->m_triangles[i].set(m_numSegments, i + 1, i);
    m_geometry->m_triangles[i].set(m_numSegments, 0, i);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094DA60 XB1.2.1 ? PC1.2 0x007A5E00 PC1.1 0x0061B8F0 PC1.0 F0x006DFDA0 XB1.0 ?.
hkReal hkDisplayCone::getHeight()
{
    return m_coneHeight;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094DA70 XB1.2.1 ? PC1.2 0x007A5E10 PC1.1 F0x004A2130 PC1.0 F0x004A2270 XB1.0 ?.
hkReal hkDisplayCone::getAngle()
{
    return m_coneAngle;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094DA80 XB1.2.1 ? PC1.2 0x007A5E20 PC1.1 F0x005F7A50 PC1.0 0x00840990 XB1.0 ?.
int hkDisplayCone::getNumSegments()
{
    return m_numSegments;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x0094D240 XB1.2.1 ? PC1.2 F0x007A55E0 PC1.1 F0x00840280 PC1.0 F0x00840160 XB1.0 ?.
hkVector4 hkDisplayCone::getPosition()
{
    return m_startPos;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x0094DAD0 XB1.2.1 ? PC1.2 0x007A5E70 PC1.1 INLINEE PC1.0 F0x00840170 XB1.0 ?.
hkVector4 hkDisplayCone::getAxis()
{
    return m_coneAxis;
}
