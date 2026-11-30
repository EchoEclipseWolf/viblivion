// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkGskManifoldUtil.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/gjk/hkGskfAgent.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollisionQualityInfo.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCdPoint.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkinternal/collide/gjk/gskmanifold/hkGskManifold.h>
#include <hkinternal/collide/gjk/hkGsk.h>
#include <hkinternal/collide/gjk/hkGskCache.h>
#include <hkmath/basetypes/hkMotionState.h>
#include <hkmath/linear/hkVector4Util.h>
#include <hkmath/impl/hkSimdRealOperators.inl>

// Name src: TH1 PDB.
// FUNCTION PC1.2.1 0x009399E0 XB1.2.1 0x82863620 PC1.2 0x00791D00 PC1.1 0x0082C910 PC1.0 0x0082C890 XB1.0 ?.
static void hkGskManifold_garbageCollect(hkGskManifold& manifold)
{
    hkUint8 verts[16];
    reinterpret_cast<hkUint32*>(verts)[0] = 0;
    reinterpret_cast<hkUint32*>(verts)[1] = 0;
    reinterpret_cast<hkUint32*>(verts)[2] = 0;
    reinterpret_cast<hkUint32*>(verts)[3] = 0;
    hkUint32 oldToNewMap[16];
    for (int i = 0; i < manifold.m_numContactPoints; ++i)
    {
        const hkGskManifold::ContactPoint& point = manifold.m_contactPoints[i];
        const int count = point.m_dimA + point.m_dimB;
        verts[point.m_vert[0] >> 4] = 1;
        verts[point.m_vert[1] >> 4] = 1;
        if (count >= 3)
        {
            verts[point.m_vert[2] >> 4] = 1;
        }
        if (count == 4)
        {
            verts[point.m_vert[3] >> 4] = 1;
        }
    }
    hkContactPointId* vertexIds = manifold.getVertexIds();
    const int oldNumVertices = manifold.m_numVertsA + manifold.m_numVertsB;
    int vertexIndex = 0;
    int newNumVertices = 0;
    int newOffset = 0;
    for (; vertexIndex < oldNumVertices; ++vertexIndex)
    {
        oldToNewMap[vertexIndex] = newOffset;
        if (verts[vertexIndex])
        {
            vertexIds[newNumVertices++] = vertexIds[vertexIndex];
            newOffset += 0x10;
        }
    }
    manifold.m_numVertsA = static_cast<hkUint8>(oldToNewMap[manifold.m_numVertsA] >> 4);
    manifold.m_numVertsB = static_cast<hkUint8>(newNumVertices - manifold.m_numVertsA);
    for (int i = 0; i < manifold.m_numContactPoints; ++i)
    {
        hkGskManifold::ContactPoint& point = manifold.m_contactPoints[i];
        point.m_vert[0] = static_cast<hkUint8>(oldToNewMap[point.m_vert[0] >> 4]);
        point.m_vert[1] = static_cast<hkUint8>(oldToNewMap[point.m_vert[1] >> 4]);
        point.m_vert[2] = static_cast<hkUint8>(oldToNewMap[point.m_vert[2] >> 4]);
        point.m_vert[3] = static_cast<hkUint8>(oldToNewMap[point.m_vert[3] >> 4]);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00939B00 XB1.2.1 0x828637D8 PC1.2 0x00791E20 PC1.1 0x0082CA30 PC1.0 0x0082C9B0 XB1.0 ?.
void HK_CALL hkGskManifold_removePoint(hkGskManifold* manifold, int pointIndex)
{
    --manifold->m_numContactPoints;
    manifold->m_contactPoints[pointIndex] = manifold->m_contactPoints[manifold->m_numContactPoints];
    hkUint32* destination = reinterpret_cast<hkUint32*>(&manifold->m_contactPoints[manifold->m_numContactPoints]);
    const hkUint32* source = reinterpret_cast<const hkUint32*>(manifold->getVertexIds() + 4);
    int lastDword = (manifold->m_numVertsA + manifold->m_numVertsB - 1) >> 1;
    for (int i = lastDword; i >= 0; i--)
    {
        *destination++ = *source++;
    }
    hkGskManifold_garbageCollect(*manifold);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00939B60 XB1.2.1 0x82863868 PC1.2 0x00791E80 PC1.1 0x0082CA90 PC1.0 0x0082CA10 XB1.0 ?.
void HK_CALL hkGskManifold_cleanup(hkGskManifold* manifold, hkContactMgr* contactMgr)
{
    for (int i = 0; i < manifold->m_numContactPoints; ++i)
    {
        const hkContactPointId id = manifold->m_contactPoints[i].m_id;
        if (id != 0xffff)
        {
            contactMgr->removeContactPoint(id);
        }
    }
    manifold->m_numContactPoints = 0;
    manifold->m_numVertsA = 0;
    manifold->m_numVertsB = 0;
}

/* Picks the manifold point to drop for the new point (points[4]): keeps the two farthest apart, the largest triangle with them and the
   point farthest from that; prefers dropping a shallower point when the new point is deeper. Returns 4 to reject the new point. */
// Name src: TH1 PDB.
// FUNCTION PC1.2.1 0x0093A7A0 XB1.2.1 0x82864548 PC1.2 0x00792AC0 PC1.1 0x0082D6D0 PC1.0 0x0082D650 XB1.0 ?.
static int hkGskManifold_findRedundant5thPoint(hkProcessCdPoint* resultPointArray)
{
    const hkVector4& newPos = resultPointArray[4].m_contact.getPosition();
    int maxIndex = 0;
    int minIndex = 0;
    hkBool used[5];
    used[0] = false;
    used[1] = false;
    used[2] = false;
    used[3] = false;
    used[4] = false;
    hkReal minDist = 3.40282346638528860e+38f;
    hkReal distSqrdFromNewPoint[4];
    hkReal maxDist = 0.0f;
    for (int i = 0; i < 4; i++)
    {
        hkVector4 d; d.setSub4(newPos, resultPointArray[i].m_contact.getPosition());
        const hkReal d2 = d.lengthSquared3();
        distSqrdFromNewPoint[i] = d2;
        if (d2 > maxDist) { maxIndex = i; maxDist = d2; }
        if (d2 < minDist) { minDist = d2; minIndex = i; }
    }
    const hkReal depthDiff = resultPointArray[4].m_contact.getDistance() - resultPointArray[minIndex].m_contact.getDistance();
    used[maxIndex] = true;

    int second = 4;
    const hkVector4& a = resultPointArray[maxIndex].m_contact.getPosition();
    hkReal best = maxDist * 1.05f;
    for (int i = 0; i < 5; i++)
    {
        if (used[i]) continue;
        hkVector4 d; d.setSub4(a, resultPointArray[i].m_contact.getPosition());
        const hkReal d2 = d.lengthSquared3();
        if (d2 > best) { second = i; best = d2; }
    }
    used[second] = true;

    int third = 0;
    hkVector4 ab; ab.setSub4(resultPointArray[maxIndex].m_contact.getPosition(), resultPointArray[second].m_contact.getPosition());
    best = 0.0f;
    for (int i = 0; i < 5; i++)
    {
        if (used[i]) continue;
        hkVector4 d; d.setSub4(resultPointArray[i].m_contact.getPosition(), resultPointArray[maxIndex].m_contact.getPosition());
        hkVector4 c; c.setCross(d, ab);
        const hkReal c2 = c.lengthSquared3();
        if (c2 > best) { third = i; best = c2; }
    }
    used[third] = true;

    int fourth = 0;
    const hkVector4& t = resultPointArray[third].m_contact.getPosition();
    best = 0.0f;
    for (int i = 0; i < 5; i++)
    {
        if (used[i]) continue;
        hkVector4 d; d.setSub4(t, resultPointArray[i].m_contact.getPosition());
        const hkReal d2 = d.lengthSquared3();
        if (d2 > best) { fourth = i; best = d2; }
    }
    used[fourth] = true;

    if (!used[4] && depthDiff < 0.0f && minDist < depthDiff * depthDiff * 526.0f)
    {
        const hkReal newDepth = resultPointArray[4].m_contact.getDistance();
        int result = 4;
        hkReal ratio = 0.0304617435f;
        for (int i = 0; i < 4; i++)
        {
            const hkReal dd = resultPointArray[i].m_contact.getDistance() - newDepth;
            const hkReal h = dd * dd + 1e-9f;
            if (h > distSqrdFromNewPoint[i] * ratio)
            {
                result = i;
                ratio = h / (distSqrdFromNewPoint[i] + 1e-9f);
            }
        }
        return result;
    }
    for (int i = 0; i < 5; i++)
    {
        if (!used[i]) return i;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0093AB40 XB1.2.1 0x82864888 PC1.2 0x00792E60 PC1.1 0x0082DA70 PC1.0 0x0082D9F0 XB1.0 ?.
hkGskManifoldAddStatus HK_CALL hkGskManifold_addPoint(hkGskManifold& manifold, const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, const hkGskCache& newPoint, hkProcessCdPoint* newCdPointInResultArray, hkProcessCdPoint* resultPointArray, hkContactMgr* mgr, hkGskManifoldUtilMgrHandling mgrHandling)
{
    int pointIndex = HK_GSK_MANIFOLD_POINT_ADDED;
    hkContactPointId id;
    if (manifold.m_numContactPoints == 4)
    {
        const int replaceIndex = hkGskManifold_findRedundant5thPoint(resultPointArray);
        if (replaceIndex == 4)
        {
            return HK_GSK_MANIFOLD_POINT_REJECTED;
        }
        hkGskManifold::ContactPoint& replaced = manifold.m_contactPoints[replaceIndex];
        mgr->removeContactPoint(replaced.m_id);
        if (replaceIndex != 0)
        {
            replaced = manifold.m_contactPoints[0];
        }
        else
        {
            replaced = manifold.m_contactPoints[1];
        }
        hkGskManifold_garbageCollect(manifold);
        id = mgr->addContactPoint(bodyA, bodyB, input, newCdPointInResultArray->m_contact);
        if (id == hkContactPointId(-1))
        {
            manifold.m_contactPoints[0] = manifold.m_contactPoints[3];
            manifold.m_numContactPoints--;
            hkUint32* dst = reinterpret_cast<hkUint32*>(&manifold.m_contactPoints[manifold.m_numContactPoints]);
            const hkUint32* src = reinterpret_cast<const hkUint32*>(&manifold.m_contactPoints[manifold.m_numContactPoints + 1]);
            for (int i = (manifold.m_numVertsA + manifold.m_numVertsB - 1) >> 1; i >= 0; i--)
            {
                *dst++ = *src++;
            }
            resultPointArray[replaceIndex] = resultPointArray[3];
            return HK_GSK_MANIFOLD_TWO_POINT2_REJECTED;
        }
        newCdPointInResultArray->m_contactPointId = id;
        resultPointArray[replaceIndex] = *newCdPointInResultArray;
        pointIndex = replaceIndex;
    }
    else
    {
        if (mgrHandling != HK_GSK_MANIFOLD_CREATE_ID_ALWAYS && newPoint.m_dimB != 3)
        {
            id = hkContactPointId(-1);
        }
        else
        {
            id = mgr->addContactPoint(bodyA, bodyB, input, newCdPointInResultArray->m_contact);
            if (id == hkContactPointId(-1))
            {
                return HK_GSK_MANIFOLD_POINT_REJECTED;
            }
        }
        newCdPointInResultArray->m_contactPointId = id;
        int last = (manifold.m_numVertsA + manifold.m_numVertsB - 1) >> 1;
        hkUint32* dst = reinterpret_cast<hkUint32*>(&manifold.m_contactPoints[manifold.m_numContactPoints + 1]) + last;
        const hkUint32* src = reinterpret_cast<const hkUint32*>(&manifold.m_contactPoints[manifold.m_numContactPoints]) + last;
        for (; last >= 0; last--)
        {
            *dst-- = *src--;
        }
        manifold.m_contactPoints[manifold.m_numContactPoints] = manifold.m_contactPoints[0];
        manifold.m_numContactPoints++;
    }

    hkGskManifold::ContactPoint& cp = manifold.m_contactPoints[0];
    cp.m_dimA = newPoint.m_dimA;
    cp.m_dimB = newPoint.m_dimB;
    cp.m_id = id;
    *reinterpret_cast<hkUint32*>(cp.m_vert) = 0;

    hkContactPointId* ids = manifold.getVertexIds();
    int added = 0;
    int i;
    for (i = 0; i < newPoint.m_dimA; i++)
    {
        const hkContactPointId v = newPoint.m_vertices[i];
        int j;
        for (j = 0; j < manifold.m_numVertsA; j++)
        {
            if (ids[j] == v) goto foundA;
        }
        for (int k = manifold.m_numVertsA + manifold.m_numVertsB; k > j; k--)
        {
            ids[k] = ids[k - 1];
        }
        ids[j] = v;
        manifold.m_numVertsA++;
        added += 0x10;
foundA:
        cp.m_vert[i] = hkUint8(j << 4);
    }
    if (added)
    {
        hkGskManifold::ContactPoint* q = &manifold.m_contactPoints[1];
        for (int p = 1; p < manifold.m_numContactPoints; q++, p++)
        {
            for (int k = q->m_dimA; k < q->m_dimA + q->m_dimB; k++)
            {
                q->m_vert[k] = hkUint8(q->m_vert[k] + added);
            }
        }
    }
    for (i = 0; i < newPoint.m_dimB; i++)
    {
        const hkContactPointId v = newPoint.m_vertices[newPoint.m_dimA + i];
        int j;
        const int end = manifold.m_numVertsA + manifold.m_numVertsB;
        for (j = manifold.m_numVertsA; j < end; j++)
        {
            if (ids[j] == v) goto foundB;
        }
        ids[j] = v;
        manifold.m_numVertsB++;
foundB:
        cp.m_vert[newPoint.m_dimA + i] = hkUint8(j << 4);
    }
    return hkGskManifoldAddStatus(pointIndex);
}

// Type location src: inferred.
struct hkGskManifoldConvertOut
{
	hkVector4 m_pointOnA;  // Name src: FNV PDB
	hkVector4 m_AminusB;  // Name src: FNV PDB
	hkVector4 m_normal;  // Name src: FNV PDB
};
// Type location src: inferred.
enum hkGskManifold_convertFeatureResult
{
	HK_FEATURE_OK = 0,
	HK_FEATURE_INVALID = 1
};

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE hkGskManifold_convertFeatureResult hkGskManifold_convertPointPoint(const hkGskManifoldWork& work, hkGskManifold::ContactPoint& feature, hkGskManifoldConvertOut& out)
{
	const char* vertexBase = reinterpret_cast<const char*>(&work.m_vertices[0]);
	const hkVector4& v0 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[0]);
	const hkVector4& v1 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[1]);
	hkVector4 aMinusB; aMinusB.setSub4(v0, v1);
	if (hkReal(aMinusB.lengthSquared3()) > work.m_radiusSumSqrd)
	{
		return HK_FEATURE_INVALID;
	}
	out.m_AminusB = aMinusB;
	out.m_normal = work.m_masterNormal;
	out.m_pointOnA = v0;
	return HK_FEATURE_OK;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE hkGskManifold_convertFeatureResult hkGskManifold_convertPointEdge(const hkGskManifoldWork& work, hkGskManifold::ContactPoint& feature, hkGskManifoldConvertOut& out)
{
	const char* vertexBase = reinterpret_cast<const char*>(&work.m_vertices[0]);
	/* vertex of A against an edge of B */
	const hkVector4& v0 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[0]);
	const hkVector4& v1 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[1]);
	const hkVector4& v2 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[2]);
	out.m_pointOnA = v0;
	out.m_normal = work.m_masterNormal;
	hkVector4 e; e.setSub4(v2, v1);
	hkVector4 d; d.setSub4(v2, v0);
	hkVector4 f; f.setSub4(v0, v1);
	hkVector4 c; c.setCross(e, d);
	hkVector4 dots;
	hkVector4Util::dot3_3vs3(d, e, f, e, c, c, dots);
	if (hkReal(e.lengthSquared3()) * work.m_radiusSumSqrd < dots(3) || (_mm_movemask_ps(dots.getQuad()) & 3))
	{
		return HK_FEATURE_INVALID;
	}
	hkSimdReal t = dots.getSimdAt(0) / (dots.getSimdAt(0) + dots.getSimdAt(1));
	hkVector4 pointB; pointB.setInterpolate4(v1, v2, t);
	out.m_AminusB.setSub4(v0, pointB);
	return HK_FEATURE_OK;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE hkGskManifold_convertFeatureResult hkGskManifold_convertEdgePoint(const hkGskManifoldWork& work, hkGskManifold::ContactPoint& feature, hkGskManifoldConvertOut& out)
{
	const char* vertexBase = reinterpret_cast<const char*>(&work.m_vertices[0]);
	/* edge of A against a vertex of B */
	const hkVector4& v0 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[0]);
	const hkVector4& v1 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[1]);
	const hkVector4& v2 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[2]);
	out.m_normal = work.m_masterNormal;
	hkVector4 e; e.setSub4(v1, v0);
	hkVector4 d; d.setSub4(v1, v2);
	hkVector4 f; f.setSub4(v2, v0);
	hkVector4 c; c.setCross(e, d);
	hkVector4 dots;
	hkVector4Util::dot3_3vs3(d, e, f, e, c, c, dots);
	if (hkReal(e.lengthSquared3()) * work.m_radiusSumSqrd < dots(3) || (_mm_movemask_ps(dots.getQuad()) & 3))
	{
		return HK_FEATURE_INVALID;
	}
	hkSimdReal t = dots.getSimdAt(0) / (dots.getSimdAt(0) + dots.getSimdAt(1));
	out.m_pointOnA.setInterpolate4(v1, v0, t);
	out.m_AminusB.setSub4(out.m_pointOnA, v2);

	return HK_FEATURE_OK;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE hkGskManifold_convertFeatureResult hkGskManifold_convertEdgeEdge(const hkGskManifoldWork& work, hkGskManifold::ContactPoint& feature, hkGskManifoldConvertOut& out)
{
	const char* vertexBase = reinterpret_cast<const char*>(&work.m_vertices[0]);
	/* edge against edge: both segments must straddle the other's plane */
	const hkVector4& v0 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[0]);
	const hkVector4& v1 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[1]);
	const hkVector4& v2 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[2]);
	const hkVector4& v3 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[3]);
	hkVector4 dA; dA.setSub4(v1, v0);
	hkVector4 dB; dB.setSub4(v3, v2);
	hkVector4 r0; r0.setSub4(v0, v2);
	hkVector4 r1; r1.setSub4(v1, v3);
	hkVector4 n; n.setCross(dA, dB);
	hkVector4 nA; nA.setCross(dA, n);
	hkVector4 nB; nB.setCross(dB, n);
	out.m_normal = work.m_masterNormal;
	hkVector4 dots;
	hkVector4Util::dot3_2vs2(r0, r1, nB, nA, dots);
	const int mask = _mm_movemask_ps(dots.getQuad());
	if (mask != 3 && mask != 0xc)
	{
		return HK_FEATURE_INVALID;
	}
	const hkSimdReal t = dots.getSimdAt(0) / (dots.getSimdAt(0) - dots.getSimdAt(2));
	out.m_pointOnA.setInterpolate4(v0, v1, t);
	const hkSimdReal u = dots.getSimdAt(1) / (dots.getSimdAt(1) - dots.getSimdAt(3));
	hkVector4 pointB; pointB.setInterpolate4(v2, v3, u);
	out.m_AminusB.setSub4(out.m_pointOnA, pointB);
	return HK_FEATURE_OK;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE hkGskManifold_convertFeatureResult hkGskManifold_convertPointFace(const hkGskManifoldWork& work, hkGskManifold::ContactPoint& feature, hkGskManifoldConvertOut& out)
{
	const char* vertexBase = reinterpret_cast<const char*>(&work.m_vertices[0]);
	/* vertex of A against a triangle of B */
	const hkVector4& v0 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[0]);
	const hkVector4& v1 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[1]);
	const hkVector4& v2 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[2]);
	const hkVector4& v3 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[3]);
	out.m_pointOnA = v0;
	out.m_AminusB.setSub4(v0, v1);
	hkVector4 e1; e1.setSub4(v3, v2);
	hkVector4 e2; e2.setSub4(v1, v3);
	hkVector4 e0; e0.setSub4(v2, v1);
	hkVector4 n; n.setCross(e1, e2);
	n.normalize3();
	hkVector4 dots;
	{
		hkVector4 r1; r1.setSub4(v0, v2);
		hkVector4 r2; r2.setSub4(v0, v3);
		hkVector4 r0; r0.setSub4(v0, v1);
		hkVector4 c1; c1.setCross(r1, e1);
		hkVector4 c2; c2.setCross(r2, e2);
		hkVector4 c0; c0.setCross(r0, e0);
		hkVector4Util::dot3_1vs4(n, c1, c2, c0, work.m_masterNormal, dots);
	}
	out.m_normal = n;
	const int mask = _mm_movemask_ps(dots.getQuad());
	if (mask & 8)
	{
		out.m_normal.setNeg4(n);
	}
	const int result = ~mask & 7;
	return static_cast<hkGskManifold_convertFeatureResult>(result);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE hkGskManifold_convertFeatureResult hkGskManifold_convertFacePoint(const hkGskManifoldWork& work, hkGskManifold::ContactPoint& feature, hkGskManifoldConvertOut& out)
{
	const char* vertexBase = reinterpret_cast<const char*>(&work.m_vertices[0]);
	/* triangle of A against a vertex of B: out.m_pointOnA is the vertex projected onto the triangle plane */
	const hkVector4& v0 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[0]);
	const hkVector4& v1 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[1]);
	const hkVector4& v2 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[2]);
	const hkVector4& v3 = *reinterpret_cast<const hkVector4*>(vertexBase + feature.m_vert[3]);
	out.m_pointOnA = v3;
	out.m_AminusB.setSub4(v0, v3);
	hkVector4 e1; e1.setSub4(v2, v1);
	hkVector4 e2; e2.setSub4(v0, v2);
	hkVector4 e0; e0.setSub4(v1, v0);
	hkVector4 n; n.setCross(e1, e2);
	n.normalize3();
	hkVector4 dots;
	{
		hkVector4 r1; r1.setSub4(v3, v1);
		hkVector4 r2; r2.setSub4(v3, v2);
		hkVector4 r0; r0.setSub4(v3, v0);
		hkVector4 c1; c1.setCross(r1, e1);
		hkVector4 c2; c2.setCross(r2, e2);
		hkVector4 c0; c0.setCross(r0, e0);
		hkVector4Util::dot3_1vs4(n, c1, c2, c0, work.m_masterNormal, dots);
	}
	out.m_pointOnA.setAddMul4(v3, n, out.m_AminusB.dot3(n));
	out.m_normal = n;
	const int mask = _mm_movemask_ps(dots.getQuad());
	if (mask & 8)
	{
		out.m_normal.setNeg4(n);
	}
	const int result = ~mask & 7;
	return static_cast<hkGskManifold_convertFeatureResult>(result);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE hkGskManifold_convertFeatureResult hkGskManifold_convertFeature(const hkGskManifoldWork& work, hkGskManifold::ContactPoint& feature, hkGskManifoldConvertOut& out)
{
	switch (4 * feature.m_dimA + feature.m_dimB)
	{
	case 1 * 4 + 1:
		return hkGskManifold_convertPointPoint(work, feature, out);
	case 1 * 4 + 2:
		return hkGskManifold_convertPointEdge(work, feature, out);
	case 1 * 4 + 3:
		return hkGskManifold_convertPointFace(work, feature, out);
	case 2 * 4 + 1:
		return hkGskManifold_convertEdgePoint(work, feature, out);
	case 2 * 4 + 2:
		return hkGskManifold_convertEdgeEdge(work, feature, out);
	case 3 * 4 + 1:
		return hkGskManifold_convertFacePoint(work, feature, out);
	case 0:
		return HK_FEATURE_INVALID;
	default:
		return HK_FEATURE_INVALID;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00939BB0 XB1.2.1 0x828638E0 PC1.2 0x00791ED0 PC1.1 0x0082CAE0 PC1.0 0x0082CA60 XB1.0 ?.
// Re-evaluates every manifold point from firstPointIndex on against the current
// world vertices (point/point, point/edge, edge/edge and point/triangle pairs): points whose feature pair no longer projects or which left
// the keep distance are removed (their contact id released), the rest are written to the collision output. Removed points move the
// vertex id bytes down and the vertex lists are compacted.
void HK_CALL hkGskManifold_verifyAndGetPoints(hkGskManifold& manifold, const hkGskManifoldWork& work, int firstPointIndex, hkProcessCollisionOutput& processOut, hkContactMgr* mgr)
{
	const int originalNumContactPoints = manifold.m_numContactPoints;
	for (int i = firstPointIndex; i < manifold.m_numContactPoints; i++)
	{
		hkProcessCdPoint* out = processOut.m_firstFreeContactPoint;
		hkGskManifold::ContactPoint* cp = &manifold.m_contactPoints[i];
		hkGskManifoldConvertOut convertOut;
		if (hkGskManifold_convertFeature(work, *cp, convertOut) == HK_FEATURE_OK)
		{
			hkReal dist = hkReal(convertOut.m_normal.dot3(convertOut.m_AminusB)) - work.m_radiusB;
			const hkReal distA = -dist;
			dist -= work.m_radiusA;
			if (dist < work.m_keepContact)
			{
				out->m_contact.getPosition().setAddMul4(convertOut.m_pointOnA, convertOut.m_normal, distA);
				out->m_contact.getSeparatingNormal() = convertOut.m_normal;
				out->m_contact.getSeparatingNormal()(3) = dist;
				out->m_contactPointId = cp->m_id;
				processOut.m_firstFreeContactPoint++;
				continue;
			}
		}
		if (cp->m_id != hkContactPointId(-1))
		{
			mgr->removeContactPoint(cp->m_id);
		}
		manifold.m_numContactPoints--;
		*cp = manifold.m_contactPoints[manifold.m_numContactPoints];
		i--;
	}
	if (originalNumContactPoints > manifold.m_numContactPoints)
	{
		hkUint32* src = reinterpret_cast<hkUint32*>(&manifold.m_contactPoints[originalNumContactPoints]);
		hkUint32* dst = reinterpret_cast<hkUint32*>(&manifold.m_contactPoints[manifold.m_numContactPoints]);
		for (int k = (manifold.m_numVertsA + manifold.m_numVertsB - 1) >> 1; k >= 0; k--)
		{
			*dst++ = *src++;
		}
		hkGskManifold_garbageCollect(manifold);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0093A620 XB1.2.1 0x82864358 PC1.2 0x00792940 PC1.1 0x0082D550 PC1.0 0x0082D4D0 XB1.0 ?.
// A cache point already in the
// manifold is swapped to index 0; a stale point that shares a single vertex with it is invalidated.
bool HK_CALL hkGskManifold_doesPointExistAndResort(hkGskManifold& manifold, const hkGskCache& newPoint)
{
	int i = 0;
	const int numPoints = manifold.m_numContactPoints;
	for (; i < numPoints; i++)
	{
		hkGskManifold::ContactPoint& point = manifold.m_contactPoints[i];
		if (static_cast<signed char>(newPoint.m_dimA) == point.m_dimA && static_cast<signed char>(newPoint.m_dimB) == point.m_dimB)
		{
			const int numVerts = static_cast<signed char>(newPoint.m_dimA) + static_cast<signed char>(newPoint.m_dimB);
			if (newPoint.m_vertices[0] == manifold.getVertexId(point, 0) && newPoint.m_vertices[1] == manifold.getVertexId(point, 1))
			{
				if (numVerts <= 2 || newPoint.m_vertices[2] == manifold.getVertexId(point, 2))
				{
					if (numVerts <= 3 || newPoint.m_vertices[3] == manifold.getVertexId(point, 3))
					{
						goto pointFound;
					}
				}
			}
		}
	}
	if (static_cast<signed char>(newPoint.m_dimA) == 1 || static_cast<signed char>(newPoint.m_dimB) == 1)
	{
		for (i = 0; i < numPoints; i++)
		{
			hkGskManifold::ContactPoint& point = manifold.m_contactPoints[i];
			if (static_cast<signed char>(newPoint.m_dimA) == 1 && point.m_dimA == 1 && manifold.getVertexId(point, 0) == newPoint.m_vertices[0])
			{
				point.m_dimA = 0;
				point.m_dimB = 0;
				return false;
			}
			if (static_cast<signed char>(newPoint.m_dimB) == 1 && point.m_dimB == 1 && manifold.getVertexId(point, point.m_dimA) == newPoint.m_vertices[static_cast<signed char>(newPoint.m_dimA)])
			{
				point.m_dimA = 0;
				point.m_dimB = 0;
				return false;
			}
		}
	}
	return false;

pointFound:
	if (i > 0)
	{
		hkGskManifold::ContactPoint swap = manifold.m_contactPoints[i];
		manifold.m_contactPoints[i] = manifold.m_contactPoints[0];
		manifold.m_contactPoints[0] = swap;
	}
	return true;
}
