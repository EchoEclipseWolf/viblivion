// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkBoxBoxCollisionDetection.obj).

#include <string.h>
#include <hkcollide/agent/boxbox/hkBoxBoxAgent.h>
#include <hkinternal/collide/boxbox/hkBoxBoxCollisionDetection.h>
#include <hkcollide/agent/boxbox/hkBoxBoxManifold.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCdPoint.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <math.h>
#include <hkmath/linear/hkVector4Util.h>

// Completeness test: every manifold point feature marks the box edges it touches in a 2-bit-per-edge mask; an edge
// seen twice means the contact polygon closes. The helpers are file statics with a register calling convention. ) /
// setTerminalsFromEdge(bitSetEdgeTerminals, bitSet).

// Name src: TDU map.
// FUNCTION PC1.2.1 0x009364B0 XB1.2.1 ? PC1.2 0x0078E7D0 PC1.1 0x008293E0 PC1.0 0x00829360 XB1.0 ?.
static void setTerminalsFromVertex(int& mask, int code, int excludedAxis)
{
	const int bits = code >> 4;
	const int x = (bits & 1) == 0;
	const int y = (bits & 2) == 0;
	const int z = (bits & 4) == 0;

	if (excludedAxis != 0)
	{
		const int bit = 1u << (2 * (y + 2 * z));
		if ((mask & (2 * bit)) == 0) mask += bit;
	}
	if (excludedAxis != 1)
	{
		const int bit = 1u << (2 * (x + 2 * z + 4));
		if ((mask & (2 * bit)) == 0) mask += bit;
	}
	if (excludedAxis != 2)
	{
		const int bit = 1u << (2 * (x + 2 * y + 8));
		if ((mask & (2 * bit)) == 0) mask += bit;
	}
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00936540 XB1.2.1 ? PC1.2 0x0078E860 PC1.1 0x00829470 PC1.0 0x008293F0 XB1.0 ?.
static void setTerminalsFromEdge(int& mask, int code)
{
	const int axis = code & 0x0f;
	const unsigned int bits = code >> 4;
	const int x = ~bits & 1;
	const int y = ~(bits >> 1) & 1;
	const int z = ~(bits >> 2) & 1;
	if (axis == 0)
	{
		const int bit = 1u << (2 * (y + 2 * z));
		if ((mask & (2 * bit)) == 0) mask += bit;
	}
	else if (axis == 1)
	{
		const int bit = 1u << (2 * (x + 2 * z + 4));
		if ((mask & (2 * bit)) == 0) mask += bit;
	}
	else
	{
		const int bit = 1u << (2 * (x + 2 * y + 8));
		if ((mask & (2 * bit)) == 0) mask += bit;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009365A0 XB1.2.1 0x8285F850 PC1.2 0x0078E8C0 PC1.1 0x008294D0 PC1.0 0x00829450 XB1.0 ?.
void hkBoxBoxCollisionDetection::checkCompleteness(hkBoxBoxManifold& manifold, int planeMaskA, int planeMaskB) const
{
	if (manifold.m_numPoints < 3) return;
	if (manifold.m_faceVertexFeatureCount >= 4)
	{
		manifold.setComplete(true);
		return;
	}

	const int excludedAxisABits = planeMaskA >> 4;

	const int excludedAxisA = (excludedAxisABits & 1) ? 0 : ((excludedAxisABits & 2) ? 1 : 2);
	const int excludedAxisBBits = planeMaskB >> 4;
	const int excludedAxisB = (excludedAxisBBits & 1) ? 0 : ((excludedAxisBBits & 2) ? 1 : 2);
	int maskA = 0;
	int maskB = 0;
	for (int i = 0; i < manifold.m_numPoints; ++i)
	{
		const hkFeatureContactPoint& point = manifold.m_contactPoints[i];
		if (point.m_featureIdA <= 2)
			setTerminalsFromVertex(maskB, point.m_featureIdB, excludedAxisB);
		else if (point.m_featureIdA <= 6)
			setTerminalsFromVertex(maskA, point.m_featureIdB, excludedAxisA);
		else
		{
			setTerminalsFromEdge(maskA, point.m_featureIdA);
			setTerminalsFromEdge(maskB, point.m_featureIdB);
		}
	}
	const hkBool open = ((maskA & 0x00555555) > 0 || (maskB & 0x00555555) > 0);
	manifold.setComplete(!open);
}

static void setEdgeFeatureBitSetFromAxisMap(const hkVector4& vertexA, int edgeA, const hkVector4& vertexB, int edgeB, hkFeatureContactPoint& fcp);



// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkBoxBoxCollisionDetection::edgeEdgeValidationDataFromFeatureId(hkFeaturePointCache& cache, const hkFeatureContactPoint& fcp) const
{
	cache.m_featureA = fcp.m_featureIdA;
	cache.m_featureB = fcp.m_featureIdB;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkBoxBoxCollisionDetection::contactPointFromFeaturePointCache(hkProcessCdPoint& point, const hkFeatureContactPoint& fcp, const hkFeaturePointCache& cache) const
{
	if (cache.m_featureA <= 2)
	{
		faceAVertexBContactPointFromFeaturePointCache(point, fcp, cache);
	}
	else if (cache.m_featureA <= 6)
	{
		faceBVertexAContactPointFromFeaturePointCache(point, fcp, cache);
	}
	else
	{
		edgeEdgeContactPointFromFeaturePointCache(point, fcp, cache);
	}
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009366F0 XB1.2.1 ? PC1.2 0x0078EA10 PC1.1 0x00829620 PC1.0 0x008295A0 XB1.0 ?.
inline void HK_CALL hkBoxBoxUtils::rsqrtAll3(hkVector4& v)
{
    v(0) = 1.0f / sqrtf(v(0) + 1.1920929e-07f);
    v(1) = 1.0f / sqrtf(v(1) + 1.1920929e-07f);
    v(2) = 1.0f / sqrtf(v(2) + 1.1920929e-07f);
    v(3) = 0.0f;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x009366B0 XB1.2.1 ? PC1.2 0x0078E9D0 PC1.1 0x008295E0 PC1.0 0x00829560 XB1.0 ?.
inline void HK_CALL hkBoxBoxUtils::cmpAllGT3(const hkVector4& v, const float& f, int& out)
{
    hkSimdReal s(f);
    __m128 t = s.broadcast();
    out = _mm_movemask_ps(_mm_cmpgt_ps(v.getQuad(), t)) & 7;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00936740 XB1.2.1 ? PC1.2 0x0078EA60 PC1.1 0x00829670 PC1.0 0x008295F0 XB1.0 ?.
inline void HK_CALL hkBoxBoxUtils::selectIfGT3(hkVector4& v, const hkSimdReal& a, const hkVector4& b, const hkSimdReal& c)
{
    __m128 cs = c.broadcast();
    __m128 mask = _mm_cmpgt_ps(b.getQuad(), cs);
    __m128 as = a.broadcast();
    v.getQuad() = _mm_or_ps(_mm_and_ps(mask, as), _mm_andnot_ps(mask, v.getQuad()));
}

// Name src: OR PDB. Picks the feature pair with the largest separating distance left in m_dist, builds its feature id and point cache;.
// FUNCTION PC1.2.1 0x00938190 XB1.2.1 0x82861B78 PC1.2 0x007904B0 PC1.1 0x0082B0C0 PC1.0 0x0082B040 XB1.0 ?.
// Picks the feature pair with the largest separating distance left in m_dist, builds its feature id and point cache;
// returns 0 = nothing left, 1 = already in the manifold, 2 = a new closest point (cache filled).
// Name src: TH1 PDB.
int hkBoxBoxCollisionDetection::findClosestPoint(hkBoxBoxManifold& manifold, hkFeatureContactPoint& fcp, hkFeaturePointCache& fpp) const
{
	for (int featuresToConsider = 8; featuresToConsider > 0; --featuresToConsider)
	{
		const hkReal* d = reinterpret_cast<const hkReal*>(m_dist);
		unsigned int best = 0;
		hkReal bestValue = d[0];
		if (bestValue < d[0]) { best = 0; bestValue = d[0]; }
		if (bestValue < d[1]) { best = 1; bestValue = d[1]; }
		if (bestValue < d[2]) { best = 2; bestValue = d[2]; }
		if (bestValue < d[4]) { best = 4; bestValue = d[4]; }
		if (bestValue < d[5]) { best = 5; bestValue = d[5]; }
		if (bestValue < d[6]) { best = 6; bestValue = d[6]; }
		if (bestValue < d[8]) { best = 8; bestValue = d[8]; }
		if (bestValue < d[9]) { best = 9; bestValue = d[9]; }
		if (bestValue < d[10]) { best = 10; bestValue = d[10]; }
		if (bestValue < d[12]) { best = 12; bestValue = d[12]; }
		if (bestValue < d[13]) { best = 13; bestValue = d[13]; }
		if (bestValue < d[14]) { best = 14; bestValue = d[14]; }
		if (bestValue < d[16]) { best = 16; bestValue = d[16]; }
		if (bestValue < d[17]) { best = 17; bestValue = d[17]; }
		if (bestValue < d[18]) { best = 18; bestValue = d[18]; }
		if (best <= 2)
		{
			fcp.m_featureIdA = static_cast<hkUint8>(best);
			faceAVertexBValidationDataFromFeatureIndex(fpp, best);
			const hkReal sign = fpp.m_normalSign;
			const hkUint8 signBit = static_cast<hkUint8>((*reinterpret_cast<const hkUint32*>(&sign) >> 28) & 8);
			fcp.m_featureIdB = static_cast<hkUint8>(((_mm_movemask_ps(*reinterpret_cast<const __m128*>(&fpp.m_vertexB)) & 7) << 4) | signBit);
			if (manifold.findInManifold(fcp))
			{
				return 1;
			}
			hkVector4 vertex;
			memcpy(&vertex, &fpp.m_vertexA, sizeof(vertex));
			hkVector4 absVertex;
			absVertex.setAbs4(vertex);
			if (!((absVertex.compareLessThan4(m_keepRadiusA) & HK_VECTOR3_COMPARE_MASK_XYZ) == HK_VECTOR3_COMPARE_MASK_XYZ))
			{
				goto next;
			}
			fpp.m_distance = fpp.m_vertexA(fpp.m_featureA) * fpp.m_normalSign - m_radiusA(fpp.m_featureA);
		}
		else if (best <= 6)
		{
			fcp.m_featureIdA = static_cast<hkUint8>(best);
			faceBVertexAValidationDataFromFeatureIndex(fpp, best - 4);
			const hkReal sign = fpp.m_normalSign;
			const hkUint8 signBit = static_cast<hkUint8>((*reinterpret_cast<const hkUint32*>(&sign) >> 28) & 8);
			fcp.m_featureIdB = static_cast<hkUint8>(((_mm_movemask_ps(*reinterpret_cast<const __m128*>(&fpp.m_vertexA)) & 7) << 4) | signBit);
			if (manifold.findInManifold(fcp))
			{
				return 1;
			}
			hkVector4 vertex;
			memcpy(&vertex, &fpp.m_vertexB, sizeof(vertex));
			hkVector4 absVertex;
			absVertex.setAbs4(vertex);
			if (!((absVertex.compareLessThan4(m_keepRadiusB) & HK_VECTOR3_COMPARE_MASK_XYZ) == HK_VECTOR3_COMPARE_MASK_XYZ))
			{
				goto next;
			}
			// Name src: EXE.
			const int face = fpp.m_featureA - 4;
			fpp.m_distance = -(fpp.m_vertexB(face) * fpp.m_normalSign) - m_radiusB(face);
		}
		else
		{
			const unsigned int edge = best - 8;
			fpp.m_featureA = edge >> 2;
			fpp.m_featureB = edge & 3;
			edgeEdgeValidationDataFromFeatureIndex(fpp);
			const int edgeA = fpp.m_featureA;
			const int edgeB = fpp.m_featureB;
			setEdgeFeatureBitSetFromAxisMap(fpp.m_vertexA, edgeA, fpp.m_vertexB, edgeB, fcp);
			edgeEdgeValidationDataFromFeatureId(fpp, fcp);
			if (manifold.findInManifold(fcp))
			{
				return 1;
			}
			const hkBool result = isValidEdgeEdge(fpp);
			if (!result)
			{
				goto next;
			}
		}
		return 2;
next:
		m_dist[best >> 2](best & 3) = -HK_REAL_MAX;
	}
	return 0;
}

// Name src: TH1 PDB. Encodes an edge/edge contact: each box's feature id is the.
// FUNCTION PC1.2.1 0x00936790 XB1.2.1 0x8285FB90 PC1.2 0x0078EAB0 PC1.1 0x008296C0 PC1.0 0x00829640 XB1.0 ?.
// File static with a register calling convention. Encodes an edge/edge contact: each box's feature id is the
// edge axis in the low nibble and the sign mask of the other two coordinates (the edge axis forced positive) above it.
static void setEdgeFeatureBitSetFromAxisMap(const hkVector4& vertexA, int edgeA, const hkVector4& vertexB, int edgeB, hkFeatureContactPoint& fcp)
{
	hkVector4 a;
	memcpy(&a, &vertexA, sizeof(a));
	hkVector4 b;
	memcpy(&b, &vertexB, sizeof(b));
	a(edgeA) = 1.0f;
	b(edgeB) = 1.0f;
	const int maskA = _mm_movemask_ps(a.getQuad());
	const int maskB = _mm_movemask_ps(b.getQuad());
	fcp.m_featureIdA = static_cast<hkUint8>(((maskA | 0xF8) << 4) | edgeA);
	fcp.m_featureIdB = static_cast<hkUint8>(((~maskB & 7) << 4) + edgeB);
}

/* the box vertex sign vectors, indexed by the three vertex sign bits of a feature id */
// GLOBAL PC1.2.1 0x00AA1CC0 XB1.2.1 ? PC1.2 0x00A85BE0 PC1.1 0x00A64C90 PC1.0 0x00A54080 XB1.0 ? hkBoxBoxVertexSigns. Name src: Havok 3.1
extern HK_ALIGN16(const hkQuadReal hkBoxBoxVertexSigns[8]) =
{
	{  1.0f,  1.0f,  1.0f, 0.0f },
	{ -1.0f,  1.0f,  1.0f, 0.0f },
	{  1.0f, -1.0f,  1.0f, 0.0f },
	{ -1.0f, -1.0f,  1.0f, 0.0f },
	{  1.0f,  1.0f, -1.0f, 0.0f },
	{ -1.0f,  1.0f, -1.0f, 0.0f },
	{  1.0f, -1.0f, -1.0f, 0.0f },
	{ -1.0f, -1.0f, -1.0f, 0.0f },
};

// Type location src: inferred.
union hkBoxBoxSignedOne
{
	hkReal m_real;  // Name src: inferred
	hkUint32 m_int;  // Name src: inferred
};

// The edge-edge test reads its epsilon from a writable file-scope float, not a literal.
// GLOBAL PC1.2.1 0x00B3058C XB1.2.1 ? PC1.2 0x00B2639C PC1.1 0x00AE747C PC1.0 0x00AD1E6C XB1.0 ?. Name src: inferred
static hkReal hkBoxBoxCollisionDetection_eps = HK_REAL_EPSILON;

// Name src: OR PDB. Builds the closest points of the two.
// FUNCTION PC1.2.1 0x00936810 XB1.2.1 0x82861488 PC1.2 0x0078EB30 PC1.1 0x00829740 PC1.0 0x008296C0 XB1.0 ?.
// feature edges (A in A space, B transformed into A), rejects parallel edges, points outside either edge, short normals and separations beyond the tolerance.
hkBool hkBoxBoxCollisionDetection::isValidEdgeEdge(hkFeaturePointCache& cache) const
{
	const int edgeB = cache.m_featureB & 0xf;
	const int edgeA = cache.m_featureA & 0xf;
	const hkVector4& signsA = *reinterpret_cast<const hkVector4*>(reinterpret_cast<const char*>(hkBoxBoxVertexSigns) + (hkUint8(cache.m_featureA) & 0x70));

	hkVector4 vertexA; vertexA.setMul4(signsA, m_radiusA);
	hkVector4 vertexBinB; vertexBinB.setMul4(*reinterpret_cast<const hkVector4*>(reinterpret_cast<const char*>(hkBoxBoxVertexSigns) + (hkUint8(cache.m_featureB) & 0x70)), m_radiusB);
	const hkReal lenB = m_radiusB(edgeB) + m_radiusB(edgeB);
	hkVector4 edgeDirB; edgeDirB.setMul4(lenB, m_aTb.getRotation().getColumn(edgeB));
	hkVector4 vertexB; vertexB._setTransformedPos(m_aTb, vertexBinB);
	hkVector4 diff; diff.setSub4(vertexB, vertexA);
	const hkReal lenA = m_radiusA(edgeA) * -2.0f;
	const hkReal ab = lenA * edgeDirB(edgeA);
	const hkReal bb = m_radiusB(edgeB) * m_radiusB(edgeB) * 4.0f;

	const hkReal db = edgeDirB.dot3(diff);
	const hkReal denom = hkMath::fabs((lenA * lenA) * bb - ab * ab);
	hkReal t = (lenA * diff(edgeA)) * bb - db * ab;

	if (!(hkBoxBoxCollisionDetection_eps * denom >= t))
	{
		const hkReal oneMinusEps = 1.0f - hkBoxBoxCollisionDetection_eps;
		if (!(oneMinusEps * denom <= t))
		{
			t = t / denom;
			const hkReal u = t * ab - db;
			if (!(u <= hkBoxBoxCollisionDetection_eps * bb) && !(u >= oneMinusEps * bb))
			{
				vertexA(edgeA) += t * lenA;
				hkVector4 edgeDirA; edgeDirA.setZero4();
				edgeDirA(edgeA) = lenA * 0.5f;
				hkVector4 normal; normal.setCross(edgeDirA, edgeDirB);
				const hkReal len = normal.normalizeWithLength3();
				if (!(len < m_boundaryTolerance))
				{
					if (normal.dot3(signsA) < 0.0f)
					{
						normal.setNeg4(normal);
					}
					const hkReal distance = normal.dot3(diff);
					if (!(distance > m_tolerance))
					{
						cache.m_vertexA = vertexA;
						cache.m_normalA.setNeg4(normal);
						cache.m_distance = distance;
						return true;
					}
				}
			}
		}
	}
	return false;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00936B70 XB1.2.1 ? PC1.2 0x0078EE90 PC1.1 0x00829AA0 PC1.0 0x00829A20 XB1.0 ?.
void hkBoxBoxCollisionDetection::faceAVertexBValidationDataFromFeatureId(hkFeaturePointCache& cache, const hkFeatureContactPoint& fcp) const
{
	cache.m_featureA = fcp.m_featureIdA;
	hkBoxBoxSignedOne sign;
	sign.m_real = 1.0f;
	sign.m_int |= (fcp.m_featureIdB & 8u) << 28;
	cache.m_normalSign = sign.m_real;
	hkVector4& vB = cache.m_vertexB;
	vB.setMul4(m_radiusB, *reinterpret_cast<const hkVector4*>(reinterpret_cast<const char*>(hkBoxBoxVertexSigns) + (fcp.m_featureIdB & 0x70)));
	cache.m_vertexA._setTransformedPos(m_aTb, cache.m_vertexB);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00936C10 XB1.2.1 ? PC1.2 0x0078EF30 PC1.1 0x00829B40 PC1.0 0x00829AC0 XB1.0 ?.
void hkBoxBoxCollisionDetection::faceAVertexBContactPointFromFeaturePointCache(hkProcessCdPoint& point, const hkFeatureContactPoint& fcp, const hkFeaturePointCache& cache) const
{
	const int face = fcp.m_featureIdA;
	point.m_contactPointId = fcp.m_contactPointId;
	point.m_contact.getPosition()._setTransformedPos(*m_wTb, cache.m_vertexB);
	point.m_contact.getSeparatingNormal().setMul4(-cache.m_normalSign, m_wTa->getColumn(face));
	point.m_contact.getSeparatingNormal()(3) = cache.m_distance;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00936CB0 XB1.2.1 ? PC1.2 0x0078EFD0 PC1.1 0x00829BE0 PC1.0 0x00829B60 XB1.0 ?.
void hkBoxBoxCollisionDetection::faceBVertexAValidationDataFromFeatureId(hkFeaturePointCache& cache, const hkFeatureContactPoint& fcp) const
{
	cache.m_featureA = fcp.m_featureIdA;
	hkBoxBoxSignedOne sign;
	sign.m_real = 1.0f;
	sign.m_int |= (fcp.m_featureIdB & 8u) << 28;
	cache.m_normalSign = sign.m_real;
	hkVector4& vA = cache.m_vertexA;
	hkVector4& vB = cache.m_vertexB;
	vA.setMul4(m_radiusA, *reinterpret_cast<const hkVector4*>(reinterpret_cast<const char*>(hkBoxBoxVertexSigns) + (fcp.m_featureIdB & 0x70)));
	vB._setTransformedInversePos(m_aTb, vA);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00936D70 XB1.2.1 ? PC1.2 0x0078F090 PC1.1 0x00829CA0 PC1.0 0x00829C20 XB1.0 ?.
void hkBoxBoxCollisionDetection::faceBVertexAContactPointFromFeaturePointCache(hkProcessCdPoint& point, const hkFeatureContactPoint& fcp, const hkFeaturePointCache& cache) const
{
	const int face = fcp.m_featureIdA - 4;
	point.m_contactPointId = fcp.m_contactPointId;
	point.m_contact.getPosition()._setTransformedPos(*m_wTa, cache.m_vertexA);
	point.m_contact.getSeparatingNormal().setMul4(-cache.m_normalSign, m_wTb->getColumn(face));
	point.m_contact.getSeparatingNormal()(3) = cache.m_distance;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00936E10 XB1.2.1 ? PC1.2 0x0078F130 PC1.1 0x00829D40 PC1.0 0x00829CC0 XB1.0 ?.
void hkBoxBoxCollisionDetection::edgeEdgeContactPointFromFeaturePointCache(hkProcessCdPoint& point, const hkFeatureContactPoint& fcp, const hkFeaturePointCache& cache) const
{
	point.m_contactPointId = fcp.m_contactPointId;
	point.m_contact.getPosition()._setTransformedPos(*m_wTa, cache.m_vertexA);
	point.m_contact.getSeparatingNormal()._setRotatedDir(m_wTa->getRotation(), cache.m_normalA);
	point.m_contact.getSeparatingNormal()(3) = cache.m_distance;
}

// GLOBAL PC1.2.1 0x00AA1D40 XB1.2.1 ? PC1.2 0x00A85C60 PC1.1 0x00A64D10 PC1.0 0x00A54100 XB1.0 ?. Name src: inferred
extern const hkUint16 hkBoxBoxNeighbourMasks[7] = { 80, 48, 96, 16, 32, 64, 0 };

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkResult hkBoxBoxCollisionDetection::addPoint(hkBoxBoxManifold& manifold, const hkFeaturePointCache& cache, hkFeatureContactPoint& fcp) const
{
	if (fcp.m_featureIdA <= 6)
	{
		hkVector4 pos;
		if (fcp.m_featureIdA <= 2) {
			pos._setTransformedPos(*m_wTb, cache.m_vertexB);
		} else {
			pos._setTransformedPos(*m_wTa, cache.m_vertexA);
		}
		for (int k = 0; k < manifold.m_numPoints; ++k)
		{
			if (manifold.m_contactPoints[k].m_featureIdA <= 6)
			{
				hkVector4 diff;
				diff.setSub4(pos, m_result->m_contactPoints[k].m_contact.getPosition());
				if (diff.lengthSquared3() <= m_tolerance * m_tolerance + 1.1920929e-7f)
				{
					return HK_FAILURE;
				}
			}
		}
	}
	if (manifold.m_numPoints >= 8)
	{
		return HK_FAILURE;
	}
	{
		const int idx = manifold.addPoint(*m_bodyA, *m_bodyB, fcp);
		if (idx < 0)
		{
			return HK_FAILURE;
		}
		hkProcessCdPoint* point = m_result->m_firstFreeContactPoint;
		contactPointFromFeaturePointCache(*point, fcp, cache);
		if (manifold.m_numPoints > 1)
		{
			if (m_result->m_firstFreeContactPoint[-1].m_contact.getSeparatingNormal().dot3(point->m_contact.getSeparatingNormal()) <= 0.0f)
			{
				manifold.removePoint(idx);
				return HK_FAILURE;
			}
		}
		const hkContactPointId id = m_contactMgr->addContactPoint(*m_bodyA, *m_bodyB, *m_env, point->m_contact);
		manifold.m_contactPoints[idx].m_contactPointId = id;
		if (id == HK_INVALID_CONTACT_POINT)
		{
			manifold.removePoint(idx);
			return HK_FAILURE;
		}
		m_result->m_firstFreeContactPoint++;
		fcp.m_contactPointId = manifold.m_contactPoints[idx].m_contactPointId;
		point->m_contactPointId = manifold.m_contactPoints[idx].m_contactPointId;
		if (fcp.m_featureIdA <= 6)
		{
			manifold.m_faceVertexFeatureCount++;
		}
	}
	return HK_SUCCESS;
}

// Name src: OR PDB. Tries the neighbouring face/edge feature combinations selected by the sign mask table.
// FUNCTION PC1.2.1 0x00936EC0 XB1.2.1 0x828600B0 PC1.2 0x0078F1E0 PC1.1 0x00829DF0 PC1.0 0x00829D70 XB1.0 ?.
// Tries the neighbouring face/edge feature combinations selected by the sign mask table.
void hkBoxBoxCollisionDetection::tryToAddPointFaceA(hkBoxBoxManifold& manifold, hkFeatureContactPoint fcp, hkUint16 mask, hkReal distance) const
{
	for (int i = 0; i < 7; i++)
	{
		const hkUint16 nm = hkBoxBoxNeighbourMasks[i];
		if (nm & mask)
		{
			continue;
		}
		hkFeatureContactPoint nfcp = fcp;
		nfcp.m_featureIdB = static_cast<hkUint8>((nm ^ fcp.m_featureIdB) | (fcp.m_featureIdB & 0xf));
		if (manifold.findInManifold(nfcp))
		{
			continue;
		}
		hkFeaturePointCache cache;
		faceAVertexBValidationDataFromFeatureId(cache, nfcp);
		hkVector4 absVertex;
		absVertex.setAbs4(cache.m_vertexA);
		if ((absVertex.compareLessThan4(m_keepRadiusA) & HK_VECTOR3_COMPARE_MASK_XYZ) != HK_VECTOR3_COMPARE_MASK_XYZ)
		{
			continue;
		}
		cache.m_distance = cache.m_normalSign * cache.m_vertexA(cache.m_featureA) - m_radiusA(cache.m_featureA);
		if (!(cache.m_distance >= distance - 1.1920929e-7f))
		{
			continue;
		}
		addPoint(manifold, cache, nfcp);
	}
}

// Name src: OR PDB. Tries the neighbouring face/edge feature combinations selected by the sign mask table.
// FUNCTION PC1.2.1 0x00937190 XB1.2.1 0x828604D8 PC1.2 0x0078F4B0 PC1.1 0x0082A0C0 PC1.0 0x0082A040 XB1.0 ?.
// Tries the neighbouring face/edge feature combinations selected by the sign mask table.
void hkBoxBoxCollisionDetection::tryToAddPointFaceB(hkBoxBoxManifold& manifold, hkFeatureContactPoint fcp, hkUint16 mask, hkReal distance) const
{
	for (int i = 0; i < 7; i++)
	{
		const hkUint16 nm = hkBoxBoxNeighbourMasks[i];
		if (nm & mask)
		{
			continue;
		}
		hkFeatureContactPoint nfcp = fcp;
		nfcp.m_featureIdB = static_cast<hkUint8>((nm ^ fcp.m_featureIdB) | (fcp.m_featureIdB & 0xf));
		if (manifold.findInManifold(nfcp))
		{
			continue;
		}
		hkFeaturePointCache cache;
		faceBVertexAValidationDataFromFeatureId(cache, nfcp);
		hkVector4 absVertex;
		absVertex.setAbs4(cache.m_vertexB);
		if ((absVertex.compareLessThan4(m_keepRadiusB) & HK_VECTOR3_COMPARE_MASK_XYZ) != HK_VECTOR3_COMPARE_MASK_XYZ)
		{
			continue;
		}
		cache.m_distance = -cache.m_normalSign * cache.m_vertexA(cache.m_featureA) - m_radiusA(cache.m_featureA);
		if (!(cache.m_distance >= distance - 1.1920929e-7f))
		{
			continue;
		}
		addPoint(manifold, cache, nfcp);
	}
}

// Name src: TDU PDB. Adds the edge/edge.
// FUNCTION PC1.2.1 0x009376E0 XB1.2.1 0x82861A68 PC1.2 0x0078FA00 PC1.1 0x0082A610 PC1.0 0x0082A590 XB1.0 ?.
// Adds the edge/edge
// point, then the three neighbouring edge combinations reached by flipping the next-vertex sign bit of either feature.
void hkBoxBoxCollisionDetection::tryToAddPointOnEdge(hkBoxBoxManifold& manifold, int edgeA, int edgeB, int nextVertA, int nextVertB, const hkVector4& normalA, const hkVector4& normalB, hkReal distance) const
{
	hkFeatureContactPoint fcp;
	fcp.m_contactPointId = 0;
	setEdgeFeatureBitSetFromAxisMap(normalA, edgeA, normalB, edgeB, fcp);
	addAdditionalEdgeHelper(manifold, fcp, distance);
	const int flipA = 1 << ((nextVertA == 0 ? 0 : (nextVertA == 1 ? 1 : 2)) + 4);
	const int axisB = (nextVertB == 0 ? 0 : (nextVertB == 1 ? 1 : 2));
	fcp.m_featureIdA ^= static_cast<hkUint8>(flipA);
	addAdditionalEdgeHelper(manifold, fcp, distance);
	fcp.m_featureIdB ^= static_cast<hkUint8>(1 << (axisB + 4));
	addAdditionalEdgeHelper(manifold, fcp, distance);
	fcp.m_featureIdA ^= static_cast<hkUint8>(flipA);
	addAdditionalEdgeHelper(manifold, fcp, distance);
}

// Name src: TDU PDB. Adds the edge/edge point of a feature pair unless it is already in the manifold,.
// FUNCTION PC1.2.1 0x00937470 XB1.2.1 0x82861770 PC1.2 0x0078F790 PC1.1 0x0082A3A0 PC1.0 0x0082A320 XB1.0 ?.
// Adds the edge/edge point of a feature pair unless it is already in the manifold,
// invalid, too deep, too close to an existing face point or the manifold would turn inconsistent.
void hkBoxBoxCollisionDetection::addAdditionalEdgeHelper(hkBoxBoxManifold& manifold, hkFeatureContactPoint& fcp, hkReal distance) const
{
	if (manifold.findInManifold(fcp))
	{
		return;
	}
	hkFeaturePointCache cache;
	edgeEdgeValidationDataFromFeatureId(cache, fcp);
	if (!isValidEdgeEdge(cache))
	{
		return;
	}
	if (!(cache.m_distance >= distance * 0.999f))
	{
		return;
	}
	if (fcp.m_featureIdA <= 6)
	{
		hkVector4 pos;
		if (fcp.m_featureIdA <= 2)
		{
			pos._setTransformedPos(*m_wTb, cache.m_vertexB);
		}
		else
		{
			pos._setTransformedPos(*m_wTa, cache.m_vertexA);
		}
		for (int k = 0; k < manifold.m_numPoints; ++k)
		{
			if (manifold.m_contactPoints[k].m_featureIdA <= 6)
			{
				hkVector4 diff;
				diff.setSub4(pos, m_result->m_contactPoints[k].m_contact.getPosition());
				if (diff.lengthSquared3() <= m_tolerance * m_tolerance + 1.1920929e-7f)
				{
					return;
				}
			}
		}
	}
	if (manifold.m_numPoints >= 8)
	{
		return;
	}
	const int idx = manifold.addPoint(*m_bodyA, *m_bodyB, fcp);
	if (idx < 0)
	{
		return;
	}
	hkProcessCdPoint* point = m_result->m_firstFreeContactPoint;
	contactPointFromFeaturePointCache(*point, fcp, cache);
	if (manifold.m_numPoints > 1)
	{
		if (m_result->m_firstFreeContactPoint[-1].m_contact.getSeparatingNormal().dot3(point->m_contact.getSeparatingNormal()) <= 0.0f)
		{
			manifold.removePoint(idx);
			return;
		}
	}
	const hkContactPointId id = m_contactMgr->addContactPoint(*m_bodyA, *m_bodyB, *m_env, point->m_contact);
	manifold.m_contactPoints[idx].m_contactPointId = id;
	if (id == HK_INVALID_CONTACT_POINT)
	{
		manifold.removePoint(idx);
		return;
	}
	m_result->m_firstFreeContactPoint++;
	fcp.m_contactPointId = manifold.m_contactPoints[idx].m_contactPointId;
	point->m_contactPointId = manifold.m_contactPoints[idx].m_contactPointId;
	if (fcp.m_featureIdA <= 6)
	{
		manifold.m_faceVertexFeatureCount++;
	}
	return;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009377C0 XB1.2.1 0x82860908 PC1.2 0x0078FAE0 PC1.1 0x0082A6F0 PC1.0 0x0082A670 XB1.0 ?.
// The 3.1 body takes the separation limit as a vector: callers pass m_tolerance4 or a local.
// Returns 1 as soon as one of the 15 axes separates the boxes by more than the limit, else 0 with m_dist[0..4] holding the signed separations
// (faces of A, faces of B, then the nine edge pairs normalised by the edge length; near-parallel edge pairs are set to -1e17).
int hkBoxBoxCollisionDetection::checkIntersection(const hkVector4& limit) const
{
	hkSimdReal tooShort(999.99994f);
	hkSimdReal replacement(-1.0e17f);

	hkRotation absR;
	absR.getColumn(0).setAbs4(m_aTb.getRotation().getColumn(0));
	absR.getColumn(1).setAbs4(m_aTb.getRotation().getColumn(1));
	absR.getColumn(2).setAbs4(m_aTb.getRotation().getColumn(2));

	/* faces of A: |t| - (|R| rB + rA) */
	{
		hkVector4 extent;
		extent._setRotatedDir(absR, m_radiusB);
		extent.add4(m_radiusA);
		hkVector4 sep;
		sep.setAbs4(m_dinA);
		sep.sub4(extent);
		if (limit.compareLessThan4(sep) & HK_VECTOR3_COMPARE_MASK_XYZ)
		{
			return 1;
		}
		m_dist[0] = sep;
	}

	/* faces of B: |R^T t| - (|R|^T rA + rB) */
	{
		hkVector4 extent;
		extent._setRotatedInverseDir(absR, m_radiusA);
		extent.add4(m_radiusB);
		hkVector4 sep;
		sep.setAbs4(m_dinB);
		sep.sub4(extent);
		if (limit.compareLessThan4(sep) & HK_VECTOR3_COMPARE_MASK_XYZ)
		{
			return 1;
		}
		m_dist[1] = sep;
	}

	hkMatrix3 t;
	t.setTranspose(m_aTb.getRotation());
	const hkVector4& t0 = t.getColumn(0);
	const hkVector4& t1 = t.getColumn(1);
	const hkVector4& t2 = t.getColumn(2);
	hkVector4 t0sq; t0sq.setMul4(t0, t0);
	hkVector4 t1sq; t1sq.setMul4(t1, t1);
	hkVector4 t2sq; t2sq.setMul4(t2, t2);


	/* edge pairs a_x cross b_j */
	{
		hkVector4 radius;
		hkVector4 a; a.setMul4(m_dinA.getSimdAt(2), t1);
		radius(0) = absR.getColumn(0)(2) * m_radiusA(1) + absR.getColumn(0)(1) * m_radiusA(2) + absR.getColumn(1)(0) * m_radiusB(2) + absR.getColumn(2)(0) * m_radiusB(1);
		radius(1) = absR.getColumn(1)(2) * m_radiusA(1) + absR.getColumn(1)(1) * m_radiusA(2) + absR.getColumn(2)(0) * m_radiusB(0) + absR.getColumn(0)(0) * m_radiusB(2);
		radius(2) = absR.getColumn(2)(2) * m_radiusA(1) + absR.getColumn(2)(1) * m_radiusA(2) + absR.getColumn(1)(0) * m_radiusB(0) + absR.getColumn(0)(0) * m_radiusB(1);
		radius(3) = 0.0f;
		const hkSimdReal dAy = m_dinA.getSimdAt(1);
		hkVector4 invLength; invLength.setAdd4(t2sq, t1sq);
		hkBoxBoxUtils::rsqrtAll3(invLength);
		hkVector4 b; b.setMul4(dAy, t2);
		hkVector4 dist; dist.setSub4(a, b);
		dist.setAbs4(dist);
		dist.sub4(radius);
		dist.setMul4(invLength, dist);
		int separated;
		hkBoxBoxUtils::cmpAllGT3(dist, m_tolerance, separated);
		if (separated)
		{
			return 1;
		}
		hkBoxBoxUtils::selectIfGT3(dist, replacement, invLength, tooShort);
		m_dist[2] = dist;
	}

	/* edge pairs a_y cross b_j */
	{
		hkVector4 radius;
		radius(0) = absR.getColumn(1)(1) * m_radiusB(2) + absR.getColumn(0)(0) * m_radiusA(2) + absR.getColumn(2)(1) * m_radiusB(1) + absR.getColumn(0)(2) * m_radiusA(0);
		radius(1) = absR.getColumn(0)(1) * m_radiusB(2) + absR.getColumn(2)(1) * m_radiusB(0) + absR.getColumn(1)(0) * m_radiusA(2) + absR.getColumn(1)(2) * m_radiusA(0);
		radius(2) = absR.getColumn(1)(1) * m_radiusB(0) + absR.getColumn(2)(0) * m_radiusA(2) + absR.getColumn(0)(1) * m_radiusB(1) + absR.getColumn(2)(2) * m_radiusA(0);
		radius(3) = 0.0f;
		hkVector4 a; a.setMul4(m_dinA.getSimdAt(0), t2);
		const hkSimdReal dAz = m_dinA.getSimdAt(2);
		hkVector4 invLength; invLength.setAdd4(t2sq, t0sq);
		hkBoxBoxUtils::rsqrtAll3(invLength);
		hkVector4 b; b.setMul4(dAz, t0);
		hkVector4 dist; dist.setSub4(a, b);
		dist.setAbs4(dist);
		dist.sub4(radius);
		dist.setMul4(invLength, dist);
		int separated;
		hkBoxBoxUtils::cmpAllGT3(dist, m_tolerance, separated);
		if (separated)
		{
			return 1;
		}
		hkBoxBoxUtils::selectIfGT3(dist, replacement, invLength, tooShort);
		m_dist[3] = dist;
	}

	/* edge pairs a_z cross b_j */
	{
		hkVector4 radius;
		radius(0) = absR.getColumn(1)(2) * m_radiusB(2) + absR.getColumn(0)(0) * m_radiusA(1) + absR.getColumn(2)(2) * m_radiusB(1) + absR.getColumn(0)(1) * m_radiusA(0);
		radius(1) = absR.getColumn(0)(2) * m_radiusB(2) + absR.getColumn(2)(2) * m_radiusB(0) + absR.getColumn(1)(0) * m_radiusA(1) + absR.getColumn(1)(1) * m_radiusA(0);
		radius(2) = absR.getColumn(1)(2) * m_radiusB(0) + absR.getColumn(2)(0) * m_radiusA(1) + absR.getColumn(0)(2) * m_radiusB(1) + absR.getColumn(2)(1) * m_radiusA(0);
		radius(3) = 0.0f;
		hkVector4 a; a.setMul4(m_dinA.getSimdAt(1), t0);
		const hkSimdReal dAx = m_dinA.getSimdAt(0);
		hkVector4 invLength; invLength.setAdd4(t1sq, t0sq);
		hkBoxBoxUtils::rsqrtAll3(invLength);
		hkVector4 b; b.setMul4(dAx, t1);
		hkVector4 dist; dist.setSub4(a, b);
		dist.setAbs4(dist);
		dist.sub4(radius);
		dist.setMul4(invLength, dist);
		int separated = limit.compareLessThan4(dist) & HK_VECTOR3_COMPARE_MASK_XYZ;
		hkBoxBoxUtils::cmpAllGT3(dist, m_tolerance, separated);
		if (separated)
		{
			return 1;
		}
		hkBoxBoxUtils::selectIfGT3(dist, replacement, invLength, tooShort);
		m_dist[4] = dist;
	}
	return 0;
}

// GLOBAL PC1.2.1 0x00AA1C94 XB1.2.1 ? PC1.2 0x00A85BB4 PC1.1 0x00A64C64 PC1.0 0x00A54054 XB1.0 ?. Name src: inferred
extern const int hkBoxBoxNextAxis[6] = { 1, 2, 0, 1, 2, 0 };

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009385C0 XB1.2.1 0x82861F78 PC1.2 0x007908E0 PC1.1 0x0082B4F0 PC1.0 0x0082B470 XB1.0 ?.
hkBool hkBoxBoxCollisionDetection::calculateClosestPoint(hkContactPoint& cp) const
{
	hkBool result = false;
	hkBoxBoxManifold manifold;
	hkFeatureContactPoint fcp;
	fcp.m_contactPointId = 0;
	initWorkVariables();
	if (!checkIntersection(m_tolerance4))
	{
		hkFeaturePointCache cache;
		if (findClosestPoint(manifold, fcp, cache) == 2)
		{
		result = true;
		hkProcessCdPoint point;
		contactPointFromFeaturePointCache(point, fcp, cache);
		hkVector4 position;
		if (fcp.m_featureIdA > 2)
		{
			position.setAddMul4(point.m_contact.getPosition(), point.m_contact.getNormal(), hkSimdReal(-point.m_contact.getDistance()));
		}
		else
		{
			position = point.m_contact.getPosition();
		}
		cp.setSeparatingNormal(point.m_contact.getSeparatingNormal());
		cp.setPosition(position);
		cp.setDistance(point.m_contact.getDistance());
		}
		else
		{
			result = false;
		}
	}
	return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE int hkProcessCollisionData::getNumContactPoints() const
{
	return int(m_firstFreeContactPoint - &m_contactPoints[0]);
}

// Name src: TDU PDB; body shape from the Godfather XBE copy.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkBoxBoxCollisionDetection::checkManifoldNormalConsistency(hkBoxBoxManifold& manifold) const
{
	hkVector4 worldNormal;
	worldNormal.setRotatedDir(m_wTa->getRotation(), manifold.m_manifoldNormalA);
	const int numPoints = manifold.m_numPoints;
	const int first = m_result->getNumContactPoints() - numPoints;
	int k = 0;
	while (k < manifold.m_numPoints)
	{
		hkProcessCollisionOutput* result = m_result;
		if (result->m_contactPoints[first + k].m_contact.getSeparatingNormal().dot3(worldNormal) < 0.95f)
		{
			result->m_contactPoints[first + k] = *(result->m_firstFreeContactPoint - 1);
			if (manifold.m_contactPoints[k].m_featureIdA <= 6)
			{
				manifold.m_faceVertexFeatureCount--;
			}
			m_contactMgr->removeContactPoint(manifold.m_contactPoints[k].m_contactPointId);
			manifold.removePoint(k);
			m_result->m_firstFreeContactPoint--;
		}
		else
		{
			k++;
		}
	}
	if (manifold.m_numPoints < 2)
	{
		manifold.m_manifoldNormalInitialized = false;
	}
	else
	{
		manifold.m_manifoldNormalInB._setRotatedInverseDir(m_aTb.getRotation(), manifold.m_manifoldNormalA);
		manifold.m_manifoldNormalInitialized = true;
	}
}

// Name src: TDU PDB; body shape from the Godfather XBE copy.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkBoxBoxCollisionDetection::findAdditionalManifoldPoints(hkBoxBoxManifold& manifold, hkFeatureContactPoint fcp) const
{
	if (manifold.m_numPoints < 1)
	{
		return;
	}
	const int numPoints = manifold.m_numPoints;

	/* look for more points on the faces most aligned with the manifold normal */
	const int first = m_result->getNumContactPoints() - numPoints;
	const hkVector4& pointNormal = m_result->m_contactPoints[first].m_contact.getSeparatingNormal();
	hkVector4 normalInA;
	normalInA._setRotatedInverseDir(m_wTa->getRotation(), pointNormal);
	hkVector4 normalInB;
	normalInB._setRotatedInverseDir(m_wTb->getRotation(), pointNormal);
	hkVector4 negNormalInA;
	negNormalInA.setNeg4(normalInA);
	hkVector4 absA;
	absA.setAbs4(negNormalInA);
	hkVector4 absB;
	absB.setAbs4(normalInB);

	int axisA;
	int maskA;
	if (absA(0) > absA(1))
	{
		axisA = 0;
		maskA = 0x10;
	}
	else
	{
		axisA = 1;
		maskA = 0x20;
	}
	if (absA(2) > absA(axisA))
	{
		axisA = 2;
		maskA = 0x40;
	}
	int axisB;
	int maskB;
	if (absB(0) > absB(1))
	{
		axisB = 0;
		maskB = 0x10;
	}
	else
	{
		axisB = 1;
		maskB = 0x20;
	}
	if (absB(2) > absB(axisB))
	{
		axisB = 2;
		maskB = 0x40;
	}
	if (absA(axisA) < 0.98f || absB(axisB) < 0.98f)
	{
		return;
	}

	hkReal sign = m_dinA(axisA);
	const hkUint32* signBits = reinterpret_cast<const hkUint32*>(&sign);
	fcp.m_featureIdB = static_cast<hkUint8>(((_mm_movemask_ps(*reinterpret_cast<const __m128*>(&normalInB)) & 7) << 4) | ((*signBits >> 28) & 8));
	hkFeatureContactPoint faceB;
	sign = m_dinB(axisB);
	faceB.m_featureIdB = static_cast<hkUint8>(((_mm_movemask_ps(*reinterpret_cast<const __m128*>(&negNormalInA)) & 7) << 4) | ((*signBits >> 28) & 8));
	fcp.m_featureIdA = static_cast<hkUint8>(axisA);
	faceB.m_contactPointId = 0;
	faceB.m_featureIdA = static_cast<hkUint8>(axisB + 4);
	hkReal distance = 1.0f;
	for (int k = 0; k < manifold.m_numPoints; ++k)
	{
		const hkReal d = m_result->m_contactPoints[first + k].m_contact.getSeparatingNormal()(3);
		if (d < distance)
		{
			distance = d;
		}
	}
	tryToAddPointFaceA(manifold, fcp, static_cast<hkUint16>(maskB), distance);
	tryToAddPointFaceB(manifold, faceB, static_cast<hkUint16>(maskA), distance);
	if (manifold.m_faceVertexFeatureCount >= 4)
	{
		manifold.m_isComplete = true;
		return;
	}
	if (hkBoxBoxAgent::getAttemptToFindAllEdges())
	{
		const int a1 = hkBoxBoxNextAxis[axisA];
		const int a2 = hkBoxBoxNextAxis[axisA + 1];
		const int b1 = hkBoxBoxNextAxis[axisB];
		const int b2 = hkBoxBoxNextAxis[axisB + 1];
		normalInB.setNeg4(normalInB);
		tryToAddPointOnEdge(manifold, a1, b1, a2, b2, negNormalInA, normalInB, distance);
		tryToAddPointOnEdge(manifold, a1, b2, a2, b1, negNormalInA, normalInB, distance);
		tryToAddPointOnEdge(manifold, a2, b1, a1, b2, negNormalInA, normalInB, distance);
		tryToAddPointOnEdge(manifold, a2, b2, a1, b1, negNormalInA, normalInB, distance);
	}
	checkCompleteness(manifold, maskA, maskB);
}

// Name src: TDU PDB; exe refresh arms: one load of m_firstFreeContactPoint, point & 1 stored back.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkProcessCdPoint* hkProcessCollisionOutput::reserveContactPoints(int) { return m_firstFreeContactPoint; }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkProcessCollisionOutput::commitContactPoints(int n) { m_firstFreeContactPoint += n; }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkBoxBoxCollisionDetection::refreshManifold(hkBoxBoxManifold& manifold) const
{
	int index = 0;
	while (index < manifold.m_numPoints)
	{
		hkFeatureContactPoint& stored = manifold.m_contactPoints[index];
		const int featureIdA = stored.m_featureIdA;
		if (featureIdA <= 2)
		{
			hkFeaturePointCache refreshCache;
			faceAVertexBValidationDataFromFeatureId(refreshCache, stored);
			hkVector4 absVertex;
			absVertex.setAbs4(refreshCache.m_vertexA);
			if ((absVertex.compareLessThan4(m_keepRadiusA) & HK_VECTOR3_COMPARE_MASK_XYZ) == HK_VECTOR3_COMPARE_MASK_XYZ)
			{
				refreshCache.m_distance = refreshCache.m_vertexA(refreshCache.m_featureA) * refreshCache.m_normalSign - m_radiusA(refreshCache.m_featureA);
				hkProcessCdPoint* point = m_result->reserveContactPoints(1);
				m_result->commitContactPoints(1);
				faceAVertexBContactPointFromFeaturePointCache(*point, stored, refreshCache);
				++index;
				continue;
			}
		}
		else if (featureIdA <= 6)
		{
			hkFeaturePointCache refreshCache;
			faceBVertexAValidationDataFromFeatureId(refreshCache, stored);
			hkVector4 absVertex;
			absVertex.setAbs4(refreshCache.m_vertexB);
			if ((absVertex.compareLessThan4(m_keepRadiusB) & HK_VECTOR3_COMPARE_MASK_XYZ) == HK_VECTOR3_COMPARE_MASK_XYZ)
			{
				refreshCache.m_distance = -(refreshCache.m_normalSign * refreshCache.m_vertexA(refreshCache.m_featureA)) - m_radiusA(refreshCache.m_featureA);
				hkProcessCdPoint* point = m_result->reserveContactPoints(1);
				m_result->commitContactPoints(1);
				faceBVertexAContactPointFromFeaturePointCache(*point, stored, refreshCache);
				++index;
				continue;
			}
		}
		else
		{
			hkFeaturePointCache refreshCache;
			edgeEdgeValidationDataFromFeatureId(refreshCache, stored);
			if (isValidEdgeEdge(refreshCache))
			{
				hkProcessCdPoint* point = m_result->reserveContactPoints(1);
				m_result->commitContactPoints(1);
				edgeEdgeContactPointFromFeaturePointCache(*point, stored, refreshCache);
				++index;
				continue;
			}
		}
		if (stored.m_featureIdA <= 6)
		{
			manifold.m_faceVertexFeatureCount--;
		}
		m_contactMgr->removeContactPoint(stored.m_contactPointId);
		manifold.removePoint(index);
	}

}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkBool hkBoxBoxCollisionDetection::queryManifoldNormalConsistency(hkBoxBoxManifold& manifold) const
{
	if (manifold.m_numPoints < 2)
	{
		manifold.m_manifoldNormalInitialized = false;
		return true;
	}
	if (!manifold.m_manifoldNormalInitialized)
	{
		manifold.m_manifoldNormalInB._setRotatedInverseDir(m_aTb.getRotation(), manifold.m_manifoldNormalA);
		manifold.m_manifoldNormalInitialized = true;
	}
	hkVector4 normalA;
	normalA._setRotatedDir(m_aTb.getRotation(), manifold.m_manifoldNormalInB);
	return manifold.m_manifoldNormalA.dot3(normalA) < 0.95f;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkBoxBoxCollisionDetection::calcManifoldNormal(hkVector4& normal, const hkFeatureContactPoint& fcp, hkFeaturePointCache& cache, hkBool isNew) const
{
	if (cache.m_featureA <= 2)
	{
		normal.setZero4();
		normal(fcp.m_featureIdA) = -cache.m_normalSign;
	}
	else if (cache.m_featureA <= 6)
	{
		normal.setMul4(-cache.m_normalSign, m_aTb.getRotation().getColumn(fcp.m_featureIdA - 4));
	}
	else
	{
		normal = cache.m_normalA;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009386C0 XB1.2.1 0x828620D8 PC1.2 0x007909E0 PC1.1 0x0082B5F0 PC1.0 0x0082B570 XB1.0 ?.
void hkBoxBoxCollisionDetection::calcManifold(hkBoxBoxManifold& manifold)
{
	initWorkVariables();
	hkProcessCdPoint* const firstPoint = m_result->m_firstFreeContactPoint;

	refreshManifold(manifold);

	const hkBool normalDiverged = queryManifoldNormalConsistency(manifold);
	if (!normalDiverged && manifold.m_isComplete)
	{
		return;
	}

	/* separation limit: the tolerance, or a little below the worst existing point */
	if (manifold.m_numPoints != 0)
	{
		hkReal minDistance = firstPoint[0].m_contact.getSeparatingNormal()(3);
		for (int k = manifold.m_numPoints - 1; k > 0; --k)
		{
			const hkReal d = firstPoint[k].m_contact.getSeparatingNormal()(3);
			if (!(minDistance < d))
			{
				minDistance = d;
			}
		}
		hkVector4 limitValue;
		limitValue.setAll(minDistance - m_tolerance4(0) * 0.05f);
		if (checkIntersection(limitValue))
		{
			return;
		}
	}
	else
	{
		if (checkIntersection(m_tolerance4))
		{
			return;
		}
	}

	{  // Fcp/cache scoped: lets the fcp colour pack with the refresh index.
	hkFeatureContactPoint fcp;
	fcp.m_contactPointId = 0;
	hkFeaturePointCache cache;
	const int found = findClosestPoint(manifold, fcp, cache);

	if (normalDiverged && found != 0)
	{
		calcManifoldNormal(manifold.m_manifoldNormalA, fcp, cache, found == 2);
		if (manifold.m_manifoldNormalInitialized)
		{
			checkManifoldNormalConsistency(manifold);
		}
	}
	if (found != 2)
	{
		return;
	}

	/* add the closest pair as a new point */
	if (fcp.m_featureIdA <= 6)
	{
		hkVector4 pos;
		if (fcp.m_featureIdA <= 2)
		{
			pos._setTransformedPos(*m_wTb, cache.m_vertexB);
		}
		else
		{
			pos._setTransformedPos(*m_wTa, cache.m_vertexA);
		}
		for (int k = 0; k < manifold.m_numPoints; ++k)
		{
			if (manifold.m_contactPoints[k].m_featureIdA <= 6)
			{
				hkVector4 diff;
				diff.setSub4(pos, m_result->m_contactPoints[k].m_contact.getPosition());
				if (diff.lengthSquared3() <= m_tolerance * m_tolerance + 1.1920929e-7f)
				{
					return;
				}
			}
		}
	}
	if (manifold.m_numPoints >= 8)
	{
		return;
	}
	const int newIndex = manifold.addPoint(*m_bodyA, *m_bodyB, fcp);
	if (newIndex >= 0)
	{
		hkProcessCdPoint* point = m_result->reserveContactPoints(1);
		contactPointFromFeaturePointCache(*point, fcp, cache);
		if (manifold.m_numPoints > 1)
		{
			if (m_result->m_firstFreeContactPoint[-1].m_contact.getSeparatingNormal().dot3(point->m_contact.getSeparatingNormal()) <= 0.0f)
			{
				manifold.removePoint(newIndex);
				return;
			}
		}
		const hkContactPointId id = m_contactMgr->addContactPoint(*m_bodyA, *m_bodyB, *m_env, point->m_contact);
		manifold.m_contactPoints[newIndex].m_contactPointId = id;
		if (id == HK_INVALID_CONTACT_POINT)
		{
			manifold.removePoint(newIndex);
		}
		else
		{
			m_result->commitContactPoints(1);
			fcp.m_contactPointId = manifold.m_contactPoints[newIndex].m_contactPointId;
			point->m_contactPointId = manifold.m_contactPoints[newIndex].m_contactPointId;
			if (fcp.m_featureIdA <= 6)
			{
				manifold.m_faceVertexFeatureCount++;
			}
		}
	}
	findAdditionalManifoldPoints(manifold, fcp);
	}
}

/* the sign bits of x, y and z (the same constant as setNeg4's mask) */


// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00937DB0 XB1.2.1 ? PC1.2 0x007900D0 PC1.1 0x0082ACE0 PC1.0 0x0082AC60 XB1.0 ?.
void hkBoxBoxCollisionDetection::faceAVertexBValidationDataFromFeatureIndex(hkFeaturePointCache& cache, int face) const
{
	cache.m_featureA = face;
	hkVector4 axis;
	axis.set(m_aTb.getRotation().getColumn(0)(face), m_aTb.getRotation().getColumn(1)(face), m_aTb.getRotation().getColumn(2)(face), 0.0f);
	if (m_dinA(face) < 0.0f)
	{
		cache.m_normalSign = -1.0f;
		cache.m_vertexB = m_radiusB;
	}
	else
	{
		cache.m_normalSign = 1.0f;
		cache.m_vertexB.setNeg4(m_radiusB);
	}
	const hkQuadReal mask = _mm_cmpgt_ps(m_dinB.getQuad(), hkSimdReal(0.0f).broadcast());
	const hkSimdReal epsilon(1e-5f);
	const hkSimdReal sign(cache.m_normalSign);
	hkVector4 eps;
	eps.getQuad() = _mm_or_ps(_mm_and_ps(mask, epsilon.broadcast()), _mm_andnot_ps(mask, _mm_set_ps1(-1e-5f)));
	axis.addMul4(sign, eps);
	hkVector4Util::mulSigns4(cache.m_vertexB, axis);
	cache.m_vertexA._setTransformedPos(m_aTb, cache.m_vertexB);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00937EF0 XB1.2.1 ? PC1.2 0x00790210 PC1.1 0x0082AE20 PC1.0 0x0082ADA0 XB1.0 ?.
void hkBoxBoxCollisionDetection::faceBVertexAValidationDataFromFeatureIndex(hkFeaturePointCache& cache, int face) const
{
	cache.m_featureA = face + 4;
	hkVector4 axis;
	memcpy(&axis, &m_aTb.getRotation().getColumn(face), sizeof(axis));
	if (m_dinB(face) < 0.0f)
	{
		cache.m_normalSign = -1.0f;
		cache.m_vertexA.setNeg4(m_radiusA);
	}
	else
	{
		cache.m_normalSign = 1.0f;
		cache.m_vertexA = m_radiusA;
	}
	const hkQuadReal mask = _mm_cmpgt_ps(m_dinA.getQuad(), hkSimdReal(0.0f).broadcast());
	const hkSimdReal epsilon(-1e-5f);
	const hkSimdReal sign(-cache.m_normalSign);
	hkVector4 eps;
	eps.getQuad() = _mm_or_ps(_mm_and_ps(mask, epsilon.broadcast()), _mm_andnot_ps(mask, _mm_set_ps1(1e-5f)));
	axis.addMul4(sign, eps);
	hkVector4Util::mulSigns4(cache.m_vertexA, axis);
	cache.m_vertexB._setTransformedInversePos(m_aTb, cache.m_vertexA);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00938060 XB1.2.1 ? PC1.2 0x00790380 PC1.1 0x0082AF90 PC1.0 0x0082AF10 XB1.0 ?.
void hkBoxBoxCollisionDetection::edgeEdgeValidationDataFromFeatureIndex(hkFeaturePointCache& cache) const
{
	const int featureB = cache.m_featureB;
	hkVector4 edgeA;
	edgeA.setZero4();
	hkVector4 edgeB;
	edgeA(cache.m_featureA) = 1.0f;
	memcpy(&edgeB, &m_aTb.getRotation().getColumn(featureB), sizeof(edgeB));
	hkVector4 normal;
	normal.setCross(edgeA, edgeB);
	const hkReal d = normal.dot3(m_dinA);
	if (d < 0.0f)
	{
		normal.setNeg4(normal);
	}
	hkVector4 normalB;
	normalB._setRotatedInverseDir(m_aTb.getRotation(), normal);
	cache.m_vertexA = normal;
	cache.m_vertexB = normalB;
}
