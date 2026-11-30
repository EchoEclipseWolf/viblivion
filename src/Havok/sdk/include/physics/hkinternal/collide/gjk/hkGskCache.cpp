// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkGskCache.obj).

#include <hkmath/linear/hkVector4Util.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkcollide/shape/hkCdVertex.h>
#include <hkcollide/shape/Triangle/hkTriangleShape.h>
#include <hkinternal/collide/gjk/hkGskCache.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0093EE40 XB1.2.1 0x828689B8 PC1.2 0x00797160 PC1.1 0x00831D70 PC1.0 0x00831CF0 XB1.0 ?.
void hkGskCache::init(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& bToA)
{
    hkVector4 centreA; shapeA->getFirstVertex(centreA);
    hkVector4 centreB; shapeB->getFirstVertex(centreB);
    hkVector4 centreBinA; centreBinA.setTransformedPos(bToA, centreB);
    hkVector4 dir; dir.setSub4(centreBinA, centreA);
    hkCdVertex vA; shapeA->getSupportingVertex(dir, vA);
    m_vertices[0] = hkUint16(vA.getId());
    dir.setSub4(centreBinA, vA);
    hkVector4 dirInB; dirInB.setRotatedInverseDir(bToA.getRotation(), dir);
    dirInB.setNeg4(dirInB);
    hkCdVertex vB; shapeB->getSupportingVertex(dirInB, vB);
    m_vertices[1] = hkUint16(vB.getId());
    m_vertices[2] = 0xffff;
    m_vertices[3] = 0xffff;
    m_dimA = 1;
    m_dimB = 1;
    m_maxDimA = (hkUint8)const_cast<hkConvexShape*>(shapeA)->getNumVertices();
    m_maxDimB = (hkUint8)const_cast<hkConvexShape*>(shapeB)->getNumVertices();
}

// Name src: TDU PDB; ported from the parked b3/f93EF30.cpp. Starts the simplex as the whole triangle B against the.
// FUNCTION PC1.2.1 0x0093EF30 XB1.2.1 0x82868B28 PC1.2 0x00797250 PC1.1 0x00831E60 PC1.0 0x00831DE0 XB1.0 ?.
// Starts the simplex as the whole triangle B against the
// vertex of A furthest along the triangle normal facing away from A's centre.
void hkGskCache::initTriangle(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& bToA)
{
	m_vertices[1] = 0;
	m_vertices[2] = 0x10;
	m_vertices[3] = 0x20;
	const hkVector4* in = &static_cast<const hkTriangleShape*>(shapeB)->getVertex(0);
	hkVector4 v[3];
	hkVector4Util::transformPoints(bToA, in, 3, v);
	hkVector4 e0; e0.setSub4(v[1], v[0]);
	hkVector4 e1; e1.setSub4(v[2], v[1]);
	hkVector4 normal; normal.setCross(e0, e1);
	hkVector4 centre; shapeA->getFirstVertex(centre);
	hkVector4 rel; rel.setSub4(centre, v[0]);
	if (hkMath::isNegative(rel.dot3(normal)))
	{
		normal.setNeg4(normal);
	}
	hkCdVertex support; shapeA->getSupportingVertex(normal, support);
	m_vertices[0] = hkUint16(support.getId());
	m_dimA = 1;
	m_dimB = 3;
	m_maxDimA = (hkUint8)const_cast<hkConvexShape*>(shapeA)->getNumVertices();
	m_maxDimB = 3;
}
