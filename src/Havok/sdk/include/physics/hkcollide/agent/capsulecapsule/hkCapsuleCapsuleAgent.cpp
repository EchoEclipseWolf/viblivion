// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkCapsuleCapsuleAgent.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/capsulecapsule/hkCapsuleCapsuleAgent.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/Capsule/hkCapsuleShape.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkinternal/collide/util/hkCollideCapsuleUtil.h>
#include <hkinternal/collide/util/hkCollideTriangleUtil.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>

// FUNCTION PC1.2.1 0x008FA150 XB1.2.1 ? PC1.2 0x0075A2B0 PC1.1 0x007EDFD0 PC1.0 0x007EDEE0 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FA110 XB1.2.1 0x82816F98 PC1.2 0x00752310 PC1.1 0x007EBFE0 PC1.0 0x007EBEF0 XB1.0 ?.
hkCollisionAgent* HK_CALL hkCapsuleCapsuleAgent::createCapsuleCapsuleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkCapsuleCapsuleAgent(mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FA950 XB1.2.1 0x828178F0 PC1.2 0x00752B20 PC1.1 0x007EC7F0 PC1.0 0x007EC700 XB1.0 ?.
void HK_CALL hkCapsuleCapsuleAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::AgentFuncs af;
    af.m_createFunc = createCapsuleCapsuleAgent;
    af.m_getPenetrationsFunc = staticGetPenetrations;
    af.m_getClosestPointFunc = staticGetClosestPoints;
    af.m_linearCastFunc = staticLinearCast;
    af.m_isFlipped = false;
    af.m_isPredictive = false;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_CAPSULE, HK_SHAPE_CAPSULE);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FA3B0 XB1.2.1 0x828172C0 PC1.2 0x00752580 PC1.1 0x007EC250 PC1.0 0x007EC160 XB1.0 ?.
void hkCapsuleCapsuleAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("CapsCaps", HK_NULL);
    const hkCapsuleShape* capsuleA = static_cast<const hkCapsuleShape*>(bodyA.getShape());
    const hkCapsuleShape* capsuleB = static_cast<const hkCapsuleShape*>(bodyB.getShape());
    hkCdPoint event(bodyA, bodyB);
    hkVector4 capsuleAInWorld[2];
    hkVector4 capsuleBInWorld[2];
    hkVector4Util::transformPoints(bodyA.getTransform(), &capsuleA->getVertex(0), 2, capsuleAInWorld);
    hkVector4Util::transformPoints(bodyB.getTransform(), &capsuleB->getVertex(0), 2, capsuleBInWorld);
    hkReal tolerance = input.m_tolerance;
    hkReal radiusB = capsuleB->getRadius();
    hkReal radiusA = capsuleA->getRadius();
    if (hkCollideCapsuleUtilClostestPointCapsVsCaps(capsuleAInWorld, radiusA, capsuleBInWorld, radiusB, tolerance, event.m_contact) == HK_SUCCESS)
    {
        collector.addCdPoint(event);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FA580 XB1.2.1 0x828174B0 PC1.2 0x00752750 PC1.1 0x007EC420 PC1.0 0x007EC330 XB1.0 ?.
void HK_CALL hkCapsuleCapsuleAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("CapsCaps", HK_NULL);
    const hkCapsuleShape* capsuleA = static_cast<const hkCapsuleShape*>(bodyA.getShape());
    const hkCapsuleShape* capsuleB = static_cast<const hkCapsuleShape*>(bodyB.getShape());
    hkCdPoint event(bodyA, bodyB);
    hkVector4 capsuleAInWorld[2];
    hkVector4 capsuleBInWorld[2];
    hkVector4Util::transformPoints(bodyA.getTransform(), &capsuleA->getVertex(0), 2, capsuleAInWorld);
    hkVector4Util::transformPoints(bodyB.getTransform(), &capsuleB->getVertex(0), 2, capsuleBInWorld);
    hkReal tolerance = input.m_tolerance;
    hkReal radiusB = capsuleB->getRadius();
    hkReal radiusA = capsuleA->getRadius();
    if (hkCollideCapsuleUtilClostestPointCapsVsCaps(capsuleAInWorld, radiusA, capsuleBInWorld, radiusB, tolerance, event.m_contact) == HK_SUCCESS)
    {
        collector.addCdPoint(event);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FA750 XB1.2.1 0x828176A0 PC1.2 0x00752920 PC1.1 0x007EC5F0 PC1.0 0x007EC500 XB1.0 ?.
void HK_CALL hkCapsuleCapsuleAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
    HK_TIMER_BEGIN("CapsCaps", HK_NULL);
    const hkCapsuleShape* capsuleA = static_cast<const hkCapsuleShape*>(bodyA.getShape());
    const hkCapsuleShape* capsuleB = static_cast<const hkCapsuleShape*>(bodyB.getShape());
    hkVector4 capsuleAInWorld[2];
    hkVector4 capsuleBInWorld[2];
    hkVector4Util::transformPoints(bodyA.getTransform(), &capsuleA->getVertex(0), 2, capsuleAInWorld);
    hkVector4Util::transformPoints(bodyB.getTransform(), &capsuleB->getVertex(0), 2, capsuleBInWorld);
    hkVector4 dA; dA.setSub4(capsuleAInWorld[1], capsuleAInWorld[0]);
    hkVector4 dB; dB.setSub4(capsuleBInWorld[1], capsuleBInWorld[0]);
    hkCollideTriangleUtil::ClosestLineSegLineSegResult result;
    hkCollideTriangleUtil::closestLineSegLineSeg(capsuleAInWorld[0], dA, capsuleBInWorld[0], dB, result);
    const hkReal radiusSum = capsuleA->getRadius() + capsuleB->getRadius();
    if (result.m_distanceSquared < radiusSum * radiusSum)
    {
        collector.addCdBodyPair(bodyA, bodyB);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FA930 XB1.2.1 0x828178D8 PC1.2 0x00752B00 PC1.1 0x007EC7D0 PC1.0 0x007EC6E0 XB1.0 ?.
void hkCapsuleCapsuleAgent::getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
    staticGetPenetrations(bodyA, bodyB, input, collector);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FA180 XB1.2.1 0x82817018 PC1.2 0x00752350 PC1.1 0x007EC020 PC1.0 0x007EBF30 XB1.0 ?.
void hkCapsuleCapsuleAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result)
{
    HK_TIMER_BEGIN("CapsCaps", HK_NULL);
    hkContactPoint points[3];
    const hkReal tolerance = input.m_tolerance;
    points[0].m_separatingNormal(3) = tolerance;
    points[1].m_separatingNormal(3) = tolerance;
    points[2].m_separatingNormal(3) = tolerance;
    /* the shapes and world-space vertices live in an inner scope: it puts points[] at the bottom of the frame */
    {
        const hkCapsuleShape* capsuleA = static_cast<const hkCapsuleShape*>(bodyA.getShape());
        const hkCapsuleShape* capsuleB = static_cast<const hkCapsuleShape*>(bodyB.getShape());
        hkVector4 capsuleAInWorld[2];
        hkVector4 capsuleBInWorld[2];
        hkVector4Util::transformPoints(bodyA.getTransform(), &capsuleA->getVertex(0), 2, capsuleAInWorld);
        hkVector4Util::transformPoints(bodyB.getTransform(), &capsuleB->getVertex(0), 2, capsuleBInWorld);
        hkCollideCapsuleUtilManifoldCapsVsCaps(capsuleAInWorld, capsuleA->getRadius(), capsuleBInWorld, capsuleB->getRadius(), points);
    }
    for (int i = 0; i < 3; i++)
    {
        if (points[i].m_separatingNormal(3) < input.m_tolerance)
        {
            if (m_contactPointId[i] == HK_INVALID_CONTACT_POINT)
            {
                m_contactPointId[i] = m_contactMgr->addContactPoint(bodyA, bodyB, input, points[i]);
            }
            if (m_contactPointId[i] != HK_INVALID_CONTACT_POINT)
            {
                hkProcessCdPoint* out = result.m_firstFreeContactPoint++;
                out->m_contact = points[i];
                out->m_contactPointId = m_contactPointId[i];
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

// Name src: EXE.
// FUNCTION PC1.2.1 F0x008FA0D0 XB1.2.1 ? PC1.2 F0x007522D0 PC1.1 F0x007EB280 PC1.0 F0x007EBEB0 XB1.0 ?.
void hkCapsuleCapsuleAgent::cleanup()
{
    for (int i = 0; i < 3; ++i)
    {
        if (m_contactPointId[i] != 0xffff)
            m_contactMgr->removeContactPoint(m_contactPointId[i]);
    }
    delete this;
}
