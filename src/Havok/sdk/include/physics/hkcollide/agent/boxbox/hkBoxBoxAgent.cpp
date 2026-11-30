// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkBoxBoxAgent.obj).

#include <string.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/boxbox/hkBoxBoxAgent.h>
#include <hkinternal/collide/boxbox/hkBoxBoxCollisionDetection.h>
#include <hkcollide/agent/gjk/hkGskfAgent.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/Box/hkBoxShape.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/linear/hkTransform.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkBoxBoxCollisionDetection::hkBoxBoxCollisionDetection(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput* env, hkContactMgr* mgr, hkProcessCollisionOutput* result, const hkTransform& aTb, const hkTransform& wTa, const hkVector4& radiusA, const hkTransform& wTb, const hkVector4& radiusB, hkReal tolerance)
    : m_bodyA(&bodyA), m_bodyB(&bodyB), m_env(env), m_contactMgr(mgr), m_result(result), m_wTa(&wTa), m_wTb(&wTb), m_aTb(aTb)
{
    memcpy(&m_radiusA, &radiusA, sizeof(m_radiusA));
    memcpy(&m_radiusB, &radiusB, sizeof(m_radiusB));
    m_tolerance = tolerance;
    m_tolerance4.setAll(m_tolerance);
    m_boundaryTolerance = 0.01f;
    m_keepRadiusA.setAdd4(m_tolerance4, m_radiusA);
    m_keepRadiusB.setAdd4(m_tolerance4, m_radiusB);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008FDA30 XB1.2.1 0x8281B988 PC1.2 0x00755C00 PC1.1 0x007EF900 PC1.0 0x007EF810 XB1.0 ?.
void hkBoxBoxAgent::cleanup()
{
    for (int i = 0; i < m_manifold.m_numPoints; ++i)
    {
        m_contactMgr->removeContactPoint(m_manifold.m_contactPoints[i].m_contactPointId);
    }
    delete this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FDFD0 XB1.2.1 0x8281C068 PC1.2 0x007561A0 PC1.1 0x007EFEA0 PC1.0 0x007EFDB0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008FE210 XB1.2.1 0x8281C318 PC1.2 0x007563E0 PC1.1 0x007F00E0 PC1.0 0x007EFFF0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FDA70 XB1.2.1 0x8281B9F8 PC1.2 0x00755C40 PC1.1 0x007EF940 PC1.0 0x007EF850 XB1.0 ?.
hkCollisionAgent* HK_CALL hkBoxBoxAgent::createBoxBoxAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    const float specializationFactor = 1.999f;
    const hkBoxShape* boxA = static_cast<const hkBoxShape*>(bodyA.getShape());
    const hkBoxShape* boxB = static_cast<const hkBoxShape*>(bodyB.getShape());
    if (boxA->m_halfExtents(3) * specializationFactor <= input.m_tolerance || boxB->m_halfExtents(3) * specializationFactor <= input.m_tolerance)
    {
        return hkGskfAgent::createGskfAgent(bodyA, bodyB, input, mgr);
    }
    return new hkBoxBoxAgent(mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FE230 XB1.2.1 0x8281C330 PC1.2 0x00756400 PC1.1 0x007F0100 PC1.0 0x007F0010 XB1.0 ?.
void HK_CALL hkBoxBoxAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::AgentFuncs af;
    af.m_createFunc = createBoxBoxAgent;
    af.m_getPenetrationsFunc = staticGetPenetrations;
    af.m_getClosestPointFunc = staticGetClosestPoints;
    af.m_linearCastFunc = staticLinearCast;
    af.m_isFlipped = false;
    af.m_isPredictive = false;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_BOX, HK_SHAPE_BOX);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FDD90 XB1.2.1 0x8281BDC8 PC1.2 0x00755F60 PC1.1 0x007EFC60 PC1.0 0x007EFB70 XB1.0 ?.
void HK_CALL hkBoxBoxAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("BoxBox", HK_NULL);
    const hkBoxShape* boxA = static_cast<const hkBoxShape*>(bodyA.getShape());
    const hkBoxShape* boxB = static_cast<const hkBoxShape*>(bodyB.getShape());
    hkVector4 rA4; rA4.setAll(boxA->getRadius());
    hkVector4 rA; rA.setAdd4(boxA->getHalfExtents(), rA4);
    hkVector4 rB4; rB4.setAll(boxB->getRadius());
    hkVector4 rB; rB.setAdd4(boxB->getHalfExtents(), rB4);
    hkTransform aTb;
    aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
    hkBoxBoxCollisionDetection bbcd(bodyA, bodyB, HK_NULL, HK_NULL, HK_NULL, aTb, bodyA.getTransform(), rA, bodyB.getTransform(), rB, input.m_tolerance);
    hkCdPoint point(bodyA, bodyB);
    hkBool hit = bbcd.calculateClosestPoint(point.m_contact);
    if (hit)
    {
        collector.addCdPoint(point);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FDFF0 XB1.2.1 0x8281C080 PC1.2 0x007561C0 PC1.1 0x007EFEC0 PC1.0 0x007EFDD0 XB1.0 ?.
void HK_CALL hkBoxBoxAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
    HK_TIMER_BEGIN("BoxBox", HK_NULL);
    const hkBoxShape* boxA = static_cast<const hkBoxShape*>(bodyA.getShape());
    const hkBoxShape* boxB = static_cast<const hkBoxShape*>(bodyB.getShape());
    hkVector4 rA4; rA4.setAll(boxA->getRadius());
    hkVector4 rA; rA.setAdd4(boxA->getHalfExtents(), rA4);
    hkVector4 rB4; rB4.setAll(boxB->getRadius());
    hkVector4 rB; rB.setAdd4(boxB->getHalfExtents(), rB4);
    hkTransform aTb;
    aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
    hkBoxBoxCollisionDetection bbcd(bodyA, bodyB, HK_NULL, HK_NULL, HK_NULL, aTb, bodyA.getTransform(), rA, bodyB.getTransform(), rB, input.m_tolerance);
    bbcd.initWorkVariables();
    if (!bbcd.checkIntersection(bbcd.m_tolerance4))
    {
        collector.addCdBodyPair(bodyA, bodyB);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FDB70 XB1.2.1 0x8281BB68 PC1.2 0x00755D40 PC1.1 0x007EFA40 PC1.0 0x007EF950 XB1.0 ?.
void hkBoxBoxAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result)
{
    HK_TIMER_BEGIN("BoxBox", HK_NULL);
    const hkBoxShape* boxA = static_cast<const hkBoxShape*>(bodyA.getShape());
    const hkBoxShape* boxB = static_cast<const hkBoxShape*>(bodyB.getShape());
    hkVector4 rA4; rA4.setAll(boxA->getRadius());
    hkVector4 rA; rA.setAdd4(boxA->getHalfExtents(), rA4);
    hkVector4 rB4; rB4.setAll(boxB->getRadius());
    hkVector4 rB; rB.setAdd4(boxB->getHalfExtents(), rB4);
    hkTransform aTb;
    aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
    hkBoxBoxCollisionDetection bbcd(bodyA, bodyB, &input, m_contactMgr, &result, aTb, bodyA.getTransform(), rA, bodyB.getTransform(), rB, input.m_tolerance);
    bbcd.calcManifold(m_manifold);
    HK_TIMER_END();
}

// GLOBAL PC1.2.1 0x00BA81CC XB1.2.1 ? PC1.2 0x00B9CBCC PC1.1 0x00B67224 PC1.0 0x00B4D59C XB1.0 ?. Name src: TDU PDB
hkBool hkBoxBoxAgent::m_attemptToFindAllEdges = false;
