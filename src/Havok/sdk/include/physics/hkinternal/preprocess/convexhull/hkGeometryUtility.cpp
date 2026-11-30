// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkGeometryUtility.obj).
// Public wrappers over the hull builder.

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkinternal/preprocess/convexhull/hkGeomConvexHullBuilder.h>
#include <hkinternal/preprocess/convexhull/hkGeometryUtility.h>
#include <hkinternal/preprocess/convexhull/hkPlaneEquationUtil.h>
#include <hkmath/basetypes/hkGeometry.h>

void HK_CALL getConvexHullFromStriding(const hkStridedVertices& vertices, hkGeomHull& hull, hkArray<hkVector4>& usedVertices, hkGeomConvexHullMode mode);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F1ED0 XB1.2.1 0x8280EEE0 PC1.2 0x0074A100 PC1.1 0x007D8920 PC1.0 0x007D88D0 XB1.0 ?.
void HK_CALL getConvexHullFromStriding(const hkStridedVertices& stridedVertices, hkGeomHull& hull, hkArray<hkVector4>& usedVertices, hkGeomConvexHullMode mode)
{
	if (stridedVertices.m_striding == sizeof(hkVector4) && (reinterpret_cast<hkUint32>(stridedVertices.m_vertices) & 15) == 0)
	{
		hkGeomConvexHullBuilder::generateConvexHull(reinterpret_cast<const hkVector4*>(stridedVertices.m_vertices), stridedVertices.m_numVertices, hull, usedVertices, mode);
		return;
	}
	hkArray<hkVector4> vertices;
	const int stride = stridedVertices.m_striding / 4;
	for (int i = 0; i < stridedVertices.m_numVertices; i++)
	{
		const int n = vertices.getSize();
		vertices.setSize(n + 1);
		hkVector4& v = vertices[n];
		v(0) = stridedVertices.m_vertices[i * stride + 0];
		v(1) = stridedVertices.m_vertices[i * stride + 1];
		v(2) = stridedVertices.m_vertices[i * stride + 2];
	}
	hkGeomConvexHullBuilder::generateConvexHull(vertices.begin(), stridedVertices.m_numVertices, hull, usedVertices, mode);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F2010 XB1.2.1 0x8280F038 PC1.2 0x0074A240 PC1.1 0x007D8A60 PC1.0 0x007D8A10 XB1.0 ?.
void HK_CALL hkGeometryUtility::createConvexGeometry(const hkStridedVertices& vertices, hkGeometry& geometry, hkArray<hkVector4>& planeEquations, hkGeomConvexHullMode mode)
{
	HK_TIMER_BEGIN_LIST("CreateConvex", "Hull");
	hkGeomHull hull;
	getConvexHullFromStriding(vertices, hull, geometry.m_vertices, mode);
	hkGeomConvexHullBuilder::buildGeometry(hull, geometry);

	HK_TIMER_SPLIT_LIST("planes");
	hkGeomConvexHullTolerances tolerances;
	tolerances.m_postFilter = true;
	tolerances.m_accurateButSlow = (mode == HK_GEOM_CONVEXHULL_MODE_ACCURATE_BUT_SLOW);
	tolerances.m_weld_tolerance = 2e-5f;
	tolerances.m_degenerate_tolerance = 4e-6f;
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
	hkGeomConvexHullBuilder::buildPlaneEquations(tolerances, hull, geometry.m_vertices, planeEquations);

	HK_TIMER_END_LIST();
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x008F21E0 XB1.2.1 0x8280F270 PC1.2 0x0074A410 PC1.1 0x007D8C30 PC1.0 0x007D8BE0 XB1.0 ?.
void HK_CALL hkGeometryUtility::createConvexGeometry(const hkStridedVertices& stridedVertsIn, hkGeometry& geometryOut, hkGeomConvexHullMode planeEquationsOut)
{
	hkGeomHull hull;
	getConvexHullFromStriding(stridedVertsIn, hull, geometryOut.m_vertices, planeEquationsOut);
	hkGeomConvexHullBuilder::buildGeometry(hull, geometryOut);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F1EC0 XB1.2.1 ? PC1.2 0x0074A0F0 PC1.1 0x007D8910 PC1.0 0x007D88C0 XB1.0 ?.
void HK_CALL hkGeometryUtility::createVerticesFromPlaneEquations(const hkArray<hkVector4>& planeEquationsIn, hkArray<hkVector4>& vertsOut)
{
	hkPlaneEquationUtil::getConvexVerticesFromPlaneEquations(planeEquationsIn, vertsOut);
}
