// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkShapeDisplayBuilder.obj).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkcollide/shape/Box/hkBoxShape.h>
#include <hkcollide/shape/bvTree/hkBvTreeShape.h>
#include <hkcollide/shape/Capsule/hkCapsuleShape.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/convextranslate/hkConvexTranslateShape.h>
#include <hkcollide/shape/convexpiecemesh/hkConvexPieceShape.h>
#include <hkcollide/shape/ConvexTransform/hkConvexTransformShape.h>
#include <hkcollide/shape/Cylinder/hkCylinderShape.h>
#include <hkcollide/shape/bv/hkBvShape.h>
#include <hkcollide/shape/multiray/hkMultiRayShape.h>
#include <hkcollide/shape/MultiSphere/hkMultiSphereShape.h>
#include <hkcollide/shape/plane/hkPlaneShape.h>
#include <hkcollide/shape/sampledheightfield/hkSampledHeightFieldShape.h>
#include <hkcollide/shape/Sphere/hkSphereShape.h>
#include <hkcollide/shape/sphererep/hkSphereRepShape.h>
#include <hkcollide/shape/Transform/hkTransformShape.h>
#include <hkcollide/shape/Triangle/hkTriangleShape.h>
#include <hkinternal/preprocess/convexhull/hkGeometryUtility.h>
#include <hkmath/basetypes/hkGeometry.h>
#include <hkmath/basetypes/hkStridedVertices.h>
#include <hkutilities/visualdebugger/viewer/hkShapeDisplayBuilder.h>
#include <hkvisualize/shape/hkDisplayBox.h>
#include <hkvisualize/shape/hkDisplayCapsule.h>
#include <hkvisualize/shape/hkDisplayConvex.h>
#include <hkvisualize/shape/hkDisplayCylinder.h>
#include <hkvisualize/shape/hkDisplayPlane.h>
#include <hkvisualize/shape/hkDisplaySphere.h>
#include <hkbase/singleton/hkSingleton.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094A560 XB1.2.1 0x828776E8 PC1.2 0x007A2930 PC1.1 0x0083D5A0 PC1.0 0x0083D480 XB1.0 ?.
hkDisplayGeometry* hkShapeDisplayBuilder::getCurrentRawGeometry(hkArray<hkDisplayGeometry*>& displayGeometries)
{
    if (m_currentGeometry == HK_NULL)
    {
        hkGeometry* geometry = new hkGeometry;
        m_currentGeometry = new hkDisplayConvex(geometry);
        displayGeometries.pushBack(m_currentGeometry);
    }
    return m_currentGeometry;
}

