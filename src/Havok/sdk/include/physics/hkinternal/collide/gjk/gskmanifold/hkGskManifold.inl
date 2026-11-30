// File src: inferred.
// Inline manifold setup shared by the GSK agents.
#ifndef HK_GSK_MANIFOLD_INL
#define HK_GSK_MANIFOLD_INL

#include <hkinternal/collide/gjk/gskmanifold/hkGskManifold.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkmath/linear/hkVector4Util.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
extern "C" HK_FORCE_INLINE void HK_CALL hkGskManifold_init(const hkGskManifold& manifold, const hkVector4& masterNormal,
    const hkCdBody& bodyA, const hkCdBody& bodyB, hkReal keepContactMaxDist, hkGskManifoldWork& work)
{
    work.m_keepContact = keepContactMaxDist;
    const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(bodyA.getShape());
    const hkConvexShape* shapeB = static_cast<const hkConvexShape*>(bodyB.getShape());
    work.m_radiusA = shapeA->getRadius();
    work.m_radiusB = shapeB->getRadius();
    const hkReal radiusSum = work.m_radiusA + work.m_radiusB + work.m_keepContact;
    work.m_radiusSumSqrd = radiusSum * radiusSum;
    work.m_masterNormal = masterNormal;

    if (manifold.m_numContactPoints)
    {
        const hkUint16* vertexIds = manifold.getVertexIds();
        shapeA->convertVertexIdsToVertices(vertexIds, manifold.m_numVertsA, work.m_vertices);
        hkVector4Util::transformPoints(bodyA.getTransform(), work.m_vertices, manifold.m_numVertsA, work.m_vertices);

        hkCdVertex* verticesB = work.m_vertices + manifold.m_numVertsA;
        shapeB->convertVertexIdsToVertices(vertexIds + manifold.m_numVertsA, manifold.m_numVertsB, verticesB);
        hkVector4Util::transformPoints(bodyB.getTransform(), verticesB, manifold.m_numVertsB, verticesB);
    }
}

#endif
