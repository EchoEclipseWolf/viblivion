// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkWorldCallbackUtil.obj).

#include <hkdynamics/action/hkActionListener.h>
#include <hkdynamics/collide/hkCollisionListener.h>
#include <hkdynamics/constraint/hkConstraintListener.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkEntityActivationListener.h>
#include <hkdynamics/entity/hkEntityListener.h>
#include <hkdynamics/Phantom/hkPhantomListener.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/listener/hkIslandActivationListener.h>
#include <hkdynamics/world/listener/hkIslandPostCollideListener.h>
#include <hkdynamics/world/listener/hkIslandPostIntegrateListener.h>
#include <hkdynamics/world/listener/hkWorldDeletionListener.h>
#include <hkdynamics/world/listener/hkWorldPostCollideListener.h>
#include <hkdynamics/world/listener/hkWorldPostIntegrateListener.h>
#include <hkdynamics/world/listener/hkWorldPostSimulationListener.h>
#include <hkdynamics/world/util/hkWorldCallbackUtil.h>

/* listeners may remove themselves during the callback (their slot becomes null): compact afterwards */
// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
static HK_FORCE_INLINE void cleanupNullPointers(hkArray<T*>& cleanupArray)
{
	for (int i = cleanupArray.getSize() - 1; i >= 0; i--)
	{
		if (cleanupArray[i] == HK_NULL)
		{
			cleanupArray.removeAtAndCopy(i);
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DC260 XB1.2.1 ? PC1.2 0x007344A0 PC1.1 0x007C51F0 PC1.0 0x007C5160 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::fireActionAdded(hkWorld* world, hkAction* action)
{
	hkArray<hkActionListener*>& listen = world->m_actionListeners;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->actionAddedCallback(action);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DC2F0 XB1.2.1 ? PC1.2 0x00734530 PC1.1 0x007C5280 PC1.0 0x007C51F0 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::fireActionRemoved(hkWorld* world, hkAction* action)
{
	hkArray<hkActionListener*>& listen = world->m_actionListeners;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->actionRemovedCallback(action);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DC380 XB1.2.1 0x827F3C98 PC1.2 0x007345C0 PC1.1 0x007C5310 PC1.0 0x007C5280 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::fireEntityAdded(hkWorld* world, hkEntity* entity)
{
	hkArray<hkEntityListener*>& listen = world->m_entityListeners;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->entityAddedCallback(entity);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DC410 XB1.2.1 0x827F3D00 PC1.2 0x00734650 PC1.1 0x007C53A0 PC1.0 0x007C5310 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::fireEntityRemoved(hkWorld* world, hkEntity* entity)
{
	hkArray<hkEntityListener*>& listen = world->m_entityListeners;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->entityRemovedCallback(entity);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DC4A0 XB1.2.1 ? PC1.2 0x007346E0 PC1.1 0x007C5430 PC1.0 0x007C53A0 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::fireEntityShapeSet(hkWorld* world, hkEntity* entity)
{
	hkArray<hkEntityListener*>& listen = world->m_entityListeners;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->entityShapeSetCallback(entity);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DC530 XB1.2.1 0x827F3DD0 PC1.2 0x00734770 PC1.1 0x007C54C0 PC1.0 0x007C5430 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::firePhantomAdded(hkWorld* world, hkPhantom* phantom)
{
	hkArray<hkPhantomListener*>& listen = world->m_phantomListeners;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->phantomAddedCallback(phantom);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DC5C0 XB1.2.1 0x827F3E38 PC1.2 0x00734800 PC1.1 0x007C5550 PC1.0 0x007C54C0 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::firePhantomRemoved(hkWorld* world, hkPhantom* phantom)
{
	hkArray<hkPhantomListener*>& listen = world->m_phantomListeners;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->phantomRemovedCallback(phantom);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DC650 XB1.2.1 ? PC1.2 0x00734890 PC1.1 0x007C55E0 PC1.0 0x007C5550 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::firePhantomShapeSet(hkWorld* world, hkPhantom* phantom)
{
	hkArray<hkPhantomListener*>& listen = world->m_phantomListeners;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->phantomShapeSetCallback(phantom);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DC6E0 XB1.2.1 0x827F3F08 PC1.2 0x00734920 PC1.1 0x007C5670 PC1.0 0x007C55E0 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::fireConstraintAdded(hkWorld* world, hkConstraintInstance* constraint)
{
	hkArray<hkConstraintListener*>& listen = world->m_constraintListeners;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->constraintAddedCallback(constraint);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DC770 XB1.2.1 0x827F3F70 PC1.2 0x007349B0 PC1.1 0x007C5700 PC1.0 0x007C5670 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::fireConstraintRemoved(hkWorld* world, hkConstraintInstance* constraint)
{
	hkArray<hkConstraintListener*>& listen = world->m_constraintListeners;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->constraintRemovedCallback(constraint);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DC800 XB1.2.1 0x827F3FD8 PC1.2 0x00734A40 PC1.1 0x007C5790 PC1.0 0x007C5700 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::fireContactPointAdded(hkWorld* world, hkContactPointAddedEvent& event)
{
	hkArray<hkCollisionListener*>& listen = world->m_collisionListeners;
	event.m_callbackFiredFrom = HK_NULL;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->contactPointAddedCallback(event);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DC890 XB1.2.1 ? PC1.2 0x00734AD0 PC1.1 0x007C5820 PC1.0 0x007C5790 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::fireContactPointConfirmed(hkWorld* world, hkContactPointConfirmedEvent& event)
{
	hkArray<hkCollisionListener*>& listen = world->m_collisionListeners;
	event.m_callbackFiredFrom = HK_NULL;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->contactPointConfirmedCallback(event);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DC920 XB1.2.1 ? PC1.2 0x00734B60 PC1.1 0x007C58B0 PC1.0 0x007C5820 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::fireContactPointRemoved(hkWorld* world, hkContactPointRemovedEvent& event)
{
	hkArray<hkCollisionListener*>& listen = world->m_collisionListeners;
	event.m_callbackFiredFrom = HK_NULL;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->contactPointRemovedCallback(event);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DC9B0 XB1.2.1 ? PC1.2 0x00734BF0 PC1.1 0x007C5940 PC1.0 0x007C58B0 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::fireContactProcess(hkWorld* world, hkContactProcessEvent& event)
{
	hkArray<hkCollisionListener*>& listen = world->m_collisionListeners;
	event.m_callbackFiredFrom = HK_NULL;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->contactProcessCallback(event);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DCA40 XB1.2.1 ? PC1.2 0x00734C80 PC1.1 0x007C59D0 PC1.0 0x007C5940 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::fireWorldDeleted(hkWorld* world)
{
	hkArray<hkWorldDeletionListener*>& listen = world->m_worldDeletionListeners;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->worldDeletedCallback(world);
	}
	cleanupNullPointers(listen);
}

/* islands and their entities: run under a critical-operations lock so listener-triggered world changes are deferred */

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DCAC0 XB1.2.1 0x827F4200 PC1.2 0x00734D00 PC1.1 0x007C5A50 PC1.0 0x007C59C0 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::fireIslandActivated(hkWorld* world, hkSimulationIsland* island)
{
	world->lockCriticalOperations();
	{
		hkArray<hkIslandActivationListener*>& listen = world->m_islandActivationListeners;
		for (int i = listen.getSize() - 1; i >= 0; i--)
		{
			if (listen[i] != HK_NULL) listen[i]->islandActivatedCallback(island);
		}
		cleanupNullPointers(listen);
	}
	for (int e = 0; e < island->m_entities.getSize(); e++)
	{
		hkEntity* entity = island->m_entities[e];
		hkArray<hkEntityActivationListener*>& listen = entity->m_activationListeners;
		for (int i = listen.getSize() - 1; i >= 0; i--)
		{
			if (listen[i] != HK_NULL) listen[i]->entityActivatedCallback(island->m_entities[e]);
		}
		cleanupNullPointers(listen);
	}
	world->unlockAndAttemptToExecutePendingOperations();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DCC10 XB1.2.1 0x827F4340 PC1.2 0x00734E50 PC1.1 0x007C5BA0 PC1.0 0x007C5B10 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::fireIslandDeactivated(hkWorld* world, hkSimulationIsland* island)
{
	world->lockCriticalOperations();
	{
		hkArray<hkIslandActivationListener*>& listen = world->m_islandActivationListeners;
		for (int i = listen.getSize() - 1; i >= 0; i--)
		{
			if (listen[i] != HK_NULL) listen[i]->islandDeactivatedCallback(island);
		}
		cleanupNullPointers(listen);
	}
	for (int e = 0; e < island->m_entities.getSize(); e++)
	{
		hkEntity* entity = island->m_entities[e];
		hkArray<hkEntityActivationListener*>& listen = entity->m_activationListeners;
		for (int i = listen.getSize() - 1; i >= 0; i--)
		{
			if (listen[i] != HK_NULL) listen[i]->entityDeactivatedCallback(island->m_entities[e]);
		}
		cleanupNullPointers(listen);
	}
	world->unlockAndAttemptToExecutePendingOperations();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DCD60 XB1.2.1 0x827F4480 PC1.2 0x00734FA0 PC1.1 0x007C5CF0 PC1.0 0x007C5C60 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::firePostSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo)
{
	hkArray<hkWorldPostSimulationListener*>& listen = world->m_worldPostSimulationListeners;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->postSimulationCallback(world, stepInfo);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DCDF0 XB1.2.1 0x827F44F0 PC1.2 0x00735030 PC1.1 0x007C5D80 PC1.0 0x007C5CF0 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::firePostIntegrateCallback(hkWorld* world, const hkStepInfo& stepInfo)
{
	hkArray<hkWorldPostIntegrateListener*>& listen = world->m_worldPostIntegrateListeners;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->postIntegrateCallback(world, stepInfo);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DCE80 XB1.2.1 0x827F4560 PC1.2 0x007350C0 PC1.1 0x007C5E10 PC1.0 0x007C5D80 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::firePostCollideCallback(hkWorld* world, const hkStepInfo& stepInfo)
{
	hkArray<hkWorldPostCollideListener*>& listen = world->m_worldPostCollideListeners;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->postCollideCallback(world, stepInfo);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DCF10 XB1.2.1 0x827F45D0 PC1.2 0x00735150 PC1.1 0x007C5EA0 PC1.0 0x007C5E10 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::fireIslandPostIntegrateCallback(hkWorld* world, hkSimulationIsland* island, const hkStepInfo& stepInfo)
{
	hkArray<hkIslandPostIntegrateListener*>& listen = world->m_islandPostIntegrateListeners;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->postIntegrateCallback(island, stepInfo);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DCFA0 XB1.2.1 0x827F4640 PC1.2 0x007351E0 PC1.1 0x007C5F30 PC1.0 0x007C5EA0 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::fireIslandPostCollideCallback(hkWorld* world, hkSimulationIsland* island, const hkStepInfo& stepInfo)
{
	hkArray<hkIslandPostCollideListener*>& listen = world->m_islandPostCollideListeners;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->postCollideCallback(island, stepInfo);
	}
	cleanupNullPointers(listen);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DD030 XB1.2.1 0x827F46B0 PC1.2 0x00735270 PC1.1 0x007C5FC0 PC1.0 0x007C5F30 XB1.0 ?.
void HK_CALL hkWorldCallbackUtil::fireInactiveEntityMoved(hkWorld* world, hkEntity* entity)
{
	hkArray<hkWorldPostSimulationListener*>& listen = world->m_worldPostSimulationListeners;
	for (int i = listen.getSize() - 1; i >= 0; i--)
	{
		if (listen[i] != HK_NULL) listen[i]->inactiveEntityMovedCallback(entity);
	}
	cleanupNullPointers(listen);
}
