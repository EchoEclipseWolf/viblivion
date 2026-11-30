// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkinternal/preprocess/convexhull/hkGeometryUtility.h).
#ifndef HK_SDK_HKINTERNAL_PREPROCESS_CONVEXHULL_HKGEOMETRYUTILITY_H
#define HK_SDK_HKINTERNAL_PREPROCESS_CONVEXHULL_HKGEOMETRYUTILITY_H
#include <hkbase/hkBase.h>
#include <hkmath/basetypes/hkGeometry.h>
#include <hkmath/basetypes/hkStridedVertices.h>
#include <hkmath/hkMath.h>

// Name + values src: OR PDB.
// Type location src: inferred.
enum hkGeomConvexHullMode { HK_GEOM_CONVEXHULL_MODE_INVALID = 0, HK_GEOM_CONVEXHULL_MODE_FAST = 1, HK_GEOM_CONVEXHULL_MODE_ACCURATE_BUT_SLOW = 2, HK_GEOM_CONVEXHULL_MODE_MAX_ID = 3 };

// Type location src: FNV PDB.
class hkGeometryUtility
{
public:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008F1EC0 XB1.2.1 ? PC1.2 0x0074A0F0 PC1.1 0x007D8910 PC1.0 0x007D88C0 XB1.0 ?.
    static void HK_CALL createVerticesFromPlaneEquations(const hkArray<hkVector4>& planeEquationsIn, hkArray<hkVector4>& vertsOut);
    // Name src: OR PDB. Args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x008F21E0 XB1.2.1 0x8280F270 PC1.2 0x0074A410 PC1.1 0x007D8C30 PC1.0 0x007D8BE0 XB1.0 ?.
    static void HK_CALL createConvexGeometry(const hkStridedVertices& vertices, hkGeometry& geometry, hkGeomConvexHullMode mode);
    // Also returns the hull plane equations.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F2010 XB1.2.1 0x8280F038 PC1.2 0x0074A240 PC1.1 0x007D8A60 PC1.0 0x007D8A10 XB1.0 ?.
    static void HK_CALL createConvexGeometry(const hkStridedVertices& vertices, hkGeometry& geometry, hkArray<hkVector4>& planeEquations, hkGeomConvexHullMode mode);
};

#endif
