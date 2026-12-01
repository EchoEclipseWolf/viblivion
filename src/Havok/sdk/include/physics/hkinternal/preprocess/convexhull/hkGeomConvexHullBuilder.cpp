// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkGeomConvexHullBuilder.obj).

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/htl/hkAlgorithm.h>
#include <hkbase/hkBase.h>
#include <hkbase/memory/hkLocalArray.h>
#include <hkinternal/preprocess/convexhull/hkGeomConvexHullBuilder.h>
#include <hkinternal/preprocess/convexhull/hkGeomConvexHullTester.h>
#include <hkinternal/preprocess/convexhull/hkGeometryUtility.h>
#include <hkmath/basetypes/hkGeometry.h>
#include <hkmath/hkMath.h>


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092C9B0 XB1.2.1 ? PC1.2 0x00784CD0 PC1.1 0x0081F8E0 PC1.0 0x0081F860 XB1.0 ?.
hkBool HK_CALL hkGeomConvexHullBuilder::vectorLessAndMergeCoordinates(hkVector4& a, hkVector4& b)
{
    if (a(0) < b(0)) return true;
    if (a(0) == b(0) && a(1) < b(1)) return true;
    if (a(0) == b(0) && a(1) == b(1) && a(2) < b(2)) return true;
    else return false;
}

