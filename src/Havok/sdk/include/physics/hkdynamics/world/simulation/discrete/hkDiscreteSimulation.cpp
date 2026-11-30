// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkDiscreteSimulation.obj).
// Discrete collide/reintegrate passes and the agent-entry callbacks handed to processAgentsOfEntities.

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/memory/hkLocalArray.h>
#include <hkbase/htl/hkPointerMap.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseDispatcher.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/filter/hkCollisionFilter.h>
#include <hkcollide/shape/hkShape.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkdynamics/action/hkAction.h>
#include <hkdynamics/constraint/setup/hkConstraintSolverSetup.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/maintenance/hkWorldMaintenanceMgr.h>
#include <hkdynamics/world/simulation/discrete/hkDiscreteSimulation.h>
#include <hkdynamics/world/util/hkWorldAgentUtil.h>
#include <hkdynamics/world/util/hkWorldCallbackUtil.h>
#include <hkdynamics/world/util/hkWorldOperationUtil.h>
#include <hkinternal/collide/agent3/machine/nn/hkAgentNnTrack.h>
#include <hkinternal/collide/agent3/machine/nn/hkAgentNnMachine.h>
#include <hkinternal/collide/agent3/machine/nn/hkLinkedCollidable.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkmath/basetypes/hkMotionState.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <hkmath/linear/hkSweptTransformUtil.h>
#include <hkdynamics/world/util/hkWorldOperationQueue.h>

void HK_CALL hkEmptyHook();

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D6D80 XB1.2.1 0x827ED298 PC1.2 0x0072EFF0 PC1.1 0x007C0280 PC1.0 0x007C0200 XB1.0 ?.
void hkDiscreteSimulation::processAgentCollideDiscrete(hkAgentNnEntry* entry, const hkProcessCollisionInput& constInput, hkProcessCollisionOutput& outputRef)
{
	hkProcessCollisionInput* input = const_cast<hkProcessCollisionInput*>(&constInput);
	hkProcessCollisionOutput* output = &outputRef;
	output->m_toi = 3.40282346638528859812e+38F;
	output->m_potentialContacts = HK_NULL;
	output->m_firstFreeContactPoint = output->m_contactPoints;
	input->m_collisionQualityInfo = &input->m_dispatcher->m_collisionQualityInfo[1];
	input->m_createPredictiveAgents = input->m_dispatcher->m_collisionQualityInfo[(signed char)entry->m_collisionQualityIndex].m_useContinuousPhysics;
	hkAgentNnMachine_ProcessAgent(entry, *input, *output);
	hkMemory& mem = hkMemory::getInstance();
	if (mem.getAvailableMemory() == 0)
	{
		mem.m_memoryState = hkMemory::MEMORY_STATE_OUT_OF_MEMORY;
	}
	if (hkMemory::getInstance().m_memoryState != hkMemory::MEMORY_STATE_OUT_OF_MEMORY && output->m_firstFreeContactPoint != output->m_contactPoints)
	{
		entry->m_contactMgr->processContact(*entry->m_collidable[0], *entry->m_collidable[1], *input, *output);
	}
}

