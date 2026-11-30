// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkGeomConvexHullTester.obj).

#include <hkinternal/preprocess/convexhull/hkGeomConvexHullTester.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x009510E0 XB1.2.1 0x8287E0B0 PC1.2 0x007A9440 PC1.1 0x008440D0 PC1.0 0x00843FD0 XB1.0 ?.
hkBool hkGeomConvexHullTester::findSameEdges(const hkGeomConvexHullBuilder::PlaneAndPoints& a, const hkGeomConvexHullBuilder::PlaneAndPoints& b, hkBool& edge0Shared, hkBool& edge1Shared, hkBool& edge2Shared)
{
	const int a0 = a.m_v0->m_vertex;
	const int a1 = a.m_v1->m_vertex;
	const int a2 = a.m_v2->m_vertex;
	const int b0 = b.m_v0->m_vertex;
	const int b1 = b.m_v1->m_vertex;
	const int b2 = b.m_v2->m_vertex;
	hkBool result = true;
	if (a0 == b0)
	{
		if (a1 == b1 || a1 == b2)
		{
		    if (edge0Shared)
		    {
		    	result = false;
		    }
		    edge0Shared = true;
		}
		if (a2 == b1 || a2 == b2)
		{
		    if (edge1Shared)
		    {
		    	result = false;
		    }
		    edge1Shared = true;
		}
	}
	if (a0 == b1)
	{
		if (a1 == b2)
		{
		    if (edge0Shared)
		    {
		    	result = false;
		    }
		    edge0Shared = true;
		}
		if (a2 == b2)
		{
		    if (edge1Shared)
		    {
		    	result = false;
		    }
		    edge1Shared = true;
		}
	}
	if ((a1 == b0 && (a2 == b1 || a2 == b2)) || (a1 == b1 && a2 == b2))
	{
		if (edge2Shared)
		{
			result = false;
		}
		edge2Shared = true;
	}
	return result;
}

