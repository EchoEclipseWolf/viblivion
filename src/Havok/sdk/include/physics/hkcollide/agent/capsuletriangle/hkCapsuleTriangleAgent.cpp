// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkCapsuleTriangleAgent.obj).

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/capsuletriangle/hkCapsuleTriangleAgent.h>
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
#include <hkcollide/shape/Triangle/hkTriangleShape.h>
#include <hkinternal/collide/util/hkCollideCapsuleUtil.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008FA0D0 XB1.2.1 ? PC1.2 0x007522D0 PC1.1 0x007EB280 PC1.0 0x007EBEB0 XB1.0 ?.
void hkCapsuleTriangleAgent::cleanup()
{
    for (int i = 0; i < 3; ++i)
    {
        if (m_contactPointId[i] != 0xffff)
            m_contactMgr->removeContactPoint(m_contactPointId[i]);
    }
    delete this;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkCapsuleTriangleAgent::hkCapsuleTriangleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
    : hkIterativeLinearCastAgent(mgr)
{
    m_contactPointId[0] = HK_INVALID_CONTACT_POINT;
    m_contactPointId[1] = HK_INVALID_CONTACT_POINT;
    m_contactPointId[2] = HK_INVALID_CONTACT_POINT;
    const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(bodyB.getShape());
    hkCollideTriangleUtil::setupPointTriangleDistanceCache(&triangle->getVertex(0), m_triangleCache);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F92C0 XB1.2.1 0x82815F10 PC1.2 0x007515B0 PC1.1 0x007EB2C0 PC1.0 0x007EB0A0 XB1.0 ?.
hkCollisionAgent* HK_CALL hkCapsuleTriangleAgent::createCapsuleTriangleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkCapsuleTriangleAgent(bodyA, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F9410 XB1.2.1 0x82816080 PC1.2 0x00751610 PC1.1 0x007EB320 PC1.0 0x007EB1F0 XB1.0 ?.
hkCollisionAgent* HK_CALL hkCapsuleTriangleAgent::createTriangleCapsuleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkSymmetricAgent<hkCapsuleTriangleAgent>(bodyA, bodyB, input, mgr);
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008F9320 XB1.2.1 0x82815F98 PC1.2 0x00750290 PC1.1 0x007E9250 PC1.0 0x007EB100 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F9EA0 XB1.2.1 0x82816CC8 PC1.2 F0x00751CF0 PC1.1 0x007EBDB0 PC1.0 0x007EBC80 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F9EE0 XB1.2.1 0x82816D18 PC1.2 0x007520E0 PC1.1 0x007EBDF0 PC1.0 0x007EBCC0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F9F20 XB1.2.1 0x82816D68 PC1.2 F0x007518A0 PC1.1 0x007EBE30 PC1.0 0x007EBD00 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F9F60 XB1.2.1 0x82816DB8 PC1.2 0x00752160 PC1.1 0x007EBE70 PC1.0 0x007EBD40 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F9FA0 XB1.2.1 0x82816E08 PC1.2 F0x00751670 PC1.1 0x007EBEB0 PC1.0 0x007EBD80 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FA040 XB1.2.1 0x82816EC8 PC1.2 0x00752240 PC1.1 0x007EBF50 PC1.0 0x007EBE20 XB1.0 ?.
void HK_CALL hkCapsuleTriangleAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::AgentFuncs af;
    af.m_createFunc = createTriangleCapsuleAgent;
    af.m_getPenetrationsFunc = hkSymmetricAgent<hkCapsuleTriangleAgent>::staticGetPenetrations;
    af.m_getClosestPointFunc = hkSymmetricAgent<hkCapsuleTriangleAgent>::staticGetClosestPoints;
    af.m_linearCastFunc = hkSymmetricAgent<hkCapsuleTriangleAgent>::staticLinearCast;
    af.m_isFlipped = true;
    af.m_isPredictive = false;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_TRIANGLE, HK_SHAPE_CAPSULE);

    af.m_createFunc = createCapsuleTriangleAgent;
    af.m_getPenetrationsFunc = staticGetPenetrations;
    af.m_getClosestPointFunc = staticGetClosestPoints;
    af.m_linearCastFunc = staticLinearCast;
    af.m_isFlipped = false;
    af.m_isPredictive = false;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_CAPSULE, HK_SHAPE_TRIANGLE);
}

