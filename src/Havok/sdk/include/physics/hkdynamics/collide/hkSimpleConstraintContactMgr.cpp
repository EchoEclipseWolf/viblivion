// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkSimpleConstraintContactMgr.obj).

#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkbase/multithreaded/hkCriticalSection.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkProcessCollisionData.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkconstraintsolver/constraint/contact/hkContactPointProperties.h>
#include <hkdynamics/collide/hkCollisionListener.h>
#include <hkdynamics/collide/hkSimpleConstraintContactMgr.h>
#include <hkdynamics/constraint/contact/hkDynamicsCpIdMgr.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/entity/util/hkEntityCallbackUtil.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/util/hkWorldCallbackUtil.h>
#include <hkdynamics/world/util/hkWorldOperationUtil.h>
#include <hkmath/basetypes/hkContactPointMaterial.h>
#include <hkmath/hkMath.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DBC40 XB1.2.1 0x827F33C8 PC1.2 0x00733E80 PC1.1 0x007C4F30 PC1.0 0x007C4EA0 XB1.0 ?.
void hkSimpleConstraintContactMgr::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject(0, hkStatisticsCollector::MEMORY_RUNTIME, this);
    collector->addArray("Props", hkStatisticsCollector::MEMORY_RUNTIME, m_contactConstraintData.m_properties);
    collector->addArray("ContactPts", hkStatisticsCollector::MEMORY_RUNTIME, m_contactConstraintData.m_contactPoints);
    collector->addArray("ContactIds", hkStatisticsCollector::MEMORY_RUNTIME, m_contactConstraintData.m_idMgrA.m_values);
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DB910 XB1.2.1 0x827F30C0 PC1.2 0x00733B50 PC1.1 0x007C4C30 PC1.0 0x007C4B70 XB1.0 ?.
void hkSimpleConstraintContactMgr::removeContactPoint(unsigned short contactPointId)
{
	hkEntity* entityA = m_constraint.m_entities[0];
	hkEntity* entityB = m_constraint.m_entities[1];
	hkContactPointRemovedEvent event(contactPointId, *this, entityA, entityB);
	if (contactPointId != 0xffff)
	{
		hkContactPointProperties* properties = getContactPointProperties(contactPointId);
		event.m_contactPointMaterial = properties;
	}
	hkWorldCallbackUtil::fireContactPointRemoved(m_world, event);
	hkEntityCallbackUtil::fireContactPointRemoved(entityA, event);
	hkEntityCallbackUtil::fireContactPointRemoved(entityB, event);
	m_contactConstraintData.freeContactPoint(contactPointId);
	if (m_contactConstraintData.m_properties.m_size == 0)
	{
		if (m_world->m_modifyConstraintCriticalSection == 0)
		{
			hkWorldOperationUtil::removeConstraintImmediately(m_world, &m_constraint, hkWorldOperationUtil::DO_FIRE_CALLBACKS);
		}
		else
		{
			m_world->m_modifyConstraintCriticalSection->enter();
			hkWorldOperationUtil::removeConstraintImmediately(m_world, &m_constraint, hkWorldOperationUtil::DO_FIRE_CALLBACKS);
			m_world->m_modifyConstraintCriticalSection->leave();
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DBC30 XB1.2.1 ? PC1.2 0x00733E70 PC1.1 0x007C4F20 PC1.0 0x007C4E90 XB1.0 ?.
void hkSimpleConstraintContactMgr::getAllContactPointIds(hkArray<unsigned short>& ids)
{
	m_contactConstraintData.m_idMgrA.getAllUsedIds(ids);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DB5C0 XB1.2.1 0x827F2CA8 PC1.2 0x00733800 PC1.1 0x007C48E0 PC1.0 0x007C4820 XB1.0 ?.
hkContactMgr::ToiAccept hkSimpleConstraintContactMgr::addToi(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkContactPoint& cp, float toi, float projectedVelocity, hkContactPointMaterial& material)
{
	hkEntity* entityA = static_cast<hkEntity*>(bodyA.getRootCollidable()->getOwner());
	hkEntity* entityB = static_cast<hkEntity*>(bodyB.getRootCollidable()->getOwner());
	material.m_friction = static_cast<hkUint16>(hkMath::hkToIntFast(hkMath::sqrt(entityB->getMaterial().getFriction() * entityA->getMaterial().getFriction()) * 256.0f));
	material.m_restitution = static_cast<hkUint8>(hkMath::hkToIntFast(hkMath::sqrt(entityB->getMaterial().getRestitution() * entityA->getMaterial().getRestitution()) * 128.0f));
	hkToiPointAddedEvent event(*this, bodyA, bodyB, &cp, &material, projectedVelocity, toi);
	hkWorldCallbackUtil::fireContactPointAdded(m_world, event);
	hkEntityCallbackUtil::fireContactPointAdded(entityA, event);
	hkEntityCallbackUtil::fireContactPointAdded(entityB, event);
	return static_cast<hkContactMgr::ToiAccept>(event.m_status);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008DBBB0 XB1.2.1 ? PC1.2 F0x00733DF0 PC1.1 F0x007C47F0 PC1.0 F0x007C4E10 XB1.0 ?.
// FUNCTION PC1.2.1 0x008DBE70 XB1.2.1 0x827F3710 PC1.2 0x007340B0 PC1.1 0x007C5170 PC1.0 0x007C50E0 XB1.0 ?.
hkContactMgr* hkSimpleConstraintContactMgr::Factory::createContactMgr(const hkCollidable& a, const hkCollidable& b, const hkCollisionInput&)
{
	hkEntity* entityA = static_cast<hkEntity*>(a.getOwner());
	hkEntity* entityB = static_cast<hkEntity*>(b.getOwner());
	return new hkSimpleConstraintContactMgr(m_world, entityA, entityB);
}

// FUNCTION PC1.2.1 0x008DBD90 XB1.2.1 0x827F35D8 PC1.2 0x00733FD0 PC1.1 0x007C5080 PC1.0 0x007C4FF0 XB1.0 ?.
hkSimpleConstraintContactMgr::hkSimpleConstraintContactMgr(hkWorld* world, hkEntity* bodyA, hkEntity* bodyB)
	: m_contactConstraintData(&m_constraint),
	  m_constraint(bodyA, bodyB, &m_contactConstraintData, hkConstraintInstance::ConstraintPriority(1), hkConstraintInstance::AddReferences(0))
{
	m_skipNextNprocessCallbacks = 0;
	m_reservedContactPoints = 0;
	m_contactConstraintData.m_memSizeAndFlags = 0;
	m_world = world;
	m_constraint.m_memSizeAndFlags = 0;
	hkCollisionDispatcher* dispatcher = world->m_collisionDispatcher;
	int qualityA = bodyA->getCollidable()->getBroadPhaseHandle()->m_objectQualityType;
	int qualityB = bodyB->getCollidable()->getBroadPhaseHandle()->m_objectQualityType;
	int index = reinterpret_cast<const signed char(*)[8]>(dispatcher->m_collisionQualityTable)[qualityA][qualityB];
	m_constraint.setPriority(hkConstraintInstance::ConstraintPriority(dispatcher->m_collisionQualityInfo[index].m_constraintPriority));
}

// FUNCTION PC1.2.1 0x008DBE10 XB1.2.1 0x827F3690 PC1.2 0x00734050 PC1.1 0x007C5110 PC1.0 0x007C5080 XB1.0 ?.
hkSimpleConstraintContactMgr::~hkSimpleConstraintContactMgr()
{
	if (m_contactConstraintData.m_properties.getSize())
	{
		hkWorldOperationUtil::removeConstraintImmediately(m_world, &m_constraint, hkWorldOperationUtil::DO_FIRE_CALLBACKS);
	}
	m_constraint.m_entities[0] = HK_NULL;
	m_constraint.m_entities[1] = HK_NULL;
	m_constraint.m_data = HK_NULL;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DBA50 XB1.2.1 0x827F31D0 PC1.2 0x00733C90 PC1.1 0x007C4D70 PC1.0 0x007C4CB0 XB1.0 ?.
void hkSimpleConstraintContactMgr::processContact(const hkCollidable& a, const hkCollidable& b, const hkProcessCollisionInput& input, hkProcessCollisionData& collisionData)
{
	if (m_skipNextNprocessCallbacks-- == 0)
	{
		hkEntity* entityA = static_cast<hkEntity*>(a.getOwner());
		hkEntity* entityB = static_cast<hkEntity*>(b.getOwner());
		m_skipNextNprocessCallbacks = hkMath::min2(entityA->getProcessContactCallbackDelay(), entityB->getProcessContactCallbackDelay());

		hkContactProcessEvent event(*this, a, b, collisionData);
		{
			hkContactPointProperties** props = &event.m_contactPointProperties[0];
			hkProcessCdPoint* ccp = &collisionData.m_contactPoints[0];
			hkProcessCdPoint* end = collisionData.m_firstFreeContactPoint;
			for (; ccp < end; ccp++)
			{
				*props++ = &m_contactConstraintData.m_properties[m_contactConstraintData.m_idMgrA.m_values[ccp->m_contactPointId]];
			}
		}
		hkWorldCallbackUtil::fireContactProcess(m_world, event);
		hkEntityCallbackUtil::fireContactProcess(entityA, event);
		hkEntityCallbackUtil::fireContactProcess(entityB, event);
	}

	// copy the contact points into the constraint
	{
		hkProcessCdPoint* end = collisionData.m_firstFreeContactPoint;
		for (hkProcessCdPoint* ccp = &collisionData.m_contactPoints[0]; ccp < end; ccp++)
		{
			hkContactPoint* dcp = &m_contactConstraintData.m_contactPoints[m_contactConstraintData.m_idMgrA.m_values[ccp->m_contactPointId]];
			ccp->m_contact.getPosition().storeUncached(&dcp->getPosition());
			ccp->m_contact.getSeparatingNormal().storeUncached(&dcp->getSeparatingNormal());
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DBA10 XB1.2.1 ? PC1.2 0x00733C50 PC1.1 0x007C4D30 PC1.0 0x007C4C70 XB1.0 ?.
hkContactPoint* hkSimpleConstraintContactMgr::getContactPoint(unsigned short id)
{
	return &m_contactConstraintData.m_contactPoints[m_contactConstraintData.m_idMgrA.m_values[id]];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DBA30 XB1.2.1 ? PC1.2 0x00733C70 PC1.1 0x007C4D50 PC1.0 0x007C4C90 XB1.0 ?.
hkContactPointProperties* hkSimpleConstraintContactMgr::getContactPointProperties(unsigned short id)
{
	return &m_contactConstraintData.m_properties[m_contactConstraintData.m_idMgrA.m_values[id]];
}

// FUNCTION PC1.2.1 0x008DBEC0 XB1.2.1 0x827F3778 PC1.2 0x00734100 PC1.1 0x007C51C0 PC1.0 0x007C5130 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DBB90 XB1.2.1 0x827F3310 PC1.2 0x00733DD0 PC1.1 0x007C4EB0 PC1.0 0x007C4DF0 XB1.0 ?.
hkSimpleConstraintContactMgr::Factory::Factory(hkWorld* world)
{
	m_world = world;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DB580 XB1.2.1 0x827F2C70 PC1.2 0x007337C0 PC1.1 0x007C48A0 PC1.0 0x007C47E0 XB1.0 ?.
hkResult hkSimpleConstraintContactMgr::reserveContactPoints(int numPoints)
{
	if (m_reservedContactPoints + m_contactConstraintData.m_properties.getSize() + numPoints > 0xfe)
	{
		return HK_FAILURE;
	}
	m_reservedContactPoints = hkUchar(m_reservedContactPoints + numPoints);
	return HK_SUCCESS;
}

// Name src: TDU PDB. Allocates a contact point & properties slot (the contact.
// FUNCTION PC1.2.1 0x008DB6D0 XB1.2.1 0x827F2DE8 PC1.2 0x00733910 PC1.1 0x007C49F0 PC1.0 0x007C4930 XB1.0 ?.
// HkContactMgr virtual, slot 2. Allocates a contact point + properties slot (the contact
// constraint joins the world with its first point), stores the point, derives friction / restitution from the two materials, fires the contact point
// added callbacks and removes the point again when a listener rejects it.
unsigned short hkSimpleConstraintContactMgr::addContactPoint(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkContactPoint& cp)
{
	if (m_reservedContactPoints + m_contactConstraintData.m_properties.m_size > 0xfe)
	{
		return 0xffff;
	}
	hkRigidBody* entityA = static_cast<hkRigidBody*>(bodyA.getRootCollidable()->getOwner());
	hkRigidBody* entityB = static_cast<hkRigidBody*>(bodyB.getRootCollidable()->getOwner());
	if (m_contactConstraintData.m_properties.m_size == 0)
	{
		if (m_world->m_modifyConstraintCriticalSection == 0)
		{
			hkWorldOperationUtil::addConstraintImmediately(m_world, &m_constraint, hkWorldOperationUtil::DO_FIRE_CALLBACKS);
		}
		else
		{
			m_world->m_modifyConstraintCriticalSection->enter();
			hkWorldOperationUtil::addConstraintImmediately(m_world, &m_constraint, hkWorldOperationUtil::DO_FIRE_CALLBACKS);
			m_world->m_modifyConstraintCriticalSection->leave();
		}
	}
	hkContactPointProperties* properties;
	unsigned short id;
	{
		hkContactPoint* storedPoint;
		id = m_contactConstraintData.allocateContactPoint(storedPoint, properties);
		*storedPoint = cp;
	}
	hkVector4 velA;
	entityA->getPointVelocity(cp.getPosition(), velA);
	hkVector4 velB;
	entityB->getPointVelocity(cp.getPosition(), velB);
	float friction = hkMath::sqrt(entityB->getMaterial().getFriction() * entityA->getMaterial().getFriction());
	hkVector4 relVel;
	relVel.setSub4(velA, velB);
	float projectedVelocity = relVel.dot3(cp.getSeparatingNormal());
	properties->setFriction(friction);
	properties->setRestitution(hkMath::sqrt(entityB->getMaterial().getRestitution() * entityA->getMaterial().getRestitution()));
	properties->m_impulseApplied = 0.0f;
	hkManifoldPointAddedEvent event(id, *this, bodyA, bodyB, &cp, properties, projectedVelocity);
	hkWorldCallbackUtil::fireContactPointAdded(m_world, event);
	hkEntityCallbackUtil::fireContactPointAdded(entityA, event);
	hkEntityCallbackUtil::fireContactPointAdded(entityB, event);
	if (event.m_status == HK_CONTACT_POINT_REJECT)
	{
		removeContactPoint(id);
		return 0xffff;
	}
	m_skipNextNprocessCallbacks = event.m_nextProcessCallbackDelay;
	return id;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008DBBE0 XB1.2.1 ? PC1.2 0x00733E20 PC1.1 0x007C4ED0 PC1.0 0x007C4E40 XB1.0 ?.
void hkDynamicsCpIdMgr::getAllUsedIds(hkArray<hkUint16>& ids)
{
    for (int i = 0; i < m_values.m_size; i++)
    {
        if (m_values.m_data[i] != FREE_VALUE)
        {
            ids.pushBack(static_cast<hkUint16>(i));
        }
    }
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008DB120 XB1.2.1 ? PC1.2 F0x00733370 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
enum hkResult hkContactMgr::reserveContactPoints(int)
{
    return (hkResult)0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092A380 XB1.2.1 ? PC1.2 F0x00725C70 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
hkDynamicsContactMgr::Type hkSimpleConstraintContactMgr::getType()
{
    return TYPE_SIMPLE_CONSTRAINT_CONTACT_MGR;
}
