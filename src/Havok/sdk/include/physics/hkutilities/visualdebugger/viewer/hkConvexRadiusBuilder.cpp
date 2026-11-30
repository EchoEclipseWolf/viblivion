// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkConvexRadiusBuilder.obj).

#include <hkbase/singleton/hkSingleton.h>
#include <hkcollide/shape/Box/hkBoxShape.h>
#include <hkcollide/shape/bvTree/hkBvTreeShape.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/convextranslate/hkConvexTranslateShape.h>
#include <hkcollide/shape/convexpiecemesh/hkConvexPieceShape.h>
#include <hkcollide/shape/ConvexTransform/hkConvexTransformShape.h>
#include <hkcollide/shape/ConvexVertices/hkConvexVerticesShape.h>
#include <hkcollide/shape/Cylinder/hkCylinderShape.h>
#include <hkcollide/shape/bv/hkBvShape.h>
#include <hkcollide/shape/plane/hkPlaneShape.h>
#include <hkcollide/shape/Sphere/hkSphereShape.h>
#include <hkcollide/shape/Transform/hkTransformShape.h>
#include <hkcollide/shape/Triangle/hkTriangleShape.h>
#include <hkcollide/util/hkTriangleUtil.h>
#include <hkinternal/preprocess/convexhull/hkGeometryUtility.h>
#include <hkmath/basetypes/hkGeometry.h>
#include <hkmath/basetypes/hkStridedVertices.h>
#include <hkutilities/visualdebugger/viewer/hkConvexRadiusBuilder.h>
#include <hkvisualize/shape/hkDisplayBox.h>
#include <hkvisualize/shape/hkDisplayConvex.h>
#include <hkvisualize/shape/hkDisplayCylinder.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094B840 XB1.2.1 ? PC1.2 0x007A3C90 PC1.1 0x0083E890 PC1.0 0x0083E720 XB1.0 ?.
hkConvexRadiusBuilder::hkConvexRadiusBuilderEnvironment::hkConvexRadiusBuilderEnvironment()
	: m_minVisibleRadius(0.001f)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0094B880 XB1.2.1 ? PC1.2 F0x007A2900 PC1.1 F0x0083E8D0 PC1.0 F0x0083E760 XB1.0 ?.
hkConvexRadiusBuilder::hkConvexRadiusBuilder(const hkConvexRadiusBuilderEnvironment& env)
	: m_environment(env), m_currentGeometry(HK_NULL)
{
}

