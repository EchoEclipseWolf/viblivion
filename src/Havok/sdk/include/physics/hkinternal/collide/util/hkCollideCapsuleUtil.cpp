// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkCollideCapsuleUtil.obj).

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkinternal/collide/util/hkCollideCapsuleUtil.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/linear/hkVector4Util.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D0A10 XB1.2.1 0x827E6C10 PC1.2 0x00728CD0 PC1.1 0x007A4870 PC1.0 0x007A49C0 XB1.0 ?.
/* Closest points of the two capsule axes; fails when farther apart than both radii plus the tolerance. The cpointOut.getSeparatingNormal() is the axis
   difference, or for intersecting axes their cross product (or a perpendicular when parallel), pointing from B to A. */
extern "C" hkResult HK_CALL hkCollideCapsuleUtilClostestPointCapsVsCaps(const hkVector4* capsAPoints, hkReal capsARadius, const hkVector4* capsBPoints, hkReal capsBRadius, hkReal collisionTolerance, hkContactPoint& cpointOut)
{
	hkVector4 dA; dA.setSub4(capsAPoints[1], capsAPoints[0]);
	hkVector4 dB; dB.setSub4(capsBPoints[1], capsBPoints[0]);
	hkCollideTriangleUtil::ClosestLineSegLineSegResult result;
	const int code = hkCollideTriangleUtil::closestLineSegLineSeg(capsAPoints[0], dA, capsBPoints[0], dB, result);
	const hkReal radiusSum = collisionTolerance + capsARadius + capsBRadius;
	if (result.m_distanceSquared > radiusSum * radiusSum)
	{
		return HK_FAILURE;
	}
	const hkReal distance = hkMath::sqrt(result.m_distanceSquared);
	if (code != 0)
	{
		if (result.m_distanceSquared > 0.0f)
		{
			cpointOut.getSeparatingNormal() = result.m_closestAminusClosestB;
			goto haveNormal;
		}
	}
	else
	{
		hkVector4 cross; cross.setCross(dA, dB);
		if (cross.lengthSquared3() > HK_REAL_EPSILON)
		{
			if (cross.dot3(result.m_closestAminusClosestB) < 0.0f)
			{
				cross.setNeg4(cross);
			}
			cpointOut.getSeparatingNormal() = cross;
			goto haveNormal;
		}
	}
	hkVector4Util::calculatePerpendicularVector(dA, cpointOut.getSeparatingNormal());
haveNormal:
	{
		cpointOut.getSeparatingNormal().normalize3();
		cpointOut.getPosition().setAddMul4(result.m_closestPointA, cpointOut.getSeparatingNormal(), capsBRadius - distance);
		cpointOut.getSeparatingNormal()(3) = distance - (capsARadius + capsBRadius);
	}
	return HK_SUCCESS;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D0290 XB1.2.1 0x827E6670 PC1.2 0x00728550 PC1.1 0x007A40F0 PC1.0 0x007A4240 XB1.0 ?.
/* Closest points of the two axes (A flipped so both run the same way; t / u clamped with flags 1 = t at end, 2 = t at start,
   4 = u at end, 8 = u at start) give point 0; for nearly parallel axes the two end points of the overlap give points 1 and 2.
   A point is only written when closer than the radii plus its search distance (normal w on entry); the position is on B. */
extern "C" void HK_CALL hkCollideCapsuleUtilManifoldCapsVsCaps(const hkVector4* capsAPointsIn, hkReal capsARadius, const hkVector4* capsBPoints, hkReal capsBRadius, hkContactPoint* pointsOut)
{
	hkVector4 dA; dA.setSub4(capsAPointsIn[1], capsAPointsIn[0]);
	hkVector4 dB; dB.setSub4(capsBPoints[1], capsBPoints[0]);
	hkReal dAdB = dA.dot3(dB);
	hkVector4 capsAPoints[2];
	if (dAdB < 0.0f)
	{
		dAdB = -dAdB;
		dA.setNeg4(dA);
		capsAPoints[0] = capsAPointsIn[1];
		capsAPoints[1] = capsAPointsIn[0];
	}
	else
	{
		capsAPoints[0] = capsAPointsIn[0];
		capsAPoints[1] = capsAPointsIn[1];
	}
	hkVector4 d; d.setSub4(capsBPoints[0], capsAPoints[0]);
	const hkReal dAd = dA.dot3(d);
	const hkReal dBd = dB.dot3(d);
	const hkReal dAdA = dA.dot3(dA);
	const hkReal dBdB = dB.dot3(dB);
	int flags;
	const hkReal dAdAdBdB = dBdB * dAdA;
	const hkReal dAdB2 = dAdB * dAdB;
	const hkReal det = hkMath::fabs(dAdAdBdB - dAdB2);
	hkReal t = dBdB * dAd - dBd * dAdB;
	if (t * det >= det * det)
	{
		t = 1.0f;
		flags = 1;
	}
	else if (t <= 0.0f)
	{
		t = 0.0f;
		flags = 2;
	}
	else
	{
		const hkReal threshold = (hkMath::fabs(dAdAdBdB) + dAdB2) * 9.5367431640625e-07f;
		if (threshold < det)
		{
			t = t / det;
			flags = 0;
		}
		else
		{
			t = 1.0f;
			flags = 1;
		}
	}
	hkReal u = dAdB * t - dBd;
	if (u >= dBdB)
	{
		u = 1.0f;
		flags = 4;
		goto recalcT;
	}
	else if (u <= 0.0f)
	{
		u = 0.0f;
		flags = 8;
recalcT:
		t = u * dAdB + dAd;
		if (t <= 0.0f)
		{
			t = 0.0f;
			flags |= 2;
		}
		else if (t >= dAdA)
		{
			t = 1.0f;
			flags |= 1;
		}
		else
		{
			t = t / dAdA;
		}
	}
	else
	{
		u = u / dBdB;
	}

	hkVector4 closestA; closestA.setAddMul4(capsAPoints[0], dA, t);
	hkVector4 closestB; closestB.setAddMul4(capsBPoints[0], dB, u);
	const hkReal searchRadius = (capsARadius + capsBRadius) + pointsOut[0].getSeparatingNormal()(3);
	hkVector4 diff; diff.setSub4(closestA, closestB);
	const hkReal dist2 = diff.lengthSquared3();
	const hkReal invDist = 1.0f / hkMath::sqrt(dist2);
	hkVector4& normal0 = pointsOut[0].getSeparatingNormal();
	normal0 = diff;
	if (dist2 < searchRadius * searchRadius)
	{
	{
		hkReal dist;
		if (dist2 < HK_REAL_EPSILON)
		{
			dist = 0.0f;
			hkVector4Util::calculatePerpendicularVector(dA, normal0);
			normal0.normalize3();
		}
		else
		{
			normal0.mul4(invDist);
			dist = dist2 * invDist;
		}
		pointsOut[0].getPosition().setAddMul4(closestA, normal0, capsBRadius - dist);
		normal0(3) = dist - (capsARadius + capsBRadius);
	}

	if (dAdAdBdB * 0.2f < det)
	{
		return;
	}
	{
		const hkReal radiusSum = capsARadius + capsBRadius;
		const hkReal inv = 1.0f / dAdAdBdB;
		const hkReal invDAdA = dBdB * inv;
		const hkReal invDBdB = inv * dAdA;
		hkReal b = -dBd;
		hkReal a = dAd;
		hkVector4 pA = capsAPoints[0];
		hkVector4 pB = capsBPoints[0];
		hkContactPoint* point = pointsOut + 1;
		int mask = 0xa;
		for (int i = 0; ; i++)
		{
			if (!(flags & mask))
			{
				if (b > 0.0f)
				{
					if (b > dBdB)
					{
						goto next;
					}
					if (a > 0.0f)
					{
						if (a > dAdA)
						{
							goto next;
						}
						if (b * b * invDBdB > a * a * invDAdA)
						{
							pA.addMul4(invDAdA * a, dA);
						}
						else
						{
							pB.addMul4(b * invDBdB, dB);
						}
					}
					else
					{
						pB.addMul4(b * invDBdB, dB);
					}
				}
				else if (a > 0.0f)
				{
					if (a > dAdA)
					{
						goto next;
					}
					pA.addMul4(invDAdA * a, dA);
				}
				{
					const hkReal search = radiusSum + point->getSeparatingNormal()(3);
					hkVector4 pd; pd.setSub4(pA, pB);
					const hkReal pdist2 = pd.lengthSquared3();
					if (pdist2 < search * search)
					{
						hkVector4& normal = point->getSeparatingNormal();
						normal = pd;
						const hkReal pdist = hkMath::sqrt(pdist2);
						if (pdist2 > HK_REAL_EPSILON)
						{
							normal.mul4(pd.lengthInverse3());
						}
						else
						{
							normal = normal0;
						}
						point->getPosition().setAddMul4(pA, normal, capsBRadius - pdist);
						normal(3) = pdist - radiusSum;
					}
				}
			}
next:
			if (i == 1)
			{
				return;
			}
			pA = capsAPoints[1];
			pB = capsBPoints[1];
			b = dBdB - b - dAdB;
			dA.setNeg4(dA);
			dB.setNeg4(dB);
			a = dAdA - a - dAdB;
			point++;
			mask = 5;
		}
	}
	}
	else
	{
		normal0.mul4(invDist);
		normal0(3) = dist2 * invDist - (capsARadius + capsBRadius);
	}
}

extern const hkQuadReal hkQuadReal1111;

/* edge j of a triangle runs from vertex next[j] to vertex prev[j] (shared with hkGsk) */

// The capsule end points are expressed against the triangle prism: three edge planes (columns 0..2, sign bit set = inside) and
// the triangle plane (column 3). An axis that pierces the triangle gives one penetrating point (deepest end or closest edge
// crossing); ends inside the prism give face points; otherwise the edges are tested, either as capsule-capsule manifolds
// (searchManifold) or as the single closest edge point.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D0CA0 XB1.2.1 0x827E6E60 PC1.2 0x00728F60 PC1.1 0x007A4B00 PC1.0 0x007A4C50 XB1.0 ?.
extern "C" void HK_CALL hkCollideCapsuleUtilCapsVsTri(const hkVector4* capsulePoints, hkReal capsuleRadius, const hkVector4* triangleVertices, hkReal triangleRadius,
	const hkCollideTriangleUtil::PointTriangleDistanceCache& cache, hkReal collisionTolerance, int searchManifold, hkContactPoint* pointsOut)
{
	hkVector4 e0; e0.setSub4(triangleVertices[2], triangleVertices[1]);
	hkVector4 e1; e1.setSub4(triangleVertices[0], triangleVertices[2]);
	hkVector4 normal; normal.setCross(e0, e1);
	normal.mul4(cache.m_invNormalLen);
	hkVector4 se0; se0.setMul4(cache.m_invEdgeLen[0], e0);
	hkVector4 se1; se1.setMul4(cache.m_invEdgeLen[1], e1);
	hkVector4 e2; e2.setSub4(triangleVertices[1], triangleVertices[0]);
	hkVector4 se2; se2.setMul4(cache.m_invEdgeLen[2], e2);
	/* rows of the transposed edge-plane matrix; the triangle normal is the fourth column */
	hkVector4 planes[4];
	planes[0].setCross(se0, normal);
	planes[1].setCross(se1, normal);
	planes[2].setCross(se2, normal);
	{
		{ const hkUint32 av = reinterpret_cast<hkUint32&>(planes[0](1)); const hkReal bv = planes[1](0); reinterpret_cast<hkUint32&>(planes[1](0)) = av; planes[0](1) = bv; }
		{ const hkUint32 av = reinterpret_cast<hkUint32&>(planes[0](2)); const hkReal bv = planes[2](0); reinterpret_cast<hkUint32&>(planes[2](0)) = av; planes[0](2) = bv; }
		{ const hkUint32 av = reinterpret_cast<hkUint32&>(planes[1](2)); const hkReal bv = planes[2](1); reinterpret_cast<hkUint32&>(planes[2](1)) = av; planes[1](2) = bv; }
		planes[0](3) = normal(0);
		planes[1](3) = normal(1);
		planes[2](3) = normal(2);
	}
	planes[3].setZero4();
	planes[3](0) = -cache.m_normalLen * cache.m_invEdgeLen[0];
	hkVector4 dist[2];
	dist[0].setSub4(capsulePoints[0], triangleVertices[0]);
	dist[1].setSub4(capsulePoints[1], triangleVertices[0]);
	for (int i = 0; i < 2; i++)
	{
		const hkVector4& p = dist[i];
		hkVector4 bz; bz.setBroadcast(p, 2);
		hkVector4 z; z.setMul4(planes[2], bz);
		hkVector4 by; by.setBroadcast(p, 1);
		hkVector4 y; y.setMul4(planes[1], by);
		hkVector4 br; br.setBroadcast(p, 0);
		hkVector4 r; r.setMul4(planes[0], br);
		z.add4(planes[3]);
		r.add4(y);
		r.add4(z);
		dist[i] = r;
	}

	pointsOut[0].getSeparatingNormal()(3) = HK_REAL_MAX;
	pointsOut[1].getSeparatingNormal()(3) = HK_REAL_MAX;
	pointsOut[2].getSeparatingNormal()(3) = HK_REAL_MAX;
	const hkReal radiusSum = capsuleRadius + triangleRadius;
	const hkReal searchRadius = radiusSum + collisionTolerance;
	hkVector4 checkRadius4; checkRadius4.setAll(searchRadius);
	{
		const int outside0 = checkRadius4.compareLessThan4(dist[0]);
		const int outside1 = checkRadius4.compareLessThan4(dist[1]);
		if (outside0 & outside1)
		{
			return;
		}
	}
	if (dist[0](3) < -searchRadius && dist[1](3) < -searchRadius)
	{
		return;
	}
	int masks[2];
	masks[0] = _mm_movemask_ps(dist[0].getQuad());
	masks[1] = _mm_movemask_ps(dist[1].getQuad());
	if ((masks[0] ^ masks[1]) & 8)
	{
		const hkReal t = dist[0](3) / (dist[0](3) - dist[1](3));
		hkVector4 tv; tv.setAll(t);
		hkVector4 s; s.setSub4(reinterpret_cast<const hkVector4&>(hkQuadReal1111), tv);
		hkVector4 cross; cross.setMul4(tv, dist[1]);
		s.mul4(dist[0]);
		s.add4(cross);
		if ((_mm_movemask_ps(s.getQuad()) & 7) == 7)
		{
			/* the axis pierces the triangle */
			hkContactPoint& point = pointsOut[1];
			point.getSeparatingNormal()(3) = -HK_REAL_MAX;
			for (int i = 0; i < 2; i++)
			{
				const int m = masks[i];
				if ((m & 7) != 7)
				{
					continue;
				}
				const hkReal depth = -hkMath::fabs(dist[i](3)) - radiusSum;
				if (!(depth > point.getSeparatingNormal()(3)))
				{
					continue;
				}
				if (m & 8)
				{
					point.getSeparatingNormal() = normal;
					point.getPosition().setAddMul4(capsulePoints[i], normal, triangleRadius - dist[i](3));
				}
				else
				{
					point.getSeparatingNormal().setNeg4(normal);
					point.getPosition().setAddMul4(capsulePoints[i], normal, -triangleRadius - dist[i](3));
				}
				point.getSeparatingNormal()(3) = depth;
			}
			hkVector4 dd; dd.setSub4(dist[1], dist[0]);
			const hkReal ddw2 = dd(3) * dd(3);
			for (int j = 0; j < 3; j++)
			{
				hkReal w = dd(3);
				hkReal e = dd(j);
				const hkReal inv = 1.0f / (e * e + ddw2);
				const hkReal num = dist[0](3) * e - w * dist[0](j);
				const hkReal d2 = num * num * inv;
				const hkReal limit = radiusSum + point.getSeparatingNormal()(3);
				if (!(d2 < limit * limit))
				{
					continue;
				}
				const hkReal tt = -((e * dist[0](j) + w * dist[0](3)) * inv);
				if (!(tt > -9.9999997e-05f) || !(tt < 1.0001f))
				{
					continue;
				}
				hkVector4 edgeNormal;
				edgeNormal(0) = planes[0](j);
				edgeNormal(1) = planes[1](j);
				edgeNormal(2) = planes[2](j);
				edgeNormal(3) = 0.0f;
				if (w < 0.0f)
				{
					w = -w;
					e = -e;
				}
				edgeNormal.mul4(w);
				point.getSeparatingNormal().setAddMul4(edgeNormal, normal, -e);
				const hkReal d = -hkMath::sqrt(d2);
				point.getSeparatingNormal().normalize3();
				hkVector4 tv; tv.setAll(tt);
				hkVector4 a; a.setSub4(reinterpret_cast<const hkVector4&>(hkQuadReal1111), tv);
				hkVector4 b; b.setMul4(tv, capsulePoints[1]);
				a.mul4(capsulePoints[0]);
				a.add4(b);
				a.addMul4(triangleRadius - d, point.getSeparatingNormal());
				point.getPosition() = a;
				point.getSeparatingNormal()(3) = d - radiusSum;
			}
			return;
		}
	}

	hkVector4 capsuleDir; capsuleDir.setSub4(capsulePoints[1], capsulePoints[0]);
	int current = 0;
	int edgesOutside = masks[0] | masks[1];
	bool singlePoint = false;
	hkContactPoint* point = pointsOut;
	if ((edgesOutside & 7) != 7)
	{
		if (searchManifold)
		{
			pointsOut[0].getSeparatingNormal()(3) = collisionTolerance;
			pointsOut[1].getSeparatingNormal()(3) = collisionTolerance;
			pointsOut[2].getSeparatingNormal()(3) = collisionTolerance;
			for (int bit = 1, j = 0; j < 3; j++, bit <<= 1)
			{
				if (!(bit & edgesOutside))
				{
					hkVector4 edge[2];
					edge[0] = triangleVertices[hkCollideTriangleUtil::vertexToEdgeLut[j + 2]];
					edge[1] = triangleVertices[hkCollideTriangleUtil::vertexToEdgeLut[j]];
					hkCollideCapsuleUtilManifoldCapsVsCaps(capsulePoints, capsuleRadius, edge, triangleRadius, pointsOut);
				}
			}
			return;
		}
		singlePoint = true;
		goto edges;
	}
	for (;;)
	{
		if (current >= 2)
		{
			return;
		}
		{
			if ((masks[current] & 7) == 7)
			{
				if (masks[current] & 8)
				{
					point->getSeparatingNormal().setNeg4(normal);
					point->getPosition().setAddMul4(capsulePoints[current], normal, -triangleRadius - dist[current](3));
					point->getSeparatingNormal()(3) = -dist[current](3) - radiusSum;
					point++;
					current++;
					continue;
				}
				else
				{
					point->getSeparatingNormal() = normal;
					point->getPosition().setAddMul4(capsulePoints[current], normal, triangleRadius - dist[current](3));
					point->getSeparatingNormal()(3) = dist[current](3) - radiusSum;
					point++;
					current++;
					continue;
				}
			}
		}
edges:
		for (int bit = 1, j = 0; j < 3; j++, bit <<= 1)
		{
			if (!singlePoint ? (masks[current] & bit) : (masks[0] & (bit & masks[1])))
			{
				continue;
			}
			const hkVector4& edgeStart = triangleVertices[hkCollideTriangleUtil::vertexToEdgeLut[j + 2]];
			hkVector4 edgeDir; edgeDir.setSub4(triangleVertices[hkCollideTriangleUtil::vertexToEdgeLut[j]], edgeStart);
			hkCollideTriangleUtil::ClosestLineSegLineSegResult result;
			const int code = hkCollideTriangleUtil::closestLineSegLineSeg(capsulePoints[0], capsuleDir, edgeStart, edgeDir, result);
			const hkReal limit = radiusSum + point->getSeparatingNormal()(3);
			if (!(result.m_distanceSquared < limit * limit))
			{
				continue;
			}
			if (code & (1 << current))
			{
				if (!singlePoint)
				{
					continue;
				}
				current = 1;
			}
			hkVector4 n;
			if (code == 0)
			{
				n.setCross(capsuleDir, edgeDir);
			}
			else if (!(result.m_distanceSquared <= 1.4210855e-14f))
			{
				n = result.m_closestAminusClosestB;
			}
			else
			{
				result.m_closestAminusClosestB(0) = planes[0](j);
				result.m_closestAminusClosestB(1) = planes[1](j);
				result.m_closestAminusClosestB(2) = planes[2](j);
				n.setCross(capsuleDir, edgeDir);
				result.m_closestAminusClosestB(3) = 0.0f;
				if (n.lengthSquared3() <= 1.4210855e-14f)
				{
					n = result.m_closestAminusClosestB;
				}
			}
			n.normalize3();
			hkReal d = n.dot3(result.m_closestAminusClosestB);
			if (d < 0.0f)
			{
				n.setNeg4(n);
				d = -d;
			}
			point->getSeparatingNormal() = n;
			point->getPosition().setAddMul4(result.m_closestPointA, n, triangleRadius - d);
			point->getSeparatingNormal()(3) = d - radiusSum;
		}
		if (singlePoint)
		{
			return;
		}
		point++;
		current++;
	}
}
