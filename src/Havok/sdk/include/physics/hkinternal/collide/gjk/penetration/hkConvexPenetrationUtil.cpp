// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkConvexPenetrationUtil.obj).
// The vector arithmetic keeps the 3.1 operation order through file-local helpers. Name src: TDU PDB.

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/shape/convex/hkConvexShape.h>
#include <hkinternal/collide/gjk/penetration/hkConvexPenetrationUtil.h>
#include <hkinternal/collide/gjk/penetration/hkWingedEdge.h>
#include <hkinternal/collide/util/hkCollideTriangleUtil.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/linear/hkVector4Util.h>
#include <math.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x009517D0 XB1.2.1 ? PC1.2 0x007A9B30 PC1.1 0x008447C0 PC1.0 0x008446C0 XB1.0 ?.
hkWingedEdge::Triangle* hkWingedEdge::findTriangleOnNearestPlane()
{
	Triangle* triangle = &m_triangles[0];
	float bestDistance = triangle->m_distanceToOrigin;
	Triangle* best = triangle;
	int remaining = m_numTriangles - 2;
	for (; remaining >= 0; --remaining)
	{
		++triangle;
		float distance = triangle->m_distanceToOrigin;
		if (distance < bestDistance)
		{
			best = triangle;
			bestDistance = distance;
		}
	}
	return best;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009518B0 XB1.2.1 0x8287F0C0 PC1.2 0x007A9C10 PC1.1 0x008448A0 PC1.0 0x008447A0 XB1.0 ?.
hkResult hkConvexPenetrationUtil::tryToExpandPolytope(hkWingedEdge& we, hkWingedEdge::Triangle* nearestTriangle, hkWingedEdge::Vertex* newVertex, hkGskStatus& failureReason)
{
	hkRotation relativeColumns;
	relativeColumns.getColumn(0).setSub4(newVertex->m_position, nearestTriangle->m_edge[0].m_vertex->m_position);
	relativeColumns.getColumn(1).setSub4(newVertex->m_position, nearestTriangle->m_edge[1].m_vertex->m_position);
	relativeColumns.getColumn(2).setSub4(newVertex->m_position, nearestTriangle->m_edge[2].m_vertex->m_position);
	hkVector4 projected;
	projected.setRotatedInverseDir(relativeColumns, nearestTriangle->m_normal);
	if ((projected.compareLessThan4(m_epsTol) & HK_VECTOR3_COMPARE_MASK_XYZ) != 0)
	{
		failureReason = HK_GSK_OK;
		return HK_FAILURE;
	}
	int numBoundaryEdges = 0;
	hkWingedEdge::Edge* lastBoundaryEdge;
	if (we.findVisibilityBoundaryEdges(nearestTriangle, newVertex->m_position, numBoundaryEdges, lastBoundaryEdge) != hkWingedEdge::HK_WINGED_EDGE_OK)
	{
		failureReason = HK_GSK_PD_UNSOLVABLE;
		return HK_FAILURE;
	}
	if (we.numFreeTriangles() < numBoundaryEdges)
	{
		failureReason = HK_GSK_PD_OUT_OF_MEMORY;
		return HK_FAILURE;
	}
	if (we.patchInBoundaryToPointOfViewExpansion(numBoundaryEdges, lastBoundaryEdge, newVertex) != hkWingedEdge::HK_WINGED_EDGE_OK)
	{
		failureReason = HK_GSK_PD_UNSOLVABLE;
		return HK_FAILURE;
	}
	return HK_SUCCESS;
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00951BD0 XB1.2.1 0x8287F4C0 PC1.2 0x007A9F30 PC1.1 0x00844BC0 PC1.0 0x00844AC0 XB1.0 ?.
void hkWingedEdge::init(const hkCdVertex* AinA, const hkCdVertex* BinB, const hkVector4* simplex)
{
	m_numVertices = 4;
	for (int i = 0; i < 4; ++i)
	{
		m_vertex[i].m_pointAinA.getQuad() = AinA[i].getQuad();
		m_vertex[i].m_pointBinB.getQuad() = BinB[i].getQuad();
		m_vertex[i].m_position.getQuad() = simplex[i].getQuad();
		m_vertex[i].m_referee = HK_NULL;
	}
	addTetrahedron();
	m_numFreeTriangle = 0;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00951C80 XB1.2.1 ? PC1.2 0x007A9FE0 PC1.1 0x00844C70 PC1.0 0x00844B70 XB1.0 ?.
inline void hkConvexPenetrationUtil::init(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb, hkReal epsTol, hkCdVertex* pointsAinA, hkCdVertex* pointsBinB, hkVector4* simplex, int* simplexSize)
{
	m_aTb = aTb;
	m_shapeA = shapeA;
	m_shapeB = shapeB;
	m_epsTol.getQuad() = _mm_set1_ps(epsTol);
	m_epsTolSqrd = epsTol * epsTol;
	m_pointsAinA = pointsAinA;
	m_pointsBinB = pointsBinB;
	m_backupTries = 0;
	m_simplex = simplex;
	m_simplexSize = simplexSize;
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00951D00 XB1.2.1 0x8287F548 PC1.2 0x007AA060 PC1.1 0x00844CF0 PC1.0 0x00844BF0 XB1.0 ?.
void hkConvexPenetrationUtil::getPointForSimplex(const hkVector4& direction, hkWingedEdge::Vertex& result)
{
	m_shapeA->getSupportingVertex(direction, result.m_pointAinA);
	hkVector4 negDirection;
	negDirection.setNeg4(direction);
	hkVector4 directionInB;
	directionInB._setRotatedInverseDir(m_aTb.getRotation(), negDirection);
	m_shapeB->getSupportingVertex(directionInB, result.m_pointBinB);
	hkVector4 pointBInA;
	pointBInA._setTransformedPos(m_aTb, result.m_pointBinB);
	result.m_position.setSub4(result.m_pointAinA, pointBInA);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00951DF0 XB1.2.1 0x8287F638 PC1.2 0x007AA150 PC1.1 0x00844DE0 PC1.0 0x00844CE0 XB1.0 ?.
void hkConvexPenetrationUtil::findBestProjection(const hkVector4& direction, const hkVector4& from, hkWingedEdge::Vertex& result, hkReal& bestDistanceOut)
{
	hkVector4 oppositeDirection;
	oppositeDirection.setNeg4(direction);
	hkWingedEdge::Vertex pA;
	getPointForSimplex(direction, pA);
	getPointForSimplex(oppositeDirection, result);
	hkVector4 positiveDelta; positiveDelta.setSub4(pA.m_position, from);
	const float positiveDistance = positiveDelta.dot3(direction);
	hkVector4 negativeDelta; negativeDelta.setSub4(result.m_position, from);
	const float negativeDistance = negativeDelta.dot3(oppositeDirection);
	if (positiveDistance >= negativeDistance)
	{
		result.m_position = pA.m_position;
		result.m_pointAinA = pA.m_pointAinA;
		result.m_pointBinB = pA.m_pointBinB;
		result.m_referee = pA.m_referee;
		bestDistanceOut = positiveDistance;
		return;
	}
	bestDistanceOut = negativeDistance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00952190 XB1.2.1 0x8287FA08 PC1.2 0x007AA4F0 PC1.1 0x00845180 PC1.0 0x00845080 XB1.0 ?.
void hkConvexPenetrationUtil::case2To3()
{
	hkVector4 edge;
	edge.setSub4(m_simplex[0], m_simplex[1]);
	hkVector4 perpendicular;
	hkVector4Util::calculatePerpendicularVector(edge, perpendicular);
	hkVector4 secondPerpendicular;
	secondPerpendicular.setCross(edge, perpendicular);
	perpendicular.normalize3();
	secondPerpendicular.normalize3();
	hkWingedEdge::Vertex first;
	hkWingedEdge::Vertex second;
	hkReal firstAdvancement;
	hkReal secondAdvancement;
	findBestProjection(perpendicular, m_simplex[0], first, firstAdvancement);
	findBestProjection(secondPerpendicular, m_simplex[0], second, secondAdvancement);
	if (firstAdvancement > secondAdvancement)
	{
		m_simplex[*m_simplexSize].getQuad() = first.m_position.getQuad();
		m_pointsAinA[*m_simplexSize].getQuad() = first.m_pointAinA.getQuad();
		m_pointsBinB[*m_simplexSize].getQuad() = first.m_pointBinB.getQuad();
	}
	else
	{
		m_simplex[*m_simplexSize].getQuad() = second.m_position.getQuad();
		m_pointsAinA[*m_simplexSize].getQuad() = second.m_pointAinA.getQuad();
		m_pointsBinB[*m_simplexSize].getQuad() = second.m_pointBinB.getQuad();
	}
	int* const count = m_simplexSize;
	*count = *count + 1;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x009523F0 XB1.2.1 0x8287FC48 PC1.2 0x007AA750 PC1.1 0x008453E0 PC1.0 0x008452E0 XB1.0 ?.
hkResult hkConvexPenetrationUtil::case3To4(const hkVector4& normal)
{
	hkWingedEdge::Vertex support;
	hkReal distance;
	findBestProjection(normal, m_simplex[0], support, distance);
	if (distance < *reinterpret_cast<const hkReal*>(&m_epsTol))
	{
		return HK_FAILURE;
	}
	m_simplex[*m_simplexSize].getQuad() = support.m_position.getQuad();
	m_pointsAinA[*m_simplexSize].getQuad() = support.m_pointAinA.getQuad();
	m_pointsBinB[*m_simplexSize].getQuad() = support.m_pointBinB.getQuad();
	++*m_simplexSize;
	return HK_SUCCESS;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00952480 XB1.2.1 0x8287FD00 PC1.2 0x007AA7E0 PC1.1 0x00845470 PC1.0 0x00845370 XB1.0 ?.
hkResult hkConvexPenetrationUtil::builtTetrahedron(hkGskOut& output, hkGskStatus& gjkStatus)
{
	int lastCase = -1;
	hkVector4 normal;
	switch (*m_simplexSize)
	{
	case 0: goto size0;
	case 1: goto size1;
	case 2: goto size2;
	case 3: goto size3;
	case 4: goto size4;
	default: goto unsolvable;
	}

size4:
	{
		hkVector4 e01, e12;
		e01.setSub4(m_simplex[0], m_simplex[1]);
		e12.setSub4(m_simplex[1], m_simplex[2]);
		normal.setCross(e01, e12);
		const float normalLengthSquared = normal.dot3(normal);
		hkVector4 e03; e03.setSub4(m_simplex[3], m_simplex[0]);
		const float volume = e03.dot3(normal);
		if (volume * volume <= normalLengthSquared * m_epsTolSqrd)
		{
			if (3 <= lastCase)
			{
				gjkStatus = HK_GSK_PD_UNSOLVABLE;
				return HK_FAILURE;
			}
			--*m_simplexSize;
			goto size3;
		}
	}
	gjkStatus = HK_GSK_OK;
	return HK_SUCCESS;

size3:
	{
		hkVector4 e01, e12;
		e01.setSub4(m_simplex[0], m_simplex[1]);
		e12.setSub4(m_simplex[1], m_simplex[2]);
		normal.setCross(e01, e12);
		if (normal.dot3(normal) == 0.0f)
		{
			if (2 <= lastCase)
			{
				goto collinear;
			}
			--*m_simplexSize;
			goto size2;
		}
		lastCase = 3;
		normal.normalize3();
		if (case3To4(normal) == HK_FAILURE)
		{
			output.m_distance = 0.0f;
			output.m_normalInA = normal;
			hkReal lambda[3];
			hkCollideTriangleUtil::calcBarycentricCoordinates(hkVector4Zero, m_simplex[0], m_simplex[1], m_simplex[2], lambda);
			hkVector4 a;
			a.setMul4(lambda[0], m_pointsAinA[0]);
			a.addMul4(lambda[1], m_pointsAinA[1]);
			a.addMul4(lambda[2], m_pointsAinA[2]);
			output.m_pointAinA = a;
			output.m_featureWeight = 0.5f;
			gjkStatus = HK_GSK_OK;
			return HK_FAILURE;
		}
		goto size4;
	}

size2:
	{
		hkVector4 edge;
		edge.setSub4(m_simplex[0], m_simplex[1]);
		if (!(edge.dot3(edge) <= m_epsTolSqrd))
		{
			lastCase = 2;
			case2To3();
			goto size3;
		}
	}
	if (1 <= lastCase)
	{
		gjkStatus = HK_GSK_PD_UNSOLVABLE;
		return HK_FAILURE;
	}
	--*m_simplexSize;

size1:
	if (!(m_simplex[0].dot3(m_simplex[0]) <= m_epsTolSqrd))
	{
		lastCase = 1;
		case1To2();
		goto size2;
	}
	if (0 <= lastCase)
		goto unsolvable;
	--*m_simplexSize;

size0:
	if (case0To1(output))
	{
		gjkStatus = HK_GSK_OK;
		return HK_FAILURE;
	}
	lastCase = 0;
	goto size1;

collinear:
	{
		output.m_distance = 0.0f;
		hkVector4 edge;
		edge.setSub4(m_simplex[0], m_simplex[1]);
		hkVector4Util::calculatePerpendicularVector(edge, output.m_normalInA);
		output.m_normalInA.normalize3();
		hkVector4 absolute;
		absolute.setAbs4(m_simplex[0]);
		const hkSimdReal sum = absolute.horizontalAdd3();
		const hkReal f = sum;
		const float weight = f / (sum + f + 1.1920929e-7f);
		output.m_pointAinA.setInterpolate4(m_pointsAinA[0], m_pointsAinA[1], weight);
		output.m_featureWeight = 0.5f;
		gjkStatus = HK_GSK_OK;
		return HK_FAILURE;
	}

unsolvable:
	gjkStatus = HK_GSK_PD_UNSOLVABLE;
	return HK_FAILURE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00951EE0 XB1.2.1 0x8287F720 PC1.2 0x007AA240 PC1.1 0x00844ED0 PC1.0 0x00844DD0 XB1.0 ?.
hkBool hkConvexPenetrationUtil::case0To1(hkGskOut& output)
{
	const float initialLengthSquared = m_aTb.getTranslation().lengthSquared3();
	hkVector4 direction;
	direction.setNeg4(m_aTb.getTranslation());
	if (initialLengthSquared <= m_epsTolSqrd)
	{
		direction = hkTransform::getIdentity().getColumn(1);
	}
	hkWingedEdge::Vertex support;
	getPointForSimplex(direction, support);
	m_simplex[*m_simplexSize].getQuad() = support.m_position.getQuad();
	m_pointsAinA[*m_simplexSize].getQuad() = support.m_pointAinA.getQuad();
	m_pointsBinB[*m_simplexSize].getQuad() = support.m_pointBinB.getQuad();
	++*m_simplexSize;
	hkVector4* const simplex = m_simplex;
	if (m_simplex[0].lengthSquared3() <= m_epsTolSqrd)
	{
		output.m_distance = simplex[0].length3();
		output.m_normalInA.getQuad() = direction.getQuad();
		output.m_pointAinA.getQuad() = support.m_pointAinA.getQuad();
		output.m_featureWeight = 0.5f;
		return hkBool(true);
	}
	return hkBool(false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00952050 XB1.2.1 0x8287F8C0 PC1.2 0x007AA3B0 PC1.1 0x00845040 PC1.0 0x00844F40 XB1.0 ?.
void hkConvexPenetrationUtil::case1To2()
{
	hkVector4* const simplex = m_simplex;
	hkWingedEdge::Vertex positive;
	getPointForSimplex(simplex[0], positive);
	hkVector4 positiveDelta; positiveDelta.setSub4(positive.m_position, m_simplex[0]);
	const float positiveDistance = positiveDelta.lengthSquared3();
	hkVector4 negativeDirection;
	negativeDirection.setNeg4(simplex[0]);
	hkWingedEdge::Vertex negative;
	getPointForSimplex(negativeDirection, negative);
	hkVector4 negativeDelta; negativeDelta.setSub4(negative.m_position, m_simplex[0]);
	const float negativeDistance = negativeDelta.lengthSquared3();
	if (positiveDistance >= negativeDistance)
	{
		m_simplex[*m_simplexSize].getQuad() = positive.m_position.getQuad();
		m_pointsAinA[*m_simplexSize].getQuad() = positive.m_pointAinA.getQuad();
		m_pointsBinB[*m_simplexSize].getQuad() = positive.m_pointBinB.getQuad();
		++*m_simplexSize;
	}
	else
	{
		m_simplex[*m_simplexSize].getQuad() = negative.m_position.getQuad();
		m_pointsAinA[*m_simplexSize].getQuad() = negative.m_pointAinA.getQuad();
		m_pointsBinB[*m_simplexSize].getQuad() = negative.m_pointBinB.getQuad();
		++*m_simplexSize;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009519C0 XB1.2.1 0x8287F250 PC1.2 0x007A9D20 PC1.1 0x008449B0 PC1.0 0x008448B0 XB1.0 ?.
void hkConvexPenetrationUtil::convertResultToFeature(hkWingedEdge& we, hkWingedEdge::Triangle* triangle, hkGskOut& output)
{
	hkReal barycentric[3];
	for (int tries = 0; tries < 10; ++tries)
	{
		m_simplex[0].getQuad() = triangle->m_edge[0].m_vertex->m_position.getQuad();
		m_simplex[1].getQuad() = triangle->m_edge[1].m_vertex->m_position.getQuad();
		m_simplex[2].getQuad() = triangle->m_edge[2].m_vertex->m_position.getQuad();
		hkCollideTriangleUtil::calcBarycentricCoordinates(hkVector4Zero, m_simplex[0], m_simplex[1], m_simplex[2], barycentric);
		if (!(barycentric[0] < 0.0f)&& !(barycentric[1] < 0.0f)&& !(barycentric[2] < 0.0f))
		{
			break;
		}
		triangle = we.findTriangleNearestOrigin(triangle);
	}
	for (int i = 0; i < 3; i++)
	{
		const hkWingedEdge::Vertex* v = triangle->m_edge[i].m_vertex;
		m_pointsAinA[i].getQuad() = v->m_pointAinA.getQuad();
		m_pointsBinB[i].getQuad() = v->m_pointBinB.getQuad();
	}
	*m_simplexSize = 3;
	const hkVector4* pointsA = m_pointsAinA;
	hkGskOut* out = &output;
	hkVector4 point;
	point.setMul4(hkSimdReal(barycentric[0]), pointsA[0]);
	point.addMul4(hkSimdReal(barycentric[1]), pointsA[1]);
	point.addMul4(hkSimdReal(barycentric[2]), pointsA[2]);
	out->m_pointAinA.getQuad() = point.getQuad();
	out->m_distance = -triangle->m_distanceToOrigin;
	out->m_normalInA.setNeg4(triangle->m_normal);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00952A00 XB1.2.1 0x82880208 PC1.2 0x007AAD60 PC1.1 0x008459F0 PC1.0 0x008458F0 XB1.0 ?.
hkGskStatus hkConvexPenetrationUtil::calculatePenetrationDepth(hkGskOut& output)
{
	hkWingedEdge we;
	hkGskStatus gjkStatus;
	hkWingedEdge::Triangle* nearest;
	for (;;)
	{
		gjkStatus = HK_GSK_OK;
		if (builtTetrahedron(output, gjkStatus) == HK_FAILURE)
		{
			if (gjkStatus != HK_GSK_PD_UNSOLVABLE)
			{
				return gjkStatus;
			}
		}
		else
		{
			we.init(m_pointsAinA, m_pointsBinB, m_simplex);
			nearest = we.findTriangleOnNearestPlane();
			hkWingedEdge::Vertex* newVertex = we.allocateVertex();
			newVertex->m_referee = HK_NULL;
			getPointForSimplex(nearest->m_normal, *newVertex);
			while (tryToExpandPolytope(we, nearest, newVertex, gjkStatus) != HK_FAILURE)
			{
				if (!we.hasFreeVertex())
				{
					gjkStatus = HK_GSK_PD_OUT_OF_MEMORY;
					break;
				}
				nearest = we.findTriangleOnNearestPlane();
				newVertex = we.allocateVertex();
				newVertex->m_referee = HK_NULL;
				getPointForSimplex(nearest->m_normal, *newVertex);
			}
			if (gjkStatus != HK_GSK_PD_UNSOLVABLE)
			{
				convertResultToFeature(we, nearest, output);
				break;
			}
		}
		if (++m_backupTries == 1)
		{
			*m_simplexSize = m_backupTries;
		}
		else
		{
			if (m_backupTries >= 20)
			{
				gjkStatus = HK_GSK_PD_UNSOLVABLE;
				break;
			}
			*m_simplexSize = 0;
			hkVector4 random;
			randomVector(m_backupTries, -1e-4f, 1e-4f, random);
			random.add4(m_aTb.getTranslation());
			m_aTb.getTranslation().getQuad() = random.getQuad();
		}
	}
	return gjkStatus;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00951B40 XB1.2.1 ? PC1.2 0x007A9EA0 PC1.1 0x00844B30 PC1.0 0x00844A30 XB1.0 ?.
void HK_CALL hkConvexPenetrationUtil::randomVector(int seed, hkReal min, hkReal max, hkVector4& vecOut)
{
	const float range = max - min;
	seed = static_cast<int>(((12345u - 0x3e39b193u * (static_cast<unsigned int>(seed))) & 0x7fffffffu));
	float value = static_cast<float>(seed) * (1.0f / 2147483648.0f);
	int next = static_cast<int>(((12345u - 0x3e39b193u * (static_cast<unsigned int>(seed))) & 0x7fffffffu));
	value += min;
	value *= range;
	vecOut(0) = value;
	seed = next;
	value = static_cast<float>(seed) * (1.0f / 2147483648.0f);
	next = static_cast<int>(((12345u - 0x3e39b193u * (static_cast<unsigned int>(seed))) & 0x7fffffffu));
	value += min;
	value *= range;
	vecOut(1) = value;
	seed = next;
	value = static_cast<float>(seed) * (1.0f / 2147483648.0f);
	value += min;
	value *= range;
	vecOut(2) = value;
}

void hkCvxCvxDistByHeuristicSampling(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& btoa, hkCdVertex* pointsAinA, hkCdVertex* pointsBinB, hkGskOut& output);
// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00952B90 XB1.2.1 0x828803D8 PC1.2 0x007AAEF0 PC1.1 0x00845B80 PC1.0 0x00845A80 XB1.0 ?.
hkGskStatus HK_CALL hkCalculatePenetrationDepth(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& btoa, hkReal epsTol, hkCdVertex* pointsAinA, hkCdVertex* pointsBinB, hkVector4* simplex, int* simplexSize, hkGskOut& output)
{
	HK_TIMER_BEGIN("Penetration", HK_NULL);
	hkConvexPenetrationUtil util;
	util.init(shapeA, shapeB, btoa, epsTol, pointsAinA, pointsBinB, simplex, simplexSize);
	hkGskStatus result = util.calculatePenetrationDepth(output);
	if (result == HK_GSK_PD_UNSOLVABLE)
	{
		hkCvxCvxDistByHeuristicSampling(shapeA, shapeB, btoa, pointsAinA, pointsBinB, output);
		*simplexSize = 1;
		result = HK_GSK_PD_HEURISTIC_SAMPLING;
	}
	HK_TIMER_END();
	return result;
}
// Per shape-B stack record of hkCalcMultiPenetrationDepth.
// Type location src: inferred.
struct hkCalcMultiPenetrationDepthWork
{
	hkConvexPenetrationUtil m_util;            // +0x000. Name src: FNV PDB
	hkCdVertex m_pointsAinA[4];                // +0x070. Name src: FNV PDB
	hkCdVertex m_pointsBinB[4];                // +0x0B0. Name src: FNV PDB
	hkVector4 m_simplex[4];                    // +0x0F0. Name src: FNV PDB
	int m_simplexSize;                         // +0x130. Name src: inferred
	const hkConvexShape* m_shapeB;             // +0x134. Name src: FNV PDB
	hkContactPoint* m_pointOut;                // +0x138. Name src: FNV PDB
	hkWingedEdge m_wingedEdge;                 // +0x140. Name src: FNV PDB
	hkWingedEdge::Triangle* m_nearestTriangle; // +0x2FF0. Name src: FNV PDB
};
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00952C90 XB1.2.1 0x82880588 PC1.2 0x007AAFF0 PC1.1 0x00845C80 PC1.0 0x00845B80 XB1.0 ?.
// hkContactPoint**); locals direction, gjkStatii, gjkOut, gjkStatus, output). Builds one penetration polytope per shape B, then expands the two
// closest ones until neither grows and writes the resulting contact points.
hkResult HK_CALL hkCalcMultiPenetrationDepth(const hkTransform& transformA, const hkConvexShape* shapeA, const hkConvexShape** shapeBs, int numShapeBs, const hkTransform& aTb, hkContactPoint** pointsOut)
{
	hkCalcMultiPenetrationDepthWork* entries = static_cast<hkCalcMultiPenetrationDepthWork*>(hkThreadMemory::getInstance().allocateStack(numShapeBs * sizeof(hkCalcMultiPenetrationDepthWork)));
	hkVector4 direction;
	hkGskOut gjkOut;
	{
		int workId = 0;
		for (int i = 0; i < numShapeBs; i++)
		{
			hkCalcMultiPenetrationDepthWork* entry = &entries[workId];
			hkGskStatus gjkStatus;
			entry->m_shapeB = shapeBs[i];
			entry->m_pointOut = pointsOut[i];
			entry->m_simplexSize = 0;
			entry->m_util.init(shapeA, shapeBs[i], aTb, 0.0001f, entry->m_pointsAinA, entry->m_pointsBinB, entry->m_simplex, &entry->m_simplexSize);
			if (entry->m_util.builtTetrahedron(gjkOut, gjkStatus) == HK_FAILURE)
			{
				numShapeBs--;
			}
			else
			{
				workId++;
				entry->m_wingedEdge.init(entry->m_pointsAinA, entry->m_pointsBinB, entry->m_simplex);
			}
		}
	}
	if (numShapeBs > 2)
	{
		numShapeBs = 2;
	}
	else if (numShapeBs < 2)
	{
		hkThreadMemory::getInstance().deallocateStack(entries);
		return HK_FAILURE;
	}
	{
		bool expanded;
		do
		{
			hkWingedEdge::find2ClosestMultiTriangles(entries[0].m_wingedEdge, entries[1].m_wingedEdge, direction, entries[0].m_nearestTriangle, entries[1].m_nearestTriangle);
			expanded = false;
			for (int i = 0; i < numShapeBs; i++)
			{
				hkCalcMultiPenetrationDepthWork& entry = entries[i];
				if (entry.m_wingedEdge.hasFreeVertex())
				{
					hkWingedEdge::Vertex* newVertex = entry.m_wingedEdge.allocateVertex();
					newVertex->m_referee = HK_NULL;
					entry.m_util.getPointForSimplex(entry.m_nearestTriangle->m_normal, *newVertex);
					hkGskStatus failureReason;
					if (entry.m_util.tryToExpandPolytope(entry.m_wingedEdge, entry.m_nearestTriangle, newVertex, failureReason) == HK_FAILURE)
					{
						if (failureReason == HK_GSK_PD_UNSOLVABLE)
						{
							hkThreadMemory::getInstance().deallocateStack(entries);
							return HK_FAILURE;
						}
					}
					else
					{
						expanded = true;
					}
				}
			}
		}
		while (expanded);
	}
	hkVector4 negDirection;
	negDirection.setNeg4(direction);
	hkReal negW = -direction(3);
	hkReal radiusA = shapeA->getRadius();
	for (int i = 0; i < numShapeBs; i++)
	{
		hkCalcMultiPenetrationDepthWork& entry = entries[i];
		entry.m_util.convertResultToFeature(entry.m_wingedEdge, entry.m_nearestTriangle, gjkOut);
		entry.m_pointOut->getSeparatingNormal()._setRotatedDir(transformA.getRotation(), negDirection);
		hkReal w = negW - radiusA - entry.m_shapeB->getRadius(); // Name src: FNV PDB
		entry.m_pointOut->getPosition()._setTransformedPos(transformA, gjkOut.m_pointAinA);
		entry.m_pointOut->getSeparatingNormal()(3) = w;
	}
	hkThreadMemory::getInstance().deallocateStack(entries);
	return HK_SUCCESS;
}
