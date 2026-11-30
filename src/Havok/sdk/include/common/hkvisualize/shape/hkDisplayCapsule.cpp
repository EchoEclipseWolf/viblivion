// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplayCapsule.obj).

#include <hkbase/htl/hkAlgorithm.h>
#include <hkmath/basetypes/hkGeometry.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkQuaternion.h>
#include <hkmath/linear/hkRotation.h>
#include <hkmath/linear/hkTransform.h>
#include <hkvisualize/shape/hkDisplayCapsule.h>
#include <hkvisualize/shape/hkDisplayGeometry.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F4080 XB1.2.1 0x8280BEC8 PC1.2 0x0074C2B0 PC1.1 0x007DAA50 PC1.0 0x007DAA00 XB1.0 ?.
hkDisplayCapsule::hkDisplayCapsule(const hkVector4& top, const hkVector4& bottom, hkReal radius, int numSides, int numHeightSegments)
    : hkDisplayGeometry(HK_DISPLAY_CAPSULE), m_numSides(numSides), m_numHeightSegments(numHeightSegments)
{
    m_top = top;
    m_bottom = bottom;
    m_radius = radius;
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008F3FA0 XB1.2.1 ? PC1.2 0x0074C200 PC1.1 0x007DA9A0 PC1.0 0x007DA950 XB1.0 ?.
static hkBool isOutward(hkGeometry::Triangle& t, hkArray<hkVector4>& verts)
{
    hkVector4 e0;
    e0.setSub4(verts[t.m_b], verts[t.m_a]);
    hkVector4 e1;
    e1.setSub4(verts[t.m_c], verts[t.m_a]);
    hkVector4 c;
    c.setCross(e0, e1);
    return c.dot3(verts[t.m_a]) > 0.0f;
}

// Winding fix-up: the sweep below is built around the capsule centre (translation added afterwards), so a triangle
// faces outward exactly when cross(b - a, c - a) . a > 0 (isOutward); inward triangles get their a and b swapped.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F4100 XB1.2.1 ? PC1.2 0x0074C330 PC1.1 0x007DAAD0 PC1.0 0x007DAA80 XB1.0 ?.
void hkDisplayCapsule::buildGeometry()
{
    const hkVector4& start = m_top;
    const hkVector4& end = m_bottom;
    const hkReal radius = m_radius;
    const int heightSamples = m_numHeightSegments;
    const int thetaSamples = m_numSides;
    const int phiSamples = thetaSamples >> 1;

    hkArray<hkVector4> verts;
    hkTransform capsuleToLocal;

    hkVector4 axis;
    axis.setSub4(end, start);
    hkReal height = axis.length3();
    if (height > 0.0f)
    {
        axis.normalize3();
        hkVector4 canonicalZ; canonicalZ.set(0.0f, 0.0f, 1.0f, 0.0f);
        if (hkMath::fabs(axis.dot3(canonicalZ)) < 1 - 1e-5f)
        {
            hkRotation rotation;
            hkVector4& col0 = rotation.getColumn(0);
            hkVector4& col1 = rotation.getColumn(1);
            hkVector4& col2 = rotation.getColumn(2);
            col2 = axis;
            col1.setCross(col2, canonicalZ);
            col1.normalize3();
            col0.setCross(col2, col1);
            capsuleToLocal.setRotation(rotation);
        }
        else
        {
            capsuleToLocal.setIdentity();
        }
    }
    else
    {
        capsuleToLocal.setIdentity();
    }

    {
        hkVector4 toCentre;
        toCentre.setAdd4(start, end);
        toCentre.mul4(0.5f);
        capsuleToLocal.setTranslation(toCentre);
    }

    int i, j;
    hkVector4 vert;
    hkVector4 bottomInGeom; bottomInGeom.set(0, 0, -height / 2);
    hkVector4 topInGeom; topInGeom.set(0, 0, height / 2);
    hkVector4 axisInGeom;
    axisInGeom.setSub4(topInGeom, bottomInGeom);
    hkVector4 axisNInGeom; axisNInGeom.set(0, 0, 1);
    hkVector4 normalInGeom; normalInGeom.set(1, 0, 0);
    hkVector4 binormalInGeom; binormalInGeom.set(0, -1, 0);

    verts.reserveExactly(2 * phiSamples * thetaSamples + 2 + (heightSamples - 1) * thetaSamples);

    vert = hkVector4(0, 0, height * 0.5f + radius);
    vert.setTransformedPos(capsuleToLocal, vert);
    verts.pushBack(vert);

    for (i = phiSamples - 1; i >= 0; i--)
    {
        hkQuaternion qTop(binormalInGeom, hkReal(i) / phiSamples * HK_REAL_PI * .5f);
        hkVector4 topElevation;
        topElevation.setRotatedDir(qTop, normalInGeom);
        for (j = 0; j < thetaSamples; j++)
        {
            hkQuaternion rotationTop(axisNInGeom, hkReal(j) / thetaSamples * HK_REAL_PI * 2);
            hkVector4 topDirection;
            topDirection.setRotatedDir(rotationTop, topElevation);
            hkReal dist = radius;
            vert.setAddMul4(topInGeom, topDirection, dist);
            vert.setTransformedPos(capsuleToLocal, vert);
            verts.pushBack(vert);
        }
    }

    for (j = heightSamples - 1; j > 0; j--)
    {
        for (i = 0; i < thetaSamples; i++)
        {
            hkQuaternion q(axisNInGeom, hkReal(i) / thetaSamples * HK_REAL_PI * 2);
            hkVector4 direction;
            direction.setRotatedDir(q, normalInGeom);
            hkVector4 s;
            s.setAddMul4(bottomInGeom, axisInGeom, hkReal(j) / hkReal(heightSamples));
            hkReal dist = radius;
            vert.setAddMul4(s, direction, dist);
            vert.setTransformedPos(capsuleToLocal, vert);
            verts.pushBack(vert);
        }
    }

    for (i = 0; i < phiSamples; i++)
    {
        hkQuaternion qBottom(binormalInGeom, -hkReal(i) / phiSamples * HK_REAL_PI * .5f);
        hkVector4 bottomElevation;
        bottomElevation.setRotatedDir(qBottom, normalInGeom);
        for (j = 0; j < thetaSamples; j++)
        {
            hkQuaternion rotationBottom(axisNInGeom, hkReal(j) / thetaSamples * HK_REAL_PI * 2);
            hkVector4 bottomDirection;
            bottomDirection.setRotatedDir(rotationBottom, bottomElevation);
            hkReal dist = radius;
            vert.setAddMul4(bottomInGeom, bottomDirection, dist);
            vert.setTransformedPos(capsuleToLocal, vert);
            verts.pushBack(vert);
        }
    }

    vert.set(0, 0, -(height * 0.5f + radius));
    vert.setTransformedPos(capsuleToLocal, vert);
    verts.pushBack(vert);

    hkGeometry* geom = new hkGeometry;
    /* now move the centred sweep to the capsule centre and into world space */
    geom->m_vertices = verts;
    for (int vi = 0; vi < geom->m_vertices.getSize(); ++vi)
    {
        geom->m_vertices[vi].setTransformedPos(m_transform, geom->m_vertices[vi]);
    }

    hkGeometry::Triangle tr;

    int currentBaseIndex = 1;
    for (i = 0; i < thetaSamples; i++)
    {
        tr.m_a = 0;
        tr.m_b = currentBaseIndex + i;
        tr.m_c = currentBaseIndex + (i + 1) % (thetaSamples);
        if (!isOutward(tr, verts))
        {
            hkAlgorithm::swap(tr.m_b, tr.m_a);
        }
        geom->m_triangles.pushBack(tr);
    }

    for (j = 0; j < 2 * (phiSamples - 1) + heightSamples; j++)
    {
        for (i = 0; i < thetaSamples; i++)
        {
            tr.m_a = currentBaseIndex + i;
            tr.m_b = currentBaseIndex + thetaSamples + i;
            tr.m_c = currentBaseIndex + thetaSamples + (i + 1) % (thetaSamples);
            if (!isOutward(tr, verts))
            {
                hkAlgorithm::swap(tr.m_b, tr.m_a);
            }
            geom->m_triangles.pushBack(tr);

            tr.m_a = currentBaseIndex + i;
            tr.m_b = currentBaseIndex + (i + 1) % (thetaSamples);
            tr.m_c = currentBaseIndex + thetaSamples + (i + 1) % (thetaSamples);
            if (!isOutward(tr, verts))
            {
                hkAlgorithm::swap(tr.m_b, tr.m_a);
            }
            geom->m_triangles.pushBack(tr);
        }
        currentBaseIndex += thetaSamples;
    }

    for (i = 0; i < thetaSamples; i++)
    {
        tr.m_a = currentBaseIndex + i;
        tr.m_b = currentBaseIndex + (i + 1) % (thetaSamples);
        tr.m_c = currentBaseIndex + thetaSamples;
        if (!isOutward(tr, verts))
        {
            hkAlgorithm::swap(tr.m_b, tr.m_a);
        }
        geom->m_triangles.pushBack(tr);
    }

    m_geometry = geom;
}

// FUNCTION PC1.2.1 0x008F4050 XB1.2.1 ? PC1.2 0x007B0950 PC1.1 0x00840AD0 PC1.0 0x0080AFF0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkDisplayCapsule::getWireframeGeometry(class hkArray<class hkVector4> &)
{
}
