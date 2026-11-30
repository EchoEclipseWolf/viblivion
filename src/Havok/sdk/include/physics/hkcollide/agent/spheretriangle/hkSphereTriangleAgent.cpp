// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkSphereTriangleAgent.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/spheretriangle/hkSphereTriangleAgent.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCdPoint.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/agent/symmetric/hkSymmetricAgent.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkcollide/shape/Sphere/hkSphereShape.h>
#include <hkcollide/shape/Triangle/hkTriangleShape.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>

// FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FA9A0 XB1.2.1 0x82818BD8 PC1.2 0x00752B70 PC1.1 0x007EC840 PC1.0 0x007EC750 XB1.0 ?.
// FOLDED: ICF shares this body with the other single-contact-point iterative agents (SphereBox, SphereCapsule).
void hkSphereTriangleAgent::cleanup()
{
    if (m_contactPointId != HK_INVALID_CONTACT_POINT)
        m_contactMgr->removeContactPoint(m_contactPointId);
    delete this;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSphereTriangleAgent::hkSphereTriangleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
    : hkIterativeLinearCastAgent(mgr)
{
    m_contactPointId = HK_INVALID_CONTACT_POINT;
    const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(bodyB.getShape());
    hkCollideTriangleUtil::setupClosestPointTriangleCache(&triangle->getVertex(0), m_closestPointTriangleCache);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FB6E0 XB1.2.1 0x82818C38 PC1.2 0x007538B0 PC1.1 0x007ED580 PC1.0 0x007ED490 XB1.0 ?.
hkCollisionAgent* HK_CALL hkSphereTriangleAgent::createSphereTriangleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkSphereTriangleAgent(bodyA, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FB730 XB1.2.1 0x82818DA0 PC1.2 0x00753900 PC1.1 0x007ED5D0 PC1.0 0x007ED4E0 XB1.0 ?.
hkCollisionAgent* HK_CALL hkSphereTriangleAgent::createTriangleSphereAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkSymmetricAgent<hkSphereTriangleAgent>(bodyA, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FBCE0 XB1.2.1 0x82819480 PC1.2 0x00753EB0 PC1.1 0x007EDB80 PC1.0 0x007EDA90 XB1.0 ?.
void hkSphereTriangleAgent::getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
    HK_TIMER_BEGIN("SphereTri", HK_NULL);
    const hkSphereShape* sphere = static_cast<const hkSphereShape*>(bodyA.getShape());
    const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(bodyB.getShape());
    hkVector4 sphereCenterInTriangle;
    sphereCenterInTriangle._setTransformedInversePos(bodyB.getTransform(), bodyA.getTransform().getTranslation());
    hkCollideTriangleUtil::ClosestPointTriangleResult result;
    hkCollideTriangleUtil::closestPointTriangle(sphereCenterInTriangle, &triangle->getVertex(0), m_closestPointTriangleCache, result);
    if (result.distance < sphere->getRadius() + triangle->getRadius())
    {
        collector.addCdBodyPair(bodyA, bodyB);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FBE30 XB1.2.1 0x82819618 PC1.2 0x00754000 PC1.1 0x007EDCD0 PC1.0 0x007EDBE0 XB1.0 ?.
void HK_CALL hkSphereTriangleAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
    HK_TIMER_BEGIN("SphereTri", HK_NULL);
    const hkSphereShape* sphere = static_cast<const hkSphereShape*>(bodyA.getShape());
    const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(bodyB.getShape());
    hkCollideTriangleUtil::ClosestPointTriangleCache cache;
    hkCollideTriangleUtil::setupClosestPointTriangleCache(&triangle->getVertex(0), cache);
    hkVector4 sphereCenterInTriangle;
    sphereCenterInTriangle._setTransformedInversePos(bodyB.getTransform(), bodyA.getTransform().getTranslation());
    hkCollideTriangleUtil::ClosestPointTriangleResult result;
    hkCollideTriangleUtil::closestPointTriangle(sphereCenterInTriangle, &triangle->getVertex(0), cache, result);
    if (result.distance < sphere->getRadius() + triangle->getRadius())
    {
        collector.addCdBodyPair(bodyA, bodyB);
    }
    HK_TIMER_END();
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008FBF90 XB1.2.1 0x828197C0 PC1.2 F0x00753660 PC1.1 0x007EDE30 PC1.0 0x007EDD40 XB1.0 ?.
// FUNCTION PC1.2.1 0x008FC010 XB1.2.1 0x82819860 PC1.2 0x007541E0 PC1.1 0x007EDEB0 PC1.0 0x007EDDC0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008FC090 XB1.2.1 0x82819900 PC1.2 0x00754260 PC1.1 0x007EDF30 PC1.0 0x007EDE40 XB1.0 ?.

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008FBFD0 XB1.2.1 0x82819810 PC1.2 0x007541A0 PC1.1 0x007EDE70 PC1.0 0x007EDD80 XB1.0 ?.
// FUNCTION PC1.2.1 0x008FC050 XB1.2.1 0x828198B0 PC1.2 0x00754220 PC1.1 0x007EDEF0 PC1.0 0x007EDE00 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FC130 XB1.2.1 0x828199C0 PC1.2 0x00754300 PC1.1 0x007EE000 PC1.0 0x007EDF10 XB1.0 ?.
void HK_CALL hkSphereTriangleAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::AgentFuncs af;
    af.m_createFunc = createTriangleSphereAgent;
    af.m_getPenetrationsFunc = hkSymmetricAgent<hkSphereTriangleAgent>::staticGetPenetrations;
    af.m_getClosestPointFunc = hkSymmetricAgent<hkSphereTriangleAgent>::staticGetClosestPoints;
    af.m_linearCastFunc = hkSymmetricAgent<hkSphereTriangleAgent>::staticLinearCast;
    af.m_isFlipped = true;
    af.m_isPredictive = false;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_TRIANGLE, HK_SHAPE_SPHERE);

    af.m_createFunc = createSphereTriangleAgent;
    af.m_getPenetrationsFunc = staticGetPenetrations;
    af.m_getClosestPointFunc = staticGetClosestPoints;
    af.m_linearCastFunc = staticLinearCast;
    af.m_isFlipped = false;
    af.m_isPredictive = false;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_SPHERE, HK_SHAPE_TRIANGLE);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSphereTriangleAgent::ClosestPointResult hkSphereTriangleAgent::getClosestPointInl(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCollideTriangleUtil::ClosestPointTriangleCache& cache, hkContactPoint& cpoint)
{
    const hkSphereShape* sphereA = static_cast<const hkSphereShape*>(bodyA.getShape());
    const hkTriangleShape* triB = static_cast<const hkTriangleShape*>(bodyB.getShape());
    const hkVector4& spherePos = bodyA.getTransform().getTranslation();
    hkVector4 triVertices[3];
    hkVector4Util::transformPoints(bodyB.getTransform(), &triB->getVertex(0), 3, triVertices);
    hkCollideTriangleUtil::ClosestPointTriangleResult cptr;
    hkCollideTriangleUtil::ClosestPointTriangleStatus status = hkCollideTriangleUtil::closestPointTriangle(spherePos, triVertices, cache, cptr);
    const float radiusSum = sphereA->getRadius() + triB->getRadius();
    if (cptr.distance < radiusSum + input.m_tolerance)
    {
        cpoint.getPosition().setAddMul4(spherePos, cptr.hitDirection, triB->getRadius() - cptr.distance);
        cpoint.setSeparatingNormal(cptr.hitDirection);
        cpoint.m_separatingNormal(3) = cptr.distance - radiusSum;
        if (status == hkCollideTriangleUtil::HIT_TRIANGLE_FACE)
        {
            return ST_CP_FACE;
        }
        return ST_CP_EDGE;
    }
    return ST_CP_MISS;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FB980 XB1.2.1 0x82819088 PC1.2 0x00753B50 PC1.1 0x007ED820 PC1.0 0x007ED730 XB1.0 ?.
void hkSphereTriangleAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("SphereTri", HK_NULL);
    hkCdPoint event(bodyA, bodyB);
    if (getClosestPointInl(bodyA, bodyB, input, m_closestPointTriangleCache, event.m_contact) != ST_CP_MISS)
    {
        collector.addCdPoint(event);
    }
    HK_TIMER_END();
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FBB20 XB1.2.1 0x82819278 PC1.2 0x00753CF0 PC1.1 0x007ED9C0 PC1.0 0x007ED8D0 XB1.0 ?.
void HK_CALL hkSphereTriangleAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("SphereTri", HK_NULL);
    hkCollideTriangleUtil::ClosestPointTriangleCache cache;
    hkCollideTriangleUtil::setupClosestPointTriangleCache(&static_cast<const hkTriangleShape*>(bodyB.getShape())->getVertex(0), cache);
    hkCdPoint event(bodyA, bodyB);
    if (getClosestPointInl(bodyA, bodyB, input, cache, event.m_contact) != ST_CP_MISS)
    {
        collector.addCdPoint(event);
    }
    HK_TIMER_END();
}

// Name src: OR PDB; ported from the parked b3/f8FB790.cpp. Same closest point as.
// FUNCTION PC1.2.1 0x008FB790 XB1.2.1 0x82818E28 PC1.2 0x00753960 PC1.1 0x007ED630 PC1.0 0x007ED540 XB1.0 ?.
// Same closest point as
// getClosestPoints, written into the output stream and kept alive through the contact manager.
void hkSphereTriangleAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result)
{
	HK_TIMER_BEGIN("SphereTri", HK_NULL);
	hkProcessCdPoint& point = *result.m_firstFreeContactPoint;
	if (getClosestPointInl(bodyA, bodyB, input, m_closestPointTriangleCache, point.m_contact) != ST_CP_MISS)
	{
		if (m_contactPointId == HK_INVALID_CONTACT_POINT)
		{
			m_contactPointId = m_contactMgr->addContactPoint(bodyA, bodyB, input, point.m_contact);
		}
		if (m_contactPointId != HK_INVALID_CONTACT_POINT)
		{
			point.m_contactPointId = m_contactPointId;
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

