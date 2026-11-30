// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkGsk.obj).
// The per-query GJK working set built from a hkGskCache (support vertex counts and the vertex lists of both shapes).
// Only the pieces the predictive agent3 separating-normal callback uses are declared; the member names are recovery
// labels.
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_GJK_HKGSK_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_GJK_HKGSK_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkinternal/collide/gjk/hkGskCache.h>
#include <hkcollide/shape/hkCdVertex.h>
#include <hkinternal/collide/util/hkCollideTriangleUtil.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
class hkTransform;

// Closest-distance result of hkGsk::convertFeatureToClosestDistance.
// Type location src: inferred.
enum hkGskStatus
{
    HK_GSK_OK = 0,
    HK_GSK_PD_HEURISTIC_SAMPLING = 1,
    HK_GSK_PD_OUT_OF_MEMORY = 2,
    HK_GSK_PD_UNSOLVABLE = 3,
    HK_GSK_PENETRATING = 4
};

// Type location src: FNV PDB.
struct hkGskOut
{
    hkVector4 m_normalInA;  // +0x00. Name src: FNV PDB
    hkVector4 m_pointAinA;  // +0x10. Name src: FNV PDB
    hkReal m_distance;  // +0x20. Name src: inferred
    hkReal m_featureWeight;  // +0x24 (1 for a single A vertex, 0 for a single B vertex, 0.5 otherwise). Name src: inferred
};

HK_CLASSALIGN16(class) hkGsk
{
public:
    // Result of processEdgeTriangle ( ). Name src: TH1 PDB.
    // Type location src: inferred.
    enum NextCase
    {
        NEXT_IS_BREAK = 0,
        NEXT_IS_PENETRATION = 1,
        NEXT_IS_EDGE_EDGE = 2
    };
    // Name src: TH1 PDB.
    // Type location src: inferred.
    enum SupportTypes
    {
        BUILD_NEG_SUPPORT = -1,
        BUILD_NO_SUPPORT = 0,
        BUILD_POS_SUPPORT = 1
    };
    // Name src: TH1 PDB.
    // Type location src: inferred.
    enum SupportState
    {
        SUPPORT_CHANGED = 0,
        DONT_CALL_GET_SUPPORTING_VERTEX_A = 1,
        DONT_CALL_GET_SUPPORTING_VERTEX_B = -1
    };

    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkGsk() { m_doNotHandlePenetration = false; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void init(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkGskCache& cache);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkGsk(const hkGskCache* cache)
    {
        m_doNotHandlePenetration = false;
        m_dimA = (signed char)cache->m_dimA;
        m_dimB = (signed char)cache->m_dimB;
        m_maxDimA = (signed char)cache->m_maxDimA;
        m_maxDimB = (signed char)cache->m_maxDimB;
        m_featureChange = 0;
    }
    // Input of the static getClosestPoint. Name src: TDU PDB.
    // Type location src: inferred.
    struct GetClosesetPointInput
    {
        const hkTransform* m_aTb;  // +0x00. Name src: FNV PDB
        const hkTransform* m_transformA;  // +0x04. Name src: FNV PDB
        const hkConvexShape* m_shapeA;  // +0x08. Name src: FNV PDB
        const hkConvexShape* m_shapeB;  // +0x0C. Name src: FNV PDB
        hkReal m_collisionTolerance;  // +0x10. Name src: FNV PDB
    };
    static hkResult HK_CALL getClosestPoint(const GetClosesetPointInput& input, hkGskCache& cache, hkVector4& separatingNormalOut, hkVector4& pointOnBOut);  // 0x0093D4A0
    hkGskStatus getClosestFeature(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb, hkVector4& separatingNormalOut);  // 0x0093C690
    void handlePenetration(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb);  // 0x0093C350
    int checkTriangleBoundaries(const hkVector4& a, hkVector4* b, int checkSupport);  // 0x0093B000
    NextCase processEdgeTriangle(hkVector4* vertexA, hkVector4* vertexB, int& dimA, int& dimB, hkBool comingFromEdgeEdge, int supportType);  // 0x0093B220
    void reduceDimensionExtended();  // 0x0093B7D0
    void exitAndExportCacheImpl(hkGskCache& cache);  // 0x0093B660
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void exitAndExportCache(hkGskCache& cache)
    {
        if (m_featureChange)
        {
            exitAndExportCacheImpl(cache);
        }
    }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setFeatureChange(int featureChange) { m_featureChange = featureChange; }
    void convertFeatureToClosestDistance(const hkVector4& feature, hkGskOut& out);  // 0x0093B740
    // Name src: TH1 PDB.
    int m_dimA;  // +0x00
    int m_dimB;  // +0x04
    int m_maxDimA;  // +0x08
    int m_maxDimB;  // +0x0C
    bool m_doNotHandlePenetration;  // +0x10
    int m_featureChange;  // +0x14
    hkCdVertex m_verticesA[4];  // +0x20
    hkVector4 m_dummy[4];  // +0x60 (parallel array of the vertex slots; swapped together with m_verticesA by the generic edge/triangle code)
    hkVector4 m_verticesBinA[4];  // +0xA0
    hkCdVertex m_verticesBinB[4];  // +0xE0
    hkVector4 m_support;  // +0x120 (w = distance)
    hkCollideTriangleUtil::ClosestLineSegLineSegResult m_closestLineLineResult;  // +0x130
    hkVector4 m_checkTriangleDots;  // +0x160
    int m_supportState;  // +0x170
    int m_lastDimB;  // +0x174
};

// Name src: Havok.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkGsk::init(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkGskCache& cache)
{
    m_dimA = (signed char)cache.m_dimA;
    m_dimB = (signed char)cache.m_dimB;
    m_maxDimA = (signed char)cache.m_maxDimA;
    m_maxDimB = (signed char)cache.m_maxDimB;
    m_featureChange = 0;
    shapeA->convertVertexIdsToVertices(cache.m_vertices, m_dimA, m_verticesA);
    shapeB->convertVertexIdsToVertices(&cache.m_vertices[m_dimA], m_dimB, m_verticesBinB);
}

#endif
