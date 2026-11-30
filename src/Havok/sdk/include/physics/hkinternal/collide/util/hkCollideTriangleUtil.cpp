// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkCollideTriangleUtil.obj).

#include <hkinternal/collide/util/hkCollideTriangleUtil.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008D1EF0 XB1.2.1 0x827E7E90 PC1.2 0x0072A1B0 PC1.1 0x007A5D50 PC1.0 0x007A5EA0 XB1.0 ?.
void hkCollideTriangleUtil::setupPointTriangleDistanceCache(const hkVector4* tri, PointTriangleDistanceCache& cache)
{
	hkVector4 e0; e0.setSub4(tri[2], tri[1]);
	hkVector4 e1; e1.setSub4(tri[0], tri[2]);
	hkVector4 e2; e2.setSub4(tri[1], tri[0]);
	cache.m_invEdgeLen[0] = e0.lengthInverse3();
	cache.m_invEdgeLen[1] = e1.lengthInverse3();
	cache.m_invEdgeLen[2] = e2.lengthInverse3();
	hkVector4 n; n.setCross(e0, e1);
	hkReal len = n.length3();
	cache.m_normalLen = len;
	cache.m_invNormalLen = 1.0f / len;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008D1700 XB1.2.1 ? PC1.2 0x007299C0 PC1.1 0x007A5560 PC1.0 0x007A56B0 XB1.0 ?.
void hkCollideTriangleUtil::calcBarycentricCoordinates(const hkVector4& pos, const hkVector4& t0, const hkVector4& t1, const hkVector4& t2, float* result)
{
	hkVector4 e1; e1.setSub4(t0, t1);
	hkVector4 e2; e2.setSub4(t2, t1);
	hkReal aa = e1.lengthSquared3();
	hkReal cc = e2.lengthSquared3();
	hkReal bb = e2.dot3(e1);
	hkReal det = cc * aa - bb * bb;
	if (det > 0.0f)
	{
		hkReal inv = 1.0f / det;
		hkVector4 w; w.setSub4(t1, pos);
		hkReal d1 = w.dot3(e1);
		hkReal d2 = w.dot3(e2);
		hkReal x = d2 * bb - d1 * cc;
		hkReal y = bb * d1 - d2 * aa;
		result[0] = x * inv;
		result[1] = (det - x - y) * inv;
		result[2] = y * inv;
		return;
	}
	hkVector4 ac; ac.setSub4(t0, t2);
	hkReal acl = ac.lengthSquared3();
	if (aa >= cc)
	{
		if (acl >= aa)
		{
			result[1] = 0;
			if (acl > 0.0f)
			{
				hkVector4 d; d.setSub4(pos, t2);
				hkReal t = d.dot3(ac) / acl;
				result[0] = t; result[2] = 1.0f - t;
			}
			else
			{
				result[0] = 0; result[2] = 0;
			}
			return;
		}
		hkVector4 d; d.setSub4(pos, t1);
		hkReal t = d.dot3(e1) / aa;
		result[0] = t; result[2] = 0; result[1] = 1.0f - t;
		return;
	}
	if (acl >= cc)
	{
		hkVector4 d; d.setSub4(pos, t2);
		hkReal t = d.dot3(ac) / acl;
		result[0] = t; result[1] = 0; result[2] = 1.0f - t;
		return;
	}
	hkVector4 d; d.setSub4(pos, t1);
	hkReal t = d.dot3(e2) / cc;
	result[0] = 0; result[2] = t; result[1] = 1.0f - t;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D1CD0 XB1.2.1 ? PC1.2 0x00729F90 PC1.1 0x007A5B30 PC1.0 0x007A5C80 XB1.0 ?.
// Returns the CLSLS flag of the segment end the point projects beyond (by value: 8 before the start, 4 past the end) or 0 for the interior.
int HK_CALL hkCollideTriangleUtil::closestPointLineSeg(const hkVector4& point, const hkVector4& a, const hkVector4& b, ClosestPointLineSegResult& result)
{
	hkVector4 ap; ap.setSub4(point, a);
	hkVector4 ab; ab.setSub4(b, a);
	hkReal dot = ab.dot3(ap);
	hkReal len2 = ab.dot3(ab);
	if (dot <= 0.0f)
	{
		result.m_pointOnEdge = a;
		return CLSLS_POINTB_END;
	}
	if (dot >= len2)
	{
		result.m_pointOnEdge.setAdd4(a, ab);
		return CLSLS_POINTB_START;
	}
	hkReal t = dot / len2;
	result.m_pointOnEdge.setAddMul4(a, ab, t);
	return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D1A30 XB1.2.1 ? PC1.2 0x00729CF0 PC1.1 0x007A5890 PC1.0 0x007A59E0 XB1.0 ?.
// Closest points of segments p+s*d1 and q+t*d2; returns the clamp flags
// (1: s==1, 2: s==0, 4: t==1, 8: t==0).
int HK_CALL hkCollideTriangleUtil::closestLineSegLineSeg(const hkVector4& p, const hkVector4& d1, const hkVector4& q, const hkVector4& d2, ClosestLineSegLineSegResult& result)
{
	hkVector4 r; r.setSub4(q, p);
	hkReal b = d1.dot3(d2);
	hkReal c = d1.dot3(r);
	hkReal f = d2.dot3(r);
	hkReal a = d1.dot3(d1);
	hkReal e = d2.dot3(d2);

	hkReal denom = hkMath::fabs(a * e - b * b);
	hkReal num = e * c - f * b;
	hkReal s, t;
	int flags;

	if (!(num * denom >= denom * denom))
	{
		if (num <= 0.0f)
		{
			s = 0.0f; flags = 2;
		}
		else if ((b * b + a * e) * 9.5367431640625e-07f < denom)
		{
			s = num / denom; flags = 0;
		}
		else
		{
			s = 1.0f; flags = 1;
		}
	}
	else
	{
		s = 1.0f; flags = 1;
	}

	t = b * s - f;
	if (t >= e)
	{
		t = 1.0f; flags = 4;
	}
	else if (t <= 0.0f)
	{
		t = 0.0f; flags = 8;
	}
	else
	{
		t = t / e;
		goto computePoints;
	}
	num = b * t + c;
	if (num <= 0.0f) { s = 0.0f; flags |= 2; }
	else if (num >= a) { s = 1.0f; flags |= 1; }
	else s = num / a;
computePoints:
	hkVector4 cb;
	result.m_closestPointA.setAddMul4(p, d1, s);
	cb.setAddMul4(q, d2, t);
	result.m_closestAminusClosestB.setSub4(result.m_closestPointA, cb);
	result.m_distanceSquared = result.m_closestAminusClosestB.lengthSquared3();
	return flags;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008D1DB0 XB1.2.1 0x827E7DB8 PC1.2 0x0072A070 PC1.1 0x007A5C10 PC1.0 0x007A5D60 XB1.0 ?.
/* Det and len appear in the Stonewall debug assertions. */
void HK_CALL hkCollideTriangleUtil::setupClosestPointTriangleCache(const hkVector4* tri, ClosestPointTriangleCache& cache)
{
	hkVector4 e0, e1;
	e0.setSub4(tri[0], tri[1]);
	e1.setSub4(tri[2], tri[1]);
	float a = e0.dot3(e0);
	float c = e1.dot3(e1);
	float b = e1.dot3(e0);
	const hkReal Det = (c * a) - (b * b);
	const hkReal invDet = (1.0f / Det);

	cache.m_QQ = a * invDet;
	cache.m_RR = c * invDet;
	cache.m_QR = b * invDet;
	hkVector4 n;
	n.setCross(e0, e1);
	const hkReal len = n.length3();
	cache.m_invTriNormal = 1.0f / len;
}

// GLOBAL PC1.2.1 0x00A99F04 XB1.2.1 ? PC1.2 0x00A7DDE8 PC1.1 0x00A59054 PC1.0 0x00A484F0 XB1.0 ? hkCollideTriangleUtil::maskToIndex. Name src: OR PDB
const char hkCollideTriangleUtil::maskToIndex[] = { -1, 0, 1, -6, 2, -7, -8, -1 };
// GLOBAL PC1.2.1 0x00A99F0C XB1.2.1 ? PC1.2 0x00A7DDF0 PC1.1 0x00A5905C PC1.0 0x00A484F8 XB1.0 ? hkCollideTriangleUtil::vertexToEdgeLut. Name src: OR PDB
const char hkCollideTriangleUtil::vertexToEdgeLut[] = { 2, 0, 1, 2, 0 };

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008D20C0 XB1.2.1 0x827E7FC0 PC1.2 0x0072A380 PC1.1 0x007A5F20 PC1.0 0x007A6070 XB1.0 ?.
// Barycentric test against the slightly grown triangle: inside
// gives the face normal (pointing towards the point) and plane distance; otherwise the closest edge, or the closer of the two edges
// meeting at the closest vertex, gives the direction and distance.
hkCollideTriangleUtil::ClosestPointTriangleStatus HK_CALL hkCollideTriangleUtil::closestPointTriangle(const hkVector4& position, const hkVector4* tri, const ClosestPointTriangleCache& cache, ClosestPointTriangleResult& result)
{
	hkVector4 e0; e0.setSub4(tri[0], tri[1]);
	hkVector4 rel; rel.setSub4(tri[1], position);
	const hkReal a = rel.dot3(e0);
	hkVector4 e1; e1.setSub4(tri[2], tri[1]);
	const hkReal b = rel.dot3(e1);
	const hkReal s = b * cache.m_QR - a * cache.m_RR;
	const hkReal t = a * cache.m_QR - b * cache.m_QQ;
	hkVector4 bary;
	bary(3) = 0.001f;
	bary(0) = s + 0.001f;
	bary(1) = 1.001f - s - t;
	bary(2) = t + 0.001f;
	const int mask = hkVector4Zero.compareLessThan4(bary) & HK_VECTOR3_COMPARE_MASK_XYZ;
	if (mask == 7)
	{
		result.hitDirection.setCross(e0, e1);
		hkVector4 normal; normal.setMul4(cache.m_invTriNormal, result.hitDirection);
		const hkReal distance = normal.dot3(rel);
		result.hitDirection = normal;
		result.distance = distance;
		if (distance > 0.0f)
		{
			result.hitDirection.setNeg4(normal);
			return HIT_TRIANGLE_FACE;
		}
		result.distance = -distance;
		return HIT_TRIANGLE_FACE;
	}
	int vertex = maskToIndex[mask];
	if (vertex < 0)
	{
		ClosestPointLineSegResult edge;
		vertex += 8;
		closestPointLineSeg(position, tri[vertexToEdgeLut[vertex + 2]], tri[vertexToEdgeLut[vertex]], edge);
		hkVector4 dir; dir.setSub4(position, edge.m_pointOnEdge);
		result.hitDirection = dir;
		result.distance = result.hitDirection.normalizeWithLength3();
		return HIT_TRIANGLE_EDGE;
	}
	ClosestPointLineSegResult edge0;
	closestPointLineSeg(position, tri[vertex], tri[vertexToEdgeLut[vertex + 2]], edge0);
	ClosestPointLineSegResult edge1;
	closestPointLineSeg(position, tri[vertexToEdgeLut[vertex]], tri[vertex], edge1);
	hkVector4 dir0; dir0.setSub4(position, edge0.m_pointOnEdge);
	hkVector4 dir1; dir1.setSub4(position, edge1.m_pointOnEdge);
	const hkReal len0 = dir0.dot3(dir0);
	const hkReal len1 = dir1.dot3(dir1);
	if (len0 < len1)
	{
		const hkReal inv = 1.0f / hkMath::sqrt(len0);
		result.distance = len0 * inv;
		result.hitDirection.setMul4(inv, dir0);
		return HIT_TRIANGLE_EDGE;
	}
	const hkReal inv = 1.0f / hkMath::sqrt(len1);
	result.distance = len1 * inv;
	result.hitDirection.setMul4(inv, dir1);
	return HIT_TRIANGLE_EDGE;
}
