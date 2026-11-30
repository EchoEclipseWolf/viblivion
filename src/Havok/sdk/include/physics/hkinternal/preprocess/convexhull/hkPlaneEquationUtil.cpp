// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkPlaneEquationUtil.obj).

#include <hkbase/htl/hkAlgorithm.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/htl/hkArray.h>
#include <hkbase/memory/hkLocalArray.h>
#include <hkbase/types/hkBaseTypes.h>
#include <hkinternal/preprocess/convexhull/hkGeomConvexHullBuilder.h>
#include <hkinternal/preprocess/convexhull/hkPlaneEquationUtil.h>
#include <hkmath/linear/hkVector4.h>
#include <hkmath/linear/hkVector4Util.h>


// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0092B580 XB1.2.1 0x8284EA68 PC1.2 0x007838A0 PC1.1 0x0081E4B0 PC1.0 0x0081E430 XB1.0 ?.
// intersectionLineDir): cross of two plane normals, flipped to face away from the third.
void HK_CALL hkPlaneEquationUtil::calculateIntersectionLine(const hkArray<hkVector4>& planeEquations, int planeAIndex, int planeBIndex, int planeCIndex, hkVector4& intersectionLineDir)
{
    intersectionLineDir.setCross(planeEquations[planeAIndex], planeEquations[planeBIndex]);
    if (intersectionLineDir.dot4xyz1(planeEquations[planeCIndex]) > 0.0f)
    {
        intersectionLineDir.setNeg4(intersectionLineDir);
    }
}


