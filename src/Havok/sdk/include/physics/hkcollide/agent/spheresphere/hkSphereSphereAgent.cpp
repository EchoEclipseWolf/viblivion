// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkSphereSphereAgent.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/spheresphere/hkSphereSphereAgent.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCdPoint.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkcollide/shape/Sphere/hkSphereShape.h>
#include <hkmath/linear/hkTransform.h>
#include <math.h>

// FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FCF20 XB1.2.1 0x8281AAA8 PC1.2 0x007550F0 PC1.1 0x007EEDF0 PC1.0 0x007EED00 XB1.0 ?.
void hkSphereSphereAgent::cleanup()
{
    if (m_contactPointId != HK_INVALID_CONTACT_POINT)
    {
        m_contactMgr->removeContactPoint(m_contactPointId);
        m_contactPointId = HK_INVALID_CONTACT_POINT;
    }
    delete this;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkBool hkSphereSphereAgent::getClosestPoint(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactPoint& contact)
{
	const hkSphereShape* sphereA = static_cast<const hkSphereShape*>(bodyA.getShape());
	const hkSphereShape* sphereB = static_cast<const hkSphereShape*>(bodyB.getShape());
	const hkVector4& posA = bodyA.getTransform().getTranslation();
	const hkVector4& posB = bodyB.getTransform().getTranslation();
	hkVector4 vec; vec.setSub4(posA, posB);
	const float distSquared = vec.lengthSquared3();
	const float tol = input.m_tolerance;
	const float radiusSum = tol + sphereA->getRadius() + sphereB->getRadius();
	if (distSquared < radiusSum * radiusSum)
	{
		float dist;
		if (distSquared > 0.0f)
		{
			const float invDist = hkMath::sqrtInverse(distSquared);
			contact.getSeparatingNormal().setMul4(invDist, vec);
			dist = distSquared * invDist;
		}
		else
		{
			dist = 0.0f;
			const float w = contact.m_separatingNormal(3);
			contact.setSeparatingNormal(hkTransform::getIdentity().getColumn(0));
			contact.m_separatingNormal(3) = w;
		}
		dist -= sphereA->getRadius() + sphereB->getRadius();
		contact.getPosition().setAddMul4(posB, contact.getSeparatingNormal(), sphereB->getRadius());
		contact.setDistance(dist);
		return true;
	}
	return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FD160 XB1.2.1 0x8281ADD8 PC1.2 0x00755330 PC1.1 0x007EF030 PC1.0 0x007EEF40 XB1.0 ?.
void hkSphereSphereAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
	HK_TIMER_BEGIN("SphereSphere", HK_NULL);
	hkCdPoint event(bodyA, bodyB);
	if (getClosestPoint(bodyA, bodyB, input, event.m_contact))
	{
		collector.addCdPoint(event);
	}
	HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FD300 XB1.2.1 0x8281AFF8 PC1.2 0x007554D0 PC1.1 0x007EF1D0 PC1.0 0x007EF0E0 XB1.0 ?.
void HK_CALL hkSphereSphereAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
	HK_TIMER_BEGIN("SphereSphere", HK_NULL);
	hkCdPoint event(bodyA, bodyB);
	if (getClosestPoint(bodyA, bodyB, input, event.m_contact))
	{
		collector.addCdPoint(event);
	}
	HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FD4A0 XB1.2.1 0x8281B220 PC1.2 0x00755670 PC1.1 0x007EF370 PC1.0 0x007EF280 XB1.0 ?.
void hkSphereSphereAgent::getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
    HK_TIMER_BEGIN("SphereSphere", HK_NULL);
    hkVector4 delta; delta.setSub4(bodyB.getTransform().getTranslation(), bodyA.getTransform().getTranslation());
    const hkReal distanceSquared = delta.lengthSquared3();
    const hkSphereShape* sphereA = static_cast<const hkSphereShape*>(bodyA.getShape());
    const hkSphereShape* sphereB = static_cast<const hkSphereShape*>(bodyB.getShape());
    const float radius = sphereA->getRadius() + sphereB->getRadius();
    if (distanceSquared < radius * radius)
    {
        collector.addCdBodyPair(bodyA, bodyB);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FD590 XB1.2.1 0x8281B368 PC1.2 0x00755760 PC1.1 0x007EF460 PC1.0 0x007EF370 XB1.0 ?.
void HK_CALL hkSphereSphereAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
    HK_TIMER_BEGIN("SphereSphere", HK_NULL);
    hkVector4 delta; delta.setSub4(bodyB.getTransform().getTranslation(), bodyA.getTransform().getTranslation());
    const hkReal distanceSquared = delta.lengthSquared3();
    const hkSphereShape* sphereA = static_cast<const hkSphereShape*>(bodyA.getShape());
    const hkSphereShape* sphereB = static_cast<const hkSphereShape*>(bodyB.getShape());
    const float radius = sphereA->getRadius() + sphereB->getRadius();
    if (distanceSquared < radius * radius)
    {
        collector.addCdBodyPair(bodyA, bodyB);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FD680 XB1.2.1 0x8281B4C0 PC1.2 0x00755850 PC1.1 0x007EF550 PC1.0 0x007EF460 XB1.0 ?.
void HK_CALL hkSphereSphereAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::AgentFuncs af;
    af.m_createFunc = createSphereSphereAgent;
    af.m_getPenetrationsFunc = staticGetPenetrations;
    af.m_getClosestPointFunc = staticGetClosestPoints;
    af.m_linearCastFunc = staticLinearCast;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_SPHERE, HK_SHAPE_SPHERE);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkSphereSphereAgent::hkSphereSphereAgent(hkContactMgr* mgr)
	: hkIterativeLinearCastAgent(mgr)
{
	m_contactPointId = HK_INVALID_CONTACT_POINT;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FCF50 XB1.2.1 0x8281AB10 PC1.2 0x00755120 PC1.1 0x007EEE20 PC1.0 0x007EED30 XB1.0 ?.
hkCollisionAgent* HK_CALL hkSphereSphereAgent::createSphereSphereAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
	return new hkSphereSphereAgent(mgr);
}

// Name src: OR PDB; ported from the parked b3/f8FCF80.cpp. One contact point on sphere B's.
// FUNCTION PC1.2.1 0x008FCF80 XB1.2.1 0x8281AB80 PC1.2 0x00755150 PC1.1 0x007EEE50 PC1.0 0x007EED60 XB1.0 ?.
// One contact point on sphere B's
// surface along the centre line (x axis for coincident centres), kept while within the tolerance.
void hkSphereSphereAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result)
{
	HK_TIMER_BEGIN("SphereSphere", HK_NULL);
	const hkSphereShape* sphereA = static_cast<const hkSphereShape*>(bodyA.getShape());
	const hkSphereShape* sphereB = static_cast<const hkSphereShape*>(bodyB.getShape());
	const hkVector4& posA = bodyA.getTransform().getTranslation();
	const hkVector4& posB = bodyB.getTransform().getTranslation();
	hkVector4 vec; vec.setSub4(posA, posB);
	const float distSquared = vec.lengthSquared3();
	const hkReal radiusA = sphereA->getRadius();
	const hkReal radiusB = sphereB->getRadius();
	const float radiusSum = input.m_tolerance + radiusA + radiusB;
	if (distSquared < radiusSum * radiusSum)
	{
		hkProcessCdPoint& point = *result.m_firstFreeContactPoint;
		float dist;
		if (distSquared > 0.0f)
		{
			const float invDist = hkMath::sqrtInverse(distSquared);
			point.m_contact.getSeparatingNormal().setMul4(invDist, vec);
			dist = distSquared * invDist - (sphereA->getRadius() + sphereB->getRadius());
		}
		else
		{
			point.m_contact.setSeparatingNormal(hkTransform::getIdentity().getColumn(0));
			dist = -(sphereA->getRadius() + sphereB->getRadius());
		}
		point.m_contact.getPosition().setAddMul4(posB, point.m_contact.getSeparatingNormal(), sphereB->getRadius());
		point.m_contact.m_separatingNormal(3) = dist;
		if (m_contactPointId == HK_INVALID_CONTACT_POINT)
		{
			m_contactPointId = m_contactMgr->addContactPoint(bodyA, bodyB, input, point.m_contact);
		}
		const hkContactPointId id = m_contactPointId;
		if (id != HK_INVALID_CONTACT_POINT)
		{
			point.m_contactPointId = id;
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
