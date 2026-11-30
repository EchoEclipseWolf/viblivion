// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkMultiRayConvexAgent.obj).

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/agent/multirayconvex/hkMultiRayConvexAgent.h>
#include <hkcollide/agent/symmetric/hkSymmetricAgent.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkcollide/shape/multiray/hkMultiRayShape.h>
#include <hkmath/linear/hkTransform.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F7330 XB1.2.1 0x828137B8 PC1.2 0x0074F530 PC1.1 0x007E9210 PC1.0 0x007E9120 XB1.0 ?.
void hkMultiRayConvexAgent::cleanup()
{
    const int n = m_contactPointIds.m_size;
    for (int i = 0; i < n; ++i)
    {
        const unsigned short id = m_contactPointIds.m_data[i];
        if (id != 0xffff)
        {
            m_contactMgr->removeContactPoint(id);
        }
    }
    delete this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F78F0 XB1.2.1 0x82813F68 PC1.2 0x0074FAF0 PC1.1 0x007E98C0 PC1.0 0x007E96E0 XB1.0 ?.
hkMultiRayConvexAgent::hkMultiRayConvexAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
    : hkIterativeLinearCastAgent(mgr)
{
    const hkMultiRayShape* shape = static_cast<const hkMultiRayShape*>(bodyA.getShape());
    const int numRays = shape->getRays().m_size;
    m_contactPointIds.setSize(numRays);
    for (int i = 0; i < numRays; ++i)
    {
        m_contactPointIds.m_data[i] = 0xffff;
    }
}

// FUNCTION PC1.2.1 0x008F7DB0 XB1.2.1 ? PC1.2 0x0074FFB0 PC1.1 0x007E9D70 PC1.0 0x007E9B90 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F7C30 XB1.2.1 0x828143B8 PC1.2 0x0074FE30 PC1.1 0x007E9C00 PC1.0 0x007E9A20 XB1.0 ?.
hkCollisionAgent* hkMultiRayConvexAgent::createMultiRayConvexAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkMultiRayConvexAgent(bodyA, bodyB, input, mgr);
}

// RayOutput per ray and the castRay result in a named hkBool give the game frame (rayInput, point, output, hit).
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F7610 XB1.2.1 0x82813C18 PC1.2 0x0074F810 PC1.1 0x007E95E0 PC1.0 0x007E9400 XB1.0 ?.
void HK_CALL hkMultiRayConvexAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("multiRay-cvx", HK_NULL);
    const hkMultiRayShape* rayShape = static_cast<const hkMultiRayShape*>(bodyA.getShape());
    const hkShape* convexShape = bodyB.getShape();
    hkTransform bTa;
    bTa.setMulInverseMul(bodyB.getTransform(), bodyA.getTransform());
    const hkMultiRayShape::Ray* ray = rayShape->getRays().m_data;
    int i = rayShape->getRays().m_size;
    hkCdPoint event(bodyA, bodyB);
    hkShapeRayCastInput rayInput;
    for (; i > 0; i--, ray++)
    {
        rayInput.m_from._setTransformedPos(bTa, ray->m_start);
        rayInput.m_to._setTransformedPos(bTa, ray->m_end);
        hkShapeRayCastOutput rayResults;
        rayResults.m_hitFraction = 1.0f;
        hkBool rayHit = convexShape->castRay(rayInput, rayResults);
        if (rayHit)
        {
            const float fraction = rayResults.m_hitFraction;
            hkVector4 local;
            local.setInterpolate4(rayInput.m_from, rayInput.m_to, fraction);
            event.m_contact.getPosition()._setTransformedPos(bodyB.getTransform(), local);
            event.m_contact.getSeparatingNormal()._setRotatedDir(bodyB.getTransform().getRotation(), rayResults.m_normal);
            float dist = (fraction - 1.0f) * ((const float*)&ray->m_start)[3] + rayShape->getRayPenetrationDistance();
            ((float*)&event.m_contact.getSeparatingNormal())[3] = dist;
            collector.addCdPoint(event);
        }
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F7370 XB1.2.1 0x82813918 PC1.2 0x0074F570 PC1.1 0x007E9340 PC1.0 0x007E9160 XB1.0 ?.
// Written out in full: the game member is the static body in place.
void hkMultiRayConvexAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("multiRay-cvx", HK_NULL);
    const hkMultiRayShape* rayShape = static_cast<const hkMultiRayShape*>(bodyA.getShape());
    const hkShape* convexShape = bodyB.getShape();
    hkTransform bTa;
    bTa.setMulInverseMul(bodyB.getTransform(), bodyA.getTransform());
    const hkMultiRayShape::Ray* ray = rayShape->getRays().m_data;
    int i = rayShape->getRays().m_size;
    hkCdPoint event(bodyA, bodyB);
    hkShapeRayCastInput rayInput;
    for (; i > 0; i--, ray++)
    {
        rayInput.m_from._setTransformedPos(bTa, ray->m_start);
        rayInput.m_to._setTransformedPos(bTa, ray->m_end);
        hkShapeRayCastOutput rayResults;
        rayResults.m_hitFraction = 1.0f;
        hkBool rayHit = convexShape->castRay(rayInput, rayResults);
        if (rayHit)
        {
            const float fraction = rayResults.m_hitFraction;
            hkVector4 local;
            local.setInterpolate4(rayInput.m_from, rayInput.m_to, fraction);
            event.m_contact.getPosition()._setTransformedPos(bodyB.getTransform(), local);
            event.m_contact.getSeparatingNormal()._setRotatedDir(bodyB.getTransform().getRotation(), rayResults.m_normal);
            float dist = (fraction - 1.0f) * ((const float*)&ray->m_start)[3] + rayShape->getRayPenetrationDistance();
            ((float*)&event.m_contact.getSeparatingNormal())[3] = dist;
            collector.addCdPoint(event);
        }
    }
    HK_TIMER_END();
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F7970 XB1.2.1 0x82814020 PC1.2 0x0074FB70 PC1.1 0x007E9940 PC1.0 0x007E9760 XB1.0 ?.
void hkMultiRayConvexAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result)
{
    HK_TIMER_BEGIN("multiRay-cvx", HK_NULL);
    const hkMultiRayShape* rayShape = static_cast<const hkMultiRayShape*>(bodyA.getShape());
    const hkShape* convexShape = bodyB.getShape();
    hkTransform bTa;
    bTa.setMulInverseMul(bodyB.getTransform(), bodyA.getTransform());
    const int numRays = rayShape->getRays().m_size;
    hkShapeRayCastInput rayInput;
    const hkMultiRayShape::Ray* ray = rayShape->getRays().m_data;
    for (int i = 0; i < numRays; ray++, i++)
    {
        rayInput.m_from._setTransformedPos(bTa, ray->m_start);
        rayInput.m_to._setTransformedPos(bTa, ray->m_end);
        hkShapeRayCastOutput rayResults;
        rayResults.m_hitFraction = 1.0f;
        hkBool rayHit = convexShape->castRay(rayInput, rayResults);
        if (!rayHit)
        {
            if (m_contactPointIds.m_data[i] != 0xffff)
            {
                m_contactMgr->removeContactPoint(m_contactPointIds.m_data[i]);
                m_contactPointIds.m_data[i] = 0xffff;
            }
        }
        else
        {
            hkProcessCdPoint* point = result.m_firstFreeContactPoint;
            hkVector4 hitpoint;
            hitpoint.setInterpolate4(rayInput.m_from, rayInput.m_to, rayResults.m_hitFraction);
            point->m_contact.getPosition().setTransformedPos(bodyB.getTransform(), hitpoint);
            point->m_contact.getSeparatingNormal().setRotatedDir(bodyB.getTransform().getRotation(), rayResults.m_normal);
            ((float*)&point->m_contact.getSeparatingNormal())[3] = (rayResults.m_hitFraction - 1.0f) * ((const float*)&ray->m_start)[3] + rayShape->getRayPenetrationDistance();
            if (m_contactPointIds[i] == 0xffff)
            {
                m_contactPointIds[i] = m_contactMgr->addContactPoint(bodyA, bodyB, input, point->m_contact);
            }
            if (m_contactPointIds[i] != 0xffff)
            {
                result.m_firstFreeContactPoint++;
                point->m_contactPointId = m_contactPointIds[i];
            }
        }
    }
    HK_TIMER_END();
}

