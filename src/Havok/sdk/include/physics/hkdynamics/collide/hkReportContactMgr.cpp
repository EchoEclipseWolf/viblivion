// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkReportContactMgr.obj).

#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkProcessCollisionData.h>
#include <hkconstraintsolver/constraint/contact/hkContactPointProperties.h>
#include <hkdynamics/collide/hkCollisionListener.h>
#include <hkdynamics/collide/hkReportContactMgr.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/entity/util/hkEntityCallbackUtil.h>
#include <hkdynamics/world/util/hkWorldCallbackUtil.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/basetypes/hkContactPointMaterial.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008DBBB0 XB1.2.1 ? PC1.2 F0x00733DF0 PC1.1 F0x007C47F0 PC1.0 F0x007C4E10 XB1.0 ?.
// FUNCTION PC1.2.1 0x008DB500 XB1.2.1 ? PC1.2 0x007973A0 PC1.1 0x007C5100 PC1.0 0x007C5070 XB1.0 ?.
void hkReportContactMgr::cleanup()
{
    delete this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DB130 XB1.2.1 0x827F27E8 PC1.2 0x00733380 PC1.1 0x007C4420 PC1.0 0x007C43A0 XB1.0 ?.
unsigned short hkReportContactMgr::addContactPoint(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkContactPoint& cp)
{
	hkRigidBody* rigidBodyB = m_bodyB;
	hkRigidBody* rigidBodyA = m_bodyA;
	hkRigidMotion* motionA = rigidBodyA->getRigidMotion();
	hkRigidMotion* motionB = rigidBodyB->getRigidMotion();
	hkVector4 relA;
	relA.setSub4(cp.getPosition(), motionA->getCenterOfMassInWorld());
	hkVector4 relB;
	relB.setSub4(cp.getPosition(), motionB->getCenterOfMassInWorld());
	hkVector4 velA;
	velA.setCross(motionA->getAngularVelocity(), relA);
	velA.add4(motionA->getLinearVelocity());
	hkVector4 velB;
	velB.setCross(motionB->getAngularVelocity(), relB);
	velB.add4(motionB->getLinearVelocity());
	hkVector4 relVel;
	relVel.setSub4(velB, velA);
	float projectedVelocity = relVel.dot3(cp.getSeparatingNormal());

	hkManifoldPointAddedEvent event(0, *this, bodyA, bodyB, &cp, 0, projectedVelocity);
	hkWorldCallbackUtil::fireContactPointAdded(m_world, event);
	hkEntityCallbackUtil::fireContactPointAdded(rigidBodyA, event);
	hkEntityCallbackUtil::fireContactPointAdded(rigidBodyB, event);
	if (event.m_status == HK_CONTACT_POINT_ACCEPT)
	{
		m_nextProcessCallbackDelay = event.m_nextProcessCallbackDelay;
		return 0;
	}
	return 0xffff;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DB2A0 XB1.2.1 0x827F2940 PC1.2 0x007334F0 PC1.1 0x007C4590 PC1.0 0x007C4510 XB1.0 ?.
hkContactMgr::ToiAccept hkReportContactMgr::addToi(const hkCdBody& a, const hkCdBody& b, const hkProcessCollisionInput& input, hkContactPoint& cp, float toi, float projectedVel, hkContactPointMaterial& material)
{
	material.m_friction = 0;
	material.m_restitution = 0;
	material.m_flags = 1;
	hkToiPointAddedEvent event(*this, a, b, &cp, &material, projectedVel, toi);
	hkWorldCallbackUtil::fireContactPointAdded(m_world, event);
	hkEntityCallbackUtil::fireContactPointAdded(m_bodyA, event);
	hkEntityCallbackUtil::fireContactPointAdded(m_bodyB, event);
	return hkContactMgr::ToiAccept(event.m_status);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DB350 XB1.2.1 0x827F29E8 PC1.2 0x007335A0 PC1.1 0x007C4640 PC1.0 0x007C45C0 XB1.0 ?.
void hkReportContactMgr::removeContactPoint(unsigned short contactPointId)
{
	hkEntity* entityA = m_bodyA;
	hkEntity* entityB = m_bodyB;
	hkContactPointRemovedEvent event(contactPointId, *this, entityA, entityB);
	if (contactPointId != 0xffff)
	{
		hkContactPointProperties* properties = getContactPointProperties(contactPointId);
		event.m_contactPointMaterial = properties;
	}
	hkWorldCallbackUtil::fireContactPointRemoved(m_world, event);
	hkEntityCallbackUtil::fireContactPointRemoved(entityA, event);
	hkEntityCallbackUtil::fireContactPointRemoved(entityB, event);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE int hkProcessCollisionData::getNumContactPoints() const
{
	return int(m_firstFreeContactPoint - &m_contactPoints[0]);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DB3F0 XB1.2.1 0x827F2A58 PC1.2 0x00733640 PC1.1 0x007C46E0 PC1.0 0x007C4660 XB1.0 ?.
void hkReportContactMgr::processContact(const hkCollidable& a, const hkCollidable& b, const hkProcessCollisionInput& input, hkProcessCollisionData& collisionData)
{
	if (m_nextProcessCallbackDelay-- == 0)
	{
		hkEntity* entityA = static_cast<hkEntity*>(a.getOwner());
		hkEntity* entityB = static_cast<hkEntity*>(b.getOwner());
		m_nextProcessCallbackDelay = hkMath::min2(entityA->getProcessContactCallbackDelay(), entityB->getProcessContactCallbackDelay());

		hkContactProcessEvent event(*this, a, b, collisionData);
		for (int i = collisionData.getNumContactPoints() - 1; i >= 0; i--)
		{
			event.m_contactPointProperties[i] = HK_NULL;
		}
		hkWorldCallbackUtil::fireContactProcess(m_world, event);
		hkEntityCallbackUtil::fireContactProcess(entityA, event);
		hkEntityCallbackUtil::fireContactProcess(entityB, event);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008DBBB0 XB1.2.1 ? PC1.2 F0x00733DF0 PC1.1 F0x007C47F0 PC1.0 F0x007C4E10 XB1.0 ?.
// FUNCTION PC1.2.1 0x008DB4E0 XB1.2.1 ? PC1.2 0x00733730 PC1.1 0x007C47D0 PC1.0 0x007C4750 XB1.0 ?.
hkReportContactMgr::Factory::Factory(hkWorld* world)
{
	m_world = world;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkReportContactMgr::hkReportContactMgr(hkWorld* world, hkRigidBody* bodyA, hkRigidBody* bodyB)
{
	m_nextProcessCallbackDelay = hkMath::min2(bodyA->getProcessContactCallbackDelay(), bodyB->getProcessContactCallbackDelay());
	m_bodyB = bodyB;
	m_bodyA = bodyA;
	m_world = world;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DB510 XB1.2.1 0x827F2BD8 PC1.2 0x00733750 PC1.1 0x007C4830 PC1.0 0x007C4770 XB1.0 ?.
hkContactMgr* hkReportContactMgr::Factory::createContactMgr(const hkCollidable& a, const hkCollidable& b, const hkCollisionInput& input)
{
	hkRigidBody* bodyA = static_cast<hkRigidBody*>(a.getOwner());
	hkRigidBody* bodyB = static_cast<hkRigidBody*>(b.getOwner());
	return new hkReportContactMgr(m_world, bodyA, bodyB);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008ECC50 XB1.2.1 ? PC1.2 F0x007455B0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
hkDynamicsContactMgr::Type hkReportContactMgr::getType()
{
    return TYPE_REPORT_CONTACT_MGR;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008DB500 XB1.2.1 ? PC1.2 F0x007973A0 PC1.1 F0x007C5100 PC1.0 F0x007C5070 XB1.0 ?.
void hkContactMgr::cleanup()
{
    delete this;
}
