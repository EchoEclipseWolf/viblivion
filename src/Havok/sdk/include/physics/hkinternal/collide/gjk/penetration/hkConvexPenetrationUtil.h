// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkConvexPenetrationUtil.obj).
// Name src: TDU PDB findBestProjection, tryToExpandPolytope, case0To1 / case1To2 / case3To4,
// calculatePenetrationDepth, randomVector.
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_GJK_HKCONVEXPENETRATIONUTIL_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_GJK_HKCONVEXPENETRATIONUTIL_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/hkCdVertex.h>
#include <hkinternal/collide/gjk/hkGsk.h>
#include <hkinternal/collide/gjk/penetration/hkWingedEdge.h>

class hkConvexShape;

HK_CLASSALIGN16(class) hkConvexPenetrationUtil
{
public:
    void init(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb, hkReal epsTol, hkCdVertex* pointsAinA, hkCdVertex* pointsBinB, hkVector4* simplex, int* simplexSize);
    void getPointForSimplex(const hkVector4& direction, hkWingedEdge::Vertex& result);
    void findBestProjection(const hkVector4& direction, const hkVector4& from, hkWingedEdge::Vertex& result, hkReal& bestDistanceOut);
    void convertResultToFeature(hkWingedEdge& we, hkWingedEdge::Triangle* triangle, hkGskOut& output);
    hkResult tryToExpandPolytope(hkWingedEdge& we, hkWingedEdge::Triangle* nearestTriangle, hkWingedEdge::Vertex* newVertex, hkGskStatus& failureReason);
    hkResult builtTetrahedron(hkGskOut& output, hkGskStatus& status);
    hkGskStatus calculatePenetrationDepth(hkGskOut& output);
    static void HK_CALL randomVector(int seed, hkReal min, hkReal max, hkVector4& vecOut);

protected:
    hkBool case0To1(hkGskOut& output);
    void case1To2();
    void case2To3();
    hkResult case3To4(const hkVector4& normal);

public:
    hkTransform m_aTb;                  // +0x00
    hkVector4 m_epsTol;                 // +0x40 (epsTol in all lanes)
    hkReal m_epsTolSqrd;                // +0x50
    const hkConvexShape* m_shapeA;      // +0x54
    const hkConvexShape* m_shapeB;      // +0x58
    int m_backupTries;                  // +0x5C
    hkCdVertex* m_pointsAinA;           // +0x60
    hkCdVertex* m_pointsBinB;           // +0x64
    hkVector4* m_simplex;               // +0x68
    int* m_simplexSize;                 // +0x6C
};


// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00952B90 XB1.2.1 0x828803D8 PC1.2 0x007AAEF0 PC1.1 0x00845B80 PC1.0 0x00845A80 XB1.0 ?.
hkGskStatus HK_CALL hkCalculatePenetrationDepth(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& btoa, hkReal epsTol, hkCdVertex* pointsAinA, hkCdVertex* pointsBinB, hkVector4* simplex, int* simplexSize, hkGskOut& output);

#endif
