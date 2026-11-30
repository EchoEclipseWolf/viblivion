// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkMultiSphereTriangleAgent.obj).

#include <hkmath/linear/hkVector4Util.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/multispheretriangle/hkMultiSphereTriangleAgent.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/agent/symmetric/hkSymmetricAgent.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkcollide/shape/Triangle/hkTriangleShape.h>
#include <hkmath/linear/hkTransform.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F7FF0 XB1.2.1 0x828147C8 PC1.2 0x007501F0 PC1.1 0x007E9FB0 PC1.0 0x007E9DD0 XB1.0 ?.
void hkMultiSphereTriangleAgent::cleanup()
{
    for (int i = 0; i < hkMultiSphereShape::MAX_SPHERES; i++)
    {
        if (m_contactPointId[i] != HK_INVALID_CONTACT_POINT)
        {
            m_contactMgr->removeContactPoint(m_contactPointId[i]);
        }
    }
    delete this;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkMultiSphereTriangleAgent::hkMultiSphereTriangleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
    : hkIterativeLinearCastAgent(mgr)
{
    for (int i = 0; i < hkMultiSphereShape::MAX_SPHERES; i++)
    {
        m_contactPointId[i] = HK_INVALID_CONTACT_POINT;
    }
    const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(bodyB.getShape());
    hkCollideTriangleUtil::setupClosestPointTriangleCache(&triangle->getVertex(0), m_closestPointTriangleCache);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F8030 XB1.2.1 0x82814838 PC1.2 0x00750230 PC1.1 0x007E9FF0 PC1.0 0x007E9E10 XB1.0 ?.
hkCollisionAgent* HK_CALL hkMultiSphereTriangleAgent::createMultiSphereTriangleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkMultiSphereTriangleAgent(bodyA, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F8090 XB1.2.1 0x828149B0 PC1.2 0x00750380 PC1.1 0x007EA050 PC1.0 0x007E9E70 XB1.0 ?.
hkCollisionAgent* HK_CALL hkMultiSphereTriangleAgent::createTriangleMultiSphereAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkSymmetricAgentLinearCast<hkMultiSphereTriangleAgent>(bodyA, bodyB, input, mgr);
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008F8AF0 XB1.2.1 0x82815530 PC1.2 F0x00750B00 PC1.1 0x007EAAB0 PC1.0 0x007EA8D0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F8B30 XB1.2.1 0x82815580 PC1.2 0x00750E20 PC1.1 0x007EAAF0 PC1.0 0x007EA910 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F8B70 XB1.2.1 0x828155D0 PC1.2 F0x00750670 PC1.1 0x007EAB30 PC1.0 0x007EA950 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F8BB0 XB1.2.1 0x82815620 PC1.2 0x00750EA0 PC1.1 0x007EAB70 PC1.0 0x007EA990 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F8BF0 XB1.2.1 0x82815670 PC1.2 F0x007503E0 PC1.1 0x007EABB0 PC1.0 0x007EA9D0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F8C90 XB1.2.1 0x82815730 PC1.2 0x00750F80 PC1.1 0x007EAC50 PC1.0 0x007EAA70 XB1.0 ?.
void HK_CALL hkMultiSphereTriangleAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::AgentFuncs af;
    af.m_createFunc = createTriangleMultiSphereAgent;
    af.m_getPenetrationsFunc = hkSymmetricAgentLinearCast<hkMultiSphereTriangleAgent>::staticGetPenetrations;
    af.m_getClosestPointFunc = hkSymmetricAgentLinearCast<hkMultiSphereTriangleAgent>::staticGetClosestPoints;
    af.m_linearCastFunc = hkSymmetricAgentLinearCast<hkMultiSphereTriangleAgent>::staticLinearCast;
    af.m_isFlipped = true;
    af.m_isPredictive = false;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_TRIANGLE, HK_SHAPE_MULTI_SPHERE);

    af.m_createFunc = createMultiSphereTriangleAgent;
    af.m_getPenetrationsFunc = staticGetPenetrations;
    af.m_getClosestPointFunc = staticGetClosestPoints;
    af.m_linearCastFunc = staticLinearCast;
    af.m_isFlipped = false;
    af.m_isPredictive = false;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_MULTI_SPHERE, HK_SHAPE_TRIANGLE);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F8810 XB1.2.1 0x82815248 PC1.2 0x00750B00 PC1.1 0x007EA7D0 PC1.0 0x007EA5F0 XB1.0 ?.
void hkMultiSphereTriangleAgent::getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
    const hkMultiSphereShape* multiSphere = static_cast<const hkMultiSphereShape*>(bodyA.getShape());
    const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(bodyB.getShape());
    hkVector4 triangleWorld[3];
    hkVector4Util::transformPoints(bodyB.getTransform(), &triangle->getVertex(0), 3, triangleWorld);
    const hkVector4* spheres = multiSphere->getSpheres();
    const int numSpheres = multiSphere->getNumSpheres();
    hkVector4 sphereWorld[hkMultiSphereShape::MAX_SPHERES];
    hkVector4Util::transformPoints(bodyA.getTransform(), spheres, numSpheres, sphereWorld);
    for (int i = 0; i < numSpheres; i++)
    {
        const float sr = ((const float*)&spheres[i])[3]; const float radiusSum = sr + triangle->getRadius();
        hkCollideTriangleUtil::ClosestPointTriangleResult result;
        hkCollideTriangleUtil::closestPointTriangle(sphereWorld[i], triangleWorld, m_closestPointTriangleCache, result);
        if (result.distance < radiusSum)
        {
            collector.addCdBodyPair(bodyA, bodyB);
            return;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F8980 XB1.2.1 0x828153B8 PC1.2 0x00750C70 PC1.1 0x007EA940 PC1.0 0x007EA760 XB1.0 ?.
void HK_CALL hkMultiSphereTriangleAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
    const hkMultiSphereShape* multiSphere = static_cast<const hkMultiSphereShape*>(bodyA.getShape());
    const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(bodyB.getShape());
    const hkVector4* vertices = &triangle->getVertex(0);
    hkVector4 triangleWorld[3];
    hkVector4Util::transformPoints(bodyB.getTransform(), vertices, 3, triangleWorld);
    const hkVector4* spheres = multiSphere->getSpheres();
    const int numSpheres = multiSphere->getNumSpheres();
    hkVector4 sphereWorld[hkMultiSphereShape::MAX_SPHERES];
    hkVector4Util::transformPoints(bodyA.getTransform(), spheres, numSpheres, sphereWorld);
    hkCollideTriangleUtil::ClosestPointTriangleCache cache;
    hkCollideTriangleUtil::setupClosestPointTriangleCache(vertices, cache);
    for (int i = 0; i < numSpheres; i++)
    {
        const float sr = ((const float*)&spheres[i])[3];
        const float radiusSum = sr + triangle->getRadius();
        hkCollideTriangleUtil::ClosestPointTriangleResult result;
        hkCollideTriangleUtil::closestPointTriangle(sphereWorld[i], triangleWorld, cache, result);
        if (result.distance < radiusSum)
        {
            collector.addCdBodyPair(bodyA, bodyB);
            return;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F8380 XB1.2.1 0x82814D50 PC1.2 0x00750670 PC1.1 0x007EA340 PC1.0 0x007EA160 XB1.0 ?.
void hkMultiSphereTriangleAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("MultiSphereTriangle", HK_NULL);
    const hkMultiSphereShape* multiSphere = static_cast<const hkMultiSphereShape*>(bodyA.getShape());
    const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(bodyB.getShape());
    hkVector4 triangleWorld[3];
    const hkVector4* vertices = &triangle->getVertex(0);
    hkVector4Util::transformPoints(bodyB.getTransform(), vertices, 3, triangleWorld);
    const hkVector4* spheres = multiSphere->getSpheres();
    const int numSpheres = multiSphere->getNumSpheres();
    hkVector4 sphereWorld[hkMultiSphereShape::MAX_SPHERES];
    hkVector4Util::transformPoints(bodyA.getTransform(), spheres, numSpheres, sphereWorld);
    hkCdPoint point(bodyA, bodyB);
    for (int i = 0; i < numSpheres; i++)
    {
        const hkVector4& sw = sphereWorld[i];
        const float sr = ((const float*)&spheres[i])[3];
        const float radiusSum = sr + triangle->getRadius();
        hkCollideTriangleUtil::ClosestPointTriangleResult result;
        hkCollideTriangleUtil::closestPointTriangle(sw, triangleWorld, m_closestPointTriangleCache, result);
        if (result.distance < radiusSum + input.m_tolerance)
        {
            point.m_contact.getPosition().setAddMul4(sw, result.hitDirection, hkSimdReal(triangle->getRadius() - result.distance));
            point.m_contact.setSeparatingNormal(result.hitDirection);
            ((float*)&point.m_contact.getSeparatingNormal())[3] = result.distance - radiusSum;
            collector.addCdPoint(point);
        }
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F85C0 XB1.2.1 0x82814FC8 PC1.2 0x007508B0 PC1.1 0x007EA580 PC1.0 0x007EA3A0 XB1.0 ?.
void HK_CALL hkMultiSphereTriangleAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("MultiSphereTriangle", HK_NULL);
    const hkMultiSphereShape* multiSphere = static_cast<const hkMultiSphereShape*>(bodyA.getShape());
    const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(bodyB.getShape());
    const hkVector4* vertices = &triangle->getVertex(0);
    hkVector4 triVertices[3];
    hkVector4Util::transformPoints(bodyB.getTransform(), vertices, 3, triVertices);
    const hkVector4* spheres = multiSphere->getSpheres();
    const int numSpheres = multiSphere->getNumSpheres();
    hkVector4 worldSpheres[hkMultiSphereShape::MAX_SPHERES];
    hkVector4Util::transformPoints(bodyA.getTransform(), spheres, numSpheres, worldSpheres);
    hkCollideTriangleUtil::ClosestPointTriangleCache closestPointTriangleCache;
    hkCdPoint event(bodyA, bodyB);
    hkCollideTriangleUtil::setupClosestPointTriangleCache(vertices, closestPointTriangleCache);
    for (int i = 0; i < numSpheres; i++)
    {
        const hkVector4& sw = worldSpheres[i];
        const float sr = spheres[i](3);
        const float radiusSum = sr + triangle->getRadius();
        hkCollideTriangleUtil::ClosestPointTriangleResult cptr;
        hkCollideTriangleUtil::closestPointTriangle(sw, triVertices, closestPointTriangleCache, cptr);
        if (cptr.distance < radiusSum + input.m_tolerance)
        {
            const hkReal d = triangle->getRadius() - cptr.distance;
            event.m_contact.getPosition().setAddMul4(sw, cptr.hitDirection, d);
            event.m_contact.setSeparatingNormal(cptr.hitDirection);
            event.m_contact.setDistance(cptr.distance - radiusSum);
            collector.addCdPoint(event);
        }
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F80F0 XB1.2.1 0x82814A50 PC1.2 0x007503E0 PC1.1 0x007EA0B0 PC1.0 0x007E9ED0 XB1.0 ?.
void hkMultiSphereTriangleAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result)
{
    HK_TIMER_BEGIN("MultiSphereTri", HK_NULL);
    const hkMultiSphereShape* multiSphere = static_cast<const hkMultiSphereShape*>(bodyA.getShape());
    const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(bodyB.getShape());
    const hkVector4* vertices = &triangle->m_vertexA;
    hkVector4 triangleWorld[3];
    hkVector4Util::transformPoints(bodyB.getTransform(), vertices, 3, triangleWorld);
    const hkVector4* spheres = multiSphere->m_spheres;
    const int numSpheres = multiSphere->m_numSpheres;
    hkVector4 sphereWorld[hkMultiSphereShape::MAX_SPHERES];
    hkVector4Util::transformPoints(bodyA.getTransform(), spheres, numSpheres, sphereWorld);
    const hkVector4* sphere = spheres;
    const hkVector4* sw = sphereWorld;
    for (int i = numSpheres - 1; i >= 0; sphere++, sw++, i--)
    {
        const float sr = ((const float*)sphere)[3];
        const float radiusSum = sr + triangle->m_radius;
        hkCollideTriangleUtil::ClosestPointTriangleResult cpResult;
        hkCollideTriangleUtil::closestPointTriangle(*sw, triangleWorld, m_closestPointTriangleCache, cpResult);
        if (cpResult.distance < radiusSum + input.m_tolerance)
        {
            hkProcessCdPoint* point = result.m_firstFreeContactPoint;
            point->m_contact.m_position.setAddMul4(*sw, cpResult.hitDirection, hkSimdReal(triangle->m_radius - cpResult.distance));
            point->m_contact.m_separatingNormal = cpResult.hitDirection;
            ((float*)&point->m_contact.m_separatingNormal)[3] = cpResult.distance - radiusSum;
            if (m_contactPointId[i] == HK_INVALID_CONTACT_POINT)
            {
                m_contactPointId[i] = m_contactMgr->addContactPoint(bodyA, bodyB, input, point->m_contact);
            }
            if (m_contactPointId[i] != HK_INVALID_CONTACT_POINT)
            {
                result.m_firstFreeContactPoint++;
                point->m_contactPointId = m_contactPointId[i];
            }
        }
        else if (m_contactPointId[i] != HK_INVALID_CONTACT_POINT)
        {
            m_contactMgr->removeContactPoint(m_contactPointId[i]);
            m_contactPointId[i] = HK_INVALID_CONTACT_POINT;
        }
    }
    HK_TIMER_END();
}

