// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkBroadPhaseBorder.obj).

#include <string.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/Phantom/hkAabbPhantom.h>
#include <hkdynamics/phantom/hkPhantomOverlapListener.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/broadphaseborder/hkBroadPhaseBorder.h>
#include <hkmath/basetypes/hkAabb.h>

// FUNCTION PC1.2.1 0x008DEED0 XB1.2.1 0x827F6ED0 PC1.2 0x00737140 PC1.1 0x007C73C0 PC1.0 0x007C7320 XB1.0 ?.
hkBroadPhaseBorder::~hkBroadPhaseBorder()
{
	for (int i = 0; i < 6; ++i)
	{
		if (m_phantoms[i])
		{
			m_phantoms[i]->removeReference();
			m_phantoms[i] = HK_NULL;
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DEF20 XB1.2.1 0x827F6F60 PC1.2 0x00737190 PC1.1 0x007C7410 PC1.0 0x007C7370 XB1.0 ?.
void hkBroadPhaseBorder::maxPositionExceededCallback(hkEntity* body)
{
	switch (m_type)
	{
	case hkWorldCinfo::BROADPHASE_BORDER_ASSERT:
		static_cast<hkRigidBody*>(body)->setMotionType(hkMotion::MOTION_FIXED, HK_ENTITY_ACTIVATION_DO_ACTIVATE, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK);
		break;
	case hkWorldCinfo::BROADPHASE_BORDER_FIX_ENTITY:
		static_cast<hkRigidBody*>(body)->setMotionType(hkMotion::MOTION_FIXED, HK_ENTITY_ACTIVATION_DO_ACTIVATE, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK);
		break;
	case hkWorldCinfo::BROADPHASE_BORDER_REMOVE_ENTITY:
		m_world->removeEntity(body);
		break;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DEF60 XB1.2.1 0x827F6FC0 PC1.2 0x007371D0 PC1.1 0x007C7450 PC1.0 0x007C73B0 XB1.0 ?.
void hkBroadPhaseBorder::worldDeletedCallback(hkWorld*)
{
	m_world->removeWorldDeletionListener(this);
	removeReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DEFA0 XB1.2.1 0x827F7038 PC1.2 0x00737210 PC1.1 0x007C7490 PC1.0 0x007C73F0 XB1.0 ?.
void hkBroadPhaseBorder::deactivate()
{
	if (m_world)
	{
		m_world->removePhantomBatch(m_phantoms, 6);
		for (int i = 0; i < 6; ++i)
		{
			m_phantoms[i]->removePhantomOverlapListener(this);
			m_phantoms[i]->removeReference();
			m_phantoms[i] = HK_NULL;
		}
		worldDeletedCallback(m_world);
		m_world = HK_NULL;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DF050 XB1.2.1 ? PC1.2 0x007372C0 PC1.1 0x007C7540 PC1.0 0x007C74A0 XB1.0 ?.
void hkBroadPhaseBorder::collidableAddedCallback(const hkCollidableAddedEvent& event)
{
	const hkCollidable* collidable = event.m_collidable;
	if (collidable->getType() == hkWorldObject::BROAD_PHASE_ENTITY)
	{
		hkRigidBody* body = static_cast<hkRigidBody*>(collidable->getOwner());
		if (body)
		{
			maxPositionExceededCallback(body);
		}
	}
}

// FUNCTION PC1.2.1 0x008DF020 XB1.2.1 0x827F7500 PC1.2 0x00737290 PC1.1 0x007C7510 PC1.0 0x007C7470 XB1.0 ?.
// FUNCTION PC1.2.1 0x008DF000 XB1.2.1 0x827F70B8 PC1.2 0x00737270 PC1.1 0x007C74F0 PC1.0 0x007C7450 XB1.0 ?.
// FUNCTION PC1.2.1 0x008DF010 XB1.2.1 0x827F70C0 PC1.2 0x00737280 PC1.1 0x007C7500 PC1.0 0x007C7460 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DF080 XB1.2.1 0x827F70C8 PC1.2 0x007372F0 PC1.1 0x007C7570 PC1.0 0x007C74D0 XB1.0 ?.
// Registers for world deletion and surrounds the broad phase extents with six thin
// aabb phantoms (+x, -x, +y, -y, +z, -z faces), each of which reports overlaps back to this border.
hkBroadPhaseBorder::hkBroadPhaseBorder(hkWorld* world, hkWorldCinfo::BroadPhaseBorderBehaviour type)
	: m_world(world), m_type(type)
{
	addReference();
	world->addWorldDeletionListener(this);
	hkVector4 worldMin; memcpy(&worldMin, &m_world->m_broadPhaseExtents[0], sizeof(worldMin));
	hkVector4 worldMax; memcpy(&worldMax, &m_world->m_broadPhaseExtents[1], sizeof(worldMax));
	{
		hkAabb aabb;
		aabb.m_min(0) = worldMax(0); aabb.m_min(1) = worldMin(1); aabb.m_min(2) = worldMin(2); aabb.m_min(3) = 0.0f;
		aabb.m_max(0) = worldMax(0); aabb.m_max(1) = worldMax(1); aabb.m_max(2) = worldMax(2); aabb.m_max(3) = 0.0f;
		hkPhantom* phantom = new hkAabbPhantom(aabb, 0);
		phantom->addPhantomOverlapListener(this);
		m_phantoms[0] = phantom;
		world->addPhantom(phantom);
	}
	{
		hkAabb aabb;
		aabb.m_min(0) = worldMin(0); aabb.m_min(1) = worldMin(1); aabb.m_min(2) = worldMin(2); aabb.m_min(3) = 0.0f;
		aabb.m_max(0) = worldMin(0); aabb.m_max(1) = worldMax(1); aabb.m_max(2) = worldMax(2); aabb.m_max(3) = 0.0f;
		hkPhantom* phantom = new hkAabbPhantom(aabb, 0);
		phantom->addPhantomOverlapListener(this);
		m_phantoms[1] = phantom;
		world->addPhantom(phantom);
	}
	{
		hkAabb aabb;
		aabb.m_min(0) = worldMin(0); aabb.m_min(1) = worldMax(1); aabb.m_min(2) = worldMin(2); aabb.m_min(3) = 0.0f;
		aabb.m_max(0) = worldMax(0); aabb.m_max(1) = worldMax(1); aabb.m_max(2) = worldMax(2); aabb.m_max(3) = 0.0f;
		hkPhantom* phantom = new hkAabbPhantom(aabb, 0);
		phantom->addPhantomOverlapListener(this);
		m_phantoms[2] = phantom;
		world->addPhantom(phantom);
	}
	{
		hkAabb aabb;
		aabb.m_min(0) = worldMin(0); aabb.m_min(1) = worldMin(1); aabb.m_min(2) = worldMin(2); aabb.m_min(3) = 0.0f;
		aabb.m_max(0) = worldMax(0); aabb.m_max(1) = worldMin(1); aabb.m_max(2) = worldMax(2); aabb.m_max(3) = 0.0f;
		hkPhantom* phantom = new hkAabbPhantom(aabb, 0);
		phantom->addPhantomOverlapListener(this);
		m_phantoms[3] = phantom;
		world->addPhantom(phantom);
	}
	{
		hkAabb aabb;
		aabb.m_min(0) = worldMin(0); aabb.m_min(1) = worldMin(1); aabb.m_min(2) = worldMax(2); aabb.m_min(3) = 0.0f;
		aabb.m_max(0) = worldMax(0); aabb.m_max(1) = worldMax(1); aabb.m_max(2) = worldMax(2); aabb.m_max(3) = 0.0f;
		hkPhantom* phantom = new hkAabbPhantom(aabb, 0);
		phantom->addPhantomOverlapListener(this);
		m_phantoms[4] = phantom;
		world->addPhantom(phantom);
	}
	{
		hkAabb aabb;
		aabb.m_min(0) = worldMin(0); aabb.m_min(1) = worldMin(1); aabb.m_min(2) = worldMin(2); aabb.m_min(3) = 0.0f;
		aabb.m_max(0) = worldMax(0); aabb.m_max(1) = worldMax(1); aabb.m_max(2) = worldMin(2); aabb.m_max(3) = 0.0f;
		hkPhantom* phantom = new hkAabbPhantom(aabb, 0);
		phantom->addPhantomOverlapListener(this);
		m_phantoms[5] = phantom;
		world->addPhantom(phantom);
	}
}