// The two weight orders the builder sorts its records by.

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0092CA50 XB1.2.1 ? PC1.2 0x00784D70 PC1.1 0x0081F980 PC1.0 0x0081F900 XB1.0 ?.
hkBool HK_CALL weightedNeighbourLess(const hkGeomConvexHullBuilder::WeightedNeighbour& a, const hkGeomConvexHullBuilder::WeightedNeighbour& b)
{
    return a.m_weight < b.m_weight;
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0092CA80 XB1.2.1 ? PC1.2 0x00784DA0 PC1.1 0x0081F9B0 PC1.0 0x0081F930 XB1.0 ?.
hkBool HK_CALL weightedLineLess(const hkGeomConvexHullBuilder::WeightedLine& a, const hkGeomConvexHullBuilder::WeightedLine& b)
{
    return a.m_weight < b.m_weight;
}

namespace hkAlgorithm
{

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0092CAB0 XB1.2.1 ? PC1.2 0x00784DD0 PC1.1 0x0081F9E0 PC1.0 0x0081F960 XB1.0 ?.
    template void HK_CALL quickSortRecursive<hkGeomConvexHullBuilder::WeightedLine, hkBool (HK_CALL*)(const hkGeomConvexHullBuilder::WeightedLine&, const hkGeomConvexHullBuilder::WeightedLine&)>(hkGeomConvexHullBuilder::WeightedLine*, int, int, hkBool (HK_CALL*)(const hkGeomConvexHullBuilder::WeightedLine&, const hkGeomConvexHullBuilder::WeightedLine&));

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0092CC50 XB1.2.1 ? PC1.2 0x00784F70 PC1.1 0x0081FB80 PC1.0 0x0081FB00 XB1.0 ?.
    template void HK_CALL quickSortRecursive<hkGeomConvexHullBuilder::WeightedNeighbour, hkBool (HK_CALL*)(const hkGeomConvexHullBuilder::WeightedNeighbour&, const hkGeomConvexHullBuilder::WeightedNeighbour&)>(hkGeomConvexHullBuilder::WeightedNeighbour*, int, int, hkBool (HK_CALL*)(const hkGeomConvexHullBuilder::WeightedNeighbour&, const hkGeomConvexHullBuilder::WeightedNeighbour&));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092EB50 XB1.2.1 0x82852098 PC1.2 0x00786E70 PC1.1 0x00821A80 PC1.0 0x00821A00 XB1.0 ?.
void HK_CALL hkGeomConvexHullBuilder::removeFlaggedVertices(hkArray<hkVector4>& vertices)
{
    const int size = vertices.m_size;
    const hkVector4* source = vertices.m_data;
    hkVector4* destination = vertices.m_data;
    for (int remaining = size - 1; remaining >= 0; --remaining)
    {
        if ((*source)(3) == 0.0f)
        {
            *destination++ = *source;
        }
        ++source;
    }
    vertices.setSize(static_cast<int>(destination - vertices.m_data));
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x0092CD60 XB1.2.1 ? PC1.2 0x00785080 PC1.1 0x0081FC90 PC1.0 0x0081FC10 XB1.0 ?.
void HK_CALL hkGeomConvexHullBuilder::getAabb(const hkArray<hkVector4>& vertices, hkAabb& aabbOut)
{
    if (vertices.m_size > 0)
    {
        aabbOut.m_min = vertices.m_data[0];
        aabbOut.m_max = vertices.m_data[0];
        for (int i = 0; i < vertices.m_size; ++i)
        {
            aabbOut.m_min(0) = hkMath::min2(aabbOut.m_min(0), vertices.m_data[i](0));
            aabbOut.m_max(0) = hkMath::max2(aabbOut.m_max(0), vertices.m_data[i](0));
            aabbOut.m_min(1) = hkMath::min2(aabbOut.m_min(1), vertices.m_data[i](1));
            aabbOut.m_max(1) = hkMath::max2(aabbOut.m_max(1), vertices.m_data[i](1));
            aabbOut.m_min(2) = hkMath::min2(aabbOut.m_min(2), vertices.m_data[i](2));
            aabbOut.m_max(2) = hkMath::max2(aabbOut.m_max(2), vertices.m_data[i](2));
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092F1D0 XB1.2.1 0x82852758 PC1.2 0x007874F0 PC1.1 0x00822100 PC1.0 0x00822080 XB1.0 ?.
template hkArray<hkGeomEdge>& hkArray<hkGeomEdge>::operator=(const hkArray<hkGeomEdge>&);

// Name src: TH1 PDB.
// FUNCTION PC1.2.1 0x0092CA20 XB1.2.1 ? PC1.2 0x00784D40 PC1.1 0x0081F950 PC1.0 0x0081F8D0 XB1.0 ?.
static void vector4Sub(const hkVector4& v1In, const hkVector4& v2In, hkVector4& vOut)
{
	vOut(0) = v1In(0) - v2In(0);
	vOut(1) = v1In(1) - v2In(1);
	vOut(2) = v1In(2) - v2In(2);
	vOut(3) = v1In(3) - v2In(3);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092D6D0 XB1.2.1 0x82850F68 PC1.2 0x007859F0 PC1.1 0x00820600 PC1.0 0x00820580 XB1.0 ?.
void HK_CALL hkGeomConvexHullBuilder::getCommonTangent(
    hkGeomHull& firstSet,
    hkGeomHull& secondSet,
    WeightedLine& pairOut,
    hkVector4& directionInOut)
{
    hkVector4* vertices = firstSet.m_vertexBase;
    pairOut.m_leftEdge = firstSet.m_edges.m_data;
    pairOut.m_rightEdge = secondSet.m_edges.m_data;
    pairOut.m_source = HK_NULL;
    pairOut.m_lastVertex = -1;
    pairOut.m_weight = 0.0f;

    const hkVector4* firstPoint =
        &vertices[pairOut.m_leftEdge->m_vertex];
    const hkVector4* secondPoint =
        &vertices[pairOut.m_rightEdge->m_vertex];
    getPlaneEquationZaxis(*firstPoint, *secondPoint, directionInOut);

    int iterationLimit = firstSet.m_edges.m_size;
    iterationLimit += secondSet.m_edges.m_size;
    iterationLimit *= 2;
    for (int iteration = 0; iteration < iterationLimit; ++iteration)
    {
        hkBool changed = false;

        for (int edgeIndex = firstSet.m_edges.m_size - 1;
             edgeIndex >= 0; --edgeIndex)
        {
            hkGeomEdge* edge = &firstSet.m_edges.m_data[edgeIndex];
            const hkVector4* candidate =
                &vertices[edge->m_vertex];
            hkVector4 displacement;
            displacement(0) = (*candidate)(0) - (*firstPoint)(0);
            displacement(1) = (*candidate)(1) - (*firstPoint)(1);
            displacement(2) = (*candidate)(2) - (*firstPoint)(2);
            displacement(3) = (*candidate)(3) - (*firstPoint)(3);
            if (directionInOut.dot3(displacement) >
                1e-7f)
            {
                pairOut.m_leftEdge = edge;
                firstPoint = candidate;
                getPlaneEquationZaxis(*firstPoint, *secondPoint,
                                      directionInOut);
                changed = true;
            }
        }

        for (int edgeIndex = secondSet.m_edges.m_size - 1;
             edgeIndex >= 0; --edgeIndex)
        {
            hkGeomEdge* edge = &secondSet.m_edges.m_data[edgeIndex];
            const hkVector4* candidate =
                &vertices[edge->m_vertex];
            hkVector4 displacement;
            displacement(0) = (*candidate)(0) - (*secondPoint)(0);
            displacement(1) = (*candidate)(1) - (*secondPoint)(1);
            displacement(2) = (*candidate)(2) - (*secondPoint)(2);
            displacement(3) = (*candidate)(3) - (*secondPoint)(3);
            if (directionInOut.dot3(displacement) >
                1e-7f)
            {
                pairOut.m_rightEdge = edge;
                secondPoint = candidate;
                getPlaneEquationZaxis(*firstPoint, *secondPoint,
                                      directionInOut);
                changed = true;
            }
        }

        if (!changed)
            break;

        getPlaneEquationZaxis(*firstPoint, *secondPoint, directionInOut);
    }
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x0092DC50 XB1.2.1 ? PC1.2 0x00785F70 PC1.1 0x00820B80 PC1.0 0x00820B00 XB1.0 ?.
void hkGeomConvexHullBuilder::PlaneAndPoints::sort()
{
    if (m_v0->m_vertex > m_v1->m_vertex)
        hkAlgorithm::swap(m_v0, m_v1);
    if (m_v1->m_vertex > m_v2->m_vertex)
        hkAlgorithm::swap(m_v1, m_v2);
    if (m_v0->m_vertex > m_v1->m_vertex)
        hkAlgorithm::swap(m_v0, m_v1);
}

/* setSize with the grow select spelled n < 2 * cap ? 2 * cap : n (the shared setSize selects the other way round) */
// Name src: OR PDB. Appends.
// FUNCTION PC1.2.1 0x00931140 XB1.2.1 0x82854338 PC1.2 0x00789460 PC1.1 0x00824070 PC1.0 0x00823FF0 XB1.0 ?.
// Appends
// the edges whose info is 1 or 2 to the destination, recording each source edge's new index (0xFFFF when dropped) in remap, then
// rewrites the mirror/next links of the appended edges through remap.
void HK_CALL hkGeomConvexHullBuilder::appendAndReindexEdges(hkGeomHull& src, hkBool unused, hkGeomHull& dst, hkArray<hkUint16>& remap)
{
    remap.setSize(src.m_edges.getSize());
    int firstNew = dst.m_edges.getSize();
    for (int i = 0; i < src.m_edges.getSize(); i++)
    {
        const hkGeomEdge& edge = src.m_edges[i];
        if (edge.m_info == 1 || edge.m_info == 2)
        {
            remap[i] = static_cast<hkUint16>(dst.m_edges.getSize());
            dst.m_edges.pushBack(edge);
        }
        else
        {
            remap[i] = 0xFFFF;
        }
    }
    for (int j = firstNew; j < dst.m_edges.getSize(); j++)
    {
        hkGeomEdge& edge = dst.m_edges[j];
        edge.m_mirror = remap[edge.m_mirror];
        edge.m_next = remap[edge.m_next];
    }
}


// Name src: OR PDB. Two hulls.
// FUNCTION PC1.2.1 0x0092CE60 XB1.2.1 0x828508C8 PC1.2 0x00785180 PC1.1 0x0081FD90 PC1.0 0x0081FD10 XB1.0 ?.
// Two hulls
// of at most one edge each whose vertices are collinear collapse to the single longest edge.
hkBool HK_CALL hkGeomConvexHullBuilder::isSingleLine(hkReal degenerateTolerance, hkGeomHull& lhull, hkGeomHull& rhull, hkGeomHull& hullOut)
{
	const hkVector4* vertexBase = lhull.m_vertexBase;
	if (lhull.m_edges.getSize() >= 3 || rhull.m_edges.getSize() >= 3)
	{
		return false;
	}

	int vertex3 = 0;
	int numVertices = 3;
	int vertex0;
	int vertex1;
	int vertex2;
	if (lhull.m_edges.getSize() == 2)
	{
		vertex1 = lhull.m_edges[0].m_vertex;
		vertex2 = lhull.m_edges[lhull.m_edges[0].m_mirror].m_vertex;
		if (vertex2 < vertex1)
		{
			hkAlgorithm::swap(vertex1, vertex2);
		}
		vertex0 = rhull.m_edges[0].m_vertex;
		if (rhull.m_edges.getSize() == 2)
		{
			vertex3 = rhull.m_edges[rhull.m_edges[0].m_mirror].m_vertex;
			if (vertex3 < vertex0)
			{
				hkAlgorithm::swap(vertex3, vertex0);
			}
			numVertices = 4;
		}
	}
	else if (rhull.m_edges.getSize() == 2)
	{
		vertex1 = lhull.m_edges[0].m_vertex;
		vertex2 = rhull.m_edges[rhull.m_edges[0].m_mirror].m_vertex;
		vertex0 = rhull.m_edges[0].m_vertex;
		if (vertex2 < vertex1)
		{
			hkAlgorithm::swap(vertex1, vertex2);
		}
	}
	else
	{
		hullOut.initializeWithEdge(lhull.m_edges[0].m_vertex, rhull.m_edges[0].m_vertex);
		return true;
	}

	
	hkVector4 difft2t1;
	vector4Sub(vertexBase[vertex2], vertexBase[vertex1], difft2t1);
	const hkVector4& t2 = vertexBase[vertex2];
	hkReal lenA = difft2t1.lengthSquared3();
	const hkVector4& t3 = vertexBase[vertex0];
	hkVector4 difft3t2;
	vector4Sub(t3, t2, difft3t2);
	hkReal lenB = difft3t2.lengthSquared3();
	hkVector4 difft1t3;
	vector4Sub(vertexBase[vertex1], t3, difft1t3);
	hkReal lenC = difft1t3.lengthSquared3();

	difft2t1.normalize3();
	difft3t2.normalize3();
	difft1t3.normalize3();

	hkVector4 d;
	vector4Sub(difft3t2, difft2t1, d);
	if (d.lengthSquared3() < degenerateTolerance)
	{
		if (numVertices == 4)
		{
			const hkVector4& t4 = vertexBase[vertex3];
			hkVector4 difft2t4;
			vector4Sub(t4, t2, difft2t4);
			hkReal lenD = difft2t4.lengthSquared3();
			difft2t4.normalize3();
			hkVector4 d;
			vector4Sub(difft3t2, difft2t4, d);
			if (!(d.lengthSquared3() < degenerateTolerance))
			{
				return false;
			}
			if (lenD > lenB)
			{
				vertex0 = vertex3;
				vector4Sub(vertexBase[vertex1], t4, difft1t3);
				lenC = difft1t3.lengthSquared3();
			}
		}

		hkReal maxLen = (lenB > lenC) ? lenB : lenC;
		if (lenA > maxLen)
		{
			maxLen = lenA;
		}
		if (lenA == maxLen)
		{
			hullOut.initializeWithEdge(vertex1, vertex2);
		}
		else if (lenB == maxLen)
		{
			hullOut.initializeWithEdge(vertex2, vertex0);
		}
		else if (lenC == maxLen)
		{
			hullOut.initializeWithEdge(vertex0, vertex1);
		}
		return true;
	}
	return false;
}

// Name src: OR PDB. Flags.
// FUNCTION PC1.2.1 0x0092DE30 XB1.2.1 0x828516B0 PC1.2 0x00786150 PC1.1 0x00820D60 PC1.0 0x00820CE0 XB1.0 ?.
// Flags
// (w = 1.0f) the live vertices lying inside a hull edge's line and the vertices whose surrounding faces are all coplanar.
void HK_CALL hkGeomConvexHullBuilder::postFilterVertices(hkGeomHull& hull, int startVertex, int endVertex, const hkGeomConvexHullTolerances& tolerances, hkBool& vertsHaveChanged)
{
	vertsHaveChanged = false;
	if (!tolerances.m_postFilter)
	{
		return;
	}

	hkGeomEdge* edgeBase = hull.m_edges.begin();
	hkVector4* vertexBase = hull.m_vertexBase;
	int i;
	for (i = 0; i < hull.m_edges.getSize(); i++)
	{
		hull.m_edges[i].m_info = 0;
	}

	for (i = 0; i < hull.m_edges.getSize(); i++)
	{
		hkGeomEdge& edge = edgeBase[i];
		if (edge.m_info == 1)
		{
			continue;
		}
		edge.m_info = 1;
		int endIndex = edgeBase[edge.m_mirror].m_vertex;
		edgeBase[edge.m_mirror].m_info = 1;
		int startIndex = edge.m_vertex;
		const hkVector4& start = vertexBase[startIndex];
		const hkVector4& end = vertexBase[endIndex];
		int minVertex = startIndex;
		int maxVertex = endIndex;

		hkVector4 d1;
		vector4Sub(end, start, d1);
		hkArray<int> possibles;
		hkReal minDot = 1e-6f;
		hkReal maxDot = d1.lengthSquared3();
		if (endIndex != startIndex && start(3) == 0.0f && end(3) == 0.0f)
		{
			for (int k = startVertex; k < endVertex + 1; k++)
			{
				if (k == startIndex || k == endIndex || vertexBase[k](3) != 0.0f)
				{
					continue;
				}
				hkVector4 d2;
				vector4Sub(vertexBase[k], start, d2);
				hkReal dot = d1.dot3(d2);
				hkVector4 normal;
				normal.setCross(d1, d2);
				if (normal.lengthSquared3() < tolerances.m_degenerate_tolerance)
				{
					if (dot < minDot)
					{
						possibles.pushBack(minVertex);
						minVertex = k;
						minDot = dot;
					}
					else if (dot > maxDot)
					{
						possibles.pushBack(maxVertex);
						maxDot = dot;
						maxVertex = k;
					}
					else
					{
						possibles.pushBack(k);
					}
				}
			}
		}

		for (int p = 0; p < possibles.getSize(); p++)
		{
			int v = possibles[p];
			if (v != minVertex && v != maxVertex)
			{
				vertexBase[v](3) = 1.0f;
				vertsHaveChanged = true;
			}
		}
	}

	for (i = 0; i < hull.m_edges.getSize(); i++)
	{
		hull.m_edges[i].m_info = 0;
	}

	if (endVertex - startVertex <= 2 || hull.m_edges.getSize() <= 2)
	{
		return;
	}

	for (int v = startVertex; v < endVertex + 1; v++)
	{
		if (vertexBase[v](3) != 0.0f)
		{
			continue;
		}
		hkArray<hkVector4> normals;
		for (int e = 0; e < hull.m_edges.getSize(); e++)
		{
			if (hull.m_edges[e].m_info == 1 || hull.m_edges[e].m_vertex != v)
			{
				continue;
			}
			hull.m_edges[e].m_info = 1;
			const hkGeomEdge* startEdge = &edgeBase[hull.m_edges[e].m_mirror];
			const hkGeomEdge* edge = startEdge;
			do
			{
				const hkGeomEdge* next = &edgeBase[edge->m_next];
				edgeBase[edge->m_next].m_info = 1;
				const hkVector4& centre = vertexBase[next->m_vertex];
				hkVector4 tangentDir;
				vector4Sub(vertexBase[edge->m_vertex], centre, tangentDir);
				hkVector4 other;
				vector4Sub(vertexBase[edgeBase[next->m_next].m_vertex], centre, other);
				hkVector4 normal;
				normal.setCross(tangentDir, other);
				normal.normalize3();
				normals.pushBack(normal);
				edge = &edgeBase[next->m_mirror];
			}
			while (edge != startEdge);
		}

		int numNormals = normals.getSize();
		if (numNormals > 0)
		{
			hkVector4 sum;
			sum.setZero4();
			for (int n = 0; n < numNormals; n++)
			{
				sum.add4(normals[n]);
			}
			if (sum.lengthSquared3() > tolerances.m_coplanar_vertices_tolerance)
			{
				sum.normalize3();
				hkReal limit = 1.0f - tolerances.m_coplanar_vertices_tolerance;
				hkBool foundNonCoplanar = false;
				for (int n = 0; n < numNormals; n++)
				{
					if (normals[n].dot3(sum) < limit)
					{
						foundNonCoplanar = true;
						break;
					}
				}
				if (!foundNonCoplanar)
				{
					vertexBase[v](3) = 1.0f;
					vertsHaveChanged = true;
				}
			}
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00932250 XB1.2.1 0x82855778 PC1.2 0x0078A570 PC1.1 0x00825180 PC1.0 0x00825100 XB1.0 ?.
// startPlaneEquation, config, wrapping, wrappingLength, leftNeighbours, tangentPlaneEquation, rightNeighbours, tangentDir, other,
// newTangentDir, newOther). Grows the candidate tangent lines between the two hulls (stack-allocated line arrays) until a
// closed wrapping is found, then stitches the hulls along it.
hkResult HK_CALL hkGeomConvexHullBuilder::mergeHulls(const hkGeomConvexHullTolerances& tolerances, hkGeomHull& lhull, hkGeomHull& rhull, hkGeomHull& hullOut)
{
	hullOut.m_vertexBase = lhull.m_vertexBase;
	if (isSingleLine(tolerances.m_degenerate_tolerance, lhull, rhull, hullOut))
	{
		return HK_SUCCESS;
	}

	const hkVector4* vertexBase = lhull.m_vertexBase;
	hkInplaceArray<WeightedLine, 1> firstTangentLines;
	firstTangentLines.setSize(1);
	hkVector4 startPlaneEquation;
	getCommonTangent(lhull, rhull, firstTangentLines[0], startPlaneEquation);
	hkVector4 previousPlaneEquation = startPlaneEquation;

	hkGeomConvexHullConfig config;
	hkInplaceArray<hkInplaceArray<WeightedLine, 16>*, 64> allTangentArrays;
	int wrappingLength = rhull.m_edges.getSize() + lhull.m_edges.getSize() + 2;
	config.m_maxAngle = tolerances.m__maxAngle;
	config.m_maxIterations = wrappingLength * 3;
	hkInplaceArray<WrappingLine, 128> wrapping;

	hkArray<WeightedLine>* lastTangents = &firstTangentLines;
	int iteration = 0;
	if (config.m_maxIterations > 0)
	for (;;)
	{
		if (iteration > wrappingLength)
		{
			config.m_maxAngle *= 1.1f;
			if (config.m_maxAngle > 1.0f)
			{
				wrappingLength++;
			}
		}

		hkInplaceArray<WeightedLine, 16>* tangentLines = static_cast<hkInplaceArray<WeightedLine, 16>*>(hkThreadMemory::getInstance().allocateStack(sizeof(hkInplaceArray<WeightedLine, 16>)));
		new (tangentLines) hkInplaceArray<WeightedLine, 16>;
		allTangentArrays.pushBack(tangentLines);

		for (int i = 0; i < lastTangents->getSize(); i++)
		{
			WeightedLine* line = &(*lastTangents)[i];
			hkInplaceArray<WeightedNeighbour, 64> leftNeighbours;
			hkInplaceArray<WeightedNeighbour, 64> rightNeighbours;
			const hkVector4* tangentStart = &vertexBase[line->m_leftEdge->m_vertex];
			const hkVector4* tangentEnd = &vertexBase[line->m_rightEdge->m_vertex];

			hkVector4 tangentPlaneEquation;
			if (line->m_source)
			{
				const hkVector4* sourceStart = &vertexBase[line->m_source->m_leftEdge->m_vertex];
				const hkVector4* sourceEnd = &vertexBase[line->m_source->m_rightEdge->m_vertex];
				const hkVector4* otherVertex = (sourceStart == tangentStart) ? tangentEnd : tangentStart;

				hkVector4 tangentDir;
				vector4Sub(*sourceEnd, *sourceStart, tangentDir);
				tangentDir.normalize3();
				hkVector4 other;
				vector4Sub(*otherVertex, *sourceStart, other);
				other.normalize3();
				tangentPlaneEquation.setCross(tangentDir, other);
				if (tangentPlaneEquation.lengthSquared3() < 1e-6f)
				{
					vector4Sub(*otherVertex, *sourceEnd, other);
					other.normalize3();
					tangentPlaneEquation.setCross(tangentDir, other);
					if (tangentPlaneEquation.lengthSquared3() < 1e-6f)
					{
						hkVector4 newTangentDir;
						newTangentDir(0) = other(0) + tangentDir(0);
						newTangentDir(1) = other(1) + tangentDir(1);
						newTangentDir(2) = other(2) + tangentDir(2);
						newTangentDir(3) = other(3) + tangentDir(3);
						hkVector4 newOther;
						vector4Sub(tangentDir, other, newOther);
						if (newOther.lengthSquared3() < 1e-6f || newTangentDir.lengthSquared3() < 1e-6f)
						{
							tangentPlaneEquation = previousPlaneEquation;
						}
						else
						{
							newTangentDir.normalize3();
							newOther.normalize3();
							tangentPlaneEquation.setCross(newOther, newTangentDir);
						}
					}
				}
				tangentPlaneEquation.normalize3();
			}
			else
			{
				tangentPlaneEquation = startPlaneEquation;
			}
			previousPlaneEquation = tangentPlaneEquation;

			findWeightedNeighbours(tolerances, lhull, tangentPlaneEquation, line->m_lastVertex, line->m_leftEdge, tangentStart, tangentEnd, leftNeighbours);
			findWeightedNeighbours(tolerances, rhull, tangentPlaneEquation, line->m_lastVertex, line->m_rightEdge, tangentStart, tangentEnd, rightNeighbours);
			validateNeighbours(tolerances, rhull.m_vertexBase, tangentPlaneEquation, line->m_lastVertex, line, tangentStart, tangentEnd, leftNeighbours, rightNeighbours);
			addWrappingLines(config, line, leftNeighbours, rightNeighbours, *tangentLines);
		}

		lastTangents = tangentLines;
		if (tangentLines->getSize() > 1)
		{
			hkAlgorithm::quickSortRecursive(tangentLines->begin(), 0, tangentLines->getSize() - 1, weightedLineLess);
		}
		findWrapping(lhull, rhull, *tangentLines, wrapping);
		if (wrapping.getSize() != 0)
		{
			break;
		}
		iteration++;
	}

	for (int k = allTangentArrays.getSize() - 1; k >= 0; k--)
	{
		allTangentArrays[k]->~hkInplaceArray<WeightedLine, 16>();
		void* mem = allTangentArrays[k];
		hkThreadMemory::getInstance().deallocateStack(mem);
	}
	allTangentArrays.clear();

	if (wrapping.getSize() != 0)
	{
		stitchHulls(lhull, rhull, wrapping, hullOut);
		return HK_SUCCESS;
	}
	return HK_FAILURE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00932D60 XB1.2.1 0x82856078 PC1.2 0x0078B080 PC1.1 0x00825C90 PC1.0 0x00825C10 XB1.0 ?.
// leftVertsHaveChanged, vertices). Divide and conquer: up to three live (w == 0) vertices seed a hull directly, otherwise both
// halves are built and post-filtered until stable, then merged.
void HK_CALL hkGeomConvexHullBuilder::buildConvexSubHull(const hkGeomConvexHullTolerances& tolerances, hkArray<hkVector4>& xSortedVerts, int startVertex, int endVertex, hkGeomHull& hullOut)
{
	int numVertices = 0;
	for (int i = startVertex; i < endVertex + 1; i++)
	{
		numVertices += (xSortedVerts[i](3) == 0.0f) ? 1 : 0;
	}

	if (numVertices > 3)
	{
		int midVertex = (startVertex + endVertex) / 2;
		hkGeomHull rhull;
		rhull.m_vertexBase = xSortedVerts.begin();
		hkGeomHull lhull;
		lhull.m_vertexBase = xSortedVerts.begin();

		hkBool vertsHaveChanged = true;
		while (vertsHaveChanged)
		{
			while (vertsHaveChanged)
			{
				rhull.m_edges.clear();
				buildConvexSubHull(tolerances, xSortedVerts, startVertex, midVertex, rhull);
				postFilterVertices(rhull, startVertex, midVertex, tolerances, vertsHaveChanged);
			}
			vertsHaveChanged = true;
			while (vertsHaveChanged)
			{
				lhull.m_edges.clear();
				buildConvexSubHull(tolerances, xSortedVerts, midVertex + 1, endVertex, lhull);
				postFilterVertices(lhull, midVertex + 1, endVertex, tolerances, vertsHaveChanged);
			}

			hkBool rightVertsHaveChanged = true;
			postFilterVertices(rhull, startVertex, endVertex, tolerances, rightVertsHaveChanged);
			hkBool leftVertsHaveChanged = true;
			postFilterVertices(lhull, startVertex, endVertex, tolerances, leftVertsHaveChanged);
			vertsHaveChanged = rightVertsHaveChanged || leftVertsHaveChanged;
		}

		if (rhull.m_edges.getSize() == 0)
		{
			for (int i = 0; i < lhull.m_edges.getSize(); i++)
			{
				hullOut.m_edges.pushBack(lhull.m_edges[i]);
			}
		}
		else if (lhull.m_edges.getSize() == 0)
		{
			for (int i = 0; i < rhull.m_edges.getSize(); i++)
			{
				hullOut.m_edges.pushBack(rhull.m_edges[i]);
			}
		}
		else
		{
			mergeHulls(tolerances, rhull, lhull, hullOut);
		}

		if (hullOut.m_edges.getSize() == 0)
		{
			hullOut.m_edges = rhull.m_edges;
		}
	}
	else
	{
		hullOut.m_vertexBase = xSortedVerts.begin();
		hkInplaceArray<int, 3> vertices;
		for (int i = startVertex; i < endVertex + 1; i++)
		{
			if (xSortedVerts[i](3) == 0.0f)
			{
				vertices.pushBack(i);
			}
		}
		switch (numVertices)
		{
			case 0:
				break;
			case 1:
				hullOut.initializeWithVertex(vertices[0]);
				break;
			case 2:
				hullOut.initializeWithEdge(vertices[0], vertices[1]);
				break;
			default:
				hullOut.initializeWithTriangle(vertices[0], vertices[1], vertices[2]);
				break;
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092EA40 XB1.2.1 0x82850768 PC1.2 0x00786D60 PC1.1 0x00821970 PC1.0 0x008218F0 XB1.0 ?.
void HK_CALL hkGeomConvexHullBuilder::convertFromUnitCube(hkArray<hkVector4>& vertices, hkVector4& extents, hkVector4& aabbCenter)
{
	hkMatrix3 scale;
	scale.setDiagonal(extents(0), extents(1), extents(2));
	for (int i = 0; i < vertices.getSize(); i++)
	{
		hkMatrix3 m;
		m.setRows(vertices[i], hkVector4Zero, hkVector4Zero);
		m.mul(scale);
		m.getRow(0, vertices[i]);
		vertices[i].add4(aabbCenter);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092E860 XB1.2.1 0x82850530 PC1.2 0x00786B80 PC1.1 0x00821790 PC1.0 0x00821710 XB1.0 ?.
void HK_CALL hkGeomConvexHullBuilder::convertToUnitCube(hkArray<hkVector4>& vertices, hkVector4& extents, hkVector4& aabbCenter)
{
	hkAabb aabb;
	getAabb(vertices, aabb);
	aabbCenter.set(aabb.m_max(0) + aabb.m_min(0), aabb.m_max(1) + aabb.m_min(1), aabb.m_max(2) + aabb.m_min(2), aabb.m_max(3) + aabb.m_min(3));
	aabbCenter.mul4(hkSimdReal(0.5f));
	extents.set(aabb.m_max(0) - aabb.m_min(0), aabb.m_max(1) - aabb.m_min(1), aabb.m_max(2) - aabb.m_min(2), aabb.m_max(3) - aabb.m_min(3));

	hkMatrix3 scale;
	scale.setDiagonal(extents(0) > 1.192092896e-07f ? 1.0f / extents(0) : 1.0f,
		extents(1) > 1.192092896e-07f ? 1.0f / extents(1) : 1.0f,
		extents(2) > 1.192092896e-07f ? 1.0f / extents(2) : 1.0f);
	for (int i = 0; i < vertices.getSize(); i++)
	{
		hkVector4 v;
		const hkVector4& vi = vertices[i];
		v.set(vi(0) - aabbCenter(0), vi(1) - aabbCenter(1), vi(2) - aabbCenter(2));
		hkMatrix3 m;
		m.setRows(v, hkVector4Zero, hkVector4Zero);
		m.mul(scale);
		m.getRow(0, vertices[i]);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00931A30 XB1.2.1 0x82854E18 PC1.2 0x00789D50 PC1.1 0x00824960 PC1.0 0x008248E0 XB1.0 ?.
void HK_CALL hkGeomConvexHullBuilder::buildGeometry(hkGeomHull& hull, hkGeometry& geometryOut)
{
	hkGeomEdge* edges = hull.m_edges.begin();
	for (int i = 0; i < hull.m_edges.getSize(); i++)
	{
		hkGeomEdge edge0 = hull.m_edges[i];
		if (i < edge0.m_next && i < edges[edge0.m_next].m_next)
		{
			hkGeometry::Triangle t;
			t.m_a = edge0.m_vertex;
			t.m_c = edges[edge0.m_next].m_vertex;
			t.m_b = edges[edges[edge0.m_next].m_next].m_vertex;
			*geometryOut.m_triangles.expandBy(1) = t;
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00930040 XB1.2.1 0x82853300 PC1.2 0x00788360 PC1.1 0x00822F70 PC1.0 0x00822EF0 XB1.0 ?.
// newNumPlanes, minDir, axis, planarHullVertices). One plane per hull triangle, bevel planes between opposite (planar) triangles,
// then sort/weld; a degenerate (point/line) hull gets a box of six planes around it.
hkBool HK_CALL hkGeomConvexHullBuilder::buildPlaneEquations(const hkGeomConvexHullTolerances& tolerances, hkGeomHull& hull, const hkArray<hkVector4>& usedVertices, hkVector4& planarPlaneEquationOut, hkBool& isPlanarOut, hkArray<hkVector4>& planeEquationsOut, hkArray<PlaneAndPoints>& tangentPlanesOut)
{
	const hkVector4* vertexBase = hull.m_vertexBase;
	hkGeomEdge* edges = hull.m_edges.begin();
	for (int i = 0; i < hull.m_edges.getSize(); i++)
	{
		hkGeomEdge edge0 = hull.m_edges[i];
		int next = edge0.m_next;
		int nextNext = edges[next].m_next;
		if (i < next && i < nextNext)
		{
			hkVector4& plane = *planeEquationsOut.expandBy(1);
			hkVector4 v0 = hull.m_vertexBase[edge0.m_vertex];
			hkVector4 v1 = hull.m_vertexBase[edges[next].m_vertex];
			hkVector4 tangentDir;
			vector4Sub(v0, v1, tangentDir);
			hkVector4 v2 = hull.m_vertexBase[edges[nextNext].m_vertex];
			tangentDir.normalize3();
			hkVector4 other;
			vector4Sub(v2, v1, other);
			other.normalize3();
			plane.setCross(tangentDir, other);
			hkReal len2 = plane.lengthSquared3();
			if (len2 < tolerances.m_degenerate_tolerance)
			{
				planeEquationsOut.setSize(planeEquationsOut.getSize() - 1);
				continue;
			}
			plane.normalize3();
			plane(3) = -hkReal(plane.dot3(v0));

			{
				hkVector4 e1;
				vector4Sub(v1, v0, e1);
				e1.mul4(0.5f);
				hkVector4 e2;
				vector4Sub(v2, v0, e2);
				e2.mul4(0.5f);
			}

			PlaneAndPoints& pp = *tangentPlanesOut.expandBy(1);
			pp.m_planeEquation = plane;
			pp.m_v0 = &edges[i];
			pp.m_v1 = &edges[next];
			pp.m_v2 = &edges[nextNext];
			pp.sort();
		}
	}

	isPlanarOut = false;
	for (int a = 0; a < tangentPlanesOut.getSize(); a++)
	{
		for (int b = a + 1; b < tangentPlanesOut.getSize(); b++)
		{
			PlaneAndPoints pp1 = tangentPlanesOut[a];
			PlaneAndPoints pp2 = tangentPlanesOut[b];
			hkVector4 sum;
			sum(0) = pp2.m_planeEquation(0) + pp1.m_planeEquation(0);
			sum(1) = pp2.m_planeEquation(1) + pp1.m_planeEquation(1);
			sum(2) = pp2.m_planeEquation(2) + pp1.m_planeEquation(2);
			sum(3) = pp2.m_planeEquation(3) + pp1.m_planeEquation(3);
			hkReal sumLen = sum.lengthSquared4();
			if (sumLen < tolerances.m_oppositeNormal_tolerance)
			{
				pp1.m_planeEquation(0) = -pp2.m_planeEquation(0);
				pp1.m_planeEquation(1) = -pp2.m_planeEquation(1);
				pp1.m_planeEquation(2) = -pp2.m_planeEquation(2);
				isPlanarOut = true;
				if (PlaneAndPoints::findPair(edges, pp1.m_v0, pp2.m_v0, pp1.m_v1, pp2.m_v1, pp1, pp2) || PlaneAndPoints::findPair(edges, pp1.m_v0, pp2.m_v1, pp1.m_v1, pp2.m_v2, pp1, pp2))
				{
					isPlanarOut = true;
					createBevelPlane(pp1.m_planeEquation, vertexBase[pp1.m_v0->m_vertex], vertexBase[pp1.m_v1->m_vertex], vertexBase[pp1.m_v2->m_vertex], planeEquationsOut);
				}
				if (PlaneAndPoints::findPair(edges, pp1.m_v0, pp2.m_v0, pp1.m_v2, pp2.m_v1, pp1, pp2) || PlaneAndPoints::findPair(edges, pp1.m_v0, pp2.m_v0, pp1.m_v2, pp2.m_v2, pp1, pp2))
				{
					isPlanarOut = true;
					createBevelPlane(pp1.m_planeEquation, vertexBase[pp1.m_v0->m_vertex], vertexBase[pp1.m_v2->m_vertex], vertexBase[pp1.m_v1->m_vertex], planeEquationsOut);
				}
				if (PlaneAndPoints::findPair(edges, pp1.m_v1, pp2.m_v0, pp1.m_v2, pp2.m_v1, pp1, pp2) || PlaneAndPoints::findPair(edges, pp1.m_v1, pp2.m_v0, pp1.m_v2, pp2.m_v2, pp1, pp2) || PlaneAndPoints::findPair(edges, pp1.m_v1, pp2.m_v1, pp1.m_v2, pp2.m_v2, pp1, pp2))
				{
					isPlanarOut = true;
					createBevelPlane(pp1.m_planeEquation, vertexBase[pp1.m_v1->m_vertex], vertexBase[pp1.m_v2->m_vertex], vertexBase[pp1.m_v0->m_vertex], planeEquationsOut);
				}
			}
		}
	}

	if (isPlanarOut)
	{
		const hkVector4* u = usedVertices.begin();
		hkVector4 d1; d1.setSub4(u[0], u[1]);
		hkVector4 d2; d2.setSub4(u[0], u[2]);
		planarPlaneEquationOut.setCross(d1, d2);
		planarPlaneEquationOut.normalize3();
		planarPlaneEquationOut(3) = -hkReal(planarPlaneEquationOut.dot3(usedVertices[0]));
	}

	if (planeEquationsOut.getSize() > 1)
	{
		hkAlgorithm::quickSort(planeEquationsOut.begin(), planeEquationsOut.getSize(), vectorLessAndMergeCoordinates);
	}
	int newNumPlanes;
	weldXsortedVertices(tolerances.m_coplanar_plane_tolerance, planeEquationsOut, newNumPlanes);

	if (planeEquationsOut.getSize() < 2)
	{
		hkVector4 a;
		hkVector4 b;
		if (hull.m_edges.getSize() == 1)
		{
			a = hull.m_vertexBase[hull.m_edges[0].m_vertex];
			hkVector4 x; x.set(1.0f, 0.0f, 0.0f, 0.0f);
			b.setAdd4(a, x);
		}
		else
		{
			a = hull.m_vertexBase[hull.m_edges[0].m_vertex];
			b = hull.m_vertexBase[hull.m_edges[hull.m_edges[0].m_mirror].m_vertex];
		}
		hkVector4 diff; diff.setSub4(a, b);

		hkReal minDir = HK_REAL_MAX;
		hkVector4 bestAxis;
		for (int i = 0; i < 3; i++)
		{
			hkVector4 axis;
			axis(0) = 0.0f; axis(1) = 0.0f; axis(2) = 0.0f; axis(3) = 0.0f;
			axis(i) = 1.0f;
			hkReal d = hkMath::fabs(hkReal(diff.dot3(axis)));
			if (d < minDir)
			{
				minDir = d;
				bestAxis = axis;
			}
		}

		int n = planeEquationsOut.getSize();
		planeEquationsOut.setSize(n + 6);
		hkVector4* p = planeEquationsOut.begin() + n;
		p[0].setCross(diff, bestAxis);
		p[0].normalize3();
		p[0](3) = -hkReal(p[0].dot3(a));
		p[1].setCross(diff, p[0]);
		p[1].normalize3();
		p[1](3) = -hkReal(p[1].dot3(a));
		p[2].setNeg4(p[0]);
		p[2](3) = -hkReal(p[2].dot3(a));
		p[3].setNeg4(p[1]);
		p[3](3) = -hkReal(p[3].dot3(a));
		p[4] = diff;
		p[4].normalize3();
		p[4](3) = -hkReal(p[4].dot3(a));
		p[5].setNeg4(p[4]);
		p[5].normalize3();
		if (hull.m_edges.getSize() == 1)
		{
			p[5](3) = -hkReal(p[5].dot3(a));
		}
		else
		{
			p[5](3) = -hkReal(p[5].dot3(b));
		}
	}

	if (isPlanarOut && tolerances.m_accurateButSlow)
	{
		planeEquationsOut.clear();
		hkArray<hkVector4> planarHullVertices;
		generateHullFromPlanarPoints(planarPlaneEquationOut, usedVertices.begin(), usedVertices.getSize(), planarHullVertices, planeEquationsOut);
	}
	if (planeEquationsOut.getSize() > 1)
	{
		hkAlgorithm::quickSort(planeEquationsOut.begin(), planeEquationsOut.getSize(), vectorLessAndMergeCoordinates);
	}
	weldXsortedVertices(tolerances.m_coplanar_plane_tolerance, planeEquationsOut, newNumPlanes);
	return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00931AF0 XB1.2.1 0x82854EF8 PC1.2 0x00789E10 PC1.1 0x00824A20 PC1.0 0x008249A0 XB1.0 ?.
hkBool HK_CALL hkGeomConvexHullBuilder::buildPlaneEquations(const hkGeomConvexHullTolerances& tolerances, hkGeomHull& hull, const hkArray<hkVector4>& usedVertices, hkArray<hkVector4>& planeEquationsOut)
{
	hkArray<PlaneAndPoints> tangentPlanes;
	hkVector4 planarPlaneEquation;
	hkBool status;
	buildPlaneEquations(tolerances, hull, usedVertices, planarPlaneEquation, status, planeEquationsOut, tangentPlanes);
	return status;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00931520 XB1.2.1 0x828547B8 PC1.2 0x00789840 PC1.1 0x00824450 PC1.0 0x008243D0 XB1.0 ?.
hkBool HK_CALL hkGeomConvexHullBuilder::isValidEdgeCheck(hkGeomHull& hull, hkGeomEdge* startEdge, int edgeInfo)
{
	hkGeomEdge* edges = hull.m_edges.begin();
	hkInplaceArray<hkGeomEdge*, 128> openEdges;
	openEdges.pushBackUnchecked(startEdge);
	while (openEdges.getSize() != 0)
	{
		hkGeomEdge* start = openEdges.back();
		openEdges.popBack();
		hkGeomEdge* edge = start;
		do
		{
			edge = &edges[edge->m_next];
			switch (edge->m_info)
			{
				case 2:
					if (edgeInfo == 3)
					{
						continue;
					}
					break;
				case 1:
				case 3:
					if (edge->m_info != edgeInfo)
					{
						return false;
					}
					break;
			}
			edge->m_info = static_cast<hkUint16>(edgeInfo);
		}
		while (edge != start);

		hkGeomEdge* e = start;
		do
		{
			e = &edges[e->m_next];
			hkGeomEdge* mirror = &edges[e->m_mirror];
			if (mirror->m_info == 0)
			{
				openEdges.pushBack(mirror);
			}
		}
		while (e != start);
	}
	return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009316C0 XB1.2.1 0x82854918 PC1.2 0x007899E0 PC1.1 0x008245F0 PC1.0 0x00824570 XB1.0 ?.
hkBool HK_CALL hkGeomConvexHullBuilder::isValidWrapping(hkGeomHull& hull, hkGeomEdge* otherEdgeBase, hkBool usingLeftWrapping, hkArray<WrappingLine>& wrapping)
{
	hkGeomEdge* edges = hull.m_edges.begin();
	for (int i = 0; i < hull.m_edges.getSize(); i++)
	{
		hull.m_edges[i].m_info = 0;
	}

	{
		int numChanges = 0;
		hkGeomEdge* last = usingLeftWrapping ? wrapping[0].m_leftEdge : wrapping[0].m_rightEdge;
		for (int i = wrapping.getSize() - 1; i >= 0; i--)
		{
			hkGeomEdge* edge = usingLeftWrapping ? wrapping[i].m_leftEdge : wrapping[i].m_rightEdge;
			if (edge != last)
			{
				numChanges++;
				last = edge;
				hkGeomEdge* mirror = usingLeftWrapping ? &edges[edge->m_mirror] : edge;
				if (mirror->m_info == 3)
				{
					return false;
				}
				mirror->m_info = 3;
			}
		}
		if (numChanges == 0)
		{
			return true;
		}
	}

	{
		hkGeomEdge* last = usingLeftWrapping ? wrapping[0].m_leftEdge : wrapping[0].m_rightEdge;
		for (int i = wrapping.getSize() - 1; i >= 0; i--)
		{
			hkGeomEdge* edge = usingLeftWrapping ? wrapping[i].m_leftEdge : wrapping[i].m_rightEdge;
			if (edge != last)
			{
				last = edge;
				hkGeomEdge* mirror = usingLeftWrapping ? edge : &edges[edge->m_mirror];
				switch (mirror->m_info)
				{
					case 0:
						mirror->m_info = 1;
						break;
					case 1:
						return false;
					case 3:
						mirror->m_info = 2;
						break;
				}
			}
		}
	}

	hkBool valid = true;
	{
		hkGeomEdge* last = usingLeftWrapping ? wrapping[0].m_leftEdge : wrapping[0].m_rightEdge;
		for (int i = wrapping.getSize() - 1; i >= 0; i--)
		{
			hkGeomEdge* edge = usingLeftWrapping ? wrapping[i].m_leftEdge : wrapping[i].m_rightEdge;
			if (edge != last)
			{
				last = edge;
				hkGeomEdge* inner = usingLeftWrapping ? edge : &edges[edge->m_mirror];
				if (inner->m_info == 1)
				{
					valid = valid && isValidEdgeCheck(hull, inner, 1);
				}
				hkGeomEdge* outer = &edges[inner->m_mirror];
				if (outer->m_info == 3)
				{
					valid = valid && isValidEdgeCheck(hull, outer, 3);
				}
			}
		}
	}

	{
		hkGeomEdge* last = usingLeftWrapping ? wrapping[0].m_leftEdge : wrapping[0].m_rightEdge;
		for (int i = wrapping.getSize() - 1; i >= 0; i--)
		{
			hkGeomEdge* edge = usingLeftWrapping ? wrapping[i].m_leftEdge : wrapping[i].m_rightEdge;
			if (edge != last)
			{
				last = edge;
				hkGeomEdge* inner = usingLeftWrapping ? edge : &edges[edge->m_mirror];
				if (inner->m_info == 2)
				{
					hkBool allMarked = true;
					hkGeomEdge* last2 = usingLeftWrapping ? wrapping[0].m_leftEdge : wrapping[0].m_rightEdge;
					for (int j = wrapping.getSize() - 1; j >= 0; j--)
					{
						hkGeomEdge* edge2 = usingLeftWrapping ? wrapping[j].m_leftEdge : wrapping[j].m_rightEdge;
						if (edge2 != last2)
						{
							last2 = edge2;
							if (edge2->m_info != 2)
							{
								allMarked = false;
								break;
							}
						}
					}
					hkBool foundUnmarked = false;
					for (int k = 0; k < hull.m_edges.getSize(); k++)
					{
						if (hull.m_edges[k].m_info == 0)
						{
							foundUnmarked = true;
							break;
						}
					}
					if (allMarked && foundUnmarked)
					{
						valid = valid && isValidEdgeCheck(hull, inner, 3);
					}
				}
			}
		}
	}

	for (int k = 0; k < hull.m_edges.getSize(); k++)
	{
		valid = valid && hull.m_edges[k].m_info != 0;
	}
	return valid;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009320F0 XB1.2.1 0x82855598 PC1.2 0x0078A410 PC1.1 0x00825020 PC1.0 0x00824FA0 XB1.0 ?.
void HK_CALL hkGeomConvexHullBuilder::findWrapping(hkGeomHull& lhull, hkGeomHull& rhull, const hkArray<WeightedLine>& lastTangents, hkArray<WrappingLine>& wrappingOut)
{
	for (int i = 0; i < lastTangents.getSize(); i++)
	{
		wrappingOut.clear();
		const WeightedLine& tangent = lastTangents[i];
		wrappingOut.setSize(1);
		WrappingLine& first = wrappingOut[0];
		first.m_leftEdge = tangent.m_leftEdge;
		first.m_rightEdge = tangent.m_rightEdge;
		for (const WeightedLine* line = tangent.m_source; line; line = line->m_source)
		{
			const hkBool sameLine = line->m_leftEdge == tangent.m_leftEdge && line->m_rightEdge == tangent.m_rightEdge && line->m_lastVertex == tangent.m_lastVertex;
			if (sameLine)
			{
				hkBool leftIsValid = isValidWrapping(lhull, rhull.m_edges.begin(), true, wrappingOut);
				hkBool rightIsValid = isValidWrapping(rhull, lhull.m_edges.begin(), false, wrappingOut);
				if (leftIsValid && rightIsValid)
				{
					return;
				}
			}
			WrappingLine* wrap = wrappingOut.expandBy(1);
			wrap->m_leftEdge = line->m_leftEdge;
			wrap->m_rightEdge = line->m_rightEdge;
		}
	}
	wrappingOut.clear();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092EC70 XB1.2.1 0x82852150 PC1.2 0x00786F90 PC1.1 0x00821BA0 PC1.0 0x00821B20 XB1.0 ?.
// startPoint, tangentStart, tangentEnd, neighboursOut, tangentEquation, newTangentStart, newTangentEnd, newOtherTangentPoint)
void HK_CALL hkGeomConvexHullBuilder::calculateNewNeighbours(const hkVector4* vertexBase, const hkGeomConvexHullTolerances& tolerances, hkReal lowestWeight, const hkVector4& tangentPlaneEquation, const hkGeomEdge* startPoint, const hkVector4* tangentStart, const hkVector4* tangentEnd, hkArray<WeightedNeighbour>& neighboursOut)
{
	const hkReal tolerance = tolerances.m_coplanar_vertices_tolerance;
	const hkVector4* startVertex = &vertexBase[startPoint->m_vertex];
	hkVector4 tangentEquation = tangentPlaneEquation;
	hkVector4 tangentDirection;
	vector4Sub(*tangentStart, *tangentEnd, tangentDirection);
	if (lowestWeight < tolerance || 8.0f - tolerance < lowestWeight)
	{
		tangentEquation.setCross(tangentEquation, tangentDirection);
		tangentEquation.normalize3();
	}
	else if (hkMath::fabs(lowestWeight - 4.0f) < tolerance)
	{
		tangentEquation.setCross(tangentDirection, tangentEquation);
		tangentEquation.normalize3();
	}

	hkVector4 newOtherTangentPoint;
	newOtherTangentPoint.setCross(tangentEquation, tangentDirection);
	newOtherTangentPoint.add4(*startVertex);
	hkVector4 newTangentStart;
	if (startVertex == tangentStart)
	{
		newTangentStart = newOtherTangentPoint;
	}
	else
	{
		newTangentStart = *startVertex;
	}
	hkVector4 newTangentEnd;
	if (startVertex == tangentStart)
	{
		newTangentEnd = *startVertex;
	}
	else
	{
		newTangentEnd = newOtherTangentPoint;
	}

	for (int i = 0; i < neighboursOut.getSize(); i++)
	{
		WeightedNeighbour& neighbour = neighboursOut[i];
		neighbour.m_weight = getAngleBetweenVertexAndPlane(tolerances, vertexBase[neighbour.m_edge->m_vertex], tangentEquation, newTangentStart, newTangentEnd);
	}
	hkAlgorithm::quickSort(neighboursOut.begin(), neighboursOut.getSize(), weightedNeighbourLess);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x009313E0 XB1.2.1 0x82854668 PC1.2 0x00789700 PC1.1 0x00824310 PC1.0 0x00824290 XB1.0 ?.
// sourceLine, tangentStart, tangentEnd, leftNeighboursOut, rightNeighboursOut, coplanarNeighbours)
void HK_CALL hkGeomConvexHullBuilder::validateNeighbours(const hkGeomConvexHullTolerances& tolerances, const hkVector4* vertexBase, const hkVector4& tangentPlaneEquation, hkUint16 lastVertex, WeightedLine* sourceLine, const hkVector4* tangentStart, const hkVector4* tangentEnd, hkArray<WeightedNeighbour>& leftNeighboursOut, hkArray<WeightedNeighbour>& rightNeighboursOut)
{
	if (leftNeighboursOut.getSize() == 1 && rightNeighboursOut.getSize() == 1)
	{
		const hkGeomEdge* startPoint = sourceLine->m_leftEdge;
		if (sourceLine->m_source && lastVertex != 0xffff && sourceLine->m_source->m_rightEdge->m_vertex == lastVertex)
		{
			startPoint = sourceLine->m_rightEdge;
		}
		if (hkMath::fabs(leftNeighboursOut[0].m_weight - rightNeighboursOut[0].m_weight) < tolerances.m_coplanar_vertices_tolerance)
		{
			hkInplaceArray<WeightedNeighbour, 2> coplanarNeighbours;
			const hkReal lowestWeight = rightNeighboursOut[0].m_weight;
			coplanarNeighbours.pushBackUnchecked(leftNeighboursOut[0]);
			coplanarNeighbours.pushBackUnchecked(rightNeighboursOut[0]);
			calculateNewNeighbours(vertexBase, tolerances, lowestWeight, tangentPlaneEquation, startPoint, tangentStart, tangentEnd, coplanarNeighbours);
			WeightedNeighbour& loser = (coplanarNeighbours[0].m_edge == leftNeighboursOut[0].m_edge) ? leftNeighboursOut[0] : rightNeighboursOut[0];
			loser.m_weight *= 0.5f;
		}
	}
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00931240 XB1.2.1 0x828544B8 PC1.2 0x00789560 PC1.1 0x00824170 PC1.0 0x008240F0 XB1.0 ?.
// tangentStart, tangentEnd, neighboursOut, coplanarNeighbours)
void HK_CALL hkGeomConvexHullBuilder::removeCoPlanarNeighbours(const hkGeomConvexHullTolerances& tolerances, hkGeomHull& hull, const hkVector4& tangentPlaneEquation, const hkGeomEdge* startPoint, const hkVector4* tangentStart, const hkVector4* tangentEnd, hkArray<WeightedNeighbour>& neighboursOut)
{
	const hkVector4* vertexBase = hull.m_vertexBase;
	const hkReal tolerance = tolerances.m_coplanar_vertices_tolerance;
	if (neighboursOut.getSize() > 1)
	{
		if (neighboursOut[1].m_weight - neighboursOut[0].m_weight < tolerance)
		{
			hkInplaceArray<WeightedNeighbour, 64> coplanarNeighbours;
			const hkReal lowestWeight = neighboursOut[0].m_weight;
			for (int i = 0; i < neighboursOut.getSize(); i++)
			{
				if (neighboursOut[i].m_weight - lowestWeight > tolerance)
				{
					break;
				}
				coplanarNeighbours.pushBack(neighboursOut[i]);
			}
			calculateNewNeighbours(vertexBase, tolerances, lowestWeight, tangentPlaneEquation, startPoint, tangentStart, tangentEnd, coplanarNeighbours);
			neighboursOut[0] = coplanarNeighbours[0];
			neighboursOut[0].m_weight = lowestWeight;
			neighboursOut.setSize(1);
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00931FD0 XB1.2.1 0x82855440 PC1.2 0x0078A2F0 PC1.1 0x00824F00 PC1.0 0x00824E80 XB1.0 ?.
// startPoint, tangentStart, tangentEnd, neighboursOut)
void HK_CALL hkGeomConvexHullBuilder::findWeightedNeighbours(const hkGeomConvexHullTolerances& tolerances, hkGeomHull& hull, const hkVector4& tangentPlaneEquation, hkUint16 lastVertex, const hkGeomEdge* startPoint, const hkVector4* tangentStart, const hkVector4* tangentEnd, hkArray<WeightedNeighbour>& neighboursOut)
{
	if (hull.m_edges.getSize() == 1)
	{
		return;
	}
	hkGeomEdge* edges = hull.m_edges.begin();
	const hkVector4* vertexBase = hull.m_vertexBase;
	hkGeomEdge* firstEdge = &edges[startPoint->m_mirror];
	hkGeomEdge* edge = firstEdge;
	do
	{
		hkReal weight;
		if (edge->m_vertex == lastVertex)
		{
			weight = 4.0f;
		}
		else
		{
			weight = getAngleBetweenVertexAndPlane(tolerances, vertexBase[edge->m_vertex], tangentPlaneEquation, *tangentStart, *tangentEnd);
		}
		WeightedNeighbour* neighbour = neighboursOut.expandBy(1);
		neighbour->m_edge = edge;
		neighbour->m_weight = weight;
		edge = &edges[edges[edge->m_next].m_mirror];
	}
	while (edge != firstEdge);
	hkAlgorithm::quickSort(neighboursOut.begin(), neighboursOut.getSize(), weightedNeighbourLess);
	removeCoPlanarNeighbours(tolerances, hull, tangentPlaneEquation, startPoint, tangentStart, tangentEnd, neighboursOut);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092EF10 XB1.2.1 0x828523A0 PC1.2 0x00787230 PC1.1 0x00821E40 PC1.0 0x00821DC0 XB1.0 ?.
void HK_CALL hkGeomConvexHullBuilder::addWrappingLines(const hkGeomConvexHullConfig& config, WeightedLine* sourceLine, hkArray<WeightedNeighbour>& leftN, hkArray<WeightedNeighbour>& rightN, hkArray<WeightedLine>& wrappingLinesOut)
{
	hkReal lowestWeight;
	if (leftN.getSize() == 0)
	{
		lowestWeight = rightN[0].m_weight;
	}
	else if (rightN.getSize() == 0)
	{
		lowestWeight = leftN[0].m_weight;
	}
	else
	{
		lowestWeight = hkMath::min2(leftN[0].m_weight, rightN[0].m_weight);
	}

	hkGeomEdge* rightEdge = sourceLine->m_rightEdge;
	for (int i = 0; i < leftN.getSize(); i++)
	{
		const hkReal weight = leftN[i].m_weight - lowestWeight;
		if (weight > config.m_maxAngle)
		{
			break;
		}
		WeightedLine wrappingLine;
		wrappingLine.m_leftEdge = leftN[i].m_edge;
		wrappingLine.m_rightEdge = rightEdge;
		wrappingLine.m_source = sourceLine;
		wrappingLine.m_lastVertex = sourceLine->m_leftEdge->m_vertex;
		wrappingLine.m_weight = weight + sourceLine->m_weight;
		for (int j = 0; j < wrappingLinesOut.getSize(); j++)
		{
			if (wrappingLinesOut[j].edgesAndVertexEqual(wrappingLine))
			{
				if (wrappingLinesOut[j].m_weight < wrappingLine.m_weight)
				{
					wrappingLinesOut[j] = wrappingLine;
				}
				goto nextLeft;
			}
		}
		wrappingLinesOut.pushBack(wrappingLine);
nextLeft:;
	}

	hkGeomEdge* leftEdge = sourceLine->m_leftEdge;
	for (int i = 0; i < rightN.getSize(); i++)
	{
		const hkReal weight = rightN[i].m_weight - lowestWeight;
		if (weight > config.m_maxAngle)
		{
			break;
		}
		WeightedLine wrappingLine;
		wrappingLine.m_leftEdge = leftEdge;
		wrappingLine.m_rightEdge = rightN[i].m_edge;
		wrappingLine.m_source = sourceLine;
		wrappingLine.m_lastVertex = sourceLine->m_rightEdge->m_vertex;
		wrappingLine.m_weight = weight + sourceLine->m_weight;
		for (int j = 0; j < wrappingLinesOut.getSize(); j++)
		{
			if (wrappingLinesOut[j].edgesAndVertexEqual(wrappingLine))
			{
				if (wrappingLinesOut[j].m_weight < wrappingLine.m_weight)
				{
					wrappingLinesOut[j] = wrappingLine;
				}
				goto nextRight;
			}
		}
		wrappingLinesOut.pushBack(wrappingLine);
nextRight:;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00931B80 XB1.2.1 0x82854F78 PC1.2 0x00789EA0 PC1.1 0x00824AB0 PC1.0 0x00824A30 XB1.0 ?.
void HK_CALL hkGeomConvexHullBuilder::stitchHulls(hkGeomHull& lhull, hkGeomHull& rhull, hkArray<WrappingLine>& wrapping, hkGeomHull& hullOut)
{
	hullOut.m_edges.clear();
	hkLocalArray<hkUint16> lhullReindexMap(lhull.m_edges.getSize());
	appendAndReindexEdges(lhull, true, hullOut, lhullReindexMap);
	hkLocalArray<hkUint16> rhullReindexMap(rhull.m_edges.getSize());
	appendAndReindexEdges(rhull, false, hullOut, rhullReindexMap);
	hullOut.m_edges.reserveExactly(hullOut.m_edges.getSize() + wrapping.getSize() * 3);

	for (int i = 0; i < wrapping.getSize(); i++)
	{
		WrappingLine& line = wrapping[i];
		hkGeomEdge* leftEdge = line.m_leftEdge;
		line.m_leftVertex = leftEdge->m_vertex;
		line.m_leftNextEdgeVertex = lhull.m_edges[leftEdge->m_next].m_vertex;
		line.m_rightNextEdgeVertex = line.m_rightEdge->m_vertex;
		const int leftIndex = static_cast<int>(leftEdge - lhull.m_edges.begin());
		const int rightIndex = static_cast<int>(&rhull.m_edges[line.m_rightEdge->m_mirror] - rhull.m_edges.begin());
		const int newLeft = lhullReindexMap[leftIndex];
		line.m_leftEdge = (newLeft == 0xffff) ? HK_NULL : &hullOut.m_edges[newLeft];
		const int newRight = rhullReindexMap[rightIndex];
		line.m_rightEdge = (newRight == 0xffff) ? HK_NULL : &hullOut.m_edges[newRight];
	}

	hkGeomEdge* edgeBase = hullOut.m_edges.begin();
	WrappingLine* previous = &wrapping[0];
	hkGeomEdge* lastEdge = HK_NULL;
	int lastIndex = 0xffff;
	const int firstIndex = hullOut.m_edges.getSize();
	for (int i = wrapping.getSize() - 1; i >= 0; i--)
	{
		WrappingLine& line = wrapping[i];
		const int index0 = hullOut.m_edges.getSize();
		hkGeomEdge* edge0 = hullOut.m_edges.expandByUnchecked(1);
		const int index1 = hullOut.m_edges.getSize();
		hkGeomEdge* edge1 = hullOut.m_edges.expandByUnchecked(1);
		if (line.m_leftEdge == previous->m_leftEdge)
		{
			const hkBool reuse = line.m_rightEdge->m_info == 2;
			const int mirrorIndex = reuse ? line.m_rightEdge->m_mirror : hullOut.m_edges.getSize();
			hkGeomEdge* edge2 = reuse ? &edgeBase[line.m_rightEdge->m_mirror] : hullOut.m_edges.expandByUnchecked(1);
			edge0->m_vertex = line.m_rightEdge->m_vertex;
			edge0->m_next = static_cast<hkUint16>(index1);
			edge0->m_mirror = static_cast<hkUint16>(lastIndex);
			if (lastEdge)
			{
				lastEdge->m_mirror = static_cast<hkUint16>(index0);
			}
			edge2->m_vertex = line.m_rightNextEdgeVertex;
			edge2->m_next = static_cast<hkUint16>(index0);
			edge2->m_mirror = static_cast<hkUint16>(line.m_rightEdge - edgeBase);
			line.m_rightEdge->m_mirror = static_cast<hkUint16>(mirrorIndex);
			edge1->m_vertex = line.m_leftVertex;
			edge1->m_next = static_cast<hkUint16>(mirrorIndex);
		}
		else
		{
			const hkBool reuse = line.m_leftEdge->m_info == 2;
			const int mirrorIndex = reuse ? line.m_leftEdge->m_mirror : hullOut.m_edges.getSize();
			hkGeomEdge* edge2 = reuse ? &edgeBase[line.m_leftEdge->m_mirror] : hullOut.m_edges.expandByUnchecked(1);
			edge0->m_vertex = line.m_rightNextEdgeVertex;
			edge0->m_next = static_cast<hkUint16>(mirrorIndex);
			edge0->m_mirror = static_cast<hkUint16>(lastIndex);
			if (lastEdge)
			{
				lastEdge->m_mirror = static_cast<hkUint16>(index0);
			}
			edge2->m_vertex = line.m_leftNextEdgeVertex;
			edge2->m_next = static_cast<hkUint16>(index1);
			edge2->m_mirror = static_cast<hkUint16>(line.m_leftEdge - edgeBase);
			line.m_leftEdge->m_mirror = static_cast<hkUint16>(mirrorIndex);
			edge1->m_vertex = line.m_leftEdge->m_vertex;
			edge1->m_next = static_cast<hkUint16>(index0);
		}
		lastIndex = index1;
		previous = &line;
		lastEdge = edge1;
	}
	lastEdge->m_mirror = static_cast<hkUint16>(firstIndex);
	edgeBase[firstIndex].m_mirror = static_cast<hkUint16>(lastIndex);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092C790 XB1.2.1 ? PC1.2 0x00784AB0 PC1.1 0x0081F6C0 PC1.0 0x0081F640 XB1.0 ?.
hkBool HK_CALL hkGeomConvexHullBuilder::PlaneAndPoints::findPair(hkGeomEdge* edgeBase, hkGeomEdge* p11, hkGeomEdge* p21, hkGeomEdge* p12, hkGeomEdge* p22, PlaneAndPoints& p1, PlaneAndPoints& p2)
{
	hkBool share1 = (p11 != p21 && p11->m_vertex == p21->m_vertex && p11->getMirror(edgeBase)->m_vertex != p21->getMirror(edgeBase)->m_vertex);
	hkBool share2 = (p12 != p22 && p12->m_vertex == p22->m_vertex && p12->getMirror(edgeBase)->m_vertex != p22->getMirror(edgeBase)->m_vertex);
	hkBool shared = share1 && share2;
	if (!shared)
	{
		return shared;
	}
	hkBool valid2 = ((!((p11 != p22 && p11->m_vertex == p22->m_vertex) ? hkBool(p11->getMirror(edgeBase)->m_vertex != p22->getMirror(edgeBase)->m_vertex) : hkBool(true)) || ((p12 != p22 && p12->m_vertex == p22->m_vertex) ? hkBool(p12->getMirror(edgeBase)->m_vertex != p22->getMirror(edgeBase)->m_vertex) : hkBool(true))) && !((p11->getMirror(edgeBase)->m_vertex == p22->m_vertex && p22->getMirror(edgeBase)->m_vertex == p11->m_vertex) ? (p11->getMirror(edgeBase) == p22) : (true))) ? hkBool(true) : hkBool((p12->getMirror(edgeBase)->m_vertex == p22->m_vertex && p22->getMirror(edgeBase)->m_vertex == p12->m_vertex) ? (p12->getMirror(edgeBase) == p22) : (true));
	hkBool valid1 = ((!((p11 != p21 && p11->m_vertex == p21->m_vertex) ? hkBool(p11->getMirror(edgeBase)->m_vertex != p21->getMirror(edgeBase)->m_vertex) : hkBool(true)) || ((p12 != p21 && p12->m_vertex == p21->m_vertex) ? hkBool(p12->getMirror(edgeBase)->m_vertex != p21->getMirror(edgeBase)->m_vertex) : hkBool(true))) && !((p11->getMirror(edgeBase)->m_vertex == p21->m_vertex && p21->getMirror(edgeBase)->m_vertex == p11->m_vertex) ? (p11->getMirror(edgeBase) == p21) : (true))) ? hkBool(true) : hkBool((p12->getMirror(edgeBase)->m_vertex == p21->m_vertex && p21->getMirror(edgeBase)->m_vertex == p12->m_vertex) ? (p12->getMirror(edgeBase) == p21) : (true));
	if (valid2 && valid1)
	{
		return true;
	}
	return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00933240 XB1.2.1 0x82856520 PC1.2 0x0078B560 PC1.1 0x00826170 PC1.0 0x008260F0 XB1.0 ?.
// aabbCenter, newNumVertices, vertsHaveChanged)
void HK_CALL hkGeomConvexHullBuilder::buildConvexHull(const hkGeomConvexHullTolerances& tolerances, const hkVector4* verts, int numVertices, hkGeomHull& hullOut, hkArray<hkVector4>& usedVerticesOut)
{
	usedVerticesOut.clear();
	for (int i = 0; i < numVertices; i++)
	{
		usedVerticesOut.pushBack(verts[i]);
	}

	hkVector4 extents;
	hkVector4 aabbCenter;
	if (tolerances.m_runConvertToUnitCube)
	{
		convertToUnitCube(usedVerticesOut, extents, aabbCenter);
	}

	hkAlgorithm::quickSort(usedVerticesOut.begin(), usedVerticesOut.getSize(), vectorLessAndMergeCoordinates);
	{
		int newNumVertices;
		weldXsortedVertices(tolerances.m_weld_tolerance, usedVerticesOut, newNumVertices);
		if (tolerances.m_accurateButSlow && newNumVertices < 300)
		{
			removeCollinearVertices(usedVerticesOut, 1e-3f);
		}
	}

	hkBool vertsHaveChanged = true;
	hkBool lastPass = false;
	while (!lastPass || vertsHaveChanged)
	{
		lastPass = !vertsHaveChanged;
		for (int i = 0; i < usedVerticesOut.getSize(); i++)
		{
			usedVerticesOut[i](3) = 0.0f;
		}
		hullOut.m_edges.clear();
		buildConvexSubHull(tolerances, usedVerticesOut, 0, usedVerticesOut.getSize() - 1, hullOut);
		removeUnusedVertices(hullOut, usedVerticesOut);
		removeFlaggedVertices(usedVerticesOut);
		postFilterVertices(hullOut, 0, usedVerticesOut.getSize() - 1, tolerances, vertsHaveChanged);
		removeFlaggedVertices(usedVerticesOut);
	}

	if (tolerances.m_runConvertToUnitCube)
	{
		convertFromUnitCube(usedVerticesOut, extents, aabbCenter);
	}
}

// Name src: OR PDB. For every vertex triple.
// FUNCTION PC1.2.1 0x0092FBD0 XB1.2.1 0x82853018 PC1.2 0x00787EF0 PC1.1 0x00822B00 PC1.0 0x00822A80 XB1.0 ?.
// For every vertex triple
// that is collinear, the vertex lying between the other two is flagged (w = 1.0f) and the flagged vertices are removed.
void HK_CALL hkGeomConvexHullBuilder::removeCollinearVertices(hkArray<hkVector4>& vertices, hkReal degenerateTolerance)
{
	int n;
	for (n = 0; n < vertices.getSize(); n++)
	{
		vertices[n](3) = 0.0f;
	}

	for (int i = 0; i < vertices.getSize(); i++)
	{
		for (int j = i + 1; j < vertices.getSize(); j++)
		{
			for (int k = j + 1; k < vertices.getSize(); k++)
			{
				if (vertices[i](3) == 1.0f || vertices[j](3) == 1.0f || vertices[k](3) == 1.0f)
				{
					continue;
				}

				hkVector4 pj; pj = vertices[j];
				hkVector4 d1;
				d1.setSub4(vertices[i], pj);
				{ hkVector4 t; t = d1; d1.setMul4(t.lengthInverse3(), t); }
				hkVector4 d2;
				d2.setSub4(vertices[i], vertices[k]);
				hkVector4 d3;
				d3.setSub4(vertices[k], pj);
				hkVector4 negD1;
				negD1.setNeg4(d1);
				{ hkVector4 t; t = d2; d2.setMul4(t.lengthInverse3(), t); }
				hkVector4 negD2;
				negD2.setNeg4(d2);
				{ hkVector4 t; t = d3; d3.setMul4(t.lengthInverse3(), t); }
				hkVector4 negD3;
				negD3.setNeg4(d3);

				hkVector4 c;
				c.setCross(d1, d2);
				if (c.lengthSquared3() < degenerateTolerance && d1.dot3(d2) < 0.0f)
				{
					vertices[i](3) = 1.0f;
					continue;
				}
				c.setCross(d3, negD2);
				if (c.lengthSquared3() < degenerateTolerance && d3.dot3(negD2) < 0.0f)
				{
					vertices[k](3) = 1.0f;
					continue;
				}
				c.setCross(negD1, negD3);
				if (c.lengthSquared3() < degenerateTolerance && negD1.dot3(negD3) < 0.0f)
				{
					vertices[j](3) = 1.0f;
				}
			}
		}
	}
	removeFlaggedVertices(vertices);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092F270 XB1.2.1 0x82852850 PC1.2 0x00787590 PC1.1 0x008221A0 PC1.0 0x00822120 XB1.0 ?.
// planeEquationsOut, alreadyVisited, planeDir). Gift-wraps the coplanar points inside their plane: the two faces of the plane plus
// one bevel plane per boundary edge.
void HK_CALL hkGeomConvexHullBuilder::generateHullFromPlanarPoints(const hkVector4& planeEqn, const hkVector4* verticesin, int numverts, hkArray<hkVector4>& usedVertices, hkArray<hkVector4>& planeEquationsOut)
{
	planeEquationsOut.clear();
	hkVector4 negPlane;
	negPlane.setNeg4(planeEqn);
	planeEquationsOut.pushBack(planeEqn);
	planeEquationsOut.pushBack(negPlane);

	hkArray<hkBool> alreadyVisited(numverts);
	int i;
	for (i = 0; i < numverts; i++)
	{
		alreadyVisited[i] = false;
	}

	hkVector4 planeDir;
	if (hkMath::fabs(1.0f - hkMath::fabs(planeEqn(2))) < 1e-6f)
	{
		hkVector4 axis;
		axis.set(1.0f, 0.0f, 0.0f, 0.0f);
		planeDir.setCross(axis, planeEqn);
	}
	else
	{
		hkVector4 axis;
		axis.set(0.0f, 0.0f, 1.0f, 0.0f);
		planeDir.setCross(planeEqn, axis);
	}

	int startIndex = -1;
	int current = -1;
	{
		hkReal best = -HK_REAL_MAX;
		for (i = 0; i < numverts; i++)
		{
			hkReal d = verticesin[i].dot3(planeDir);
			if (d > best)
			{
				best = d;
				startIndex = i;
				current = i;
			}
		}
	}
	alreadyVisited[current] = true;
	usedVertices.pushBack(verticesin[current]);

	hkVector4 dir;
	dir.setCross(planeDir, planeEqn);
	dir.add4(planeDir);

	int previous = current;
	int firstNext = -1;
	for (;;)
	{
		dir.normalize3();
		hkReal bestSin = -2.0f;
		hkReal bestAngle = HK_REAL_MAX;
		int next = firstNext;
		for (i = 0; i < numverts; i++)
		{
			if (i == current)
			{
				continue;
			}
			hkVector4 d;
			d.setSub4(verticesin[i], verticesin[current]);
			hkVector4 c;
			c.setCross(dir, d);
			hkReal invLen = 1.0f / d.length3();
			hkReal cosA = dir.dot3(d);
			hkReal crossLen = c.length3();
			hkReal side = c.dot3(planeEqn);
			hkReal sinA = invLen * crossLen;
			cosA = invLen * cosA;
			if (side > 0.0f)
			{
				sinA *= -1.0f;
			}
			hkReal angle;
			if (cosA < 0.0f)
			{
				angle = 2.0f - sinA;
			}
			else if (sinA > 0.0f)
			{
				angle = sinA;
			}
			else
			{
				angle = 4.0f - sinA;
			}
			if (angle < bestAngle)
			{
				bestAngle = angle;
				next = i;
				bestSin = sinA;
			}
		}

		if (current == startIndex)
		{
			firstNext = next;
		}
		else
		{
			hkVector4 e1;
			e1.setSub4(verticesin[current], verticesin[previous]);
			hkVector4 e2;
			e2.setSub4(verticesin[current], verticesin[next]);
			hkVector4& plane = planeEquationsOut.expandOne();
			hkVector4 n;
			if (previous != next)
			{
				n.setCross(e1, e2);
			}
			else
			{
				n = planeEqn;
			}
			plane.setCross(e1, n);
			hkReal sign = (plane.dot3(e2) < 1e-6f) ? -1.0f : 1.0f;
			plane.mul4(sign);
			plane.normalize3();
			plane(3) = -plane.dot3(verticesin[current]);
		}

		if (alreadyVisited[next])
		{
			hkVector4 e1;
			e1.setSub4(verticesin[next], verticesin[current]);
			hkVector4 e2;
			e2.setSub4(verticesin[next], verticesin[firstNext]);
			hkVector4& plane = planeEquationsOut.expandOne();
			plane.setCross(e1, planeEquationsOut[0]);
			hkReal sign = (plane.dot3(e2) < 1e-6f) ? -1.0f : 1.0f;
			plane.mul4(sign);
			plane.normalize3();
			plane(3) = -plane.dot3(verticesin[next]);
			break;
		}
		alreadyVisited[next] = true;
		usedVertices.pushBack(verticesin[next]);

		hkVector4 oldDir; oldDir = dir;
		dir.setSub4(verticesin[next], verticesin[current]);
		dir.normalize3();
		if (!(bestSin < 1e-4f))
		{
			dir.add4(oldDir);
		}
		previous = current;
		current = next;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009333B0 XB1.2.1 0x82856760 PC1.2 0x0078B6D0 PC1.1 0x008262E0 PC1.0 0x00826260 XB1.0 ?.
// tangentPlanes, planarPlaneEquation, isPlanar, unusedPlaneEquations). Sorts and welds the input, builds the hull and validates it; a
// failed accurate build is retried as a planar hull, a failed fast build is retried with post-filtering and tighter tolerances.
void HK_CALL hkGeomConvexHullBuilder::generateConvexHull(const hkVector4* verts, int numVertices, hkGeomHull& hullOut, hkArray<hkVector4>& usedVerticesOut, hkGeomConvexHullMode mode)
{
	hkGeomConvexHullTolerances tolerances;
	tolerances.m_accurateButSlow = (mode == HK_GEOM_CONVEXHULL_MODE_ACCURATE_BUT_SLOW);
	tolerances.m_weld_tolerance = 2e-5f;
	tolerances.m_coplanar_vertices_tolerance = 1e-6f;
	tolerances.m_coplanar_plane_tolerance = 1e-5f;
	tolerances.m_coplanar_tolerance = 0.05f;
	tolerances.m_oppositeNormal_tolerance = 1e-6f;
	tolerances.m__min_proj = 1e-6f;
	tolerances.m__maxAngle = 1e-8f;
	tolerances.m__planeEqnMinLength = 1e-6f;
	tolerances.m__tol = 1e-4f;
	tolerances.m__tol2 = 1e-5f;
	tolerances.m__tol3 = 2e-5f;
	tolerances.m_postFilter = false;
	tolerances.m_degenerate_tolerance = 4e-6f;
	tolerances.m_runConvertToUnitCube = false;

	hkArray<hkVector4> filteredVertices;
	for (int i = 0; i < numVertices; i++)
	{
		filteredVertices.pushBack(verts[i]);
	}
	hkAlgorithm::quickSort(filteredVertices.begin(), filteredVertices.getSize(), vectorLessAndMergeCoordinates);

	int newNumVertices;
	weldXsortedVertices(tolerances.m_weld_tolerance, filteredVertices, newNumVertices);

	hkArray<hkVector4> planeEquations;
	usedVerticesOut.clear();
	buildConvexHull(tolerances, filteredVertices.begin(), filteredVertices.getSize(), hullOut, usedVerticesOut);
	hkBool isValid;
	isValid = hkGeomConvexHullTester::isValidHull(tolerances, filteredVertices.begin(), filteredVertices.getSize(), hullOut, usedVerticesOut);

	if (!isValid && tolerances.m_accurateButSlow)
	{
		planeEquations.clear();
		hkBool isPlanar = false;
		hkArray<PlaneAndPoints> tangentPlanes;
		hkVector4 planarPlaneEquation;
		buildPlaneEquations(tolerances, hullOut, usedVerticesOut, planarPlaneEquation, isPlanar, planeEquations, tangentPlanes);
		if (isPlanar)
		{
			usedVerticesOut.clear();
			removeCollinearVertices(filteredVertices, 0.001f);
			hkArray<hkVector4> unusedPlaneEquations;
			generateHullFromPlanarPoints(planarPlaneEquation, filteredVertices.begin(), filteredVertices.getSize(), usedVerticesOut, unusedPlaneEquations);
			isValid = hkGeomConvexHullTester::isValidHull(tolerances, verts, numVertices, hullOut, usedVerticesOut);
		}
	}

	if (tolerances.m_accurateButSlow)
	{
		return;
	}
	{
		tolerances.m_runConvertToUnitCube = true;
		if (!isValid)
		{
			tolerances.m_postFilter = true;
			buildConvexHull(tolerances, verts, numVertices, hullOut, usedVerticesOut);
			if (!hkGeomConvexHullTester::isValidHull(tolerances, verts, numVertices, hullOut, usedVerticesOut))
			{
				tolerances.m_degenerate_tolerance = 2e-7f;
				buildConvexHull(tolerances, verts, numVertices, hullOut, usedVerticesOut);
				if (!hkGeomConvexHullTester::isValidHull(tolerances, verts, numVertices, hullOut, usedVerticesOut))
				{
					tolerances.m__tol3 = 1e-6f;
					buildConvexHull(tolerances, verts, numVertices, hullOut, usedVerticesOut);
					hkGeomConvexHullTester::isValidHull(tolerances, verts, numVertices, hullOut, usedVerticesOut);
				}
			}
		}
	}
}

// Name src: OR PDB. The vertices referenced by an edge are.
// FUNCTION PC1.2.1 0x00930FC0 XB1.2.1 0x82854100 PC1.2 0x007892E0 PC1.1 0x00823EF0 PC1.0 0x00823E70 XB1.0 ?.
// The vertices referenced by an edge are
// flagged with w = 2.0f (compared as an integer), compacted through a stack remap table, then unflagged.
void HK_CALL hkGeomConvexHullBuilder::removeUnusedVertices(hkGeomHull& hull, hkArray<hkVector4>& vertices)
{
	for (int i = 0; i < hull.m_edges.getSize(); i++)
	{
		reinterpret_cast<int*>(&vertices[hull.m_edges[i].m_vertex])[3] = 0x40000000;
	}
	{
		hkLocalArray<int> remap(vertices.getSize());
		int numUsed = 0;
		for (int i = 0; i < vertices.getSize(); i++)
		{
			if (reinterpret_cast<const int*>(&vertices[i])[3] == 0x40000000)
			{
				vertices[numUsed] = vertices[i];
				remap[i] = numUsed;
				numUsed++;
			}
			else
			{
				remap[i] = -1;
			}
		}
		vertices.setSize(numUsed);
		for (int i = 0; i < hull.m_edges.getSize(); i++)
		{
			hull.m_edges[i].m_vertex = static_cast<hkUint16>(remap[hull.m_edges[i].m_vertex]);
		}
	}
	for (int i = 0; i < hull.m_edges.getSize(); i++)
	{
		reinterpret_cast<int*>(&vertices[hull.m_edges[i].m_vertex])[3] = 0;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092DCA0 XB1.2.1 0x828514E8 PC1.2 0x00785FC0 PC1.1 0x00820BD0 PC1.0 0x00820B50 XB1.0 ?.
void HK_CALL hkGeomConvexHullBuilder::weldXsortedVertices(hkReal weldTolerance, hkArray<hkVector4>& verts, int& numVertices)
{
	hkVector4* source = verts.begin();
	hkVector4* destination = verts.begin();
	int i = verts.getSize() - 1;
	if (i >= 0)
	{
	hkVector4* lastKept = destination - 1;
	do
	{
		hkVector4* check = lastKept;
		while (check >= verts.begin() && !(check->operator()(0) < source->operator()(0) - 0.01f))
		{
			hkVector4 difference;
			difference(0) = (*check)(0) - (*source)(0);
			difference(1) = (*check)(1) - (*source)(1);
			difference(2) = (*check)(2) - (*source)(2);
			difference(3) = (*check)(3) - (*source)(3);
			const hkReal distanceSquared = difference.lengthSquared3();
			if (distanceSquared < weldTolerance)
			{
				goto weld;
			}
			check--;
		}
		hkVector4* d;   // assigned, not initialised: goto weld jumps past it
		d = destination++;
		lastKept++;
		*d = *source;
		continue;
weld:
		for (int j = i - 1; j >= 0; j--)
		{
			const hkVector4& next = source[1];
			hkVector4 forwardDifference;
			forwardDifference(0) = (*check)(0) - next(0);
			forwardDifference(1) = (*check)(1) - next(1);
			forwardDifference(2) = (*check)(2) - next(2);
			forwardDifference(3) = (*check)(3) - next(3);
			const hkReal distanceSquared = forwardDifference.lengthSquared3();
			if (!(distanceSquared < weldTolerance))
			{
				break;
			}
			source++;
			i--;
		}
	} while (source++, --i >= 0);
	}
	numVertices = static_cast<int>(destination - verts.begin());
	verts.setSize(numVertices);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x0092E640 XB1.2.1 0x82851E78 PC1.2 0x00786960 PC1.1 0x00821570 PC1.0 0x008214F0 XB1.0 ?.
void HK_CALL hkGeomConvexHullBuilder::createBevelPlane(const hkVector4& planeNormal, const hkVector4& vertex0, const hkVector4& vertex1, const hkVector4& vertex2, hkArray<hkVector4>& planeEquationsOut)
{
	hkVector4& plane = *planeEquationsOut.expandBy(1);
	hkVector4 lineDir;
	lineDir(0) = vertex0(0) - vertex1(0);
	lineDir(1) = vertex0(1) - vertex1(1);
	lineDir(2) = vertex0(2) - vertex1(2);
	lineDir(3) = vertex0(3) - vertex1(3);
	plane.setCross(planeNormal, lineDir);
	hkVector4 awayDir;
	awayDir(0) = vertex2(0) - vertex1(0);
	awayDir(1) = vertex2(1) - vertex1(1);
	awayDir(2) = vertex2(2) - vertex1(2);
	awayDir(3) = vertex2(3) - vertex1(3);
	const hkReal away = plane.dot3(awayDir);
	if (away > 1e-6f)
	{
		plane.setNeg4(plane);
	}
	const hkReal lengthSquared = plane.lengthSquared3();
	if (lengthSquared > 1e-4f)
	{
		plane.normalize3();
		const hkReal distance = plane.dot3(vertex0);
		plane(3) = -distance;
	}
	else
	{
		planeEquationsOut.setSize(planeEquationsOut.getSize() - 1);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092D400 XB1.2.1 ? PC1.2 0x00785720 PC1.1 0x00820330 PC1.0 0x008202B0 XB1.0 ?.
void HK_CALL hkGeomConvexHullBuilder::getPlaneEquationZaxis(const hkVector4& a, const hkVector4& b, hkVector4& planeEquationOut)
{
	hkVector4 aTob;
	const hkReal dx = a(0) - b(0);
	aTob(0) = dx;
	const hkReal dy = a(1) - b(1);
	aTob(1) = dy;
	aTob(2) = a(2) - b(2);
	aTob(3) = a(3) - b(3);
	if (hkMath::fabs(dx) < 1e-6f && hkMath::fabs(dy) < 1e-6f)
	{
		hkVector4 xAxis;
		xAxis.set(1.0f, 0.0f, 0.0f, 0.0f);
		hkVector4 normal;
		normal.setCross(aTob, xAxis);
		normal.normalize3();
		planeEquationOut = normal;
	}
	else
	{
		aTob.normalize3();
		hkVector4 yAxis;
		yAxis.set(0.0f, 1.0f, 0.0f, 0.0f);
		planeEquationOut.setCross(aTob, yAxis);
		const hkReal lengthSquared = planeEquationOut.lengthSquared3();
		if (lengthSquared < 1.192092896e-07f)
		{
			hkVector4 zAxis;
			zAxis.set(0.0f, 0.0f, 1.0f, 0.0f);
			planeEquationOut.setCross(aTob, zAxis);
		}
		planeEquationOut.normalize3();
	}
}

// Name src: OR PDB. Returns the.
// FUNCTION PC1.2.1 0x0092D8F0 XB1.2.1 ? PC1.2 0x00785C10 PC1.1 0x00820820 PC1.0 0x008207A0 XB1.0 ?.
// Returns the
// pseudo angle (0..8 around the tangent edge) of the vertex measured from the plane.
hkReal HK_CALL hkGeomConvexHullBuilder::getAngleBetweenVertexAndPlane(const hkGeomConvexHullTolerances& tolerances, const hkVector4& vertex, const hkVector4& planeEquation, const hkVector4& tangentStart, const hkVector4& tangentEnd)
{
	hkVector4 relP;
	relP(0) = vertex(0) - tangentStart(0);
	relP(1) = vertex(1) - tangentStart(1);
	relP(2) = vertex(2) - tangentStart(2);
	relP(3) = vertex(3) - tangentStart(3);
	const hkReal lengthSquared = relP.lengthSquared3();
	if (lengthSquared < tolerances.m_degenerate_tolerance)
	{
		return 0.0f;
	}
	relP.normalize3();
	const hkReal planeDistance = planeEquation.dot3(relP);
	const hkReal cosTheta = -planeDistance;
	hkVector4 edge;
	edge(0) = tangentStart(0) - tangentEnd(0);
	edge(1) = tangentStart(1) - tangentEnd(1);
	edge(2) = tangentStart(2) - tangentEnd(2);
	edge(3) = tangentStart(3) - tangentEnd(3);
	hkVector4 normal;
	normal.setCross(edge, planeEquation);
	normal.normalize3();
	const hkReal sinTheta = normal.dot3(relP);
	if (sinTheta * sinTheta + cosTheta * cosTheta < tolerances.m_degenerate_tolerance)
	{
		return 1.70141183e+38f;
	}

	const hkReal tolerance = tolerances.m__tol3;
	const hkReal absCos = hkMath::fabs(cosTheta);
	hkReal angle;
	if (absCos < 1e-6f && hkMath::fabs(sinTheta) < 1e-7f)
	{
		angle = (sinTheta < 0.0f) ? 4.0f : 0.0f;
	}
	else if (hkMath::fabs(sinTheta) < absCos)
	{
		angle = 2.0f - sinTheta / cosTheta;
		angle += (cosTheta < -1e-6f) ? 4.0f : 0.0f;
	}
	else
	{
		angle = cosTheta / sinTheta;
		if (sinTheta < -0.999999f && absCos < 1e-6f)
		{
			angle = 4.0f;
		}
		else
		{
			angle += (sinTheta < -1e-6f) ? 4.0f : 0.0f;
		}
		if (hkMath::fabs(angle) < tolerance)
		{
			angle = 0.0f;
		}
		else
		{
			angle += (sinTheta > 1e-6f && absCos < 1e-7f) ? 8.0f : 0.0f;
		}
	}
	if (angle < -tolerance)
	{
		angle += 8.0f;
	}
	if (angle > 8.0f)
	{
		angle = 0.0f;
	}
	return angle;
}
