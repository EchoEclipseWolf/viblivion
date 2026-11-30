// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkConvexVerticesShape.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/shape/ConvexVertices/hkConvexVerticesShape.h>
#include <hkcollide/shape/hkCdVertex.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/basetypes/hkStridedVertices.h>
#include <hkmath/linear/hkTransform.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x009176F0 XB1.2.1 ? PC1.2 F0x0076FA10 PC1.1 F0x007FF100 PC1.0 F0x007FEF80 XB1.0 ?.
// FUNCTION PC1.2.1 0x00916BB0 XB1.2.1 ? PC1.2 0x0076EED0 PC1.1 0x00808960 PC1.0 0x00808830 XB1.0 ?.
void hkConvexVerticesShape::getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo& info) const
{
    info.m_numSpheres = m_numVertices;
    info.m_useBuffer = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00916BD0 XB1.2.1 ? PC1.2 0x0076EEF0 PC1.1 0x00808980 PC1.0 0x00808850 XB1.0 ?.
void hkConvexVerticesShape::getFirstVertex(hkVector4& vertex) const
{
    vertex(0) = m_rotatedVertices.m_data[0].m_x(0);
    vertex(1) = m_rotatedVertices.m_data[0].m_y(0);
    vertex(2) = m_rotatedVertices.m_data[0].m_z(0);
    vertex(3) = 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00917640 XB1.2.1 ? PC1.2 0x0076F960 PC1.1 0x008093F0 PC1.0 0x008092C0 XB1.0 ?.
void hkConvexVerticesShape::getAabb(const hkTransform& localToWorld, float tolerance, hkAabb& out) const
{
    hkAabbUtil::calcAabb(localToWorld, m_aabbHalfExtents, m_aabbCenter, tolerance + m_radius, out);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00917720 XB1.2.1 0x8283BFA8 PC1.2 0x0076FA40 PC1.1 0x008094D0 PC1.0 0x008093A0 XB1.0 ?.
hkConvexVerticesShape::hkConvexVerticesShape(hkStridedVertices vertsIn, const hkArray<hkVector4>& planeEquations, float radius)
    : hkConvexShape(radius)
{
    m_planeEquations = planeEquations;
    copyVertexData(vertsIn.m_vertices, vertsIn.m_striding, vertsIn.m_numVertices);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00917290 XB1.2.1 0x8283BC80 PC1.2 0x0076F5B0 PC1.1 0x00809040 PC1.0 0x00808F10 XB1.0 ?.
void hkConvexVerticesShape::copyVertexData(const float* vertices, int byteStride, int numVertices)
{
    const int paddedVertexCount = (numVertices + 3) & ~3;
    m_numVertices = numVertices;
    m_rotatedVertices.setSize(paddedVertexCount / 4);
    const float* v = vertices;
    int i;
    for (i = 0; i < numVertices; i++)
    {
        int a = i / 4;
        int b = i & 3;
        m_rotatedVertices[a].m_x(b) = v[0];
        m_rotatedVertices[a].m_y(b) = v[1];
        m_rotatedVertices[a].m_z(b) = v[2];
        v = (const float*)((const char*)v + byteStride);
    }
    v = (const float*)((const char*)v - byteStride);
    for (; i < paddedVertexCount; i++)
    {
        int a = i >> 2;
        int b = i & 3;
        m_rotatedVertices[a].m_x(b) = v[0];
        m_rotatedVertices[a].m_y(b) = v[1];
        m_rotatedVertices[a].m_z(b) = v[2];
    }
    hkAabb bounds;
    hkAabbUtil::calcAabb(vertices, numVertices, byteStride, bounds);
    m_aabbCenter.setAdd4(bounds.m_min, bounds.m_max);
    m_aabbCenter.mul4(0.5f);
    m_aabbHalfExtents.setSub4(bounds.m_max, bounds.m_min);
    m_aabbHalfExtents.mul4(0.5f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009174D0 XB1.2.1 ? PC1.2 0x0076F7F0 PC1.1 0x00809280 PC1.0 0x00809150 XB1.0 ?.
const hkSphere* hkConvexVerticesShape::getCollisionSpheres(hkSphere* sphereBuffer) const
{
    /* 4x unrolled over the transposed blocks (the compiler output unrolls by hand-written lanes) */
    hkSphere* out = sphereBuffer;
    const FourVectors* v = m_rotatedVertices.m_data;
    int last = m_numVertices - 1;
    hkVector4 p;
    if (last >= 3)
    {
        int blocks = hkUint32(last + 1) >> 2;
        last -= blocks * 4;
        do
        {
            p(0) = v->m_x(0); p(1) = v->m_y(0); p(2) = v->m_z(0); p(3) = m_radius; (out++)->setPositionAndRadius(p);
            p(0) = v->m_x(1); p(1) = v->m_y(1); p(2) = v->m_z(1); p(3) = m_radius; (out++)->setPositionAndRadius(p);
            p(0) = v->m_x(2); p(1) = v->m_y(2); p(2) = v->m_z(2); p(3) = m_radius; (out++)->setPositionAndRadius(p);
            p(0) = v->m_x(3); p(1) = v->m_y(3); p(2) = v->m_z(3); p(3) = m_radius; (out++)->setPositionAndRadius(p);
            v++;
        } while (--blocks);
    }
    if (last >= 0) { p(0) = v->m_x(0); p(1) = v->m_y(0); p(2) = v->m_z(0); p(3) = m_radius; (out++)->setPositionAndRadius(p); }
    if (last >= 1) { p(0) = v->m_x(1); p(1) = v->m_y(1); p(2) = v->m_z(1); p(3) = m_radius; (out++)->setPositionAndRadius(p); }
    if (last >= 2) { p(0) = v->m_x(2); p(1) = v->m_y(2); p(2) = v->m_z(2); p(3) = m_radius; out->setPositionAndRadius(p); }
    return sphereBuffer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00916F60 XB1.2.1 0x8283B930 PC1.2 0x0076F280 PC1.1 0x00808D10 PC1.0 0x00808BE0 XB1.0 ?.
// Clips the ray against every plane equation: entering planes raise the near fraction (and give the normal), leaving planes
// lower the far fraction.
hkBool hkConvexVerticesShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& results) const
{
	HK_TIMER_BEGIN("rcConvexVert", HK_NULL);
	hkReal nearFraction = -1.0f;
	hkReal farFraction = results.m_hitFraction;
	hkVector4 normal;
	for (int i = m_planeEquations.getSize() - 1; i >= 0; i--)
	{
		const hkVector4& plane = m_planeEquations[i];
		const hkReal distFrom = plane.dot4xyz1(input.m_from);
		const hkReal distTo = plane.dot4xyz1(input.m_to);
		if (distFrom >= 0.0f)
		{
			if (distTo >= 0.0f)
			{
				HK_TIMER_END();
				return false;
			}
			const hkReal t = distFrom / (distFrom - distTo);
			if (nearFraction <= t)
			{
				normal = plane;
				nearFraction = t;
			}
		}
		else
		{
			if (!(distTo >= 0.0f))
				continue;
			const hkReal t = distFrom / (distFrom - distTo);
			if (!(farFraction < t))
			{
				farFraction = t;
			}
		}
		if (farFraction < nearFraction)
		{
			HK_TIMER_END();
			return false;
		}
	}
	if (nearFraction < 0.0f)
	{
		HK_TIMER_END();
		return false;
	}
	results.m_normal = normal;
	results.m_hitFraction = nearFraction;
	results.m_shapeKey = HK_INVALID_SHAPE_KEY;
	HK_TIMER_END();
	return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00917200 XB1.2.1 0x8283BB98 PC1.2 0x0076F520 PC1.1 0x00808FB0 PC1.0 0x00808E80 XB1.0 ?.
// Unpacks the transposed four-vector blocks.
void hkConvexVerticesShape::getOriginalVertices(hkArray<hkVector4>& vertices) const
{
    vertices.setSize(m_numVertices);
    for (int i = 0; i < m_numVertices; i++)
    {
        const int b = i / 4;
        const int l = i & 3;
        vertices.m_data[i].set(m_rotatedVertices.m_data[b].m_x(l), m_rotatedVertices.m_data[b].m_y(l), m_rotatedVertices.m_data[b].m_z(l), 0.0f);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00917670 XB1.2.1 0x8283BE70 PC1.2 0x0076F990 PC1.1 0x00809420 PC1.0 0x008092F0 XB1.0 ?.
void hkConvexVerticesShape::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject("CvxVerts", hkStatisticsCollector::MEMORY_SHARED, this);
    collector->addArray("Verts", hkStatisticsCollector::MEMORY_SHARED, m_rotatedVertices);
    collector->addArray("Verts", hkStatisticsCollector::MEMORY_SHARED, m_planeEquations);
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00916C00 XB1.2.1 0x8283B658 PC1.2 0x0076EF20 PC1.1 0x008089B0 PC1.0 0x00808880 XB1.0 ?.
void hkConvexVerticesShape::getSupportingVertex(const hkVector4& direction, hkCdVertex& supportingVertexOut) const
{
    hkVector4 bestDot;
    bestDot.setAll(-3.402823466e+38f);
    int bestIndex = 0;
    const FourVectors* fv = m_rotatedVertices.m_data;
    const int numVertices = m_rotatedVertices.m_size * 4;
    if (numVertices > 0)
    {
        const hkSimdReal dirX = direction(0);
        const hkSimdReal dirY = direction(1);
        const hkSimdReal dirZ = direction(2);
        int i = 0;
        do
        {
            hkVector4 z; z.setMul4(dirZ, fv->m_z);
            hkVector4 y; y.setMul4(dirY, fv->m_y);
            hkVector4 dot; dot.setMul4(dirX, fv->m_x);
            dot.add4(y);
            dot.add4(z);
            const int mask = bestDot.compareLessThan4(dot);
            if (mask)
            {
                hkReal best;
                switch (mask)
                {
                case 0:
                case 1: goto x;
                case 2: goto y1;
                case 4: goto z2;
                case 8: goto w3;
                case 13: goto xz;
                case 14: goto yz;
                default:
                    if (dot(0) > dot(1))
                    {
                xz:
                        if (dot(0) > dot(2))
                        {
                            if (dot(0) > dot(3))
                            {
                x:
                                best = dot(0); bestIndex = i;
                                break;
                            }
                            best = dot(3); bestIndex = i + 3; break;
                        }
                        goto zw;
                    }
                yz:
                    if (dot(1) > dot(2))
                    {
                        if (dot(1) > dot(3))
                        {
                y1:
                            best = dot(1); bestIndex = i + 1;
                            break;
                        }
                        best = dot(3); bestIndex = i + 3; break;
                    }
                zw:
                    if (dot(2) > dot(3))
                    {
                z2:
                        best = dot(2); bestIndex = i + 2;
                        break;
                    }
                w3:
                    best = dot(3); bestIndex = i + 3;
                    break;
                }
                bestDot.setAll(best);
            }
            i += 4; fv++;
        } while (i < numVertices);
    }
    const FourVectors& f = m_rotatedVertices.m_data[bestIndex >> 2];
    const int a = bestIndex & 3;
    supportingVertexOut(0) = f.m_x(a);
    supportingVertexOut(1) = f.m_y(a);
    supportingVertexOut(2) = f.m_z(a);
    supportingVertexOut.setInt24W(bestIndex);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00916DD0 XB1.2.1 ? PC1.2 0x0076F0F0 PC1.1 0x00808B80 PC1.0 0x00808A50 XB1.0 ?.
void hkConvexVerticesShape::convertVertexIdsToVertices(const unsigned short* ids, int numIds, hkCdVertex* verticesOut) const
{
    for (int i = numIds - 1; i >= 0; i--)
    {
        const int vertexId = ids[0];
        const FourVectors& fv = m_rotatedVertices.m_data[vertexId >> 2];
        const int a = vertexId & 3;
        verticesOut[0](0) = fv.m_x(a);
        hkVector4& v = verticesOut[0];
        v(1) = fv.m_y(a);
        v(2) = fv.m_z(a);
        v.setInt24W(vertexId);
        verticesOut++;
        ids++;
    }
}

// FUNCTION PC1.2.1 0x008D2490 XB1.2.1 ? PC1.2 0x00531C90 PC1.1 0x00526B40 PC1.0 0x00527090 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00916BC0 XB1.2.1 ? PC1.2 0x0076EEE0 PC1.1 0x00808970 PC1.0 0x00808840 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x009107B0 XB1.2.1 ? PC1.2 F0x00768A40 PC1.1 F0x00405350 PC1.0 F0x00802580 XB1.0 ?.
hkShapeType hkConvexVerticesShape::getType() const
{
    return HK_SHAPE_CONVEX_VERTICES;
}