// Name src: OR PDB. True while every point of both sets lies below every plane.
// FUNCTION PC1.2.1 0x009511B0 XB1.2.1 0x8287E218 PC1.2 0x007A9510 PC1.1 0x008441A0 PC1.0 0x008440A0 XB1.0 ?.
// True while every point of both sets lies below every plane.
hkBool hkGeomConvexHullTester::checkPlaneEquations(hkArray<hkVector4>& pointsA, hkArray<hkVector4>& pointsB, hkArray<hkVector4>& planes, hkReal tolerance)
{
	hkBool ok = true;
	for (int i = 0; ok && i < planes.getSize(); i++)
	{
		for (int j = 0; ok && j < pointsA.getSize(); j++)
		{
			hkReal d = planes[i].dot4xyz1(pointsA[j]);
			ok = ok && d < tolerance;
		}
		for (int k = 0; ok && k < pointsB.getSize(); k++)
		{
			ok = ok && hkReal(planes[i].dot4xyz1(pointsB[k])) < tolerance;
		}
	}
	return ok;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009512F0 XB1.2.1 0x8287E3D0 PC1.2 0x007A9650 PC1.1 0x008442E0 PC1.0 0x008441E0 XB1.0 ?.
hkBool hkGeomConvexHullTester::isValidPlanarHull(hkArray<hkVector4>& planeEquations, hkGeomHull& hull, hkArray<hkVector4>& vertices, hkArray<hkVector4>& hullPlanes, hkArray<hkGeomConvexHullBuilder::PlaneAndPoints>& planes, hkReal tolerance)
{
	hkBool ok = checkPlaneEquations(planeEquations, vertices, hullPlanes, tolerance) != false;
	hkBool edge0;
	hkBool edge1;
	hkBool edge2;
	for (int i = 0; i < planes.getSize(); i++)
	{
		edge0 = false;
		edge1 = false;
		edge2 = false;
		for (int j = 0; j < planes.getSize(); j++)
		{
			if (j != i)
			{
				findSameEdges(planes[i], planes[j], edge0, edge1, edge2);
			}
		}
		ok = ok && edge0 && edge1 && edge2;
	}
	return ok;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009513F0 XB1.2.1 0x8287E520 PC1.2 0x007A9750 PC1.1 0x008443E0 PC1.0 0x008442E0 XB1.0 ?.
hkBool hkGeomConvexHullTester::isValidNonPlanarHull(hkArray<hkVector4>& planeEquations, hkGeomHull& hull, hkArray<hkVector4>& vertices, hkArray<hkVector4>& hullPlanes, hkArray<hkGeomConvexHullBuilder::PlaneAndPoints>& planes, hkReal tolerance)
{
	hkBool ok = checkPlaneEquations(planeEquations, vertices, hullPlanes, tolerance) != false;
	for (int i = 0; i < planes.getSize(); i++)
	{
		hkBool valid = ok && planes[i].m_v0->m_vertex != planes[i].m_v1->m_vertex && planes[i].m_v1->m_vertex != planes[i].m_v2->m_vertex;
		hkBool edge0 = false;
		hkBool edge1 = false;
		hkBool edge2 = false;
		for (int j = 0; j < planes.getSize(); j++)
		{
			if (j != i)
			{
				valid = valid
					&& !(planes[i].m_v0->m_vertex == planes[j].m_v0->m_vertex && planes[i].m_v1->m_vertex == planes[j].m_v1->m_vertex && planes[i].m_v2->m_vertex == planes[j].m_v2->m_vertex
						&& planes[i].m_planeEquation.equals4(planes[j].m_planeEquation))
					&& findSameEdges(planes[i], planes[j], edge0, edge1, edge2);
			}
		}
		ok = valid && edge0 && edge1 && edge2;
	}
	int numVertices = vertices.getSize();
	if (numVertices > 2)
	{
		ok = ok && planes.getSize() - hull.m_edges.getSize() / 2 + numVertices - 2 == 0;
	}
	return ok;
}

// Name src: OR PDB. Rebuilds the plane equations of the hull and checks them against the given ones,.
// FUNCTION PC1.2.1 0x009515C0 XB1.2.1 0x8287E8C0 PC1.2 0x007A9920 PC1.1 0x008445B0 PC1.0 0x008444B0 XB1.0 ?.
// Rebuilds the plane equations of the hull and checks them against the given ones, optionally in unit-cube space.
// Name src: Godfather PDB.
hkBool hkGeomConvexHullTester::isValidHull(const hkGeomConvexHullTolerances& tolerances, const hkVector4* planeEquations, int numPlaneEquations, hkGeomHull& hull, hkArray<hkVector4>& vertices)
{
    hkBool isPlanar = false;
    hkArray<hkGeomConvexHullBuilder::PlaneAndPoints> planes;
    hkArray<hkVector4> hullPlanes;
    hkArray<hkVector4> planeEquationsCopy;
    hkReal tolerance = tolerances.m_coplanar_tolerance;
    for (int i = 0; i < numPlaneEquations; i++)
    {
        planeEquationsCopy.pushBack(planeEquations[i]);
    }

    hkVector4 vertexExtents;
    hkVector4 vertexCenter;
    hkVector4 planeExtents;
    hkVector4 planeCenter;
    if (tolerances.m_runConvertToUnitCube)
    {
        hkGeomConvexHullBuilder::convertToUnitCube(vertices, vertexExtents, vertexCenter);
        hkGeomConvexHullBuilder::convertToUnitCube(planeEquationsCopy, planeExtents, planeCenter);
    }

    hkVector4 centre;
    hkBool result = true;
    hkGeomConvexHullBuilder::buildPlaneEquations(tolerances, hull, vertices, centre, isPlanar, hullPlanes, planes);
    if (isPlanar)
    {
        result = isValidPlanarHull(planeEquationsCopy, hull, vertices, hullPlanes, planes, tolerance);
    }
    else
    {
        result = isValidNonPlanarHull(planeEquationsCopy, hull, vertices, hullPlanes, planes, tolerance);
    }

    if (tolerances.m_runConvertToUnitCube)
    {
        hkGeomConvexHullBuilder::convertFromUnitCube(vertices, vertexExtents, vertexCenter);
        hkGeomConvexHullBuilder::convertFromUnitCube(planeEquationsCopy, planeExtents, planeCenter);
    }
    return result;
}
