// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplayCylinder.obj).

#include <hkmath/basetypes/hkGeometry.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkQuaternion.h>
#include <hkvisualize/shape/hkDisplayCylinder.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00916380 XB1.2.1 0x8283AC08 PC1.2 0x0076E6A0 PC1.1 0x00808130 PC1.0 0x00808000 XB1.0 ?.
hkDisplayCylinder::hkDisplayCylinder(const hkVector4& top, const hkVector4& bottom, hkReal radius, int numSides, int numHeightSegments)
    : hkDisplayGeometry(HK_DISPLAY_CYLINDER), m_numSides(numSides), m_numHeightSegments(numHeightSegments)
{
    m_top = top;
    m_bottom = bottom;
    m_radius = radius;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00916400 XB1.2.1 0x8283ACB0 PC1.2 0x0076E720 PC1.1 0x008081B0 PC1.0 0x00808080 XB1.0 ?.
void hkDisplayCylinder::buildGeometry()
{
    int& heightSegments = m_numHeightSegments;

    {
        hkReal height;
        {
            hkVector4 segment;
            segment.setSub4(m_top, m_bottom);
            height = segment.length3();
        }

        const hkVector4& base = m_bottom;
        hkVector4 axis;
        axis.setSub4(m_top, m_bottom);
        axis.mul4(1.0f / heightSegments);

        hkVector4 unitAxis = axis;
        unitAxis.normalize3();
        hkVector4 radius;
        {
            hkVector4 tmp;
            if (hkMath::fabs(unitAxis(0)) > 0.5f)
            {
                hkVector4 v; v.set(0.0f, 1.0f, 0.0f, 0.0f); tmp = v;
            }
            else if (hkMath::fabs(unitAxis(1)) > 0.5f)
            {
                hkVector4 v; v.set(0.0f, 0.0f, 1.0f, 0.0f); tmp = v;
            }
            else if (hkMath::fabs(unitAxis(2)) > 0.5f)
            {
                hkVector4 v; v.set(1.0f, 0.0f, 0.0f, 0.0f); tmp = v;
            }
            radius.setCross(unitAxis, tmp);
            radius.mul4(m_radius);
        }
        hkQuaternion stepQuat; stepQuat.setAxisAngle(unitAxis, 6.28318548f / m_numSides);
        hkQuaternion currQuat; currQuat.setAxisAngle(unitAxis, 0);

        m_geometry = new hkGeometry;

        *(m_geometry->m_vertices.expandBy(1)) = base;
        {
            hkVector4 axisEnd;
            axisEnd.setMul4((hkReal)heightSegments, axis);
            axisEnd.add4(base);
            *(m_geometry->m_vertices.expandBy(1)) = axisEnd;
        }

        for (int s = 0; s < m_numSides; ++s)
        {
            hkVector4 point;
            {
                hkVector4 modRadius;
                modRadius.setRotatedDir(currQuat, radius);
                point.setAdd4(base, modRadius);
            }

            for (int h = 0; h < heightSegments; ++h)
            {
                *(m_geometry->m_vertices.expandBy(1)) = point;
                point.add4(axis);
            }
            *(m_geometry->m_vertices.expandBy(1)) = point;

            hkQuaternion tmp = currQuat;
            currQuat.setMul(tmp, stepQuat);
        }
    }

    {
        const int vertColLen = heightSegments + 1;
        const int allVertsCnt = 2 + m_numSides * (1 + heightSegments);
        int indices[4] = { 2 + 0, 2 + vertColLen, 2 + 1, 2 + vertColLen + 1 };

        for (int s = 0; s < m_numSides; ++s)
        {
            for (int h = 0; h < heightSegments; ++h)
            {
                m_geometry->m_triangles.expandBy(1)->set(indices[0], indices[1], indices[2]);
                m_geometry->m_triangles.expandBy(1)->set(indices[2], indices[1], indices[3]);
                ++indices[0];
                ++indices[1];
                ++indices[2];
                ++indices[3];
            }
            ++indices[0];
            ++indices[1];
            ++indices[2];
            ++indices[3];
            if (indices[3] >= allVertsCnt)
            {
                indices[1] += 2 - allVertsCnt;
                indices[3] += 2 - allVertsCnt;
            }
        }

        for (int base = 0; base < 2; ++base)
        {
            int start = 2 + (base ? heightSegments : 0);
            for (int s = 0; s < m_numSides; ++s)
            {
                int next = start + vertColLen;
                if (next >= allVertsCnt)
                {
                    next += 2 - allVertsCnt;
                }

                if (base)
                {
                    m_geometry->m_triangles.expandBy(1)->set(base, start, next);
                }
                else
                {
                    m_geometry->m_triangles.expandBy(1)->set(base, next, start);
                }
                start = next;
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkDisplayCylinder::getWireframeGeometry(class hkArray<class hkVector4> &)
{
}