// Name src: TDU PDB; params from TH1 PDB getClosestPointsPublic.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkCapsuleTriangleAgent::getClosestPointsInl(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCollideTriangleUtil::PointTriangleDistanceCache& cache, int searchManifold, hkContactPoint* points)
{
    const hkCapsuleShape* capsule = static_cast<const hkCapsuleShape*>(bodyA.getShape());
    const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(bodyB.getShape());
    hkVector4 capsuleInWorld[2];
    hkVector4Util::transformPoints(bodyA.getTransform(), &capsule->getVertex(0), 2, capsuleInWorld);
    hkVector4 triangleInWorld[3];
    hkVector4Util::transformPoints(bodyB.getTransform(), &triangle->getVertex(0), 3, triangleInWorld);
    hkCollideCapsuleUtilCapsVsTri(capsuleInWorld, capsule->getRadius(), triangleInWorld, triangle->getRadius(), cache, input.m_tolerance, searchManifold, points);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F96A0 XB1.2.1 0x828163B8 PC1.2 0x007518A0 PC1.1 0x007EB5B0 PC1.0 0x007EB480 XB1.0 ?.
void hkCapsuleTriangleAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("CapsTriangle", HK_NULL);
    hkCdPoint event(bodyA, bodyB);
    hkContactPoint points[3];
    getClosestPointsInl(bodyA, bodyB, input, m_triangleCache, 0, points);
    if (points[0].m_separatingNormal(3) < points[1].m_separatingNormal(3))
    {
        if (points[0].m_separatingNormal(3) < input.m_tolerance)
        {
            event.m_contact = points[0];
            collector.addCdPoint(event);
        }
    }
    else if (points[1].m_separatingNormal(3) < input.m_tolerance)
    {
        event.m_contact = points[1];
        collector.addCdPoint(event);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F98C0 XB1.2.1 0x82816618 PC1.2 0x00751AC0 PC1.1 0x007EB7D0 PC1.0 0x007EB6A0 XB1.0 ?.
void HK_CALL hkCapsuleTriangleAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("CapsTriangle", HK_NULL);
    hkContactPoint points[3];
    hkCollideTriangleUtil::PointTriangleDistanceCache cache;
    hkCollideTriangleUtil::setupPointTriangleDistanceCache(&static_cast<const hkTriangleShape*>(bodyB.getShape())->getVertex(0), cache);
    hkCdPoint event(bodyA, bodyB);
    getClosestPointsInl(bodyA, bodyB, input, cache, 0, points);
    if (points[0].m_separatingNormal(3) < points[1].m_separatingNormal(3))
    {
        if (points[0].m_separatingNormal(3) < input.m_tolerance)
        {
            event.m_contact = points[0];
            collector.addCdPoint(event);
        }
    }
    else if (points[1].m_separatingNormal(3) < input.m_tolerance)
    {
        event.m_contact = points[1];
        collector.addCdPoint(event);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F9AF0 XB1.2.1 0x82816890 PC1.2 0x00751CF0 PC1.1 0x007EBA00 PC1.0 0x007EB8D0 XB1.0 ?.
void hkCapsuleTriangleAgent::getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
    HK_TIMER_BEGIN("CapsTriangle", HK_NULL);
    hkContactPoint points[3];
    getClosestPointsInl(bodyA, bodyB, input, m_triangleCache, 0, points);
    if (points[0].m_separatingNormal(3) < 0.0f || points[1].m_separatingNormal(3) < 0.0f)
        collector.addCdBodyPair(bodyA, bodyB);
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F9CC0 XB1.2.1 0x82816AA0 PC1.2 0x00751EC0 PC1.1 0x007EBBD0 PC1.0 0x007EBAA0 XB1.0 ?.
void HK_CALL hkCapsuleTriangleAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
    HK_TIMER_BEGIN("CapsTriangle", HK_NULL);
    hkContactPoint points[3];
    hkCollideTriangleUtil::PointTriangleDistanceCache cache;
    hkCollideTriangleUtil::setupPointTriangleDistanceCache(&static_cast<const hkTriangleShape*>(bodyB.getShape())->getVertex(0), cache);
    {
        const hkCapsuleShape* capsule = static_cast<const hkCapsuleShape*>(bodyA.getShape());
        hkVector4 capsuleInWorld[2];
        hkVector4Util::transformPoints(bodyA.getTransform(), &capsule->getVertex(0), 2, capsuleInWorld);
        hkVector4 triangleInWorld[3];
        hkVector4Util::transformPoints(bodyB.getTransform(), &static_cast<const hkTriangleShape*>(bodyB.getShape())->getVertex(0), 3, triangleInWorld);
        hkCollideCapsuleUtilCapsVsTri(capsuleInWorld, capsule->getRadius(), triangleInWorld, static_cast<const hkTriangleShape*>(bodyB.getShape())->getRadius(), cache, input.m_tolerance, 0, points);
    }
    if (points[0].m_separatingNormal(3) < 0.0f || points[1].m_separatingNormal(3) < 0.0f)
        collector.addCdBodyPair(bodyA, bodyB);
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F9470 XB1.2.1 0x82816118 PC1.2 0x00751670 PC1.1 0x007EB380 PC1.0 0x007EB250 XB1.0 ?.
void hkCapsuleTriangleAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result)
{
    HK_TIMER_BEGIN("CapsuleTri", HK_NULL);
    hkContactPoint points[3];
    getClosestPointsInl(bodyA, bodyB, input, m_triangleCache, 1, points);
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