// Name src: OR PDB; 3.1 body decoded from 0x0094A630: the.
// FUNCTION PC1.2.1 0x0094A630 XB1.2.1 0x82877840 PC1.2 0x007A2A80 PC1.1 0x0083D680 PC1.0 0x0083D510 XB1.0 ?.
void hkShapeDisplayBuilder::buildShapeDisplay(const hkShape* shape, const hkTransform& transform, hkArray<hkDisplayGeometry*>& displayGeometries)
{
    switch (shape->getType())
    {
    case HK_SHAPE_SPHERE:
        {
            hkVector4 zero; zero.setZero4();
            hkSphere sphere(zero, static_cast<const hkSphereShape*>(shape)->getRadius());
            hkDisplaySphere* displaySphere = new hkDisplaySphere(sphere, m_environment.m_sphereThetaRes, m_environment.m_spherePhiRes);
            displaySphere->getTransform() = transform;
            displayGeometries.pushBack(displaySphere);
            return;
        }
    case HK_SHAPE_MULTI_SPHERE:
        {
            const hkMultiSphereShape* s = static_cast<const hkMultiSphereShape*>(shape);
            const hkVector4* v = s->getSpheres();
            for (int i = 0; i < s->getNumSpheres(); i++)
            {
                hkSphere sphere(hkVector4::getZero(), v[i](3));
                hkDisplaySphere* displaySphere = new hkDisplaySphere(sphere, m_environment.m_sphereThetaRes, m_environment.m_spherePhiRes);
                displaySphere->getTransform().setIdentity();
                displaySphere->getTransform().setTranslation(v[i]);
                displayGeometries.pushBack(displaySphere);
            }
            return;
        }
    case HK_SHAPE_PLANE:
        {
            const hkPlaneShape* planeShape = static_cast<const hkPlaneShape*>(shape);
            const hkVector4& pEq = planeShape->getPlane();
            hkAabb localAabb;
            planeShape->getAabb(hkTransform::getIdentity(), 0.001f, localAabb);
            hkVector4 c;
            c.setSub4(localAabb.m_max, localAabb.m_min);
            hkVector4 perpToNorm;
            perpToNorm.setZero4();
            perpToNorm(c.getMajorAxis()) = 1;
            c.mul4(0.5f);
            hkVector4 ext = c;
            c.add4(localAabb.m_min);

            hkDisplayPlane* displayPlane = new hkDisplayPlane(pEq, perpToNorm, c, ext);
            displayPlane->getTransform() = transform;
            displayGeometries.pushBack(displayPlane);
            return;
        }
    case HK_SHAPE_CAPSULE:
        {
            const hkCapsuleShape* s = static_cast<const hkCapsuleShape*>(shape);
            hkDisplayCapsule* displayCapsule = new hkDisplayCapsule(s->getVertex(1), s->getVertex(0), s->getRadius(), 6, 1);
            displayCapsule->getTransform() = transform;
            displayGeometries.pushBack(displayCapsule);
            return;
        }
    case HK_SHAPE_CYLINDER:
        {
            const hkCylinderShape* s = static_cast<const hkCylinderShape*>(shape);
            hkVector4 top;
            top.setTransformedPos(transform, s->getVertex(1));
            hkVector4 bottom;
            bottom.setTransformedPos(transform, s->getVertex(0));
            hkDisplayCylinder* displayCylinder = new hkDisplayCylinder(top, bottom, s->getCylinderRadius(), 9, 1);
            displayCylinder->getTransform() = transform;
            displayGeometries.pushBack(displayCylinder);
            return;
        }
    case HK_SHAPE_MULTI_RAY:
        {
            const hkMultiRayShape* s = static_cast<const hkMultiRayShape*>(shape);
            hkDisplayGeometry* displayGeom = getCurrentRawGeometry(displayGeometries);
            hkGeometry* geom = displayGeom->getGeometry();
            int vertBase = 0;
            for (int j = 0; j < s->getRays().getSize(); j++)
            {
                hkMultiRayShape::Ray seg = s->getRays()[j];

                hkVector4& start = *geom->m_vertices.expandBy(1);
                start = seg.m_start;
                start.setTransformedPos(transform, start);

                hkVector4& joggle = *geom->m_vertices.expandBy(1);
                joggle = seg.m_start;
                hkVector4 offset;
                offset.set(0.01f, 0.f, 0.f);
                joggle.add4(offset);

                hkVector4& end = *geom->m_vertices.expandBy(1);
                end = seg.m_end;
                end.setTransformedPos(transform, end);

                hkGeometry::Triangle& tri = *geom->m_triangles.expandBy(1);
                tri.set(vertBase, vertBase + 1, vertBase + 2);
                vertBase += 3;
            }
            return;
        }
    case HK_SHAPE_BOX:
        {
            hkDisplayBox* displayBox = new hkDisplayBox(static_cast<const hkBoxShape*>(shape)->getHalfExtents());
            displayBox->getTransform() = transform;
            displayGeometries.pushBack(displayBox);
            return;
        }
    case HK_SHAPE_CONVEX_TRANSLATE:
        {
            const hkConvexTranslateShape* ts = static_cast<const hkConvexTranslateShape*>(shape);
            hkTransform tst;
            tst.setIdentity();
            tst.setTranslation(ts->m_translation);
            hkTransform T;
            T.setMul(transform, tst);
            buildShapeDisplay(ts->m_childShape, T, displayGeometries);
            return;
        }
    case HK_SHAPE_CONVEX_TRANSFORM:
        {
            const hkConvexTransformShape* ts = static_cast<const hkConvexTransformShape*>(shape);
            hkTransform T;
            T.setMul(transform, ts->getTransform());
            buildShapeDisplay(ts->getChildShape(), T, displayGeometries);
            return;
        }
    case HK_SHAPE_TRANSFORM:
        {
            const hkTransformShape* ts = static_cast<const hkTransformShape*>(shape);
            hkTransform T;
            T.setMul(transform, ts->getTransform());
            buildShapeDisplay(ts->getChildShape(), T, displayGeometries);
            return;
        }
    case HK_SHAPE_BV:
        buildShapeDisplay(static_cast<const hkBvShape*>(shape)->m_boundingVolumeShape, transform, displayGeometries);
        return;
    case HK_SHAPE_BV_TREE:
    case HK_SHAPE_MOPP:
        buildShapeDisplay(static_cast<const hkBvTreeShape*>(shape)->m_shapeCollection, transform, displayGeometries);
        return;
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
            return;
        }
    case HK_SHAPE_TRIANGLE:
        {
            const hkTriangleShape* triangleShape = static_cast<const hkTriangleShape*>(shape);
            hkDisplayGeometry* displayGeom = getCurrentRawGeometry(displayGeometries);
            hkGeometry* geom = displayGeom->getGeometry();
            const int vertBase = geom->m_vertices.getSize();
            geom->m_vertices.expandBy(1)->setTransformedPos(transform, triangleShape->getVertex(0));
            geom->m_vertices.expandBy(1)->setTransformedPos(transform, triangleShape->getVertex(1));
            geom->m_vertices.expandBy(1)->setTransformedPos(transform, triangleShape->getVertex(2));
            hkGeometry::Triangle& tri = *geom->m_triangles.expandBy(1);
            tri.set(vertBase, vertBase + 1, vertBase + 2);
            return;
        }
    case HK_SHAPE_CONVEX_VERTICES:
        {
            const hkSphereRepShape* sphereRep = static_cast<const hkSphereRepShape*>(shape);
            hkSphereRepShape::hkCollisionSpheresInfo info;
            sphereRep->getCollisionSpheresInfo(info);
            const int numSpheres = info.m_numSpheres;
            hkArray<hkSphere> vertices;
            if (info.m_useBuffer)
            {
                vertices.reserveExactly(numSpheres);
            }
            vertices.setSizeUnchecked(numSpheres);
            const hkSphere* spheres = sphereRep->getCollisionSpheres(vertices.begin());

            hkArray<hkVector4> transformedVertices;
            transformedVertices.reserveExactly(numSpheres);
            transformedVertices.setSizeUnchecked(numSpheres);
            for (int i = 0; i < numSpheres; i++)
            {
                transformedVertices[i].setTransformedPos(transform, spheres[i].getPosition());
            }

            hkGeometry* outputGeom = new hkGeometry;
            hkStridedVertices stridedVerts;
            stridedVerts.m_numVertices = transformedVertices.getSize();
            stridedVerts.m_striding = 16;
            stridedVerts.m_vertices = &transformedVertices[0](0);
            hkGeometryUtility::createConvexGeometry(stridedVerts, *outputGeom, static_cast<hkGeomConvexHullMode>(1));

            hkDisplayConvex* displayGeom = new hkDisplayConvex(outputGeom);
            displayGeometries.pushBack(displayGeom);
            return;
        }
    case HK_SHAPE_CONVEX_PIECE:
        {
            const hkConvexPieceShape* piece = static_cast<const hkConvexPieceShape*>(shape);
            hkGeometry* outputGeom = new hkGeometry;
            hkShapeCollection::ShapeBuffer buffer2;
            for (int i = 0; i < piece->m_numKeys; i++)
            {
                hkGeometry::Triangle& tri = *outputGeom->m_triangles.expandBy(1);
                const hkTriangleShape& triangleShape = *static_cast<const hkTriangleShape*>(piece->m_container->getChildShape(piece->m_keys[i], buffer2));
                const int vertexSize = outputGeom->m_vertices.getSize();
                tri.set(vertexSize, vertexSize + 1, vertexSize + 2);
                for (int j = 0; j < 3; j++)
                {
                    hkVector4& transformedVertex = *outputGeom->m_vertices.expandBy(1);
                    transformedVertex.setTransformedPos(transform, triangleShape.getVertex(j));
                }
            }
            hkDisplayConvex* displayGeom = new hkDisplayConvex(outputGeom);
            displayGeometries.pushBack(displayGeom);
            return;
        }
    case HK_SHAPE_SAMPLED_HEIGHT_FIELD:
        {
            const hkSampledHeightFieldShape* heightField = static_cast<const hkSampledHeightFieldShape*>(shape);
            hkDisplayGeometry* displayGeom = getCurrentRawGeometry(displayGeometries);
            hkGeometry* geom = displayGeom->getGeometry();
            hkVector4 scale = heightField->m_intToFloatScale;
            for (int i = 0; i < heightField->m_xRes - 1; i++)
            {
                for (int j = 0; j < heightField->m_zRes - 1; j++)
                {
                    hkVector4 p00; p00.set(i + 0.f, heightField->getHeightAt(i + 0, j + 0), j + 0.f); p00.mul4(scale);
                    hkVector4 p01; p01.set(i + 0.f, heightField->getHeightAt(i + 0, j + 1), j + 1.f); p01.mul4(scale);
                    hkVector4 p10; p10.set(i + 1.f, heightField->getHeightAt(i + 1, j + 0), j + 0.f); p10.mul4(scale);
                    hkVector4 p11; p11.set(i + 1.f, heightField->getHeightAt(i + 1, j + 1), j + 1.f); p11.mul4(scale);

                    int vertBase = geom->m_vertices.getSize();
                    geom->m_vertices.expandBy(1)->setTransformedPos(transform, p00);
                    geom->m_vertices.expandBy(1)->setTransformedPos(transform, p01);
                    geom->m_vertices.expandBy(1)->setTransformedPos(transform, p10);
                    geom->m_vertices.expandBy(1)->setTransformedPos(transform, p11);

                    if (heightField->getTriangleFlip())
                    {
                        geom->m_triangles.expandBy(1)->set(vertBase + 0, vertBase + 1, vertBase + 3);
                        geom->m_triangles.expandBy(1)->set(vertBase + 0, vertBase + 3, vertBase + 2);
                    }
                    else
                    {
                        geom->m_triangles.expandBy(1)->set(vertBase + 0, vertBase + 1, vertBase + 2);
                        geom->m_triangles.expandBy(1)->set(vertBase + 3, vertBase + 2, vertBase + 1);
                    }
                }
            }
            return;
        }
    default:
        {
            for (int i = 0; i < hkUserShapeDisplayBuilder::getInstance().m_userShapeBuilders.getSize(); i++)
            {
                if (hkUserShapeDisplayBuilder::getInstance().m_userShapeBuilders[i].type == shape->getType())
                {
                    hkUserShapeDisplayBuilder::getInstance().m_userShapeBuilders[i].f(shape, transform, displayGeometries, this);
                }
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094B7E0 XB1.2.1 0x82878AB0 PC1.2 0x007A3C30 PC1.1 0x0083E830 PC1.0 0x0083E6C0 XB1.0 ?.
void hkShapeDisplayBuilder::buildDisplayGeometries(const hkShape* shape, hkArray<hkDisplayGeometry*>& displayGeometries)
{
    hkTransform transform;
    transform.setIdentity();

    resetCurrentRawGeometry();
    displayGeometries.clear();

    buildShapeDisplay(shape, transform, displayGeometries);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094A520 XB1.2.1 0x82877628 PC1.2 0x007A28C0 PC1.1 0x0083D560 PC1.0 0x0083D440 XB1.0 ?.
hkShapeDisplayBuilder::hkShapeDisplayBuilderEnvironment::hkShapeDisplayBuilderEnvironment()
	: m_spherePhiRes(8), m_sphereThetaRes(8)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094A530 XB1.2.1 0x82877638 PC1.2 0x007A28D0 PC1.1 0x0083D570 PC1.0 0x0083D450 XB1.0 ?.
hkShapeDisplayBuilder::hkShapeDisplayBuilder(const hkShapeDisplayBuilderEnvironment& env)
	: m_environment(env), m_currentGeometry(HK_NULL)
{
}

/* compiler-generated scalar deleting destructor */
// FUNCTION PC1.2.1 0x0094B880 XB1.2.1 0x82878B68 PC1.2 0x007A2900 PC1.1 0x0083E8D0 PC1.0 0x0083E760 XB1.0 ?.

/* singleton creator (HK_SINGLETON_IMPLEMENTATION spelling) */
// Name src: TDU map.
// FUNCTION PC1.2.1 0x0094A5F0 XB1.2.1 0x828777D8 PC1.2 0x007A29C0 PC1.1 0x0083EC10 PC1.0 0x0083EAA0 XB1.0 ?.
hkReferencedObject* HK_CALL hkUserShapeDisplayBuildercreate()
{
	return new hkUserShapeDisplayBuilder();
}

// The implicit destructor.
// FUNCTION PC1.2.1 0x0094BBF0 XB1.2.1 0x82878F58 PC1.2 0x007A2A30 PC1.1 0x0083D630 PC1.0 0x0083EB10 XB1.0 ?.

// FUNCTION PC1.2.1 0x0094BBC0 XB1.2.1 ? PC1.2 0x007A2A00 PC1.1 0x0083EC50 PC1.0 0x0083EAE0 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA9510 XB1.2.1 ? PC1.2 0x00B9DF10 PC1.1 0x00B68778 PC1.0 0x00B4EAF8 XB1.0 ? hkSingleton<hkUserShapeDisplayBuilder>::s_instance. Name src: OR PDB
template<> hkUserShapeDisplayBuilder* hkSingleton<hkUserShapeDisplayBuilder>::s_instance = HK_NULL;

// Name src: Havok.
// FUNCTION PC1.2.1 0x00A15A10 XB1.2.1 ? PC1.2 0x00A03B20 PC1.1 0x009ED930 PC1.0 0x009DC2E0 XB1.0 ?.
static hkSingletonInitNode hkSingletonRegisterhkUserShapeDisplayBuilder(&hkUserShapeDisplayBuildercreate, (void**)&hkSingleton<hkUserShapeDisplayBuilder>::s_instance);
