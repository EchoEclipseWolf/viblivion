// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkSphereCapsuleAgent.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/spherecapsule/hkSphereCapsuleAgent.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/agent/symmetric/hkSymmetricAgent.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/Capsule/hkCapsuleShape.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkcollide/shape/Sphere/hkSphereShape.h>
#include <hkinternal/collide/util/hkCollideTriangleUtil.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008FC1C0 XB1.2.1 0x82819A90 PC1.2 0x00754390 PC1.1 0x007EE090 PC1.0 0x007EDFA0 XB1.0 ?.
hkCollisionAgent* HK_CALL hkSphereCapsuleAgent::createSphereCapsuleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkSphereCapsuleAgent(mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FC1F0 XB1.2.1 0x82819BE8 PC1.2 0x007543C0 PC1.1 0x007EE0C0 PC1.0 0x007EDFD0 XB1.0 ?.
hkCollisionAgent* HK_CALL hkSphereCapsuleAgent::createCapsuleSphereAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkSymmetricAgent<hkSphereCapsuleAgent>(mgr);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkBool hkSphereCapsuleAgent::getClosestPoint(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactPoint& contactOut)
{
    const hkSphereShape* sphere = static_cast<const hkSphereShape*>(bodyA.getShape());
    const hkCapsuleShape* capsule = static_cast<const hkCapsuleShape*>(bodyB.getShape());
    const hkVector4* spherePosition = &bodyA.getTransform().getTranslation();
    hkVector4 capsuleInWorld[2];
    hkVector4Util::transformPoints(bodyB.getTransform(), &capsule->getVertex(0), 2, capsuleInWorld);
    hkCollideTriangleUtil::ClosestPointLineSegResult result;
    hkCollideTriangleUtil::closestPointLineSeg(*spherePosition, capsuleInWorld[0], capsuleInWorld[1], result);
    const float radiusSum = sphere->getRadius() + capsule->getRadius();
    hkVector4 delta; delta.setSub4(*spherePosition, result.m_pointOnEdge);
    const float limit = radiusSum + input.m_tolerance;
    const float distanceSquared = delta.lengthSquared3();
    if (distanceSquared >= limit * limit)
    {
        return false;
    }
    float distance;
    if (distanceSquared > 0.0f)
    {
        contactOut.setSeparatingNormal(delta);
        distance = hkMath::sqrt(distanceSquared);
    }
    else
    {
        distance = 0.0f;
        hkVector4 axis;
        axis.setSub4(capsuleInWorld[1], capsuleInWorld[0]);
        float minimum = hkMath::fabs(axis(0));
        const float ay = hkMath::fabs(axis(1));
        const float az = hkMath::fabs(axis(2));
        int smallest = 0;
        int a = 1;
        int b = 2;
        if (ay < minimum)
        {
            minimum = ay;
            a = 0;
            smallest = 1;
        }
        if (az < minimum)
        {
            b = smallest;
            smallest = 2;
        }
        hkVector4& perpendicular = contactOut.getSeparatingNormal();
        perpendicular(smallest) = 0.0f;
        perpendicular(3) = 0.0f;
        perpendicular(a) = axis(b);
        perpendicular(b) = -axis(a);
    }
    contactOut.getSeparatingNormal().normalize3();
    const float t = capsule->getRadius() - distance;
    contactOut.getPosition().setAddMul4(*spherePosition, contactOut.getSeparatingNormal(), t);
    contactOut.m_separatingNormal(3) = distance - radiusSum;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FCB50 XB1.2.1 0x8281A5F8 PC1.2 0x00754D20 PC1.1 0x007EEA20 PC1.0 0x007EE930 XB1.0 ?.
void HK_CALL hkSphereCapsuleAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
    HK_TIMER_BEGIN("SphereCapsule", HK_NULL);
    const hkSphereShape* sphere = static_cast<const hkSphereShape*>(bodyA.getShape());
    const hkCapsuleShape* capsule = static_cast<const hkCapsuleShape*>(bodyB.getShape());
    const hkVector4* spherePosition = &bodyA.getTransform().getTranslation();
    hkVector4 capsuleInWorld[2];
    hkVector4Util::transformPoints(bodyB.getTransform(), &capsule->getVertex(0), 2, capsuleInWorld);
    hkCollideTriangleUtil::ClosestPointLineSegResult result;
    hkCollideTriangleUtil::closestPointLineSeg(*spherePosition, capsuleInWorld[0], capsuleInWorld[1], result);
    const float radiusSum = capsule->getRadius() + sphere->getRadius();
    hkVector4 delta; delta.setSub4(result.m_pointOnEdge, *spherePosition);
    const hkReal d2 = delta.lengthSquared3();
    if (d2 < radiusSum * radiusSum)
    {
        collector.addCdBodyPair(bodyA, bodyB);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FCCD0 XB1.2.1 0x8281A7C8 PC1.2 0x00754EA0 PC1.1 0x007EEBA0 PC1.0 0x007EEAB0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008FCCF0 XB1.2.1 0x8281A7E0 PC1.2 0x00754EC0 PC1.1 0x007EEBC0 PC1.0 0x007EEAD0 XB1.0 ?.

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008FCD70 XB1.2.1 0x8281A878 PC1.2 0x00754F40 PC1.1 0x007EEC40 PC1.0 0x007EEB50 XB1.0 ?.
// FUNCTION PC1.2.1 0x008FCDF0 XB1.2.1 0x8281A918 PC1.2 0x00754FC0 PC1.1 0x007EECC0 PC1.0 0x007EEBD0 XB1.0 ?.

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008FCD30 XB1.2.1 0x8281A828 PC1.2 0x00754F00 PC1.1 0x007EEC00 PC1.0 0x007EEB10 XB1.0 ?.
// FUNCTION PC1.2.1 0x008FCDB0 XB1.2.1 0x8281A8C8 PC1.2 0x00754F80 PC1.1 0x007EEC80 PC1.0 0x007EEB90 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FCE90 XB1.2.1 0x8281A9D8 PC1.2 0x00755060 PC1.1 0x007EED60 PC1.0 0x007EEC70 XB1.0 ?.
void HK_CALL hkSphereCapsuleAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::AgentFuncs af;
    af.m_createFunc = createCapsuleSphereAgent;
    af.m_getPenetrationsFunc = hkSymmetricAgent<hkSphereCapsuleAgent>::staticGetPenetrations;
    af.m_getClosestPointFunc = hkSymmetricAgent<hkSphereCapsuleAgent>::staticGetClosestPoints;
    af.m_linearCastFunc = hkSymmetricAgent<hkSphereCapsuleAgent>::staticLinearCast;
    af.m_isFlipped = true;
    af.m_isPredictive = false;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_CAPSULE, HK_SHAPE_SPHERE);

    af.m_createFunc = createSphereCapsuleAgent;
    af.m_getPenetrationsFunc = staticGetPenetrations;
    af.m_getClosestPointFunc = staticGetClosestPoints;
    af.m_linearCastFunc = staticLinearCast;
    af.m_isFlipped = false;
    af.m_isPredictive = false;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_SPHERE, HK_SHAPE_CAPSULE);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FC570 XB1.2.1 0x82819FC8 PC1.2 0x00754740 PC1.1 0x007EE440 PC1.0 0x007EE350 XB1.0 ?.
void hkSphereCapsuleAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("SphereCapsule", HK_NULL);
    hkCdPoint point(bodyA, bodyB);
    if (hkSphereCapsuleAgent::getClosestPoint(bodyA, bodyB, input, point.m_contact))
    {
        collector.addCdPoint(point);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FC860 XB1.2.1 0x8281A2E0 PC1.2 0x00754A30 PC1.1 0x007EE730 PC1.0 0x007EE640 XB1.0 ?.
void HK_CALL hkSphereCapsuleAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("SphereCapsule", HK_NULL);
    hkCdPoint point(bodyA, bodyB);
    if (hkSphereCapsuleAgent::getClosestPoint(bodyA, bodyB, input, point.m_contact))
    {
        collector.addCdPoint(point);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FC220 XB1.2.1 0x82819C58 PC1.2 0x007543F0 PC1.1 0x007EE0F0 PC1.0 0x007EE000 XB1.0 ?.
void hkSphereCapsuleAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result)
{
    HK_TIMER_BEGIN("SphereCapsule", HK_NULL);
    hkProcessCdPoint* point = result.m_firstFreeContactPoint;
    if (hkSphereCapsuleAgent::getClosestPoint(bodyA, bodyB, input, point->m_contact))
    {
        if (m_contactPointId == HK_INVALID_CONTACT_POINT)
        {
            m_contactPointId = m_contactMgr->addContactPoint(bodyA, bodyB, input, point->m_contact);
        }
        if (m_contactPointId != HK_INVALID_CONTACT_POINT)
        {
            point->m_contactPointId = m_contactPointId;
            result.m_firstFreeContactPoint++;
        }
    }
    else if (m_contactPointId != HK_INVALID_CONTACT_POINT)
    {
        m_contactMgr->removeContactPoint(m_contactPointId);
        m_contactPointId = HK_INVALID_CONTACT_POINT;
    }
    HK_TIMER_END();
}


// Name src: EXE.
// FUNCTION PC1.2.1 F0x008FA9A0 XB1.2.1 ? PC1.2 F0x00752B70 PC1.1 F0x007EC840 PC1.0 F0x007EC750 XB1.0 ?.
void hkSphereCapsuleAgent::cleanup()
{
    if (m_contactPointId != HK_INVALID_CONTACT_POINT)
        m_contactMgr->removeContactPoint(m_contactPointId);
    delete this;
}