namespace hkAlgorithm
{
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0092B640 XB1.2.1 0x8284EAF0 PC1.2 0x00783960 PC1.1 0x0081E570 PC1.0 0x0081E4F0 XB1.0 ?.
    template void HK_CALL quickSortRecursive<hkVector4, hkBool (HK_CALL*)(hkVector4&, hkVector4&)>(hkVector4*, int, int, hkBool (HK_CALL*)(hkVector4&, hkVector4&));
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0092B760 XB1.2.1 ? PC1.2 0x00783A80 PC1.1 0x0081E690 PC1.0 0x0081E610 XB1.0 ?.
hkResult HK_CALL hkPlaneEquationUtil::findTriPlaneIntersectionPoint(const hkArray<hkVector4>& planeEquations, int planeAIndex, int planeBIndex, int planeCIndex, IntersectionPoint& intersectionPointOut)
{
    hkMatrix3 adjugate;
    adjugate.getColumn(0).setCross(planeEquations[planeBIndex], planeEquations[planeCIndex]);
    adjugate.getColumn(1).setCross(planeEquations[planeCIndex], planeEquations[planeAIndex]);
    adjugate.getColumn(2).setCross(planeEquations[planeAIndex], planeEquations[planeBIndex]);

    const hkReal determinant = adjugate.getColumn(0).dot3(planeEquations[planeAIndex]);
    if (hkMath::fabs(determinant) < 1.1920929e-07f)
    {
        return HK_FAILURE;
    }

    hkVector4 distances;
    distances.set(-planeEquations[planeAIndex](3), -planeEquations[planeBIndex](3), -planeEquations[planeCIndex](3), 0.0f);
    hkVector4 location;
    location._setMul3(adjugate, distances);

    intersectionPointOut.m_planeA = planeAIndex;
    intersectionPointOut.m_planeB = planeBIndex;
    const hkReal reciprocalDeterminant = 1.0f / determinant;
    intersectionPointOut.m_location.setMul4(reciprocalDeterminant, location);
    intersectionPointOut.m_planeC = planeCIndex;
    intersectionPointOut.sort();
    return HK_SUCCESS;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0092B900 XB1.2.1 0x8284ED88 PC1.2 0x00783C20 PC1.1 0x0081E830 PC1.0 0x0081E7B0 XB1.0 ?.
hkResult HK_CALL hkPlaneEquationUtil::findPlanarIntersections(
    const hkVector4& intersectionLineDir,
    const hkArray<hkVector4>& planeEquations,
    int planeAIndex, int planeBIndex,
    IntersectionPoint& upperPointOut,
    IntersectionPoint& lowerPointOut)
{
    upperPointOut.m_planeA = -1;
    upperPointOut.m_planeB = -1;
    upperPointOut.m_planeC = -1;
    lowerPointOut.m_planeA = -1;
    lowerPointOut.m_planeB = -1;
    lowerPointOut.m_planeC = -1;

    bool initialized = false;   // plain bool (hkBool puts the flag in a different stack slot)
    for (int planeIndex = 0; planeIndex < planeEquations.m_size;
         ++planeIndex)
    {
        if (planeIndex != planeAIndex && planeIndex != planeBIndex)
        {
            IntersectionPoint newPoint;
            if (findTriPlaneIntersectionPoint(planeEquations,
                    planeAIndex, planeBIndex, planeIndex, newPoint) == HK_SUCCESS)
            {
                if (!initialized)
                {
                    const float initialDistance = -100000.0f;
                    lowerPointOut.m_location.setAddMul4(newPoint.m_location, intersectionLineDir, initialDistance);
                    upperPointOut.m_location.setNeg4(
                        lowerPointOut.m_location);
                    initialized = true;
                }

                hkVector4 distance;
                distance.setSub4(lowerPointOut.m_location,
                                 newPoint.m_location);
                if (planeEquations[planeIndex].dot3(distance) >
                    -HK_REAL_EPSILON)
                {
                    lowerPointOut.m_location.getQuad() = newPoint.m_location.getQuad();
                    lowerPointOut.m_planeA = newPoint.m_planeA;
                    lowerPointOut.m_planeB = newPoint.m_planeB;
                    lowerPointOut.m_planeC = newPoint.m_planeC;
                }

                distance.setSub4(upperPointOut.m_location,
                                 newPoint.m_location);
                if (planeEquations[planeIndex].dot3(distance) >
                    -HK_REAL_EPSILON)
                {
                    upperPointOut.m_location.getQuad() = newPoint.m_location.getQuad();
                    upperPointOut.m_planeA = newPoint.m_planeA;
                    upperPointOut.m_planeB = newPoint.m_planeB;
                    upperPointOut.m_planeC = newPoint.m_planeC;
                }
            }
        }
    }

    if (upperPointOut.m_planeA == -1)
    {
        const int lowerPlaneA = lowerPointOut.m_planeA;
        if (lowerPlaneA == -1)
            return HK_FAILURE;
        upperPointOut.m_planeA = lowerPointOut.m_planeA;
        upperPointOut.m_planeB = lowerPointOut.m_planeB;
        upperPointOut.m_planeC = lowerPointOut.m_planeC;
    }
    if (lowerPointOut.m_planeA != -1)
        return HK_SUCCESS;

    {
        const int upperPlaneA = upperPointOut.m_planeA;
        if (upperPlaneA != -1)
        {
            lowerPointOut.m_planeA = upperPlaneA;
            lowerPointOut.m_planeB = upperPointOut.m_planeB;
            lowerPointOut.m_planeC = upperPointOut.m_planeC;
            return HK_SUCCESS;
        }
    }

    return HK_FAILURE;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0092BAE0 XB1.2.1 0x8284EF70 PC1.2 0x00783E00 PC1.1 0x0081EA10 PC1.0 0x0081E990 XB1.0 ?.
// vertex, pointsOut, p).
hkBool HK_CALL hkPlaneEquationUtil::isNextIntersectionPoint(const hkVector4& intersectionLineDir, const hkArray<hkVector4>& planeEquations, int planeAIndex, int planeBIndex, hkVector4& vertex, hkArray<IntersectionPoint>& pointsOut)
{
    char result = 0;
    float nearestDistance = 3.402823466e+38F;

    for (int planeIndex = 0; planeIndex < planeEquations.m_size; ++planeIndex)
    {
        if (planeIndex == planeAIndex || planeIndex == planeBIndex)
            continue;

        const float projection = planeEquations[planeIndex].dot3(intersectionLineDir);

        hkVector4 perpendicular;
        perpendicular.setCross(planeEquations[planeIndex], intersectionLineDir);
        float distance = perpendicular.dot3(perpendicular);

        if (projection > 1e-8f)
        {
            vertex(3) = 1.0f;
            const float numerator = -(float)planeEquations[planeIndex].dot4(vertex);
            const float denominator = hkMath::fabs(projection);
            distance = numerator / denominator;
            if (distance < nearestDistance + 1e-4f)
            {
                IntersectionPoint p;
                if (findTriPlaneIntersectionPoint(planeEquations, planeAIndex, planeBIndex, planeIndex, p) == HK_SUCCESS)
                {
                    result = 1;
                    if (hkMath::fabs(distance - nearestDistance) < 1e-4f)
                    {
                        pointsOut.expandOne() = p;
                    }
                    else
                    {
                        pointsOut.clear();
                        pointsOut.expandOne() = p;
                        nearestDistance = distance;
                    }
                }
            }
        }
    }
    hkBool ret;
    ret.m_bool = result;
    return ret;
}

// Name src: OR PDB. Body. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0092BD20 XB1.2.1 0x8284F168 PC1.2 0x00784040 PC1.1 0x0081EC50 PC1.0 0x0081EBD0 XB1.0 ?.
hkResult HK_CALL hkPlaneEquationUtil::getStartingPoint(const hkArray<hkVector4>& planeEquations, int& nearlyParallelPlaneLower, int& nearlyParallelPlaneUpper, IntersectionPoint& lowerPoint, IntersectionPoint& upperPoint)
{
    hkInplaceArray<hkPlaneEqnIndexPair, 32> usedPlaneEquations;

    hkBool found = false;
    while (!found)
    {
        hkPlaneEqnIndexPair usedPlaneEquation;
        usedPlaneEquation.m_first = -1;
        usedPlaneEquation.m_second = -1;
        float bestDot = -3.402823466e+38F;

        for (int lower = 0; lower < planeEquations.m_size; ++lower)
        {
            for (int upper = lower + 1; upper < planeEquations.m_size; ++upper)
            {
                const float dot = planeEquations[lower].dot3(planeEquations[upper]);
                if (dot > bestDot && dot < 0.9f)
                {
                    hkPlaneEqnIndexPair pair;
                    pair.m_first = lower;
                    pair.m_second = upper;
                    if (usedPlaneEquations.indexOf(pair) == -1)
                    {
                        bestDot = dot;
                        nearlyParallelPlaneLower = lower;
                        nearlyParallelPlaneUpper = upper;
                        usedPlaneEquation = pair;
                    }
                }
            }
        }

        if (usedPlaneEquation.m_first == -1)
            return HK_FAILURE;

        usedPlaneEquations.pushBack(usedPlaneEquation);

        hkVector4 intersectionLineDir;
        intersectionLineDir.setCross(planeEquations[nearlyParallelPlaneLower], planeEquations[nearlyParallelPlaneUpper]);

        if (findPlanarIntersections(intersectionLineDir, planeEquations, nearlyParallelPlaneLower, nearlyParallelPlaneUpper, upperPoint, lowerPoint) == HK_FAILURE)
        {
            return HK_FAILURE;
        }

        hkVector4 endpointDirection;
        endpointDirection.setSub4(upperPoint.m_location, lowerPoint.m_location);
        found = intersectionLineDir.dot3(endpointDirection) > -HK_REAL_EPSILON;
    }
    return HK_SUCCESS;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0092C020 XB1.2.1 0x8284F460 PC1.2 0x00784340 PC1.1 0x0081EF50 PC1.0 0x0081EED0 XB1.0 ?.
// next2).
void HK_CALL hkPlaneEquationUtil::walkAlongEdge(VisitedEdge& v, const hkArray<hkVector4>& planeEquations, hkArray<VisitedEdge>& visitedEdges, hkArray<hkVector4>& vertexCloudOut)
{
    if (visitedEdges.indexOf(v) != -1)
        return;

    visitedEdges.expandOne() = v;

    hkArray<IntersectionPoint> nextPoints;
    if (isNextIntersectionPoint(v.m_intersectionLineDir, planeEquations, v.m_planeA, v.m_planeB, v.m_fromPoint->m_location, nextPoints))
    {
        vertexCloudOut.pushBack(nextPoints[0].m_location);

        for (int pointIndex = 0; pointIndex < nextPoints.m_size; ++pointIndex)
        {
            VisitedEdge next1;
            next1.m_planeA = nextPoints[pointIndex].m_planeA;
            next1.m_planeB = nextPoints[pointIndex].m_planeC;
            next1.m_fromPoint = &nextPoints[pointIndex];
            calculateIntersectionLine(planeEquations, nextPoints[pointIndex].m_planeA, nextPoints[pointIndex].m_planeC, nextPoints[pointIndex].m_planeB, next1.m_intersectionLineDir);
            walkAlongEdge(next1, planeEquations, visitedEdges, vertexCloudOut);

            VisitedEdge next2;
            next2.m_planeA = nextPoints[pointIndex].m_planeB;
            next2.m_planeB = nextPoints[pointIndex].m_planeC;
            next2.m_fromPoint = &nextPoints[pointIndex];
            calculateIntersectionLine(planeEquations, nextPoints[pointIndex].m_planeB, nextPoints[pointIndex].m_planeC, nextPoints[pointIndex].m_planeA, next2.m_intersectionLineDir);
            walkAlongEdge(next2, planeEquations, visitedEdges, vertexCloudOut);
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0092C240 XB1.2.1 0x8284F6E0 PC1.2 0x00784560 PC1.1 0x0081F170 PC1.0 0x0081F0F0 XB1.0 ?.
// nearlyParallelPlanes, upperPoint, planeEquations, lower2, upper2, lower1, upper1, visitedEdges, startEdge, newNumVertices).
hkResult HK_CALL hkPlaneEquationUtil::getConvexVerticesFromPlaneEquations(const hkArray<hkVector4>& planeEquationsIn, hkArray<hkVector4>& vertexCloudOut)
{
    HK_TIMER_BEGIN("planesToVerts", HK_NULL);

    IntersectionPoint lowerPoint;
    int nearlyParallelPlanes[2];
    IntersectionPoint upperPoint;
    hkLocalArray<hkVector4> planeEquations(planeEquationsIn.m_size);
    planeEquations.m_size = planeEquationsIn.m_size;
    for (int i = 0; i < planeEquations.m_size; ++i)
        planeEquations[i] = planeEquationsIn[i];
    hkAlgorithm::quickSort(planeEquations.begin(), planeEquations.getSize(), hkGeomConvexHullBuilder::vectorLessAndMergeCoordinates);

    if (getStartingPoint(planeEquations, nearlyParallelPlanes[0], nearlyParallelPlanes[1], lowerPoint, upperPoint) == HK_FAILURE)
    {
        HK_TIMER_END();
        return HK_FAILURE;
    }

    {
    hkInplaceArray<VisitedEdge, 128> visitedEdges;
    vertexCloudOut.expandOne() = upperPoint.m_location;
    vertexCloudOut.expandOne() = lowerPoint.m_location;

    VisitedEdge startEdge;
    startEdge.m_planeA = upperPoint.m_planeA;
    startEdge.m_planeB = upperPoint.m_planeB;
    visitedEdges.m_data[visitedEdges.m_size++] = startEdge;

    {
        hkPlaneEquationUtil::VisitedEdge edge;
        edge.m_planeA = lowerPoint.m_planeA;
        edge.m_planeB = lowerPoint.m_planeC;
        edge.m_fromPoint = &lowerPoint;
        hkPlaneEquationUtil::calculateIntersectionLine(planeEquations, lowerPoint.m_planeA, lowerPoint.m_planeC, lowerPoint.m_planeB, edge.m_intersectionLineDir);
        hkPlaneEquationUtil::walkAlongEdge(edge, planeEquations, visitedEdges, vertexCloudOut);
    }
    {
        hkPlaneEquationUtil::VisitedEdge edge;
        edge.m_planeA = lowerPoint.m_planeB;
        edge.m_planeB = lowerPoint.m_planeC;
        edge.m_fromPoint = &lowerPoint;
        hkPlaneEquationUtil::calculateIntersectionLine(planeEquations, lowerPoint.m_planeB, lowerPoint.m_planeC, lowerPoint.m_planeA, edge.m_intersectionLineDir);
        hkPlaneEquationUtil::walkAlongEdge(edge, planeEquations, visitedEdges, vertexCloudOut);
    }
    {
        hkPlaneEquationUtil::VisitedEdge edge;
        edge.m_planeA = upperPoint.m_planeA;
        edge.m_planeB = upperPoint.m_planeC;
        edge.m_fromPoint = &upperPoint;
        hkPlaneEquationUtil::calculateIntersectionLine(planeEquations, upperPoint.m_planeA, upperPoint.m_planeC, upperPoint.m_planeB, edge.m_intersectionLineDir);
        hkPlaneEquationUtil::walkAlongEdge(edge, planeEquations, visitedEdges, vertexCloudOut);
    }
    {
        hkPlaneEquationUtil::VisitedEdge edge;
        edge.m_planeA = upperPoint.m_planeB;
        edge.m_planeB = upperPoint.m_planeC;
        edge.m_fromPoint = &upperPoint;
        hkPlaneEquationUtil::calculateIntersectionLine(planeEquations, upperPoint.m_planeB, upperPoint.m_planeC, upperPoint.m_planeA, edge.m_intersectionLineDir);
        hkPlaneEquationUtil::walkAlongEdge(edge, planeEquations, visitedEdges, vertexCloudOut);
    }
    }

    hkVector4* input = vertexCloudOut.m_data;
    hkVector4* output = vertexCloudOut.m_data;
    for (int vertexIndex = vertexCloudOut.m_size - 1; vertexIndex >= 0; --vertexIndex, ++input)
    {
        bool outside = false;
        for (int planeIndex = 0; planeIndex < planeEquations.m_size; ++planeIndex)
        {
            if (planeEquations[planeIndex].dot4xyz1(*input) > 1e-5f)
            {
                outside = true;
                break;
            }
        }
        if (!outside)
            *output++ = *input;
    }
    vertexCloudOut.setSize(int(output - vertexCloudOut.m_data));

    hkAlgorithm::quickSort(vertexCloudOut.begin(), vertexCloudOut.getSize(), hkGeomConvexHullBuilder::vectorLessAndMergeCoordinates);
    {
    int newNumVertices;
    hkGeomConvexHullBuilder::weldXsortedVertices(0.00002f, vertexCloudOut, newNumVertices);
    }

    HK_TIMER_END();
    return HK_SUCCESS;
}