// FUNCTION PC1.2.1 0x0094B850 XB1.2.1 ? PC1.2 0x007A3CA0 PC1.1 0x0083E8A0 PC1.0 0x0083E730 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094CC50 XB1.2.1 0x82879D78 PC1.2 0x007A4FF0 PC1.1 0x0083FC90 PC1.0 0x0083FB70 XB1.0 ?.
void hkConvexRadiusBuilder::buildDisplayGeometries(const hkShape* shape, hkArray<hkDisplayGeometry*>& displayGeometries)
{
	hkTransform transform;
	transform.setIdentity();
	resetCurrentRawGeometry();
	displayGeometries.clear();
	buildShapeDisplay(shape, transform, displayGeometries);
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0094BC40 XB1.2.1 0x82878FC8 PC1.2 0x007A3FE0 PC1.1 0x0083EC80 PC1.0 0x0083EB60 XB1.0 ?.
static hkDisplayConvex* _createConvexDisplayFromPlanes(const hkArray<hkVector4>& planeEqs, const hkTransform& transform)
{
	hkArray<hkVector4> verts;
	hkGeometryUtility::createVerticesFromPlaneEquations(planeEqs, verts);
	if (verts.getSize() < 1)
	{
		return HK_NULL;
	}

	hkArray<hkVector4> transformedVerts;
	const int numVerts = verts.getSize();
	transformedVerts.setSize(numVerts);
	for (int i = 0; i < numVerts; i++)
	{
		transformedVerts[i].setTransformedPos(transform, verts[i]);
	}

	hkGeometry* outputGeom = new hkGeometry;
	hkStridedVertices stridedVerts;
	stridedVerts.m_numVertices = transformedVerts.getSize();
	stridedVerts.m_striding = 16;
	stridedVerts.m_vertices = &transformedVerts[0](0);
	hkGeometryUtility::createConvexGeometry(stridedVerts, *outputGeom, static_cast<hkGeomConvexHullMode>(1));
	return new hkDisplayConvex(outputGeom);
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0094B8B0 XB1.2.1 0x82878BD0 PC1.2 0x007A3CD0 PC1.1 0x0083E900 PC1.0 0x0083E790 XB1.0 ?.
static float _getPlaneToSurfaceDistance(const hkConvexVerticesShape* shape)
{
	const hkArray<hkVector4>& planes = shape->getPlaneEquations();
	hkArray<hkVector4> vertices;
	shape->getOriginalVertices(vertices);

	const int numVerts = vertices.getSize();
	const int numPlanes = planes.getSize();
	float closest = -1000;
	for (int v = 0; v < numVerts; v++)
	{
		const hkVector4& vert = vertices[v];
		for (int p = 0; p < numPlanes; p++)
		{
			const hkReal distFromPlane = static_cast<hkReal>(vert.dot3(planes[p])) + planes[p](3);
			if (distFromPlane > closest)
			{
				closest = distFromPlane;
			}
		}
	}
	return closest;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0094B9B0 XB1.2.1 0x82878CE8 PC1.2 0x007A3DD0 PC1.1 0x0083EA00 PC1.0 0x0083E890 XB1.0 ?.
// (shape in ecx, plane array in esi, the extra radius on the stack).
static void _addBoundingPlanes(const hkShape* s, float extraRadius, hkArray<hkVector4>& planes)
{
	hkAabb aabb;
	s->getAabb(hkTransform::getIdentity(), extraRadius, aabb);

	hkVector4 p;
	p.set(1, 0, 0, -aabb.m_max(0));
	planes.pushBack(p);
	p.set(0, 1, 0, -aabb.m_max(1));
	planes.pushBack(p);
	p.set(0, 0, 1, -aabb.m_max(2));
	planes.pushBack(p);
	p.set(-1, 0, 0, aabb.m_min(0));
	planes.pushBack(p);
	p.set(0, -1, 0, aabb.m_min(1));
	planes.pushBack(p);
	p.set(0, 0, -1, aabb.m_min(2));
	planes.pushBack(p);
}

// Name src: OR PDB; 3.1 body decoded from 0x0094BE00 (jump table.
// FUNCTION PC1.2.1 0x0094BE00 XB1.2.1 0x828791D8 PC1.2 0x007A41A0 PC1.1 0x0083EE40 PC1.0 0x0083ED20 XB1.0 ?.
void hkConvexRadiusBuilder::buildShapeDisplay(const hkShape* shape, const hkTransform& transform, hkArray<hkDisplayGeometry*>& displayGeometries)
{
	switch (shape->getType())
	{
	case HK_SHAPE_SPHERE:
	case HK_SHAPE_MULTI_SPHERE:
	case HK_SHAPE_PLANE:
	case HK_SHAPE_CAPSULE:
	case HK_SHAPE_MULTI_RAY:
	case HK_SHAPE_SAMPLED_HEIGHT_FIELD:
		break;

	case HK_SHAPE_CONVEX_TRANSLATE:
		{
			const hkConvexTranslateShape* ts = static_cast<const hkConvexTranslateShape*>(shape);
			hkTransform tst;
			tst.setIdentity();
			tst.setTranslation(ts->m_translation);
			hkTransform T;
			T.setMul(transform, tst);
			buildShapeDisplay(ts->m_childShape, T, displayGeometries);
			break;
		}
	case HK_SHAPE_CONVEX_TRANSFORM:
		{
			const hkConvexTransformShape* ts = static_cast<const hkConvexTransformShape*>(shape);
			hkTransform T;
			T.setMul(transform, ts->getTransform());
			buildShapeDisplay(ts->getChildShape(), T, displayGeometries);
			break;
		}
	case HK_SHAPE_TRANSFORM:
		{
			const hkTransformShape* ts = static_cast<const hkTransformShape*>(shape);
			hkTransform T;
			T.setMul(transform, ts->getTransform());
			buildShapeDisplay(ts->getChildShape(), T, displayGeometries);
			break;
		}
	case HK_SHAPE_BV:
		buildShapeDisplay(static_cast<const hkBvShape*>(shape)->m_boundingVolumeShape, transform, displayGeometries);
		break;
	case HK_SHAPE_BV_TREE:
	case HK_SHAPE_MOPP:
		buildShapeDisplay(static_cast<const hkBvTreeShape*>(shape)->m_shapeCollection, transform, displayGeometries);
		break;
	case HK_SHAPE_COLLECTION:
	case HK_SHAPE_LIST:
	case HK_SHAPE_CONVEX_LIST:
	case HK_SHAPE_TRIANGLE_COLLECTION:
	case HK_SHAPE_TRI_PATCH:
		{
			const hkShapeCollection* collection = static_cast<const hkShapeCollection*>(shape);
			hkShapeCollection::ShapeBuffer buffer;
			for (hkShapeKey key = collection->getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = collection->getNextKey(key))
			{
				const hkShape* child = collection->getChildShape(key, buffer);
				buildShapeDisplay(child, transform, displayGeometries);
			}
			break;
		}
	case HK_SHAPE_CONVEX_PIECE:
		{
			const hkConvexPieceShape* piece = static_cast<const hkConvexPieceShape*>(shape);
			if (piece->getRadius() > m_environment.m_minVisibleRadius)
			{
				hkShapeCollection::ShapeBuffer buffer2;
				for (int i = 0; i < piece->m_numKeys; i++)
				{
					const hkShape* triangleShape = piece->m_container->getChildShape(piece->m_keys[i], buffer2);
					buildShapeDisplay(triangleShape, transform, displayGeometries);
				}
			}
			break;
		}
	case HK_SHAPE_CYLINDER:
		{
			const hkCylinderShape* s = static_cast<const hkCylinderShape*>(shape);
			const float cylRadius = s->getCylinderRadius();
			const float convexRadius = s->getRadius();
			if (convexRadius > m_environment.m_minVisibleRadius)
			{
				hkVector4 top;		top.setTransformedPos(transform, s->getVertex(1));
				hkVector4 bottom;	bottom.setTransformedPos(transform, s->getVertex(0));

				hkVector4 axis; axis.setSub4(top, bottom); axis.normalize3();
				axis.mul4(convexRadius);
				top.add4(axis);
				bottom.sub4(axis);

				const float totalRadius = cylRadius + convexRadius;
				hkDisplayCylinder* displayCylinder = new hkDisplayCylinder(top, bottom, totalRadius, 9, 1);
				displayCylinder->getTransform() = transform;
				displayGeometries.pushBack(displayCylinder);
			}
			break;
		}
	case HK_SHAPE_BOX:
		{
			const hkBoxShape* boxShape = static_cast<const hkBoxShape*>(shape);
			const float convexRadius = boxShape->getRadius();
			if (convexRadius > m_environment.m_minVisibleRadius)
			{
				hkVector4 trueExtents;
				trueExtents.setAll(convexRadius);
				trueExtents.add4(boxShape->getHalfExtents());

				hkDisplayBox* displayBox = new hkDisplayBox(trueExtents);
				displayBox->getTransform() = transform;
				displayGeometries.pushBack(displayBox);
			}
			break;
		}
	case HK_SHAPE_TRIANGLE:
		{
			const hkTriangleShape* triangleShape = static_cast<const hkTriangleShape*>(shape);
			const float convexRadius = triangleShape->getRadius();
			if (convexRadius > m_environment.m_minVisibleRadius)
			{
				const hkVector4& p0 = triangleShape->getVertex(0);
				const hkVector4& p1 = triangleShape->getVertex(1);
				const hkVector4& p2 = triangleShape->getVertex(2);
				if (!hkTriangleUtil::isNonDegenerate(p0, p1, p2, 0.001f))
				{
					break;
				}

				hkVector4 edge01;
				edge01.setSub4(p1, p0);
				edge01.normalize3();
				hkVector4 edge12;
				edge12.setSub4(p2, p1);
				edge12.normalize3();
				hkVector4 edge02;
				edge02.setSub4(p2, p0);
				edge02.normalize3();
				hkVector4 normal;
				normal.setCross(edge01, edge02);

				hkArray<hkVector4> planes(8);
				planes.setSize(8);
				hkVector4 convexRadiusNormal;
				hkVector4 planePoint;

				planes[0] = normal;
				convexRadiusNormal.setMul4(convexRadius, planes[0]);
				planePoint.setAdd4(convexRadiusNormal, p0);
				planes[0](3) = -planes[0].dot3(planePoint);

				planes[1].setNeg4(normal);
				convexRadiusNormal.setMul4(convexRadius, planes[1]);
				planePoint.setAdd4(convexRadiusNormal, p0);
				planes[1](3) = -planes[1].dot3(planePoint);

				planes[2].setCross(edge01, normal);
				convexRadiusNormal.setMul4(convexRadius, planes[2]);
				planePoint.setAdd4(convexRadiusNormal, p0);
				planes[2](3) = -planes[2].dot3(planePoint);

				planes[3].setCross(edge12, normal);
				convexRadiusNormal.setMul4(convexRadius, planes[3]);
				planePoint.setAdd4(convexRadiusNormal, p1);
				planes[3](3) = -planes[3].dot3(planePoint);

				planes[4].setCross(normal, edge02);
				convexRadiusNormal.setMul4(convexRadius, planes[4]);
				planePoint.setAdd4(convexRadiusNormal, p2);
				planes[4](3) = -planes[4].dot3(planePoint);

				planes[5].setAdd4(planes[2], planes[3]); planes[5].normalize3();
				convexRadiusNormal.setMul4(convexRadius, planes[5]);
				planePoint.setAdd4(convexRadiusNormal, p1);
				planes[5](3) = -planes[5].dot3(planePoint);

				planes[6].setAdd4(planes[3], planes[4]); planes[6].normalize3();
				convexRadiusNormal.setMul4(convexRadius, planes[6]);
				planePoint.setAdd4(convexRadiusNormal, p2);
				planes[6](3) = -planes[6].dot3(planePoint);

				planes[7].setAdd4(planes[4], planes[2]); planes[7].normalize3();
				convexRadiusNormal.setMul4(convexRadius, planes[7]);
				planePoint.setAdd4(convexRadiusNormal, p0);
				planes[7](3) = -planes[7].dot3(planePoint);

				hkDisplayConvex* displayGeom = _createConvexDisplayFromPlanes(planes, transform);
				if (displayGeom)
				{
					displayGeometries.pushBack(displayGeom);
				}
			}
			break;
		}
	case HK_SHAPE_CONVEX_VERTICES:
		{
			const hkConvexVerticesShape* convexVerticesShape = static_cast<const hkConvexVerticesShape*>(shape);
			const float convexRadius = convexVerticesShape->getRadius();
			if (convexRadius > m_environment.m_minVisibleRadius)
			{
				const hkArray<hkVector4>& planeEqs = convexVerticesShape->getPlaneEquations();
				const hkReal currentDist = _getPlaneToSurfaceDistance(convexVerticesShape);

				const hkReal RADIUS_EPSILON = 0.005f;
				hkArray<hkVector4> newPlanesEqs;
				newPlanesEqs = planeEqs;
				if (currentDist > (RADIUS_EPSILON - convexRadius))
				{
					const int numPlanes = planeEqs.getSize();
					for (int i = 0; i < numPlanes; i++)
					{
						newPlanesEqs[i](3) -= convexRadius;
					}
				}

				_addBoundingPlanes(convexVerticesShape, convexRadius, newPlanesEqs);
				hkDisplayConvex* displayGeom = _createConvexDisplayFromPlanes(newPlanesEqs, transform);
				if (displayGeom)
				{
					displayGeometries.pushBack(displayGeom);
				}
			}
			break;
		}
	default:
		{
			for (int i = 0; i < hkUserConvexRadiusBuilder::getInstance().m_userConvexRadiusBuilders.getSize(); ++i)
			{
				const hkUserConvexRadiusBuilder::UserShapeBuilder& entry = hkUserConvexRadiusBuilder::getInstance().m_userConvexRadiusBuilders[i];
				if (entry.type == shape->getType())
				{
					entry.f(shape, transform, displayGeometries, this);
				}
			}
			break;
		}
	}
}

// Name src: Havok.
// FUNCTION PC1.2.1 F0x0094A5F0 XB1.2.1 ? PC1.2 F0x007A29C0 PC1.1 F0x0083EC10 PC1.0 F0x0083EAA0 XB1.0 ?.
static hkReferencedObject* HK_CALL hkUserConvexRadiusBuildercreate()
{
	return new hkUserConvexRadiusBuilder();
}

// GLOBAL PC1.2.1 0x00BA9514 XB1.2.1 ? PC1.2 0x00B9DF14 PC1.1 0x00B6877C PC1.0 0x00B4EAFC XB1.0 ? hkSingleton<hkUserConvexRadiusBuilder>::s_instance. Name src: OR PDB
template<> hkUserConvexRadiusBuilder* hkSingleton<hkUserConvexRadiusBuilder>::s_instance = HK_NULL;

// Name src: Havok.
// FUNCTION PC1.2.1 0x00A15A30 XB1.2.1 ? PC1.2 0x00A03B20 PC1.1 0x009ED950 PC1.0 0x009DC300 XB1.0 ?.
static hkSingletonInitNode hkSingletonRegisterhkUserConvexRadiusBuilder(&hkUserConvexRadiusBuildercreate, (void**)&hkSingleton<hkUserConvexRadiusBuilder>::s_instance);
