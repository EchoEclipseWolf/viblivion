// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkGeomConvexHullTester.obj).
// Validity checks on a built hull.
#ifndef HK_INTERNAL_PREPROCESS_CONVEXHULL_HKGEOMCONVEXHULLTESTER_H
#define HK_INTERNAL_PREPROCESS_CONVEXHULL_HKGEOMCONVEXHULLTESTER_H
#include <hkbase/hkBase.h>
#include <hkinternal/preprocess/convexhull/hkGeomConvexHullBuilder.h>
#include <hkmath/hkMath.h>

// Type location src: TDU PDB.
class hkGeomConvexHullTester
{
public:
    /* marks the shared edges of two hull triangles; false when an edge is shared a second time */
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009512F0 XB1.2.1 0x8287E3D0 PC1.2 0x007A9650 PC1.1 0x008442E0 PC1.0 0x008441E0 XB1.0 ?.
    static hkBool HK_CALL isValidPlanarHull(hkArray<hkVector4>& planeEquations, hkGeomHull& hull, hkArray<hkVector4>& vertices, hkArray<hkVector4>& hullPlanes, hkArray<hkGeomConvexHullBuilder::PlaneAndPoints>& planes, hkReal tolerance);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009513F0 XB1.2.1 0x8287E520 PC1.2 0x007A9750 PC1.1 0x008443E0 PC1.0 0x008442E0 XB1.0 ?.
    static hkBool HK_CALL isValidNonPlanarHull(hkArray<hkVector4>& planeEquations, hkGeomHull& hull, hkArray<hkVector4>& vertices, hkArray<hkVector4>& hullPlanes, hkArray<hkGeomConvexHullBuilder::PlaneAndPoints>& planes, hkReal tolerance);
    static hkBool HK_CALL isValidHull(const hkGeomConvexHullTolerances& tolerances, const hkVector4* planeEquations, int numPlaneEquations, hkGeomHull& hull, hkArray<hkVector4>& vertices);
    static hkBool HK_CALL checkPlaneEquations(hkArray<hkVector4>& initialVerts, hkArray<hkVector4>& usedVertices, hkArray<hkVector4>& planeEquations, hkReal tolerance);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x009510E0 XB1.2.1 0x8287E0B0 PC1.2 0x007A9440 PC1.1 0x008440D0 PC1.0 0x00843FD0 XB1.0 ?.
    static hkBool HK_CALL findSameEdges(const hkGeomConvexHullBuilder::PlaneAndPoints& a, const hkGeomConvexHullBuilder::PlaneAndPoints& b, hkBool& edge0Shared, hkBool& edge1Shared, hkBool& edge2Shared);
};

#endif
