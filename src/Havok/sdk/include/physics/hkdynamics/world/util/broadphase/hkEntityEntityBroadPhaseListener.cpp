// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkEntityEntityBroadPhaseListener.obj).

#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseDispatcher.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseHandle.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/util/broadphase/hkEntityEntityBroadPhaseListener.h>
#include <hkdynamics/world/util/hkWorldAgentUtil.h>
#include <hkinternal/collide/agent3/machine/nn/hkAgentNnMachine.h>
#include <hkinternal/collide/agent3/machine/nn/hkLinkedCollidable.h>


// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008D8420 XB1.2.1 ? PC1.2 F0x00738C10 PC1.1 F0x0074C660 PC1.0 F0x007C8D60 XB1.0 ?.
// FUNCTION PC1.2.1 0x008E0980 XB1.2.1 ? PC1.2 0x00738BF0 PC1.1 0x007C8D80 PC1.0 0x007C8D40 XB1.0 ?.
hkEntityEntityBroadPhaseListener::hkEntityEntityBroadPhaseListener(hkWorld* world)
{
	m_world = world;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E09A0 XB1.2.1 0x827F9160 PC1.2 0x00738C40 PC1.1 0x007C8DA0 PC1.0 0x007C8D90 XB1.0 ?.
void hkEntityEntityBroadPhaseListener::addCollisionPair(hkTypedBroadPhaseHandlePair& pair)
{
	hkLinkedCollidable* collidableA = static_cast<hkLinkedCollidable*>(pair.getElementA()->getOwner());
	hkLinkedCollidable* collidableB = static_cast<hkLinkedCollidable*>(pair.getElementB()->getOwner());
	hkProcessCollisionInput* input = m_world->m_collisionInput;
	hkCollisionDispatcher* dispatcher = input->m_dispatcher;
	signed char quality = reinterpret_cast<const signed char(*)[8]>(dispatcher->m_collisionQualityTable)[collidableA->getBroadPhaseHandle()->m_objectQualityType][collidableB->getBroadPhaseHandle()->m_objectQualityType];
	if (quality)
	{
		input->m_createPredictiveAgents = dispatcher->m_collisionQualityInfo[quality].m_useContinuousPhysics;
		hkWorldAgentUtil::addAgent(collidableA, collidableB, *input);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E0A00 XB1.2.1 0x827F91C8 PC1.2 0x00738CA0 PC1.1 0x007C8E00 PC1.0 0x007C8DF0 XB1.0 ?.
void hkEntityEntityBroadPhaseListener::removeCollisionPair(hkTypedBroadPhaseHandlePair& pair)
{
	hkLinkedCollidable* collidableA = static_cast<hkLinkedCollidable*>(pair.getElementA()->getOwner());
	hkLinkedCollidable* collidableB = static_cast<hkLinkedCollidable*>(pair.getElementB()->getOwner());
	hkAgentNnEntry* entry = hkAgentNnMachine_FindAgent(collidableA, collidableB);
	if (entry)
	{
		hkWorldAgentUtil::removeAgent(entry);
	}
}
