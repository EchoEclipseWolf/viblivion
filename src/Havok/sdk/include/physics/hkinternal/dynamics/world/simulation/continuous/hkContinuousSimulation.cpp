// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkContinuousSimulation.obj).

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/htl/hkAlgorithm.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/htl/hkArray.h>
#include <hkbase/memory/hkLocalBuffer.h>
#include <hkbase/memory/hkLocalArray.h>
#include <hkbase/htl/hkPointerMap.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkbase/multithreaded/hkCriticalSection.h>
#include <hkbase/string/hkString.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseDispatcher.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/filter/hkCollisionFilter.h>
#include <hkcollide/shape/hkShape.h>
#include <hkconstraintsolver/accumulator/hkRigidAccumulator.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkconstraintsolver/solve/hkSolve.h>
#include <hkconstraintsolver/solve/hkSolverInfo.h>
#include <hkdynamics/collide/hkCollisionListener.h>
#include <hkdynamics/collide/hkDynamicsContactMgr.h>
#include <hkdynamics/constraint/response/hkSimpleCollisionResponse.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/constraint/setup/hkConstraintSolverSetup.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/util/hkEntityCallbackUtil.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/maintenance/hkWorldMaintenanceMgr.h>
#include <hkinternal/dynamics/world/simulation/continuous/hkContinuousSimulation.h>
#include <hkinternal/dynamics/world/simulation/continuous/toiresourcemgr/default/hkDefaultToiResourceMgr.h>
#include <hkinternal/dynamics/world/simulation/continuous/toiresourcemgr/hkToiResourceMgr.h>
#include <hkdynamics/world/util/hkWorldAgentUtil.h>
#include <hkdynamics/world/util/hkWorldCallbackUtil.h>
#include <hkinternal/collide/agent3/machine/nn/hkAgentNnTrack.h>
#include <hkinternal/collide/agent3/machine/nn/hkAgentNnMachine.h>
#include <hkinternal/collide/agent3/machine/nn/hkLinkedCollidable.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkmath/basetypes/hkMotionState.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <hkmath/linear/hkSweptTransformUtil.h>
#include <math.h>
#include <xmmintrin.h>
#include <hkdynamics/world/util/hkWorldOperationQueue.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkContinuousSimulation::fireToiEventRemoved(hkToiEvent& event)
{
	hkContactPointRemovedEvent removedEvent(0xffff, *event.m_contactMgr, event.m_entities[0], event.m_entities[1]);
	hkWorldCallbackUtil::fireContactPointRemoved(event.m_entities[0]->getWorld(), removedEvent);
	hkEntityCallbackUtil::fireContactPointRemoved(event.m_entities[0], removedEvent);
	hkEntityCallbackUtil::fireContactPointRemoved(event.m_entities[1], removedEvent);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D44D0 XB1.2.1 0x827EA4C8 PC1.2 0x0072C740 PC1.1 0x007BD9D0 PC1.0 0x007BD950 XB1.0 ?.
void hkContinuousSimulation::processAgentCollideContinuous(hkAgentNnEntry* entry, const hkProcessCollisionInput& input, hkProcessCollisionOutput& output)
{
	output.m_toi = 3.40282346638528859812e+38F;
	output.m_potentialContacts = HK_NULL;
	output.m_firstFreeContactPoint = output.m_contactPoints;
	const_cast<hkProcessCollisionInput&>(input).m_collisionQualityInfo = &input.m_dispatcher->m_collisionQualityInfo[(signed char)entry->m_collisionQualityIndex];
	const_cast<hkProcessCollisionInput&>(input).m_createPredictiveAgents = input.m_collisionQualityInfo->m_useContinuousPhysics;
	hkAgentNnMachine_ProcessAgent(entry, input, output);
	hkMemory& mem = hkMemory::getInstance();
	if (mem.getAvailableMemory() == 0)
	{
		mem.m_memoryState = hkMemory::MEMORY_STATE_OUT_OF_MEMORY;
	}
	if (hkMemory::getInstance().m_memoryState != hkMemory::MEMORY_STATE_OUT_OF_MEMORY)
	{
		if (output.m_firstFreeContactPoint != output.m_contactPoints)
		{
			entry->m_contactMgr->processContact(*entry->m_collidable[0], *entry->m_collidable[1], input, output);
		}
		if (output.m_toi < 3.40282346638528859812e+38F)
		{
			addToiEvent(output, *entry);
		}
	}
}

// NOTE: hkWorld +0x18 is the step end time here.
// Name src: TDU PDB. Backsteps every island entity to time t (swept transform collapsed onto its.
// FUNCTION PC1.2.1 0x008D40E0 XB1.2.1 0x827E9FE0 PC1.2 0x0072C350 PC1.1 0x007BD610 PC1.0 0x007BD560 XB1.0 ?.
// Backsteps every island entity to time t (swept transform collapsed onto its
// end state); entities not yet in state 8 are appended to entitiesToBeActivated and marked.
void HK_CALL hkLs_backstepAndFreezeEntireIsland(hkReal t, hkSimulationIsland* island, hkFixedArray<hkUint8>& entityState, hkArray<hkEntity*>& entitiesToBeActivated)
{
	hkUint8** flags = &entityState.m_data;
	hkArray<hkEntity*>* out = &entitiesToBeActivated;
	for (int i = 0; i < island->m_entities.getSize(); i++)
	{
		hkEntity* entity = island->m_entities[i];
		hkMotionState* ms = static_cast<hkRigidMotion*>(entity->getMotion())->getMotionState();
		hkSweptTransformUtil::backStepMotionState(t, *ms);
		if ((*flags)[i] != 8)
		{
			out->pushBack(entity);
			(*flags)[i] = 8;
		}
		ms->getSweptTransform().m_centerOfMass0 = ms->getSweptTransform().m_centerOfMass1;
		ms->getSweptTransform().m_rotation0 = ms->getSweptTransform().m_rotation1;
		ms->getSweptTransform().m_centerOfMass0(3) = t;
		ms->getSweptTransform().m_centerOfMass1(3) = 1.0f / (island->m_world->m_timeOfNextPsi - t);
	}
}

// Name src: TDU PDB. Picks which body of a time-of-impact event to re-integrate by solving the single.
// FUNCTION PC1.2.1 0x008D2F10 XB1.2.1 0x827E8950 PC1.2 0x0072B180 PC1.1 0x007BC370 PC1.0 0x007BC2C0 XB1.0 ?.
// Picks which body of a time-of-impact event to re-integrate by solving the single
// contact response and comparing the resulting velocities; picked bodies are appended to out (capacity is reserved by the caller).
void HK_CALL hkLs_doSimpleCollisionResponse(hkWorld* world, const hkToiEvent& event, hkArray<hkEntity*>& out)
{
	const hkToiEvent* toi = &event;
	hkEntity* a = toi->m_entities[0];
	hkRigidMotion* motionA = reinterpret_cast<hkRigidMotion*>(a->getMotion());
	hkEntity* b = toi->m_entities[1];
	hkRigidMotion* motionB = reinterpret_cast<hkRigidMotion*>(b->getMotion());
	hkSimpleConstraintUtilCollideParams params;
	params.m_externalSeperatingVelocity = toi->m_seperatingVelocity;
	params.m_rotateNormal = world->m_toiCollisionResponseRotateNormal;
	params.m_friction = toi->m_material.getFriction();
	params.m_restitution = toi->m_material.getRestitution();
	params.m_direction = toi->m_contactPoint.getSeparatingNormal();
	params.m_extraSeparation = 0.1f;
	hkSimpleCollisionResponse::SolveSingleOutput res;
	hkSimpleCollisionResponse::solveSingleContact(toi->m_contactPoint, toi->m_time, params, motionA, motionB, res);
	if (res.m_velocityKeyframedA < 0.0f && res.m_velocityKeyframedB < 0.0f)
	{
		if (!a->isFixedOrKeyframed()) out.m_data[out.m_size++] = a;
		if (!b->isFixedOrKeyframed()) out.m_data[out.m_size++] = b;
	}
	else if (res.m_velocityKeyframedA < 0.0f && res.m_velocityKeyframedB >= 0.0f)
	{
		if (a->isFixedOrKeyframed()) out.m_data[out.m_size++] = b; else out.m_data[out.m_size++] = a;
	}
	else if (res.m_velocityKeyframedA >= 0.0f && res.m_velocityKeyframedB < 0.0f)
	{
		if (b->isFixedOrKeyframed()) out.m_data[out.m_size++] = a; else out.m_data[out.m_size++] = b;
	}
	else
	{
		if (a->isFixedOrKeyframed()) out.m_data[out.m_size++] = b;
		else if (b->isFixedOrKeyframed()) out.m_data[out.m_size++] = a;
		else if (!(res.m_velocityKeyframedA > res.m_velocityKeyframedB)) out.m_data[out.m_size++] = a;
		else out.m_data[out.m_size++] = b;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D2EE0 XB1.2.1 ? PC1.2 0x0072B150 PC1.1 0x007BC340 PC1.0 0x007BC290 XB1.0 ?.
// Shifts the time of every queued toi event.
void hkContinuousSimulation::warpTime(hkWorld* world, hkReal timeShift)
{
	hkContinuousSimulation* simulation = static_cast<hkContinuousSimulation*>(world->m_simulation);
	for (int i = 0; i < simulation->m_toiEvents.m_size; i++)
	{
		simulation->m_toiEvents.m_data[i].m_time += timeShift;
	}
}

// FUNCTION PC1.2.1 0x008D3330 XB1.2.1 0x827E9088 PC1.2 0x0072B5A0 PC1.1 0x007BC860 PC1.0 0x007BC7B0 XB1.0 ?.
hkContinuousSimulation::hkContinuousSimulation(int steppingMode)
{
	m_collidePending = 0;
	m_steppingMode = steppingMode;
	m_toiResourceMgr = new hkDefaultToiResourceMgr();
	m_toiCounter = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D3390 XB1.2.1 0x827E9128 PC1.2 0x0072B600 PC1.1 0x007BC8C0 PC1.0 0x007BC810 XB1.0 ?.
hkContinuousSimulation::~hkContinuousSimulation()
{
	if (m_toiResourceMgr)
	{
		delete m_toiResourceMgr;
	}
}

// FUNCTION PC1.2.1 0x008D4230 XB1.2.1 0x827EA1B8 PC1.2 0x0072C4A0 PC1.1 F0x0074C000 PC1.0 0x007BD6B0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D3600 XB1.2.1 0x827E9410 PC1.2 0x0072B870 PC1.1 0x007BCB30 PC1.0 0x007BCA80 XB1.0 ?.
void hkContinuousSimulation::addToiEvent(const hkProcessCollisionOutput& output, const hkAgentNnEntry& entry)
{
	hkToiEvent& event = m_toiEvents.expandOne();
	event.m_time = output.m_toi;
	event.m_seperatingVelocity = output.m_toiSeperatingVelocity;
	event.m_contactPoint = output.m_toiContactPoint;
	event.m_entities[0] = static_cast<hkEntity*>(entry.m_collidable[0]->getOwner());
	event.m_entities[1] = static_cast<hkEntity*>(entry.m_collidable[1]->getOwner());
	event.m_material = output.m_toiMaterial;
	event.m_contactMgr = static_cast<hkDynamicsContactMgr*>(entry.m_contactMgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D5970 XB1.2.1 0x827EBB30 PC1.2 0x0072DBE0 PC1.1 0x007BEE70 PC1.0 0x007BEDF0 XB1.0 ?.
void hkContinuousSimulation::reintegrateAndRecollideEntities(hkEntity** entityBatch, int numEntities, hkWorld* world)
{
	if (world->m_lockCount != 0)
	{
		hkWorldOperation::ReintegrateAndRecollideEntityBatch op;
		op.m_entities = entityBatch;
		op.m_numEntities = (hkUint16)numEntities;
		world->queueOperation(op);
		return;
	}
	hkProcessCollisionInput* input = world->m_collisionInput;
	world->m_lockCount = 1;
	hkStepInfo savedStepInfo = input->m_stepInfo;
	hkReal stepInfoStorage[4];
	hkStepInfo& stepInfo = *reinterpret_cast<hkStepInfo*>(stepInfoStorage);
	hkReal endTime = world->m_timeOfNextPsi;
	hkReal startTime = world->m_currentTime;
	stepInfo.m_startTime = startTime;
	stepInfo.m_endTime = endTime;
	stepInfo.m_deltaTime = endTime - startTime;
	if (stepInfo.m_deltaTime == 0.0f)
	{
		stepInfo.m_invDeltaTime = 0.0f;
	}
	else
	{
		stepInfo.m_invDeltaTime = 1.0f / stepInfo.m_deltaTime;
	}
	input->m_stepInfo = stepInfo;
	for (int i = 0; i < numEntities; i++)
	{
		hkEntity* entity = entityBatch[i];
		hkSweptTransformUtil::backStepMotionState(world->m_currentTime, *static_cast<hkRigidMotion*>(entity->m_motion)->getMotionState());
		entity->m_motion->step(stepInfo);
	}
	collideEntitiesBroadPhaseContinuous(entityBatch, numEntities, world, HK_NULL);
	for (int j = 0; j < numEntities; j++)
	{
		hkWorldAgentUtil::invalidateTim(entityBatch[j], *world->m_collisionInput);
	}
	processAgentsOfEntities(entityBatch, numEntities, *world->m_collisionInput, static_cast<AgentEntryProcessFunction>(&hkContinuousSimulation::processAgentCollideContinuous));
	world->m_lockCount--;
	world->attemptToExecutePendingOperations();
	world->m_collisionInput->m_stepInfo = savedStepInfo;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D3690 XB1.2.1 0x827E94D8 PC1.2 0x0072B900 PC1.1 0x007BCBC0 PC1.0 0x007BCB10 XB1.0 ?.
// HkContinuousSimulation::removeToiEventsOfEntities; callers resetCollisionInformationForEntities, hkWorld::removeEntityBatch.
// Drops every pending toi event touching one of the entities, firing the contact-point-removed callbacks for it.
void hkContinuousSimulation::removeToiEventsOfEntities(hkEntity** entities, int numEntities)
{
	if (m_toiEvents.getSize() == 0)
	{
		return;
	}
	hkPointerMapBase<hkUlong> entitiesMap;
	entitiesMap.reserve(numEntities);
	for (int e = 0; e < numEntities; e++)
	{
		entitiesMap.insert(reinterpret_cast<hkUlong>(entities[e]), 0);
	}
	for (int i = 0; i < m_toiEvents.getSize(); i++)
	{
		hkToiEvent& event = m_toiEvents[i];
		Dummy* itA = entitiesMap.findKey(reinterpret_cast<hkUlong>(event.m_entities[0]));
		Dummy* itB = entitiesMap.findKey(reinterpret_cast<hkUlong>(event.m_entities[1]));
		if (entitiesMap.isValid(itA) || entitiesMap.isValid(itB))
		{
			fireToiEventRemoved(event);
			m_toiEvents.removeAt(i);
			i--;
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D4260 XB1.2.1 0x827EA220 PC1.2 0x0072C4D0 PC1.1 0x007BD760 PC1.0 0x007BD6E0 XB1.0 ?.
void hkContinuousSimulation::resetCollisionInformationForEntities(hkEntity** entities, int numEntities, hkWorld* world)
{
	hkDiscreteSimulation::resetCollisionInformationForEntities(entities, numEntities, world);
	removeToiEventsOfEntities(entities, numEntities);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D4AD0 XB1.2.1 ? PC1.2 0x0072CD40 PC1.1 0x007BDFD0 PC1.0 0x007BDF50 XB1.0 ?.
void hkContinuousSimulation::collideEntitiesNarrowPhaseContinuous(hkEntity** entities, int numEntities, const hkProcessCollisionInput& input)
{
	processAgentsOfEntities(entities, numEntities, input, static_cast<AgentEntryProcessFunction>(&hkContinuousSimulation::processAgentCollideContinuous));
}

// Name src: TDU PDB. Pops the earliest queued toi event before endTime, announces its removal to the contact.
// FUNCTION PC1.2.1 0x008D33E0 XB1.2.1 0x827E91B0 PC1.2 0x0072B650 PC1.1 0x007BC910 PC1.0 0x007BC860 XB1.0 ?.
// Pops the earliest queued toi event before endTime, announces its removal to the contact
// listeners (contact point id 0xffff = no real point), simulates it through the virtual simulateToi, repeats until none is left.
hkStepResult hkContinuousSimulation::handleAllToisTill(hkWorld* world, hkReal endTime)
{
	do
	{
		int best = -1;
		hkReal minTime = endTime;
		for (int i = 0; i < m_toiEvents.getSize(); i++)
		{
			if (minTime > m_toiEvents[i].m_time)
			{
				minTime = m_toiEvents[i].m_time;
				best = i;
			}
		}
		if (best < 0)
		{
			return HK_STEP_RESULT_SUCCESS;
		}
		hkToiEvent event = m_toiEvents[best];
		m_toiEvents.removeAt(best);
		world->m_currentTime = event.m_time;
		hkStepInfo physicsStepInfo(event.m_time, world->m_timeOfNextPsi);
		world->m_dynamicsStepInfo.m_stepInfo = physicsStepInfo;
		world->m_collisionInput->m_stepInfo = physicsStepInfo;
		world->lockCriticalOperations();
		simulateToi(world, event, m_currentTime);
		fireToiEventRemoved(event);
		world->unlockAndAttemptToExecutePendingOperations();
		m_toiCounter++;
	} while (hkMemory::getInstance().m_memoryState != hkMemory::MEMORY_STATE_OUT_OF_MEMORY);
	return HK_STEP_RESULT_MEMORY_FAILURE_AFTER_COLLIDE;
}

// Name src: TDU PDB. Runs every agent entry of the island's agent track through the narrow phase.
// FUNCTION PC1.2.1 0x008D4290 XB1.2.1 0x827EA258 PC1.2 0x0072C500 PC1.1 0x007BD790 PC1.0 0x007BD710 XB1.0 ?.
// Runs every agent entry of the island's agent track through the narrow phase, forwarding contacts to the
// contact manager and queueing toi events.
void hkContinuousSimulation::collideIslandNarrowPhaseContinuous(hkSimulationIsland* island, const hkProcessCollisionInput& input)
{
	HK_TIMER_BEGIN("NarrowPhase", HK_NULL);
	hkProcessCollisionOutput output;
	for (int s = 0; s < island->m_agentTrack.m_sectors.getSize(); )
	{
		hkAgentNnSector* sector = island->m_agentTrack.m_sectors[s];
		hkAgentNnEntry* entry = sector->getBegin();
		s++;
		hkAgentNnEntry* end = (s == island->m_agentTrack.m_sectors.getSize()) ? hkAddByteOffset(entry, island->m_agentTrack.m_bytesUsedInLastSector) : sector->getEnd(island->m_agentTrack);
		for (; entry < end; entry = hkAddByteOffset(entry, entry->m_size))
		{
			hkCollidable* collidableA = entry->getCollidableA();
			hkCollidable* collidableB = entry->getCollidableB();
			_mm_prefetch(reinterpret_cast<const char*>(entry) + 0x80, _MM_HINT_NTA);
			_mm_prefetch(reinterpret_cast<const char*>(entry->m_contactMgr), _MM_HINT_NTA);
			input.m_collisionQualityInfo = input.m_dispatcher->getCollisionQualityInfo(static_cast<hkCollisionDispatcher::CollisionQualityIndex>(entry->m_collisionQualityIndex));
			input.m_createPredictiveAgents = input.m_collisionQualityInfo->m_useContinuousPhysics;
			output.reset();
			hkAgentNnMachine_ProcessAgent(entry, input, output);
			hkMemory& mem = hkMemory::getInstance();
			if (mem.getAvailableMemory() == 0)
			{
				mem.m_memoryState = hkMemory::MEMORY_STATE_OUT_OF_MEMORY;
			}
			if (hkMemory::getInstance().m_memoryState == hkMemory::MEMORY_STATE_OUT_OF_MEMORY)
			{
				HK_TIMER_END();
				return;
			}
			if (!output.isEmpty())
			{
				entry->m_contactMgr->processContact(*collidableA, *collidableB, input, output);
			}
			if (output.m_toi < 3.40282346638528859812e+38F)
			{
				addToiEvent(output, *entry);
			}
		}
	}
	HK_TIMER_END();
}

// Name src: TDU PDB. Like the discrete pass, but every aabb also covers the swept path of the.
// FUNCTION PC1.2.1 0x008D4590 XB1.2.1 0x827EA5E8 PC1.2 0x0072C800 PC1.1 0x007BDA90 PC1.0 0x007BDA10 XB1.0 ?.
// Like the discrete pass, but every aabb also covers the swept path of the
// entity (clamped to a sphere around its end position, enlarged by the path back to the start) and the broadphase update runs inside the
// optional critical section.
void hkContinuousSimulation::collideEntitiesBroadPhaseContinuous(hkEntity** entities, int numEntities, hkWorld* world, hkCriticalSection* criticalSection)
{
	HK_TIMER_BEGIN_LIST("BroadPhase", "InitMem");
	hkLocalArray<hkBroadPhaseHandlePair> newPairs(world->m_broadPhaseUpdateSize);
	hkLocalArray<hkBroadPhaseHandlePair> delPairs(world->m_broadPhaseUpdateSize);
	hkAabb* aabbs = hkAllocateStack<hkAabb>(numEntities);
	hkBroadPhaseHandle** handles = hkAllocateStack<hkBroadPhaseHandle*>(numEntities);
	hkReal tolerance = world->m_collisionInput->m_tolerance * 0.5f;
	HK_TIMER_SPLIT_LIST("CalcAabbs");
	hkEntity** ep = entities;
	hkBroadPhaseHandle** hp = handles;
	hkAabb* ap = aabbs;
	for (int i = numEntities - 1; i >= 0; i--, hp++, ap++, ep++)
	{
		hkEntity* entity = *ep;
		hkCollidable* collidable = entity->getCollidable();
		const hkMotionState* ms = collidable->getMotionState();
		hkAabb& aabb = *ap;
		hkReal r = ms->m_deltaAngle(3) * ms->m_objectRadius + tolerance;
		*hp = reinterpret_cast<hkBroadPhaseHandle*>(collidable->getBroadPhaseHandle());
		collidable->getShape()->getAabb(collidable->getTransform(), r, aabb);
		hkReal radius = tolerance + ms->m_objectRadius;
		hkVector4 radius4;
		radius4.setAll(radius);
		hkVector4 lo, hi;
		lo.setSub4(ms->getSweptTransform().m_centerOfMass1, radius4);
		hi.setAdd4(ms->getSweptTransform().m_centerOfMass1, radius4);
		aabb.m_min.setMax4(aabb.m_min, lo);
		aabb.m_max.setMin4(aabb.m_max, hi);
		hkVector4 path;
		path.setSub4(ms->getSweptTransform().m_centerOfMass0, ms->getSweptTransform().m_centerOfMass1);
		hkVector4 zero;
		zero.setZero4();
		hkVector4 pathMin, pathMax;
		pathMin.setMin4(zero, path);
		aabb.m_min.add4(pathMin);
		pathMax.setMax4(zero, path);
		aabb.m_max.add4(pathMax);
	}
	HK_TIMER_SPLIT_LIST("3AxisSweep");
	if (criticalSection)
	{
		criticalSection->enter();
	}
	world->m_broadPhase->updateAabbs(handles, aabbs, numEntities, newPairs, delPairs);
	hkDeallocateStack(handles);
	hkDeallocateStack(aabbs);
	if (newPairs.m_size + delPairs.m_size > 0)
	{
		HK_TIMER_SPLIT_LIST("RemoveDup");
		hkTypedBroadPhaseDispatcher::removeDuplicates(reinterpret_cast<hkArray<hkTypedBroadPhaseHandlePair>&>(newPairs), reinterpret_cast<hkArray<hkTypedBroadPhaseHandlePair>&>(delPairs));
		HK_TIMER_SPLIT_LIST("RemoveAgt");
		world->m_broadPhaseDispatcher->removePairs(reinterpret_cast<hkTypedBroadPhaseHandlePair*>(delPairs.m_data), delPairs.m_size);
		if (newPairs.m_size * 1000 > (unsigned)hkMemory::getInstance().getAvailableMemory())
		{
			hkMemory::getInstance().m_memoryState = hkMemory::MEMORY_STATE_OUT_OF_MEMORY;
		}
		else
		{
			HK_TIMER_SPLIT_LIST("AddAgt");
			world->m_broadPhaseDispatcher->addPairs(reinterpret_cast<hkTypedBroadPhaseHandlePair*>(newPairs.m_data), newPairs.m_size, world->m_collisionFilter ? static_cast<hkCollidableCollidableFilter*>(world->m_collisionFilter) : HK_NULL);
		}
	}
	if (criticalSection)
	{
		criticalSection->leave();
	}
	HK_TIMER_END_LIST();
}

// Name src: TDU PDB. Sets the step info (and the solver step times derived from it) on the world and.
// FUNCTION PC1.2.1 0x008D5B20 XB1.2.1 0x827EBD20 PC1.2 0x0072DD90 PC1.1 0x007BF020 PC1.0 0x007BEFA0 XB1.0 ?.
// Sets the step info (and the solver step times derived from it) on the world and
// collision input, runs the continuous broadphase over every active island, then the narrow phase with the island / world post-collide
// callbacks. An out-of-memory state after either phase aborts the pass.
void hkContinuousSimulation::collide(hkWorld* world, const hkStepInfo& stepInfo)
{
	HK_TIMER_BEGIN("Collide", HK_NULL);
	world->m_dynamicsStepInfo.m_stepInfo = stepInfo;
	world->m_collisionInput->m_stepInfo = stepInfo;
	{
		hkSolverInfo& si = world->m_dynamicsStepInfo.m_solverInfo;
		si.m_deltaTime = si.m_invNumSteps * stepInfo.m_deltaTime;
		si.m_invDeltaTime = (hkReal)si.m_numSteps * stepInfo.m_invDeltaTime;
	}
	world->m_lockCount++;
	for (int i = 0; i < world->m_activeSimulationIslands.m_size; i++)
	{
		hkSimulationIsland* island = world->m_activeSimulationIslands.m_data[i];
		collideEntitiesBroadPhaseContinuous(island->m_entities.m_data, island->m_entities.m_size, world, HK_NULL);
		if (hkMemory::getInstance().m_memoryState == hkMemory::MEMORY_STATE_OUT_OF_MEMORY)
		{
			world->m_lockCount--;
			world->attemptToExecutePendingOperations();
			HK_TIMER_END();
			return;
		}
	}
	world->m_lockCount--;
	world->attemptToExecutePendingOperations();
	world->m_lockCount++;
	for (int j = 0; j < world->m_activeSimulationIslands.m_size; j++)
	{
		hkSimulationIsland* island = world->m_activeSimulationIslands.m_data[j];
		collideIslandNarrowPhaseContinuous(island, *world->m_collisionInput);
		if (hkMemory::getInstance().m_memoryState == hkMemory::MEMORY_STATE_OUT_OF_MEMORY)
		{
			world->m_lockCount--;
			world->attemptToExecutePendingOperations();
			HK_TIMER_END();
			return;
		}
		if (world->m_islandPostCollideListeners.m_size != 0)
		{
			HK_TIMER_BEGIN("IslandPostCollideCb", HK_NULL);
			hkWorldCallbackUtil::fireIslandPostCollideCallback(world, island, stepInfo);
			HK_TIMER_END();
		}
	}
	world->m_lockCount--;
	world->attemptToExecutePendingOperations();
	if (world->m_worldPostCollideListeners.m_size != 0)
	{
		HK_TIMER_BEGIN("PostCollideCB", HK_NULL);
		hkWorldCallbackUtil::firePostCollideCallback(world, stepInfo);
		HK_TIMER_END();
	}
	HK_TIMER_END();
}

// Name src: TDU PDB. NOTE: as in the discrete simulation the physics step is the THIRD argument.
// FUNCTION PC1.2.1 0x008D66F0 XB1.2.1 0x827ECAE8 PC1.2 0x0072E960 PC1.1 0x007BFBF0 PC1.0 0x007BFB70 XB1.0 ?.
// NOTE: as in the discrete simulation the physics step is the THIRD argument
// (stored as m_currentTime, added to the psi time); the second is the frame step added to the next frame time. m_steppingMode (ctor argument)
// and the flag at +0x10 split a step into an integrate part and a collide part (the flag says that collide is still pending).
hkStepResult hkContinuousSimulation::stepDeltaTime(hkWorld* world, hkReal frameDeltaTime, hkReal physicsDeltaTime)
{
	HK_TIMER_BEGIN("Simulate", HK_NULL);
	m_currentTime = physicsDeltaTime;
	world->m_timeOfNextFrame = frameDeltaTime + world->m_timeOfNextFrame;
	if (m_collidePending == 1)
	{
		goto collidePart;
	}
	for (;;)
	{
		{
			if ((hkReal)fabs(world->m_timeOfNextFrame - world->m_timeOfNextPsi) < physicsDeltaTime * 0.01f && frameDeltaTime / physicsDeltaTime > 0.1f)
			{
				world->m_timeOfNextFrame = world->m_timeOfNextPsi;
			}
			if (m_toiEvents.m_size != 0)
			{
				hkReal endTime = hkMath::min2(world->m_timeOfNextPsi, world->m_timeOfNextFrame);
				if (handleAllToisTill(world, endTime) != HK_STEP_RESULT_SUCCESS)
				{
					HK_TIMER_END();
					return HK_STEP_RESULT_MEMORY_FAILURE_AFTER_COLLIDE;
				}
			}
			if (world->m_timeOfNextPsi >= world->m_timeOfNextFrame)
			{
				world->m_currentTime = world->m_timeOfNextFrame;
				break;
			}
			m_toiCounter = 0;
			m_toiResourceMgr->markBeginningOfNewPsi();
			int memNeeded = world->getMemUsageForIntegration();
			hkThreadMemory::Stack& stack = hkThreadMemory::getInstance().m_stack;
			if (memNeeded > stack.m_end - stack.m_current - 0x10)
			{
				if (memNeeded > hkMemory::getInstance().getAvailableMemory())
				{
					hkMemory::getInstance().m_memoryState = hkMemory::MEMORY_STATE_OUT_OF_MEMORY;
					HK_TIMER_END();
					return HK_STEP_RESULT_MEMORY_FAILURE_BEFORE_INTEGRATION;
				}
			}
			world->m_timeOfLastPsi = world->m_timeOfNextPsi;
			world->m_timeOfNextPsi = physicsDeltaTime + world->m_timeOfNextPsi;
			{
			hkStepInfo stepInfo(world->m_timeOfLastPsi, world->m_timeOfNextPsi);
			world->m_maintenanceMgr->performMaintenance(world, stepInfo);
			world->m_currentTime = world->m_timeOfLastPsi;
			integrate(world, stepInfo);
			if (m_steppingMode != 0)
			{
				m_collidePending = 1;
				break;
			}
			}
		}
collidePart:
		hkStepInfo collideInfo(world->m_timeOfLastPsi, world->m_timeOfNextPsi);
		collide(world, collideInfo);
		if (hkMemory::getInstance().m_memoryState == hkMemory::MEMORY_STATE_OUT_OF_MEMORY)
		{
			HK_TIMER_END();
			return HK_STEP_RESULT_MEMORY_FAILURE_AFTER_COLLIDE;
		}
		bool partial = m_steppingMode == 2;
		m_collidePending = 0;
		if (partial)
		{
			break;
		}
	}
	if (world->m_worldPostSimulationListeners.m_size != 0)
	{
		HK_TIMER_BEGIN("PostSimulateCb", HK_NULL);
		hkReal endTime = world->m_timeOfNextFrame;
		hkStepInfo cbInfo(world->m_timeOfNextFrame - frameDeltaTime, endTime);
		hkWorldCallbackUtil::firePostSimulationCallback(world, cbInfo);
		HK_TIMER_END();
	}
	HK_TIMER_END();
	return HK_STEP_RESULT_SUCCESS;
}

// Name src: TDU PDB. After a failure before integration the step is simply repeated; after.
// FUNCTION PC1.2.1 0x008D6B30 XB1.2.1 0x827ECFF0 PC1.2 0x0072EDA0 PC1.1 0x007C0030 PC1.0 0x007BFFB0 XB1.0 ?.
// After a failure before integration the step is simply repeated; after
// a failure in collide every queued toi event is dropped (contact point removed callbacks), the collision filter re-evaluated and the collide
// pass redone.
hkStepResult hkContinuousSimulation::recoverFromStepFailure(hkWorld* world, hkStepResult stepResult)
{
	if (stepResult == HK_STEP_RESULT_MEMORY_FAILURE_BEFORE_INTEGRATION)
	{
		return stepDeltaTime(world, 0.0f, m_currentTime);
	}
	hkStepInfo stepInfo(world->m_currentTime, world->m_timeOfNextPsi);
	for (int i = m_toiEvents.m_size - 1; i >= 0; i--)
	{
		hkToiEvent& event = m_toiEvents.m_data[i];
		fireToiEventRemoved(event);
	}
	m_toiEvents.m_size = 0;
	world->updateCollisionFilterOnWorld(HK_UPDATE_FILTER_ON_WORLD_FULL_CHECK, HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS);
	if (hkMemory::getInstance().m_memoryState == hkMemory::MEMORY_STATE_OUT_OF_MEMORY)
	{
		return HK_STEP_RESULT_MEMORY_FAILURE_AFTER_COLLIDE;
	}
	collide(world, stepInfo);
	if (hkMemory::getInstance().m_memoryState == hkMemory::MEMORY_STATE_OUT_OF_MEMORY)
	{
		return HK_STEP_RESULT_MEMORY_FAILURE_AFTER_COLLIDE;
	}
	int collidePending = m_collidePending;
	m_collidePending = 0;
	if (m_steppingMode == 2 && collidePending == 1)
	{
		if (world->m_worldPostSimulationListeners.m_size != 0)
		{
			HK_TIMER_BEGIN("PostSimulateCb", HK_NULL);
			hkStepInfo cbInfo(world->m_timeOfNextFrame, world->m_timeOfNextFrame);
			hkWorldCallbackUtil::firePostSimulationCallback(world, cbInfo);
			HK_TIMER_END();
		}
		return HK_STEP_RESULT_SUCCESS;
	}
	return stepDeltaTime(world, 0.0f, m_currentTime);
}

// Localized TOI solve and the empty solver shutdown.
void HK_CALL hkLs_localizedSolveToi(const hkToiResources& toiResources, hkConstraintSolverResources& solverResources, hkToiEvent& event, hkToiResourceMgr& toiResourceMgr, hkWorld* world, hkArray<hkEntity*>& activeEntities, hkFixedArray<hkUint8>& entityState);

extern "C" bool processFlyingColors(int component);
/* set once the dynamics keycode component (3) has been validated */
// GLOBAL PC1.2.1 0x00BA8180 XB1.2.1 ? PC1.2 0x00B9CB80 PC1.1 0x00B66D88 PC1.0 0x00B4D100 XB1.0 ?. Name src: inferred
bool hkContinuousSimulation_licensed;

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkContinuousSimulation::deleteToiEventsForActiveEntitiesInIsland(const hkSimulationIsland* island, const hkFixedArray<hkUint8>& entityState, hkArray<hkToiEvent>& toiEvents)
{
	for (int i = toiEvents.m_size - 1; i >= 0; i--)
	{
		hkToiEvent& other = toiEvents.m_data[i];
		if ((other.m_entities[0]->getSimulationIsland() == island && entityState[other.m_entities[0]->m_storageIndex] == 8) ||
			(other.m_entities[1]->getSimulationIsland() == island && entityState[other.m_entities[1]->m_storageIndex] == 8))
		{
			fireToiEventRemoved(other);
			toiEvents.removeAt(i);
		}
	}
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkContinuousSimulation::collideEntitiesOfOneIslandNarrowPhaseContinuous(hkEntity** entities, int numEntities, const hkProcessCollisionInput& input)
{
	hkSimulationIsland* activeIsland = entities[0]->getSimulationIsland();
	hkLocalArray<hkUint8> processed(activeIsland->m_entities.m_size);
	hkString::memSet(processed.m_data, 0, activeIsland->m_entities.m_size);
	hkProcessCollisionOutput output;
	output.m_toi = 3.40282346638528859812e+38F;
	for (int e = 0; e < numEntities; e++)
	{
		hkEntity* entity = entities[e];
		processed[entity->m_storageIndex] = 1;
		for (int j = 0; j < entity->m_collidable.m_collisionEntries.m_size; j++)
		{
			hkLinkedCollidable::CollisionEntry& ce = entity->m_collidable.m_collisionEntries.m_data[j];
			hkEntity* partner = static_cast<hkEntity*>(ce.m_partner->getOwner());
			if (partner->getSimulationIsland() == activeIsland && processed[partner->m_storageIndex])
			{
				continue;
			}
			hkAgentNnEntry* entry = ce.m_agentEntry;
			output.m_firstFreeContactPoint = output.m_contactPoints;
			output.m_toi = 3.40282346638528859812e+38F;
			output.m_potentialContacts = HK_NULL;
			input.m_collisionQualityInfo = &input.m_dispatcher->m_collisionQualityInfo[(signed char)entry->m_collisionQualityIndex];
			input.m_createPredictiveAgents = input.m_collisionQualityInfo->m_useContinuousPhysics;
			hkAgentNnMachine_ProcessAgent(entry, input, output);
			hkMemory& mem = hkMemory::getInstance();
			if (mem.getAvailableMemory() == 0)
			{
				mem.m_memoryState = hkMemory::MEMORY_STATE_OUT_OF_MEMORY;
			}
			if (hkMemory::getInstance().m_memoryState == hkMemory::MEMORY_STATE_OUT_OF_MEMORY)
			{
				return;
			}
			if (output.m_firstFreeContactPoint != output.m_contactPoints)
			{
				entry->m_contactMgr->processContact(*entry->m_collidable[0], *entry->m_collidable[1], input, output);
			}
			if (output.m_toi < 3.40282346638528859812e+38F)
			{
				addToiEvent(output, *entry);
			}
		}
	}
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkContinuousSimulation::collideEntitiesOfOneIslandContinuous(hkEntity** entities, int numEntities, hkWorld* world, const hkProcessCollisionInput& input)
{
	collideEntitiesBroadPhaseContinuous(entities, numEntities, world, HK_NULL);
	if (hkMemory::getInstance().m_memoryState != hkMemory::MEMORY_STATE_OUT_OF_MEMORY)
	{
		collideEntitiesOfOneIslandNarrowPhaseContinuous(entities, numEntities, input);
	}
}

// Name src: TDU PDB. Asks the resource manager for a scratchpad, solves the event's island locally.
// FUNCTION PC1.2.1 0x008D5EB0 XB1.2.1 0x827EC210 PC1.2 0x0072E120 PC1.1 0x007BF3B0 PC1.0 0x007BF330 XB1.0 ?.
// Asks the resource manager for a scratchpad, solves the event's island locally
// (TOI solver info: tau 0.5, damping 1.4, no gravity, one substep), drops the queued events touching moved entities, then re-collides the
// moved entities from the event time (broad phase, then the narrow phase of each agent once) and queues their new TOI events.
void hkContinuousSimulation::simulateToi(hkWorld* world, hkToiEvent& event, hkReal physicsDeltaTime)
{
	if (!hkContinuousSimulation_licensed && !(hkContinuousSimulation_licensed = processFlyingColors(3)))
	{
		return;
	}
	hkToiResources toiResources;
	if (m_toiResourceMgr->beginToiAndSetupResources(event, m_toiEvents, toiResources) == HK_FAILURE)
	{
		return;
	}
	world->lockCriticalOperations();

	hkStepInfo stepInfo;
	stepInfo.m_startTime = event.m_time;
	stepInfo.m_endTime = world->m_timeOfNextPsi;
	stepInfo.m_deltaTime = stepInfo.m_endTime - stepInfo.m_startTime;
	stepInfo.m_invDeltaTime = 1.0f / stepInfo.m_deltaTime;

	hkSolverInfo solverInfo;
	solverInfo = world->m_dynamicsStepInfo.m_solverInfo;
	solverInfo.m_deltaTime = physicsDeltaTime;
	solverInfo.m_invDeltaTime = 1.0f / physicsDeltaTime;
	solverInfo.m_numSteps = 1;
	solverInfo.m_invNumSteps = 1.0f;
	solverInfo.m_globalAccelerationPerSubStep.setZero4();
	solverInfo.m_globalAccelerationPerStep.setZero4();
	solverInfo.m_damping = 1.4f;
	solverInfo.m_tau = 0.5f;
	solverInfo.m_frictionTau = 0.0f;

	hkConstraintQueryIn constraintQueryIn;
	constraintQueryIn.m_substepDeltaTime = physicsDeltaTime;
	constraintQueryIn.m_substepInvDeltaTime = solverInfo.m_invDeltaTime;
	constraintQueryIn.m_frameDeltaTime = stepInfo.m_deltaTime;
	constraintQueryIn.m_frameInvDeltaTime = stepInfo.m_invDeltaTime;
	constraintQueryIn.m_invNumSteps = 1.0f;

	hkConstraintSolverResources solverResources;
	hkConstraintSolverSetup::initializeSolverState(stepInfo, solverInfo, constraintQueryIn, toiResources.m_scratchpad, toiResources.m_scratchpadSize, solverResources);

	hkInplaceArray<hkEntity*, 64> activeEntities;
	HK_TIMER_BEGIN_LIST("SimulateToi", "Solve");
	hkEntity* islandEntity = event.m_entities[0];
	if (islandEntity->m_fixed)
	{
		islandEntity = event.m_entities[1];
	}
	hkSimulationIsland* island = islandEntity->getSimulationIsland();
	{
	hkLocalBuffer<hkUint8> entityState(island->m_entities.m_size);
	hkString::memSet(entityState.m_data, 0, island->m_entities.m_size);

	hkLs_localizedSolveToi(toiResources, solverResources, event, *m_toiResourceMgr, world, activeEntities, entityState);
	hkConstraintSolverSetup::shutdownSolver(solverResources);

	HK_TIMER_SPLIT_LIST("RemoveTois");
	deleteToiEventsForActiveEntitiesInIsland(island, entityState, m_toiEvents);

	HK_TIMER_SPLIT_LIST("Collide");
	world->m_collisionInput->m_stepInfo = hkStepInfo(event.m_time, world->m_timeOfNextPsi);
	}
	if (activeEntities.m_size)
	{
		collideEntitiesOfOneIslandContinuous(activeEntities.m_data, activeEntities.m_size, world, *world->m_collisionInput);
	}
	m_toiResourceMgr->endToiAndFreeResources(event, m_toiEvents, toiResources);
	world->unlockAndAttemptToExecutePendingOperations();
	HK_TIMER_END_LIST();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D2E10 XB1.2.1 ? PC1.2 0x0072B080 PC1.1 0x007BC270 PC1.0 0x007BC1C0 XB1.0 ?.

void HK_CALL hkLs_updateEntityManifolds(hkEntity* entity, hkConstraintInstance::ConstraintPriority priority, hkProcessCollisionInput& input, hkReal time, hkFixedArray<hkUint8>& entityState);
// Name src: TDU PDB. Moves the trailing infos whose constraint links a fixed or keyframed body into the active block.
// FUNCTION PC1.2.1 0x008D3140 XB1.2.1 0x827E8CA8 PC1.2 0x0072B3B0 PC1.1 0x007BC5A0 PC1.0 0x007BC4F0 XB1.0 ?.
// Moves the trailing infos whose constraint links a fixed or keyframed body into the active block.
void HK_CALL hkLs_toiActivateConstraintsLinkingToFixedAndKeyframedEntities(hkArray<hkConstraintSchemaInfo>& infos, int& firstNonActiveConstraintStatus, int numNewInfos)
{
	for (int i = infos.m_size - numNewInfos; i < infos.m_size; ++i)
	{
		hkEntity* const* entities = infos.m_data[i].m_constraint->getInternal()->m_entities;
		if (entities[0]->isFixedOrKeyframed() || entities[1]->isFixedOrKeyframed())
		{
			int dst = firstNonActiveConstraintStatus++;
			hkAlgorithm::swap(infos.m_data[dst], infos.m_data[i]);
		}
	}
}
// Name src: TDU PDB. Moves the infos whose two entities are both in state 8 (activated) into the active block.
// FUNCTION PC1.2.1 0x008D3200 XB1.2.1 0x827E8D78 PC1.2 0x0072B470 PC1.1 0x007BC660 PC1.0 0x007BC5B0 XB1.0 ?.
// Moves the infos whose two entities are both in state 8 (activated) into the active block.
void HK_CALL hkLs_toiActivateConstraintsLinkingActivatedEntities(hkArray<hkConstraintSchemaInfo>& infos, int& firstNonActiveConstraintStatus, hkFixedArray<hkUint8>& entityState)
{
	for (int i = firstNonActiveConstraintStatus; i < infos.m_size; ++i)
	{
		hkEntity* const* entities = infos.m_data[i].m_constraint->getInternal()->m_entities;
		if (entityState.m_data[entities[0]->m_storageIndex] == 8 && entityState.m_data[entities[1]->m_storageIndex] == 8)
		{
			int dst = firstNonActiveConstraintStatus++;
			hkAlgorithm::swap(infos.m_data[dst], infos.m_data[i]);
		}
	}
}
// Name src: TDU PDB. True when every |velocity| * deltaTime stays within the priority's max constraint violation scaled by the.
// FUNCTION PC1.2.1 0x008D3980 XB1.2.1 ? PC1.2 0x0072BBF0 PC1.1 0x007BCEB0 PC1.0 0x007BCE00 XB1.0 ?.
// True when every |velocity| * deltaTime stays within the priority's max constraint violation scaled by the
// info's allowed penetration depth.
hkBool HK_CALL hkLs_areVelocitiesOk(hkReal deltaTime, const hkConstraintSchemaInfo& info, const hkReal* velocities, int numVelocities, const hkProcessCollisionInput& input)
{
	int priority = info.m_constraint->getPriority();
	for (int i = 0; i < numVelocities; i++)
	{
		hkReal limit = input.m_dispatcher->m_collisionQualityInfo[(signed char)priority].m_maxContraintViolation * info.m_allowedPenetrationDepth;
		if ((hkReal)fabs(velocities[i]) * deltaTime > limit)
		{
			return hkBool(false);
		}
	}
	return hkBool(true);
}
// Name src: TDU PDB. Checks the violating velocities of every TOI-forced (priority 4) constraint.
// FUNCTION PC1.2.1 0x008D4020 XB1.2.1 0x827E8EE8 PC1.2 0x0072C290 PC1.1 0x007BD550 PC1.0 0x007BD4A0 XB1.0 ?.
// Checks the violating velocities of every TOI-forced (priority 4) constraint.
hkBool HK_CALL hkLs_toiCheckFinalValidityOfCriticalConstraints(hkConstraintSolverResources& solverResources, const hkArray<hkConstraintSchemaInfo>& infos, hkProcessCollisionInput& input)
{
	int i;
	hkReal velocities[256];
	for (i = 0; i < infos.getSize(); ++i)
	{
		const hkConstraintSchemaInfo* info = &infos[i];
		if (info->m_constraint->getPriority() == hkConstraintInstance::PRIORITY_TOI_FORCED)
		{
			int n = hkSolveGetToiViolatingConstraintVelocity(*const_cast<hkSolverInfo*>(solverResources.m_solverInfo), info->m_schema, 0x100, velocities);
			hkBool ok = hkLs_areVelocitiesOk(solverResources.m_stepInfo->m_deltaTime, *info, velocities, n, input);
			if (!ok)
			{
				return hkBool(false);
			}
		}
	}
	return hkBool(true);
}
// Name src: TDU PDB. For every island entity in state 1 or 2, recomputes the motion state's transform from the end of its swept.
// FUNCTION PC1.2.1 0x008D41A0 XB1.2.1 0x827EA0F0 PC1.2 0x0072C410 PC1.1 0x007BD6D0 PC1.0 0x007BD620 XB1.0 ?.
// For every island entity in state 1 or 2, recomputes the motion state's transform from the end of its swept
// transform.
void HK_CALL hkLs_restoreTransformOnBodiesWithUpdatedTransform(hkSimulationIsland* island, hkFixedArray<hkUint8>& entityState)
{
	for (int i = 0; i < island->m_entities.getSize(); ++i)
	{
		unsigned char state = entityState.m_data[i];
		if (state == 1 || state == 2)
		{
			hkMotionState* ms = static_cast<hkRigidMotion*>(island->m_entities[i]->getMotion())->getMotionState();
			ms->getTransform().getRotation().set(ms->getSweptTransform().m_rotation1);
			hkVector4 rotatedCentre;
			rotatedCentre._setRotatedDir(ms->getTransform().getRotation(), ms->getSweptTransform().m_centerOfMassLocal);
			ms->getTransform().getTranslation().setSub4(ms->getSweptTransform().m_centerOfMass1, rotatedCentre);
		}
	}
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D30B0 XB1.2.1 0x827E8B68 PC1.2 0x0072B320 PC1.1 0x007BC510 PC1.0 0x007BC460 XB1.0 ?.
void HK_CALL hkLs_updateManifold(hkAgentNnEntry* entry, hkProcessCollisionInput& inputRef)
{
	hkProcessCollisionInput* input = &inputRef;
	hkProcessCollisionOutput output;
	output.m_firstFreeContactPoint = output.m_contactPoints;
	input->m_collisionQualityInfo = &input->m_dispatcher->m_collisionQualityInfo[5];
	output.m_toi = 3.40282346638528859812e+38F;
	output.m_potentialContacts = HK_NULL;
	input->m_createPredictiveAgents = input->m_dispatcher->m_collisionQualityInfo[(signed char)entry->m_collisionQualityIndex].m_useContinuousPhysics;
	hkAgentNnMachine_ProcessAgent(entry, *input, output);
	if (output.m_firstFreeContactPoint != output.m_contactPoints)
	{
		entry->m_contactMgr->processContact(*entry->m_collidable[0], *entry->m_collidable[1], *input, output);
	}
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008A94B0 XB1.2.1 ? PC1.2 F0x00736E70 PC1.1 F0x0074C690 PC1.0 F0x007C8CD0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008D6E20 XB1.2.1 ? PC1.2 0x0072F090 PC1.1 0x007C0320 PC1.0 0x007C02A0 XB1.0 ?.
void hkDiscreteSimulation::processAgentResetCollisionInformation(hkAgentNnEntry* entry, const hkProcessCollisionInput& input, hkProcessCollisionOutput&)
{
	hkAgentNnMachine_InvalidateTimInAgent(entry, const_cast<hkProcessCollisionInput&>(input));
}
// Name src: TDU PDB. Temporarily replaces the accumulator velocities of the given entities by their.
// FUNCTION PC1.2.1 0x008D39E0 XB1.2.1 0x827E9810 PC1.2 0x0072BC50 PC1.1 0x007BCF10 PC1.0 0x007BCE60 XB1.0 ?.
// Temporarily replaces the accumulator velocities of the given entities by their
// swept-transform velocities, then walks the not yet active constraints of at least the given priority: a constraint whose other body is
// already critical (state 4) is activated; otherwise its violating velocities are checked and, when too large, the other body becomes critical,
// is appended to moreTouchedEntities and the constraint is activated. The saved velocities are restored at the end.
void HK_CALL hkLs_toiCheckValidityOfConstraints(hkConstraintSolverResources& solverResources, hkProcessCollisionInput& input, hkArray<hkConstraintSchemaInfo>& infos, int& firstNonActiveConstraintStatus, hkConstraintInstance::ConstraintPriority priority, hkFixedArray<hkUint8>& entityState, const hkArray<hkEntity*>& entities, hkArray<hkEntity*>& moreTouchedEntities)
{
	hkVector4* saved = static_cast<hkVector4*>(hkThreadMemory::getInstance().allocateStack(entities.m_size * 32));
	hkVector4* sp = saved;
	for (int i = 0; i < entities.m_size; i++)
	{
		hkRigidMotion* motion = static_cast<hkRigidMotion*>(entities.m_data[i]->getMotion());
		hkRigidAccumulator* acc = reinterpret_cast<hkRigidAccumulator*>(reinterpret_cast<char*>(solverResources.m_accumulators) + motion->m_solverData);
		*(sp++) = acc->m_linearVel;
		*(sp++) = acc->m_angularVel;
		hkSweptTransform& swept = motion->m_motionState.getSweptTransform();
		acc->m_linearVel.setSub4(swept.m_centerOfMass1, swept.m_centerOfMass0);
		acc->m_linearVel.setMul4(hkSimdReal(swept.m_centerOfMass1(3)), acc->m_linearVel);
		acc->m_angularVel.setMul4(hkSimdReal(swept.m_centerOfMass1(3)), motion->m_motionState.m_deltaAngle);
	}
	for (int i = firstNonActiveConstraintStatus; i < infos.m_size; i++)
	{
		hkConstraintSchemaInfo* info = &infos.m_data[i];
		hkConstraintInstance* constraint = info->m_constraint;
		if (priority <= constraint->getPriority())
		{
			hkEntity* const* ents = constraint->getInternal()->m_entities;
			hkEntity* other = ents[entityState.m_data[ents[0]->m_storageIndex] == 8];
			if (entityState.m_data[other->m_storageIndex] == 4)
			{
				int dst = firstNonActiveConstraintStatus++;
				hkAlgorithm::swap(infos.m_data[dst], infos.m_data[i]);
			}
			else
			{
				hkReal velocities[256];
				int n = hkSolveGetToiViolatingConstraintVelocity(*const_cast<hkSolverInfo*>(solverResources.m_solverInfo), info->m_schema, 0x100, velocities);
				hkBool ok = hkLs_areVelocitiesOk(solverResources.m_stepInfo->m_deltaTime, *info, velocities, n, input);
				if (!ok)
				{
					entityState.m_data[other->m_storageIndex] = 4;
					moreTouchedEntities.pushBack(other);
					int dst = firstNonActiveConstraintStatus++;
					hkAlgorithm::swap(infos.m_data[dst], infos.m_data[i]);
				}
			}
		}
	}
	sp = saved;
	for (int i = 0; i < entities.m_size; i++)
	{
		hkRigidMotion* motion = static_cast<hkRigidMotion*>(entities.m_data[i]->getMotion());
		hkRigidAccumulator* acc = reinterpret_cast<hkRigidAccumulator*>(reinterpret_cast<char*>(solverResources.m_accumulators) + motion->m_solverData);
		acc->m_linearVel = sp[0];
		sp++;
		acc->m_angularVel = sp[0];
		sp++;
	}
	hkThreadMemory::getInstance().deallocateStack(saved);
}
// Name src: TDU PDB. Re-collides.
// FUNCTION PC1.2.1 0x008D3850 XB1.2.1 0x827E9670 PC1.2 0x0072BAC0 PC1.1 0x007BCD80 PC1.0 0x007BCCD0 XB1.0 ?.
// Re-collides
// the entity's agents at the toi time (partners not yet touched are first brought to that time), skipping partners already activated.
void HK_CALL hkLs_updateEntityManifolds(hkEntity* entity, hkConstraintInstance::ConstraintPriority minPriorityToProcess, hkProcessCollisionInput& input, hkReal time, hkFixedArray<hkUint8>& entityState)
{
	hkStepInfo oldStepInfo = input.m_stepInfo;
	input.m_stepInfo.m_endTime = time;
	hkReal deltaTime = time - input.m_stepInfo.m_startTime;
	input.m_stepInfo.m_deltaTime = deltaTime;
	if (deltaTime > 0.0f)
	{
		input.m_stepInfo.m_invDeltaTime = 1.0f / deltaTime;
	}
	else
	{
		input.m_stepInfo.m_invDeltaTime = 0.0f;
	}
	hkArray<hkLinkedCollidable::CollisionEntry>& entries = entity->getLinkedCollidable()->m_collisionEntries;
	for (int i = 0; i < entries.getSize(); i++)
	{
		hkLinkedCollidable::CollisionEntry& entry = entries[i];
		if (minPriorityToProcess > entry.m_agentEntry->m_collisionQualityIndex)
		{
			continue;
		}
		hkEntity* other = static_cast<hkEntity*>(entry.m_partner->getOwner());
		if (!other->isFixed() && entityState.m_data[other->m_storageIndex] == 8)
		{
			continue;
		}
		if (!other->isFixed() && entityState.m_data[other->m_storageIndex] == 0)
		{
			entityState.m_data[other->m_storageIndex] = 1;
			hkMotionState* ms = static_cast<hkRigidMotion*>(other->getMotion())->getMotionState();
			hkSweptTransformUtil::lerp2(ms->getSweptTransform(), time, ms->getTransform());
		}
		hkLs_updateManifold(entry.m_agentEntry, input);
	}
	input.m_stepInfo = oldStepInfo;
}
// Name src: TDU PDB. Marks each given entity as activated (state 8, transform brought to.
// FUNCTION PC1.2.1 0x008D3CF0 XB1.2.1 0x827E9BC0 PC1.2 0x0072BF60 PC1.1 0x007BD220 PC1.0 0x007BD170 XB1.0 ?.
// Marks each given entity as activated (state 8, transform brought to
// time first when it was untouched), refreshes its manifolds and queues every constraint of at least the given priority: constraints to
// fixed bodies are just queued, constraints to other not yet active bodies also pull that body in (state 2, appended to moreTouchedEntities).
void HK_CALL hkLs_toiActivateEntitiesAndCheckConstraints(hkProcessCollisionInput& input, hkConstraintInstance::ConstraintPriority priority, hkReal time, const hkArray<hkEntity*>& entities, hkFixedArray<hkUint8>& entityState, hkArray<hkEntity*>& moreTouchedEntities, hkArray<hkConstraintInstance*>& constraints)
{
	for (int e = 0; e < entities.m_size; e++)
	{
		hkEntity* entity = entities.m_data[e];
		if (entityState.m_data[entity->m_storageIndex] == 0)
		{
			entityState.m_data[entity->m_storageIndex] = 1;
			hkMotionState* ms = static_cast<hkRigidMotion*>(entity->getMotion())->getMotionState();
			hkSweptTransformUtil::lerp2(ms->getSweptTransform(), time, ms->getTransform());
		}
		entityState.m_data[entity->m_storageIndex] = 8;
		hkLs_updateEntityManifolds(entity, priority, input, time, entityState);
		for (int i = 0; i < entity->m_constraintsMaster.m_size; i++)
		{
			hkConstraintInternal* internal = &entity->m_constraintsMaster.m_data[i];
			if (priority <= internal->m_constraint->getPriority())
			{
				hkEntity* other = reinterpret_cast<hkEntity*>(reinterpret_cast<hkUlong>(internal->m_entities[1]) ^ reinterpret_cast<hkUlong>(internal->m_entities[0]) ^ reinterpret_cast<hkUlong>(entity));
				if (other->isFixed())
				{
					constraints.pushBack(internal->m_constraint);
				}
				else if (entityState.m_data[other->m_storageIndex] != 8)
				{
					constraints.pushBack(internal->m_constraint);
					if (entityState.m_data[other->m_storageIndex] < 2)
					{
						moreTouchedEntities.pushBack(other);
						if (entityState.m_data[other->m_storageIndex] == 0)
						{
							entityState.m_data[other->m_storageIndex] = 1;
							hkMotionState* oms = static_cast<hkRigidMotion*>(other->getMotion())->getMotionState();
							hkSweptTransformUtil::lerp2(oms->getSweptTransform(), time, oms->getTransform());
						}
						entityState.m_data[other->m_storageIndex] = 2;
					}
				}
			}
		}
		for (int j = 0; j < entity->m_constraintsSlave.m_size; j++)
		{
			hkConstraintInternal* internal = entity->m_constraintsSlave.m_data[j]->getInternal();
			if (priority <= internal->m_constraint->getPriority())
			{
				hkEntity* other = reinterpret_cast<hkEntity*>(reinterpret_cast<hkUlong>(internal->m_entities[1]) ^ reinterpret_cast<hkUlong>(internal->m_entities[0]) ^ reinterpret_cast<hkUlong>(entity));
				if (other->isFixed())
				{
					constraints.pushBack(internal->m_constraint);
				}
				else if (entityState.m_data[other->m_storageIndex] != 8)
				{
					constraints.pushBack(internal->m_constraint);
					if (entityState.m_data[other->m_storageIndex] < 2)
					{
						moreTouchedEntities.pushBack(other);
						if (entityState.m_data[other->m_storageIndex] == 0)
						{
							entityState.m_data[other->m_storageIndex] = 1;
							hkMotionState* oms = static_cast<hkRigidMotion*>(other->getMotion())->getMotionState();
							hkSweptTransformUtil::lerp2(oms->getSweptTransform(), time, oms->getTransform());
						}
						entityState.m_data[other->m_storageIndex] = 2;
					}
				}
			}
		}
	}
}
void HK_CALL hkLs_doSimpleCollisionResponse(hkWorld* world, const hkToiEvent& event, hkArray<hkEntity*>& out);
void HK_CALL hkLs_backstepAndFreezeEntireIsland(hkReal t, hkSimulationIsland* island, hkFixedArray<hkUint8>& entityState, hkArray<hkEntity*>& entitiesToBeActivated);
// Name src: TDU PDB. Reloads each accumulator's.
// FUNCTION PC1.2.1 0x008D32C0 XB1.2.1 ? PC1.2 0x0072B530 PC1.1 0x007BC720 PC1.0 0x007BC670 XB1.0 ?.
// Reloads each accumulator's
// velocities from its motion (the angular one into the accumulator's core frame unless that frame is the identity).
void HK_CALL hkLs_toiResetVelocityAccumulatorsForEntities(hkConstraintSolverResources& solverResources, const hkArray<hkEntity*>& entities)
{
	for (int i = 0; i < entities.getSize(); i++)
	{
		hkRigidMotion* motion = static_cast<hkRigidMotion*>(entities[i]->getMotion());
		hkRigidAccumulator* acc = reinterpret_cast<hkRigidAccumulator*>(reinterpret_cast<char*>(solverResources.m_accumulators) + motion->m_solverData);
		acc->m_linearVel = motion->m_linearVelocity;
		if (acc->m_matrixIsIdentity)
		{
			acc->m_angularVel = motion->m_angularVelocity;
		}
		else
		{
			acc->m_angularVel.setRotatedDir(acc->getCoreFromWorldMatrix(), motion->m_angularVelocity);
		}
	}
}
void HK_CALL hkEmptyHook();

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void hkLs_updateTransformIfNeeded(hkEntity* entity, hkTime time, hkFixedArray<hkUint8>& entityState)
{
	if (entityState[entity->m_storageIndex] == 0)
	{
		entityState[entity->m_storageIndex] = 1;
		hkMotionState* ms = static_cast<hkRigidMotion*>(entity->getMotion())->getMotionState();
		hkSweptTransformUtil::lerp2(ms->getSweptTransform(), time, ms->getTransform());
	}
	entityState[entity->m_storageIndex] = 2;
}

// Name src: TDU PDB. Confirms the TOI contact, moves the two bodies to the event time, applies the simple.
// FUNCTION PC1.2.1 0x008D4AF0 XB1.2.1 0x827EACC8 PC1.2 0x0072CD60 PC1.1 0x007BDFF0 PC1.0 0x007BDF70 XB1.0 ?.
// Confirms the TOI contact, moves the two bodies to the event time, applies the simple
// collision response, then grows a local island: entities and constraints touched by the moved bodies are activated and their jacobians
// added while the resource limits allow, solving the active set each round. Out of resources, the manager decides between continuing and
// backstepping the whole island. Finally the critical constraints are re-solved until forcedConstraintsAreSatisfied, the moved entities integrated and their
// cached agent data invalidated.
void HK_CALL hkLs_localizedSolveToi(const hkToiResources& toiResources, hkConstraintSolverResources& solverResources, hkToiEvent& event, hkToiResourceMgr& toiResourceMgr, hkWorld* world, hkArray<hkEntity*>& activeEntities, hkFixedArray<hkUint8>& entityState)
{
	{
		hkContactPointConfirmedEvent confirmed(hkContactPointAddedEvent::TYPE_TOI, *event.m_entities[0]->getCollidable(), *event.m_entities[1]->getCollidable(),
			&event.m_contactPoint, &event.m_material, event.m_seperatingVelocity);
		hkWorldCallbackUtil::fireContactPointConfirmed(world, confirmed);
		hkEntityCallbackUtil::fireContactPointConfirmed(event.m_entities[0], confirmed);
		hkEntityCallbackUtil::fireContactPointConfirmed(event.m_entities[1], confirmed);
	}
	hkEntity* const e0 = event.m_entities[0];
	hkEntity* const e1 = event.m_entities[1];
	hkSimulationIsland* island = (e0->isFixed() ? e1 : e0)->getSimulationIsland();

	/* the non-fixed bodies of the event, moved to the event time; later the entities whose velocities get reset */
	hkLocalArray<hkEntity*> touchedEntities(island->m_entities.m_size);
	hkInplaceArray<hkConstraintSchemaInfo, 64> constraintStatus;
	int firstNonActiveConstraintStatus = 0;
	HK_TIMER_SPLIT_LIST("2BodyCollide");
	if (!e0->isFixed())
	{
		touchedEntities.pushBackUnchecked(e0);
		hkLs_updateTransformIfNeeded(e0, event.m_time, entityState);
	}
	if (!e1->isFixed())
	{
		touchedEntities.pushBackUnchecked(e1);
		hkLs_updateTransformIfNeeded(e1, event.m_time, entityState);
	}

	hkInplaceArray<hkEntity*, 64> toBeActivated;
	hkLs_doSimpleCollisionResponse(world, event, toBeActivated);
	hkEntity* initialActivatedEntities[2];
	initialActivatedEntities[0] = toBeActivated.m_data[0];
	initialActivatedEntities[1] = (toBeActivated.m_size > 1) ? toBeActivated.m_data[1] : HK_NULL;
	hkEmptyHook();

	hkConstraintSolverSetup::internalAddAccumulators(solverResources, touchedEntities.m_data, touchedEntities.m_size);
	hkInplaceArray<hkEntity*, 64> moreTouchedEntities;
	hkInplaceArray<hkConstraintInstance*, 64> moreConstraints;
	bool firstRound = true;
	hkBool expand = true;
	for (int iteration = toiResources.m_numToiSolverIterations; iteration > 0; iteration--)
	{
		if (expand)
		{
			for (;;)
			{
				HK_TIMER_SPLIT_LIST("ExpandSystem");
				int updatedFirstNonActiveConstraintStatus = firstNonActiveConstraintStatus;
				moreConstraints.m_size = 0;
				moreTouchedEntities.m_size = 0;
				if (!firstRound)
				{
					if (firstNonActiveConstraintStatus >= constraintStatus.m_size)
					{
						expand = false;
						break;
					}
					toBeActivated.m_size = 0;
					hkLs_toiCheckValidityOfConstraints(solverResources, *world->m_collisionInput, constraintStatus, updatedFirstNonActiveConstraintStatus, toiResources.m_minPriorityToProcess, entityState, touchedEntities, toBeActivated);
					if (toBeActivated.m_size == 0)
					{
						break;
					}
				}
				hkLs_toiActivateEntitiesAndCheckConstraints(*world->m_collisionInput, toiResources.m_minPriorityToProcess, event.m_time, toBeActivated, entityState, moreTouchedEntities, moreConstraints);

				HK_TIMER_SPLIT_LIST("buildAcc+Jac");
				if (!hkConstraintSolverSetup::internalIsMemoryOkForNewAccumulators(solverResources, moreTouchedEntities.m_data, moreTouchedEntities.m_size) ||
					!hkConstraintSolverSetup::internalIsMemoryOkForNewJacobianElements(solverResources, moreConstraints.m_data, moreConstraints.m_size) ||
					toiResources.m_maxNumConstraints < constraintStatus.m_size + moreConstraints.m_size ||
					toiResources.m_maxNumEntities < activeEntities.m_size + moreTouchedEntities.m_size + touchedEntities.m_size ||
					toiResources.m_maxNumActiveEntities < activeEntities.m_size + toBeActivated.m_size)
				{
					/* out of resources: undo the activation marks */
					for (int i = 0; i < toBeActivated.m_size; i++)
					{
						entityState[toBeActivated.m_data[i]->m_storageIndex] = 2;
					}
					for (int i = 0; i < moreTouchedEntities.m_size; i++)
					{
						entityState[moreTouchedEntities.m_data[i]->m_storageIndex] = 1;
					}
					const hkToiResourceMgrResponse response = toiResourceMgr.resourcesDepleted();
					if (response == HK_TOI_RESOURCE_MGR_RESPONSE_DO_NOT_EXPAND_AND_CONTINUE)
					{
						expand = false;
					}
					else if (response == HK_TOI_RESOURCE_MGR_RESPONSE_BACKSTEP)
					{
						HK_TIMER_SPLIT_LIST("Backstep");
						hkLs_backstepAndFreezeEntireIsland(event.m_time, island, entityState, activeEntities);
						HK_TIMER_SPLIT_LIST("InvalidTIMs");
						for (int i = 0; i < activeEntities.m_size; i++)
						{
							hkWorldAgentUtil::invalidateTim(activeEntities.m_data[i], *world->m_collisionInput);
						}
						activeEntities.m_size = 0;
						return;
					}
					break;
				}

				hkConstraintSolverSetup::internalAddAccumulators(solverResources, moreTouchedEntities.m_data, moreTouchedEntities.m_size);
				hkConstraintSolverSetup::internalAddJacobianElements(solverResources, moreConstraints.m_data, moreConstraints.m_size, constraintStatus);
				firstNonActiveConstraintStatus = updatedFirstNonActiveConstraintStatus;
				for (int i = 0; i < touchedEntities.m_size; i++)
				{
					if (entityState[touchedEntities.m_data[i]->m_storageIndex] == 8)
					{
						touchedEntities.removeAt(i);
						i--;
					}
				}
				activeEntities.insertAt(activeEntities.m_size, toBeActivated);
				touchedEntities.reserve(touchedEntities.m_size + moreTouchedEntities.m_size);
				for (int i = 0; i < moreTouchedEntities.m_size; i++)
				{
					if (moreTouchedEntities.m_data[i]->getMotion()->getType() != hkMotion::MOTION_KEYFRAMED)
					{
						touchedEntities.pushBackUnchecked(moreTouchedEntities.m_data[i]);
					}
				}
				hkLs_toiActivateConstraintsLinkingToFixedAndKeyframedEntities(constraintStatus, firstNonActiveConstraintStatus, moreConstraints.m_size);
				hkLs_toiActivateConstraintsLinkingActivatedEntities(constraintStatus, firstNonActiveConstraintStatus, entityState);
				hkConstraintSolverSetup::subSolve(solverResources, hkConstraintSolverSetup::SOLVER_MODE_INCREMENTAL_CONTINUE);
				if (moreConstraints.m_size == 0 && moreTouchedEntities.m_size == 0)
				{
					break;
				}
				firstRound = false;
			}
		}
		firstRound = false;
		HK_TIMER_SPLIT_LIST("Solver");
		if (solverResources.m_schemas[0].m_begin != solverResources.m_schemas[0].m_current)
		{
			hkSolveStepJacobians(*solverResources.m_solverInfo, solverResources.m_schemas[0].m_begin, solverResources.m_accumulators, solverResources.m_elemTemp);
		}
		if (solverResources.m_schemas[1].m_begin != solverResources.m_schemas[1].m_current)
		{
			hkSolveStepJacobians(*solverResources.m_solverInfo, solverResources.m_schemas[1].m_begin, solverResources.m_accumulators, solverResources.m_elemTemp);
		}
	}

	/* final iterations on the critical constraints */
	HK_TIMER_SPLIT_LIST("ForcedConstr");
	if (solverResources.m_schemas[1].m_begin != solverResources.m_schemas[1].m_current)
	{
		hkLs_toiResetVelocityAccumulatorsForEntities(solverResources, touchedEntities);
		hkBool forcedConstraintsAreSatisfied;
		forcedConstraintsAreSatisfied = hkLs_toiCheckFinalValidityOfCriticalConstraints(solverResources, constraintStatus, *world->m_collisionInput);
		{
			int forced = toiResources.m_numForcedToiFinalSolverIterations;
			while (!forcedConstraintsAreSatisfied && forced-- != 0)
			{
				hkSolveStepJacobians(*solverResources.m_solverInfo, solverResources.m_schemas[1].m_begin, solverResources.m_accumulators, solverResources.m_elemTemp);
				hkLs_toiResetVelocityAccumulatorsForEntities(solverResources, touchedEntities);
				forcedConstraintsAreSatisfied = hkLs_toiCheckFinalValidityOfCriticalConstraints(solverResources, constraintStatus, *world->m_collisionInput);
			}
			if (!forcedConstraintsAreSatisfied && toiResourceMgr.cannotSolve() == HK_TOI_RESOURCE_MGR_RESPONSE_BACKSTEP)
			{
				HK_TIMER_SPLIT_LIST("Backstep");
				hkLs_backstepAndFreezeEntireIsland(event.m_time, island, entityState, activeEntities);
				HK_TIMER_SPLIT_LIST("InvalidTIMs");
				for (int i = 0; i < activeEntities.m_size; i++)
				{
					hkWorldAgentUtil::invalidateTim(activeEntities.m_data[i], *world->m_collisionInput);
				}
				activeEntities.m_size = 0;
				return;
			}
		}
	}

	if (activeEntities.m_size == 0)
	{
		/* nothing was activated: the bodies of the collision response are the active set */
		activeEntities.insertAt(0, hkArray<hkEntity*>(&initialActivatedEntities[0], 1, 1));
		entityState[activeEntities.m_data[0]->m_storageIndex] = 8;
		if (initialActivatedEntities[1])
		{
			activeEntities.insertAt(1, hkArray<hkEntity*>(&initialActivatedEntities[1], 1, 1));
			entityState[activeEntities.m_data[1]->m_storageIndex] = 8;
		}
	}

	HK_TIMER_SPLIT_LIST("IntegMotions");
	for (int i = 0; i < activeEntities.m_size; i++)
	{
		hkMotionState* ms = static_cast<hkRigidMotion*>(activeEntities.m_data[i]->getMotion())->getMotionState();
		hkSweptTransformUtil::backStepMotionState(event.m_time, *ms);
	}
	hkConstraintSolverSetup::oneStepIntegrate(*solverResources.m_stepInfo, activeEntities.m_data, activeEntities.m_size, solverResources.m_accumulators);
	hkLs_restoreTransformOnBodiesWithUpdatedTransform(island, entityState);
	HK_TIMER_SPLIT_LIST("InvalidTIMs");
	for (int i = 0; i < activeEntities.m_size; i++)
	{
		hkWorldAgentUtil::invalidateTim(activeEntities.m_data[i], *world->m_collisionInput);
	}
}