// FUNCTION PC1.2.1 0x008F7EF0 XB1.2.1 0x82814528 PC1.2 0x007500F0 PC1.1 0x007E9EB0 PC1.0 0x007E9CD0 XB1.0 ?.

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008F7CD0 XB1.2.1 0x82814418 PC1.2 F0x0074F570 PC1.1 0x007E9C90 PC1.0 0x007E9AB0 XB1.0 ?.

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008F7D10 XB1.2.1 0x82814468 PC1.2 F0x0074FB70 PC1.1 0x007E9CD0 PC1.0 0x007E9AF0 XB1.0 ?.

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008F78B0 XB1.2.1 0x82813F18 PC1.2 0x0074FAB0 PC1.1 0x007E9880 PC1.0 0x007E96A0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F7C70 XB1.2.1 ? PC1.2 0x0074FE70 PC1.1 0x007E9C40 PC1.0 0x007E9A60 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F7F20 XB1.2.1 0x82814680 PC1.2 0x00750120 PC1.1 0x007E9EE0 PC1.0 0x007E9D00 XB1.0 ?.
hkCollisionAgent* hkMultiRayConvexAgent::createConvexMultiRayAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkSymmetricAgent<hkMultiRayConvexAgent>(bodyA, bodyB, input, mgr);
}
// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008F7E20 XB1.2.1 0x82814590 PC1.2 0x00750020 PC1.1 0x007E9DE0 PC1.0 0x007E9C00 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F7F60 XB1.2.1 0x828146F8 PC1.2 0x00750160 PC1.1 0x007E9F20 PC1.0 0x007E9D40 XB1.0 ?.
void HK_CALL hkMultiRayConvexAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::AgentFuncs af;
    af.m_createFunc = createConvexMultiRayAgent;
    af.m_getPenetrationsFunc = staticGetPenetrations;
    af.m_getClosestPointFunc = hkSymmetricAgent<hkMultiRayConvexAgent>::staticGetClosestPoints;
    af.m_linearCastFunc = hkSymmetricAgent<hkMultiRayConvexAgent>::staticLinearCast;
    af.m_isFlipped = true;
    af.m_isPredictive = true;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_CONVEX, HK_SHAPE_MULTI_RAY);

    af.m_createFunc = createMultiRayConvexAgent;
    af.m_getPenetrationsFunc = staticGetPenetrations;
    af.m_getClosestPointFunc = staticGetClosestPoints;
    af.m_linearCastFunc = hkIterativeLinearCastAgent::staticLinearCast;
    af.m_isFlipped = false;
    af.m_isPredictive = true;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_MULTI_RAY, HK_SHAPE_CONVEX);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void HK_CALL hkMultiRayConvexAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
}