// Name src: OR PDB. Runs the callback once per agent of the.
// FUNCTION PC1.2.1 0x008D72F0 XB1.2.1 0x827ED9C8 PC1.2 0x0072F560 PC1.1 0x007C07F0 PC1.0 0x007C0770 XB1.0 ?.
// Runs the callback once per agent of the
// given entities: an agent whose partner was already visited in this batch has been processed with that partner.
void hkDiscreteSimulation::processAgentsOfEntities(hkEntity** entities, int numEntities, const hkProcessCollisionInput& processInput, AgentEntryProcessFunction processingFunction)
{
	hkPointerMap<hkLinkedCollidable*, int> processedEntities;
	processedEntities.reserve(numEntities);
	hkProcessCollisionOutput processOutput;
	for (int i = 0; i < numEntities; i++)
	{
		hkLinkedCollidable* collidable = &entities[i]->m_collidable;
		processedEntities.insert(collidable, 0);
		for (int j = 0; j < collidable->m_collisionEntries.getSize(); j++)
		{
			hkLinkedCollidable::CollisionEntry& entry = collidable->m_collisionEntries[j];
			if (!processedEntities.m_map.isValid(processedEntities.findKey(entry.m_partner)))
			{
				(this->*processingFunction)(entry.m_agentEntry, processInput, processOutput);
				if (hkMemory::getInstance().m_memoryState == hkMemory::MEMORY_STATE_OUT_OF_MEMORY)
				{
					return;
				}
			}
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D7D50 XB1.2.1 0x827EE6E8 PC1.2 0x0072FFC0 PC1.1 0x007C1250 PC1.0 0x007C11D0 XB1.0 ?.
void hkDiscreteSimulation::reintegrateAndRecollideEntities(hkEntity** entityBatch, int numEntities, hkWorld* world)
{
	if (world->m_lockCount != 0)
	{
		hkWorldOperation::ReintegrateAndRecollideEntityBatch op;
		op.m_entities = entityBatch;
		op.m_numEntities = (hkUint16)numEntities;
		world->queueOperation(op);
		return;
	}
	world->m_lockCount = 1;
	hkStepInfo stepInfo(world->m_currentTime, world->m_timeOfNextPsi);
	world->m_collisionInput->m_stepInfo = stepInfo;
	for (int i = 0; i < numEntities; i++)
	{
		hkEntity* entity = entityBatch[i];
		hkSweptTransformUtil::backStepMotionState(world->m_currentTime, static_cast<hkRigidMotion*>(entity->m_motion)->m_motionState);
		entity->m_motion->step(stepInfo);
	}
	collideEntitiesBroadPhaseDiscrete(entityBatch, numEntities, world);
	for (int j = 0; j < numEntities; j++)
	{
		hkWorldAgentUtil::invalidateTim(entityBatch[j], *world->m_collisionInput);
	}
	processAgentsOfEntities(entityBatch, numEntities, *world->m_collisionInput, &hkDiscreteSimulation::processAgentCollideDiscrete);
	world->m_lockCount--;
	world->attemptToExecutePendingOperations();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D7EB0 XB1.2.1 0x827EE888 PC1.2 0x00730120 PC1.1 0x007C13B0 PC1.0 0x007C1330 XB1.0 ?.
void hkDiscreteSimulation::collideEntitiesDiscrete(hkEntity** entities, int numEntities, hkWorld* world, const hkStepInfo& stepInfo)
{
	hkStepInfo savedStepInfo = stepInfo;
	hkProcessCollisionInput* input = world->m_collisionInput;
	input->m_stepInfo = stepInfo;
	world->m_lockCount++;
	collideEntitiesBroadPhaseDiscrete(entities, numEntities, world);
	processAgentsOfEntities(entities, numEntities, *input, &hkDiscreteSimulation::processAgentCollideDiscrete);
	world->m_lockCount--;
	world->attemptToExecutePendingOperations();
	input->m_stepInfo = savedStepInfo;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D73E0 XB1.2.1 0x827EDAF0 PC1.2 0x0072F650 PC1.1 0x007C08E0 PC1.0 0x007C0860 XB1.0 ?.
void hkDiscreteSimulation::resetCollisionInformationForEntities(hkEntity** entities, int numEntities, hkWorld* world)
{
	processAgentsOfEntities(entities, numEntities, *world->m_collisionInput, &hkDiscreteSimulation::processAgentResetCollisionInformation);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D8200 XB1.2.1 0x827EECE8 PC1.2 0x00730470 PC1.1 0x007C1700 PC1.0 0x007C1680 XB1.0 ?.
hkStepResult hkDiscreteSimulation::recoverFromStepFailure(hkWorld* world, hkStepResult stepResult)
{
	if (stepResult == HK_STEP_RESULT_MEMORY_FAILURE_BEFORE_INTEGRATION)
	{
		return stepDeltaTime(world, 0.0f, m_currentTime);
	}
	hkStepInfo stepInfo(world->m_timeOfLastPsi, world->m_timeOfNextPsi);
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
	HK_TIMER_BEGIN("PostSimulateCb", HK_NULL);
	hkWorldCallbackUtil::firePostSimulationCallback(world, stepInfo);
	HK_TIMER_END();
	return HK_STEP_RESULT_SUCCESS;
}

// Name src: TDU PDB. Recomputes the aabbs of the entities, updates the broadphase and turns the.
// FUNCTION PC1.2.1 0x008D7400 XB1.2.1 0x827EDB00 PC1.2 0x0072F670 PC1.1 0x007C0900 PC1.0 0x007C0880 XB1.0 ?.
// Recomputes the aabbs of the entities, updates the broadphase and turns the
// resulting new / deleted pairs into agent creations / removals (timers: InitMem, CalcAabbs, 3AxisSweep, RemoveDup, RemoveAgt, AddAgt).
void HK_CALL hkDiscreteSimulation::collideEntitiesBroadPhaseDiscrete(hkEntity** entities, int numEntities, hkWorld* world)
{
	HK_TIMER_BEGIN_LIST("BroadPhase", "InitMem");
	hkLocalArray<hkBroadPhaseHandlePair> newPairs(world->m_broadPhaseUpdateSize);
	hkLocalArray<hkBroadPhaseHandlePair> delPairs(world->m_broadPhaseUpdateSize);
	hkAabb* aabbs = static_cast<hkAabb*>(hkThreadMemory::getInstance().allocateStack(numEntities * sizeof(hkAabb)));
	hkBroadPhaseHandle** handles = static_cast<hkBroadPhaseHandle**>(hkThreadMemory::getInstance().allocateStack(numEntities * sizeof(hkBroadPhaseHandle*)));
	hkReal tolerance = world->m_collisionInput->m_tolerance * 0.5f;
	HK_TIMER_SPLIT_LIST("CalcAabbs");
	hkEntity** ep = entities;
	hkBroadPhaseHandle** hp = handles;
	hkAabb* ap = aabbs;
	for (int i = numEntities - 1; i >= 0; i--, ap++, ep++, hp++)
	{
		hkCollidable* collidable = &(*ep)->m_collidable;
		*hp = reinterpret_cast<hkBroadPhaseHandle*>(collidable->getBroadPhaseHandle());
		collidable->getShape()->getAabb(*reinterpret_cast<const hkTransform*>(collidable->getMotionState()), tolerance, *ap);
	}
	HK_TIMER_SPLIT_LIST("3AxisSweep");
	world->m_broadPhase->updateAabbs(handles, aabbs, numEntities, newPairs, delPairs);
	hkThreadMemory::getInstance().deallocateStack(handles);
	hkThreadMemory::getInstance().deallocateStack(aabbs);
	if (newPairs.m_size + delPairs.m_size > 0)
	{
		HK_TIMER_SPLIT_LIST("RemoveDup");
		hkTypedBroadPhaseDispatcher::removeDuplicates(reinterpret_cast<hkArray<hkTypedBroadPhaseHandlePair>&>(newPairs), reinterpret_cast<hkArray<hkTypedBroadPhaseHandlePair>&>(delPairs));
		HK_TIMER_SPLIT_LIST("RemoveAgt");
		world->m_broadPhaseDispatcher->removePairs(reinterpret_cast<hkTypedBroadPhaseHandlePair*>(delPairs.m_data), delPairs.m_size);
		if (newPairs.getSize() * 640 > hkMemory::getInstance().getAvailableMemory())
		{
			hkMemory::getInstance().m_memoryState = hkMemory::MEMORY_STATE_OUT_OF_MEMORY;
			HK_TIMER_END_LIST();
			return;
		}
		else
		{
			HK_TIMER_SPLIT_LIST("AddAgt");
			world->m_broadPhaseDispatcher->addPairs(reinterpret_cast<hkTypedBroadPhaseHandlePair*>(newPairs.m_data), newPairs.m_size, world->m_collisionFilter ? static_cast<hkCollidableCollidableFilter*>(world->m_collisionFilter) : HK_NULL);
		}
	}
	HK_TIMER_END_LIST();
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkDiscreteSimulation::applyActions(hkWorld* world)
{
	for (int i = 0; i < world->m_activeSimulationIslands.m_size; i++)
	{
		hkSimulationIsland* island = world->m_activeSimulationIslands.m_data[i];
		const hkArray<hkAction*>& actions = island->getActions();
		for (int j = 0; j < actions.getSize(); j++)
		{
			actions[j]->applyAction(world->m_dynamicsStepInfo.m_stepInfo);
		}
	}
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkDiscreteSimulation::integrateIsland(hkSimulationIsland* island, const hkWorldDynamicsStepInfo& stepInfo, hkConstraintQueryIn& constraintQueryIn)
{
	if (island->m_sumSizeOfJacobians == 0)
	{
		HK_TIMER_BEGIN("SingleObj", HK_NULL);
		for (int e = island->m_entities.m_size - 1; e >= 0; e--)
		{
			island->m_entities.m_data[e]->m_motion->applyForcesAndStep(stepInfo.m_stepInfo, stepInfo.m_solverInfo.m_globalAccelerationPerStep);
		}
		HK_TIMER_END();
	}
	else
	{
		hkConstraintSolverSetup::solve(stepInfo.m_stepInfo, stepInfo.m_solverInfo, constraintQueryIn, *island, island->m_entities.m_data, island->m_entities.m_size);
	}
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkDiscreteSimulation::collideIslandNarrowPhaseDiscrete(hkSimulationIsland* island, const hkProcessCollisionInput& input)
{
	HK_TIMER_BEGIN("NarrowPhase", HK_NULL);
	input.m_collisionQualityInfo = &input.m_dispatcher->m_collisionQualityInfo[1];
	input.m_createPredictiveAgents = false;
	hkAgentNnMachine_ProcessTrack(island->m_agentTrack, input);
	HK_TIMER_END();
}

// Name src: TDU PDB. Publishes the step info and the solver / gravity step values on the world,.
// FUNCTION PC1.2.1 0x008D6E40 XB1.2.1 0x827ED3A0 PC1.2 0x0072F0B0 PC1.1 0x007C0340 PC1.0 0x007C02C0 XB1.0 ?.
// Publishes the step info and the solver / gravity step values on the world,
// applies the actions, integrates every active island (constraint solve, or a plain motion step for islands without constraints) and
// fires the post-integrate callbacks (timers: Init, Actions, Integrate, SingleObj, PostIntegrateCb).
void hkDiscreteSimulation::integrate(hkWorld* world, const hkStepInfo& stepInfo)
{
	HK_TIMER_BEGIN_LIST("Integrate", "Init");
	world->m_dynamicsStepInfo.m_stepInfo = stepInfo;
	{
		hkSolverInfo& si = world->m_dynamicsStepInfo.m_solverInfo;
		si.m_deltaTime = si.m_invNumSteps * stepInfo.m_deltaTime;
		si.m_invDeltaTime = (hkReal)si.m_numSteps * stepInfo.m_invDeltaTime;
		si.m_globalAccelerationPerSubStep.setMul4(hkSimdReal(si.m_deltaTime), world->m_gravity);
		si.m_globalAccelerationPerStep.setMul4(hkSimdReal(stepInfo.m_deltaTime), world->m_gravity);
	}
	hkEmptyHook();
	hkWorldOperationUtil::cleanupDirtyIslands(world);
	world->m_lockCount++;
	world->m_lockCountForPhantoms--;
	HK_TIMER_SPLIT_LIST("Actions");
	applyActions(world);
	world->m_lockCountForPhantoms++;
	world->m_lockCount--;
	world->attemptToExecutePendingOperations();
	world->m_lockCount++;
	hkConstraintQueryIn queryIn;
	const hkSolverInfo& solverInfo = world->m_dynamicsStepInfo.m_solverInfo;
	queryIn.m_substepDeltaTime = solverInfo.m_deltaTime;
	queryIn.m_substepInvDeltaTime = solverInfo.m_invDeltaTime;
	queryIn.m_frameDeltaTime = stepInfo.m_deltaTime;
	queryIn.m_frameInvDeltaTime = stepInfo.m_invDeltaTime;
	queryIn.m_invNumSteps = solverInfo.m_invNumSteps;
	HK_TIMER_SPLIT_LIST("Integrate");
	for (int i = world->m_activeSimulationIslands.m_size - 1; i >= 0; i--)
	{
		hkSimulationIsland* island = world->m_activeSimulationIslands.m_data[i];
		integrateIsland(island, world->m_dynamicsStepInfo, queryIn);
		if (world->m_islandPostIntegrateListeners.m_size != 0)
		{
			HK_TIMER_SPLIT_LIST("PostIntegrateCb");
			for (int k = world->m_activeSimulationIslands.m_size - 1; k >= 0; k--)
			{
				hkWorldCallbackUtil::fireIslandPostIntegrateCallback(world, world->m_activeSimulationIslands.m_data[k], stepInfo);
			}
		}
	}
	world->m_lockCount--;
	world->attemptToExecutePendingOperations();
	if (world->m_worldPostIntegrateListeners.m_size != 0)
	{
		HK_TIMER_BEGIN("PostIntegrateCb", HK_NULL);
		hkWorldCallbackUtil::firePostIntegrateCallback(world, stepInfo);
		HK_TIMER_END();
	}
	HK_TIMER_END_LIST();
}

// Name src: TDU PDB. Discrete counterpart of hkContinuousSimulation::collide: broadphase over every.
// FUNCTION PC1.2.1 0x008D7920 XB1.2.1 0x827EE198 PC1.2 0x0072FB90 PC1.1 0x007C0E20 PC1.0 0x007C0DA0 XB1.0 ?.
// Discrete counterpart of hkContinuousSimulation::collide: broadphase over every
// active island, then the agent-track narrow phase (the name of the first action of the island is reported to the monitor stream).
void hkDiscreteSimulation::collide(hkWorld* world, const hkStepInfo& stepInfo)
{
	HK_TIMER_BEGIN_LIST("Simulate", "Collide");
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
		collideEntitiesBroadPhaseDiscrete(island->m_entities.m_data, island->m_entities.m_size, world);
		if (hkMemory::getInstance().m_memoryState == hkMemory::MEMORY_STATE_OUT_OF_MEMORY)
		{
			world->m_lockCount--;
			world->attemptToExecutePendingOperations();
			HK_TIMER_END_LIST();
			return;
		}
	}
	world->m_lockCount--;
	world->attemptToExecutePendingOperations();
	world->m_lockCount++;
	for (int j = 0; j < world->m_activeSimulationIslands.m_size; j++)
	{
		hkSimulationIsland* island = world->m_activeSimulationIslands.m_data[j];
		hkProcessCollisionInput* input = world->m_collisionInput;
		if (island->m_actions.m_size != 0)
		{
			const char* name = island->m_actions.m_data[0]->m_name;
			if (name)
			{
				if (hkMonitorStream::memoryAvailable())
				{
					hkMonitorStream::AddValueCommand* command = reinterpret_cast<hkMonitorStream::AddValueCommand*>(hkMonitorStream::end());
					command->m_commandAndMonitor = name;
					command->m_value = 1.0f;
					hkMonitorStream::end() = reinterpret_cast<char*>(command + 1);
				}
			}
		}
		collideIslandNarrowPhaseDiscrete(island, *input);
		if (hkMemory::getInstance().m_memoryState == hkMemory::MEMORY_STATE_OUT_OF_MEMORY)
		{
			world->m_lockCount--;
			world->attemptToExecutePendingOperations();
			HK_TIMER_END_LIST();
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
		HK_TIMER_SPLIT_LIST("PostCollideCB");
		hkWorldCallbackUtil::firePostCollideCallback(world, stepInfo);
	}
	HK_TIMER_END_LIST();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D7F80 XB1.2.1 0x827EE990 PC1.2 0x007301F0 PC1.1 0x007C1480 PC1.0 0x007C1400 XB1.0 ?.
hkStepResult hkDiscreteSimulation::stepDeltaTime(hkWorld* world, hkReal frameDeltaTime, hkReal physicsDeltaTime)
{
	HK_TIMER_BEGIN("Simulate", HK_NULL);
	m_currentTime = physicsDeltaTime;
	int memNeeded = world->getMemUsageForIntegration();
	hkThreadMemory& threadMemory = hkThreadMemory::getInstance();
	if (memNeeded > threadMemory.m_stack.m_end - threadMemory.m_stack.m_current - 0x10)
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
	world->m_timeOfNextFrame = world->m_timeOfNextPsi;
	hkStepInfo stepInfo(world->m_timeOfLastPsi, world->m_timeOfNextPsi);
	world->m_maintenanceMgr->performMaintenance(world, stepInfo);
	integrate(world, stepInfo);
	world->m_currentTime = world->m_timeOfNextFrame;
	collide(world, stepInfo);
	if (hkMemory::getInstance().m_memoryState == hkMemory::MEMORY_STATE_OUT_OF_MEMORY)
	{
		HK_TIMER_END();
		return HK_STEP_RESULT_MEMORY_FAILURE_AFTER_COLLIDE;
	}
	HK_TIMER_BEGIN("PostSimulateCb", HK_NULL);
	hkWorldCallbackUtil::firePostSimulationCallback(world, stepInfo);
	HK_TIMER_END();
	HK_TIMER_END();
	return HK_STEP_RESULT_SUCCESS;
}
