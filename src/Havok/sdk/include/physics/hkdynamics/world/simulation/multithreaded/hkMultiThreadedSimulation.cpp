// File src: inferred.

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/htl/hkArray.h>
#include <hkbase/memory/hkMemory.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseHandle.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkdynamics/action/hkAction.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/constraint/setup/hkConstraintSolverSetup.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkMultiThreadLock.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkdynamics/world/maintenance/hkWorldMaintenanceMgr.h>
#include <hkdynamics/world/simulation/multithreaded/hkMultiThreadedSimulation.h>
#include <hkdynamics/world/util/hkWorldAgentUtil.h>
#include <hkdynamics/world/util/hkWorldCallbackUtil.h>
#include <hkdynamics/world/util/hkWorldOperationUtil.h>
#include <hkinternal/collide/agent3/machine/nn/hkAgentNnMachine.h>
#include <hkinternal/collide/agent3/machine/nn/hkAgentNnTrack.h>
#include <hkinternal/collide/agent3/machine/nn/hkLinkedCollidable.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <xmmintrin.h>



/* release build: the access checks compile away, only the lock lookup stays */
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkMultiThreadLock::markForWrite()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkMultiThreadLock::unmarkForWrite()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkWorldObject::markForWrite()
{
	getMultiThreadLock().markForWrite();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkWorldObject::unmarkForWrite()
{
	getMultiThreadLock().unmarkForWrite();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DF4E0 XB1.2.1 ? PC1.2 0x00737750 PC1.1 0x007C7910 PC1.0 0x007C7870 XB1.0 ?.
void hkMultiThreadedSimulation::resetStepDeltaTime()
{
	m_stepDeltaTimeState = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DF4F0 XB1.2.1 ? PC1.2 0x00737760 PC1.1 0x007C7920 PC1.0 0x007C7880 XB1.0 ?.
void hkMultiThreadedSimulation::leaveBroadphaseCriticalSection()
{
	m_broadphaseCriticalSection.leave();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DF530 XB1.2.1 0x827F7748 PC1.2 0x007377A0 PC1.1 0x007C7930 PC1.0 0x007C7890 XB1.0 ?.
void hkMultiThreadedSimulation::enterBroadphaseCriticalSection()
{
	m_broadphaseCriticalSection.enter();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DF540 XB1.2.1 0x827F7750 PC1.2 0x007377B0 PC1.1 0x007C7940 PC1.0 0x007C78A0 XB1.0 ?.
hkMultiThreadLock& hkWorldObject::getMultiThreadLock()
{
	for (int i = 0; i < m_properties.getSize(); i++)
	{
		if (m_properties[i].m_key == 0x1140 /* per-object multithreading debug lock key */)
		{
			return *reinterpret_cast<hkMultiThreadLock*>(&m_properties[i].m_value);
		}
	}
	hkProperty& property = m_properties.expandOne();
	property.m_key = 0x1140;
	return *new (&property.m_value) hkMultiThreadLock();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DFA10 XB1.2.1 0x827F7D80 PC1.2 0x00737C80 PC1.1 0x007C7E10 PC1.0 0x007C7D70 XB1.0 ?.
/* pairs between two islands are collected while the islands step on their own threads */
void hkMultiThreadedSimulation::MtEntityEntityBroadPhaseListener::addCollisionPair(hkTypedBroadPhaseHandlePair& pair)
{
	hkLinkedCollidable* collidableA = static_cast<hkLinkedCollidable*>(pair.getElementA()->getOwner());
	hkLinkedCollidable* collidableB = static_cast<hkLinkedCollidable*>(pair.getElementB()->getOwner());
	hkEntity* entityA = static_cast<hkEntity*>(collidableA->getOwner());
	hkEntity* entityB = static_cast<hkEntity*>(collidableB->getOwner());
	if (m_simulation->m_crossIslandPairsCollectingActive && !entityA->isFixed() && !entityB->isFixed() && entityA->getSimulationIsland() != entityB->getSimulationIsland())
	{
		m_simulation->m_addedCrossIslandPairs.pushBack(pair);
		return;
	}
	hkProcessCollisionInput* input = m_simulation->m_world->m_collisionInput;
	hkCollisionDispatcher* dispatcher = input->m_dispatcher;
	signed char quality = dispatcher->m_collisionQualityTable[collidableA->getBroadPhaseHandle()->m_objectQualityType][collidableB->getBroadPhaseHandle()->m_objectQualityType];
	if (quality)
	{
		input->m_createPredictiveAgents = dispatcher->m_collisionQualityInfo[quality].m_useContinuousPhysics;
		hkWorldAgentUtil::addAgent(collidableA, collidableB, *input);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DFAD0 XB1.2.1 0x827F7EE0 PC1.2 0x00737D40 PC1.1 0x007C7ED0 PC1.0 0x007C7E30 XB1.0 ?.
void hkMultiThreadedSimulation::MtEntityEntityBroadPhaseListener::removeCollisionPair(hkTypedBroadPhaseHandlePair& pair)
{
	hkLinkedCollidable* collidableA = static_cast<hkLinkedCollidable*>(static_cast<hkTypedBroadPhaseHandle*>(pair.m_a)->getOwner());
	hkLinkedCollidable* collidableB = static_cast<hkLinkedCollidable*>(static_cast<hkTypedBroadPhaseHandle*>(pair.m_b)->getOwner());
	hkEntity* entityA = static_cast<hkEntity*>(collidableA->getOwner());
	hkEntity* entityB = static_cast<hkEntity*>(collidableB->getOwner());
	hkMultiThreadedSimulation* simulation = m_simulation;
	if (simulation->m_crossIslandPairsCollectingActive && !entityA->isFixed() && !entityB->isFixed() && entityA->getSimulationIsland() != entityB->getSimulationIsland())
	{
		simulation->m_removedCrossIslandPairs.pushBack(pair);
		return;
	}
	hkAgentNnEntry* entry = hkAgentNnMachine_FindAgent(collidableA, collidableB);
	if (entry)
	{
		hkWorldAgentUtil::removeAgent(entry);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DFFB0 XB1.2.1 0x827F8528 PC1.2 0x00738220 PC1.1 0x007C83B0 PC1.0 0x007C8310 XB1.0 ?.
// The first thread to arrive runs the master step; any other thread joins the job queue as a worker.
hkStepResult hkMultiThreadedSimulation::stepDeltaTime(hkWorld* world, hkReal physicsDeltaTime, hkReal frameDeltaTime)
{
	HK_TIMER_BEGIN("Simulate", HK_NULL);
	m_jobQueue.m_criticalSection.enter();
	if (++m_stepDeltaTimeState == 1)
	{
		masterThreadFunc(world, physicsDeltaTime, frameDeltaTime);
	}
	else
	{
		m_jobQueue.m_criticalSection.leave();
		char threadStructureStorage[sizeof(hkMtThreadStructure)];
		hkMtThreadStructure& threadStructure = *reinterpret_cast<hkMtThreadStructure*>(threadStructureStorage);
		threadStructure.m_world = world;
		threadStructure.m_simulation = this;
		threadStructure.m_threadIndex = 1;
		threadStructure.m_collisionInput = *world->m_collisionInput;
		threadStructure.m_constraintQueryIn.m_substepDeltaTime = world->m_dynamicsStepInfo.m_solverInfo.m_deltaTime;
		threadStructure.m_constraintQueryIn.m_substepInvDeltaTime = world->m_dynamicsStepInfo.m_solverInfo.m_invDeltaTime;
		threadStructure.m_constraintQueryIn.m_invNumSteps = world->m_dynamicsStepInfo.m_solverInfo.m_invNumSteps;
		threadStructure.m_constraintQueryIn.m_frameDeltaTime = world->m_dynamicsStepInfo.m_stepInfo.m_deltaTime;
		threadStructure.m_constraintQueryIn.m_frameInvDeltaTime = world->m_dynamicsStepInfo.m_stepInfo.m_invDeltaTime;
		processNextJob(threadStructure);
	}
	HK_TIMER_END();
	return HK_STEP_RESULT_SUCCESS;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008DF500 XB1.2.1 ? PC1.2 F0x00737770 PC1.1 F0x0074C660 PC1.0 F0x007C8D60 XB1.0 ?.
// FUNCTION PC1.2.1 0x008E00F0 XB1.2.1 0x827F86D0 PC1.2 0x00738360 PC1.1 0x007C84F0 PC1.0 0x007C8450 XB1.0 ?.
void hkMultiThreadedSimulation::MtPhantomBroadPhaseListener::addCollisionPair(hkTypedBroadPhaseHandlePair& pair)
{
	if (pair.getElementA()->getType() == hkWorldObject::BROAD_PHASE_PHANTOM)
	{
		hkCollidable* collidableA = static_cast<hkCollidable*>(pair.getElementA()->getOwner());
		hkCollidable* collidableB = static_cast<hkCollidable*>(pair.getElementB()->getOwner());
		hkPhantom* phantom = static_cast<hkPhantom*>(collidableA->getOwner());
		phantom->markForWrite();
		phantom->addOverlappingCollidable(collidableB);
		phantom->unmarkForWrite();
	}
	if (pair.getElementB()->getType() == hkWorldObject::BROAD_PHASE_PHANTOM)
	{
		hkCollidable* collidableA = static_cast<hkCollidable*>(pair.getElementA()->getOwner());
		hkCollidable* collidableB = static_cast<hkCollidable*>(pair.getElementB()->getOwner());
		hkPhantom* phantom = static_cast<hkPhantom*>(collidableB->getOwner());
		phantom->markForWrite();
		phantom->addOverlappingCollidable(collidableA);
		phantom->unmarkForWrite();
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E0170 XB1.2.1 0x827F87A0 PC1.2 0x007383E0 PC1.1 0x007C8570 PC1.0 0x007C84D0 XB1.0 ?.
void hkMultiThreadedSimulation::MtPhantomBroadPhaseListener::removeCollisionPair(hkTypedBroadPhaseHandlePair& pair)
{
	if (pair.getElementA()->getType() == hkWorldObject::BROAD_PHASE_PHANTOM)
	{
		hkCollidable* collidableA = static_cast<hkCollidable*>(pair.getElementA()->getOwner());
		hkCollidable* collidableB = static_cast<hkCollidable*>(pair.getElementB()->getOwner());
		hkPhantom* phantom = static_cast<hkPhantom*>(collidableA->getOwner());
		phantom->markForWrite();
		phantom->removeOverlappingCollidable(collidableB);
		phantom->unmarkForWrite();
	}
	if (pair.getElementB()->getType() == hkWorldObject::BROAD_PHASE_PHANTOM)
	{
		hkCollidable* collidableA = static_cast<hkCollidable*>(pair.getElementA()->getOwner());
		hkCollidable* collidableB = static_cast<hkCollidable*>(pair.getElementB()->getOwner());
		hkPhantom* phantom = static_cast<hkPhantom*>(collidableB->getOwner());
		phantom->markForWrite();
		phantom->removeOverlappingCollidable(collidableA);
		phantom->unmarkForWrite();
	}
}

// FUNCTION PC1.2.1 0x008E01F0 XB1.2.1 0x827F8870 PC1.2 0x00738460 PC1.1 0x007C85F0 PC1.0 0x007C8550 XB1.0 ?.

// FUNCTION PC1.2.1 0x008E0240 XB1.2.1 0x827F88D8 PC1.2 0x007384B0 PC1.1 0x007C8640 PC1.0 0x007C85A0 XB1.0 ?.
hkMultiThreadedSimulation::~hkMultiThreadedSimulation()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E0300 XB1.2.1 0x827F8980 PC1.2 0x00738570 PC1.1 0x007C8700 PC1.0 0x007C8660 XB1.0 ?.
hkMultiThreadedSimulation::hkMultiThreadedSimulation(hkWorld* world)
	: hkContinuousSimulation(0),
	  m_addCrossIslandPairCriticalSection(4000),
	  m_removeCrossIslandPairCriticalSection(4000),
	  m_toiQueueCriticalSection(4000),
	  m_broadphaseCriticalSection(100000),
	  m_phantomCriticalSection(4000)
{
	m_world = world;
	m_stepDeltaTimeState = 0;
	m_crossIslandPairsCollectingActive = false;
	m_entityEntityBroadPhaseListener.m_simulation = this;
	m_phantomBroadPhaseListener.m_criticalSection = &m_phantomCriticalSection;
	hkTypedBroadPhaseDispatcher* dispatcher = world->m_broadPhaseDispatcher;
	dispatcher->setBroadPhaseListener(&m_entityEntityBroadPhaseListener, hkWorldObject::BROAD_PHASE_ENTITY, hkWorldObject::BROAD_PHASE_ENTITY);
	world->m_broadPhaseDispatcher->setBroadPhaseListener(&m_phantomBroadPhaseListener, hkWorldObject::BROAD_PHASE_PHANTOM, hkWorldObject::BROAD_PHASE_ENTITY);
	world->m_broadPhaseDispatcher->setBroadPhaseListener(&m_phantomBroadPhaseListener, hkWorldObject::BROAD_PHASE_ENTITY, hkWorldObject::BROAD_PHASE_PHANTOM);
	world->m_broadPhaseDispatcher->setBroadPhaseListener(&m_phantomBroadPhaseListener, hkWorldObject::BROAD_PHASE_PHANTOM, hkWorldObject::BROAD_PHASE_PHANTOM);
}

// FUNCTION PC1.2.1 0x008E03F0 XB1.2.1 0x827F8A88 PC1.2 0x00738660 PC1.1 0x007C87F0 PC1.0 0x007C8750 XB1.0 ?.

// FUNCTION PC1.2.1 0x008DF500 XB1.2.1 0x827F76E0 PC1.2 0x00737770 PC1.1 F0x0074C660 PC1.0 F0x007C8D60 XB1.0 ?.

void HK_CALL hkEmptyHook();  // 0x0060D0A0

namespace
{
	/* a 12-byte queue entry as the simulation uses it: 0 integrate (island, count), 4 collide, 5 finish, 6 narrow phase (first sector, count) */
	// Type location src: inferred.
	struct MtJob
	{
		hkUint8 m_type;  // Name src: inferred
		hkUint8 m_pad;  // Name src: inferred
		hkUint16 m_islandIndex;  // Name src: inferred
		int m_a;  // Name src: inferred
		int m_b;  // Name src: inferred
	};
}

// Name src: TDU PDB. Same as the continuous simulation's processAgentCollideContinuous, but the toi event is queued.
// FUNCTION PC1.2.1 0x008DF5C0 XB1.2.1 0x827F7820 PC1.2 0x00737830 PC1.1 0x007C79C0 PC1.0 0x007C7920 XB1.0 ?.
// Same as the continuous simulation's processAgentCollideContinuous, but the toi event is queued
// under the simulation's toi critical section (several threads run narrow phase jobs).
void HK_CALL processAgentHelperFunc(hkAgentNnEntry* entry, const hkProcessCollisionInput& input, hkProcessCollisionOutput& output, hkMultiThreadedSimulation* simulation)
{
	hkLinkedCollidable* collidableA = entry->m_collidable[0];
	hkLinkedCollidable* collidableB = entry->m_collidable[1];
	_mm_prefetch(reinterpret_cast<const char*>(entry) + 0x80, _MM_HINT_NTA);
	_mm_prefetch(reinterpret_cast<const char*>(entry->m_contactMgr), _MM_HINT_NTA);
	const_cast<hkProcessCollisionInput&>(input).m_collisionQualityInfo = &input.m_dispatcher->m_collisionQualityInfo[(signed char)entry->m_collisionQualityIndex];
	const_cast<hkProcessCollisionInput&>(input).m_createPredictiveAgents = input.m_collisionQualityInfo->m_useContinuousPhysics;
	output.m_firstFreeContactPoint = output.m_contactPoints;
	output.m_toi = 3.40282346638528859812e+38F;
	output.m_potentialContacts = HK_NULL;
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
			entry->m_contactMgr->processContact(*collidableA, *collidableB, input, output);
		}
		if (output.m_toi < 3.40282346638528859812e+38F)
		{
			simulation->m_toiQueueCriticalSection.enter();
			simulation->addToiEvent(output, *entry);
			simulation->m_toiQueueCriticalSection.leave();
		}
	}
}

// Name src: TDU PDB. Worker loop: take a job from the queue and run it - integrate one island.
// FUNCTION PC1.2.1 0x008DF6B0 XB1.2.1 0x827F7960 PC1.2 0x00737920 PC1.1 0x007C7AB0 PC1.0 0x007C7A10 XB1.0 ?.
// Worker loop: take a job from the queue and run it - integrate one island
// (actions, then constraint solve or plain motion steps), broad phase of one island (then split its agent track into narrow phase jobs), narrow
// phase over a range of agent track sectors - until the queue reports that no job is left.
void hkMultiThreadedSimulation::processNextJob(hkMtThreadStructure& threadStructure)
{
	hkMtSimulationJobQueue& queue = m_jobQueue;
	hkJobQueueEntry jobEntry;
	MtJob& job = *reinterpret_cast<MtJob*>(&jobEntry);
	HK_ALIGN16( char outputStorage[sizeof(hkProcessCollisionOutput)] );
	hkProcessCollisionOutput& output = *reinterpret_cast<hkProcessCollisionOutput*>(outputStorage);
	if (queue.getNextJob(threadStructure.m_threadIndex, jobEntry) == 0)
	{
		for (;;)
		{
			switch (job.m_type)
			{
			case 0:
			{
				hkWorld* world = threadStructure.m_world;
				hkSimulationIsland* island = world->m_activeSimulationIslands.m_data[job.m_islandIndex];
				hkWorldDynamicsStepInfo* dynamicsInfo = &world->m_dynamicsStepInfo;
				for (int i = 0; i < island->m_actions.m_size; i++)
				{
					hkAction* action = island->m_actions.m_data[i];
					if (action)
					{
						action->applyAction(dynamicsInfo->m_stepInfo);
					}
				}
				if (island->m_sumSizeOfJacobians == 0)
				{
					HK_TIMER_BEGIN("SingleObj", HK_NULL);
					for (int e = island->m_entities.m_size - 1; e >= 0; e--)
					{
						island->m_entities.m_data[e]->m_motion->applyForcesAndStep(dynamicsInfo->m_stepInfo, dynamicsInfo->m_solverInfo.m_globalAccelerationPerStep);
					}
					HK_TIMER_END();
				}
				else
				{
					hkConstraintSolverSetup::solve(dynamicsInfo->m_stepInfo, dynamicsInfo->m_solverInfo, threadStructure.m_constraintQueryIn, *island, island->m_entities.m_data, island->m_entities.m_size);
				}
				job.m_type = 4;
				queue.addJobAndGetNextJob(0, threadStructure.m_threadIndex, jobEntry);
				break;
			}
			case 4:
			{
				hkWorld* world = threadStructure.m_world;
				hkSimulationIsland* island = world->m_activeSimulationIslands.m_data[job.m_islandIndex];
				threadStructure.m_simulation->collideEntitiesBroadPhaseContinuous(island->m_entities.m_data, island->m_entities.m_size, world, &threadStructure.m_simulation->m_broadphaseCriticalSection);
				int numSectors = island->m_agentTrack.m_sectors.m_size;
				if (numSectors > 0)
				{
					job.m_type = 6;
					job.m_a = 0;
					job.m_b = numSectors;
					queue.addJobAndGetNextJob(1, threadStructure.m_threadIndex, jobEntry);
				}
				else
				{
					job.m_type = 5;
					queue.addJobAndGetNextJob(1, threadStructure.m_threadIndex, jobEntry);
				}
				break;
			}
			case 6:
			{
				hkWorld* world = threadStructure.m_world;
				hkSimulationIsland* island = world->m_activeSimulationIslands.m_data[job.m_islandIndex];
				HK_TIMER_BEGIN("NarrowPhase", HK_NULL);
				output.m_toi = 3.40282346638528859812e+38F;
				for (job.m_b--; job.m_b >= 0; job.m_b--)
				{
					const int sector = job.m_a;
					hkAgentNnTrack& track = island->m_agentTrack;
					char* p = reinterpret_cast<char*>(track.m_sectors.m_data[sector]);
					char* end;
					if (sector < track.m_sectors.m_size - 1)
					{
						end = p + track.m_sectorSize;
					}
					else
					{
						end = p + track.m_bytesUsedInLastSector;
					}
					for (; p < end; p += reinterpret_cast<hkAgentNnEntry*>(p)->m_size)
					{
						processAgentHelperFunc(reinterpret_cast<hkAgentNnEntry*>(p), threadStructure.m_collisionInput, output, threadStructure.m_simulation);
					}
					job.m_a++;
				}
				HK_TIMER_END();
			}
			case 5:
				queue.finishJob();
				if (queue.getNextJob(threadStructure.m_threadIndex, jobEntry) != 0)
				{
					queue.releaseWaitingThreads();
					return;
				}
				break;
			default:
				break;
			}
		}
	}
	queue.releaseWaitingThreads();
}

// Name src: TDU PDB. One psi step on the master thread: advance the times, queue an integrate.
// FUNCTION PC1.2.1 0x008DFB70 XB1.2.1 0x827F8010 PC1.2 0x00737DE0 PC1.1 0x007C7F70 PC1.0 0x007C7ED0 XB1.0 ?.
// One psi step on the master thread: advance the times, queue an integrate
// job for the islands, run the worker loop itself, then resolve the agents of pairs that spanned two islands (added / removed while islands were
// stepping on different threads) and handle the toi events up to the end of the step.
void hkMultiThreadedSimulation::masterThreadFunc(hkWorld* world, hkReal frameDeltaTime, hkReal physicsDeltaTime)
{
	m_currentTime = physicsDeltaTime;
	m_crossIslandPairsCollectingActive = true;
	world->m_timeOfNextFrame = physicsDeltaTime + world->m_timeOfNextFrame;
	world->m_lockCount++;
	m_toiResourceMgr->markBeginningOfNewPsi();
	world->m_timeOfLastPsi = world->m_timeOfNextPsi;
	world->m_timeOfNextPsi = physicsDeltaTime + world->m_timeOfNextPsi;
	{
	hkStepInfo stepInfo(world->m_timeOfLastPsi, world->m_timeOfNextPsi);
	world->m_currentTime = world->m_timeOfLastPsi;
	hkStepInfo& dynStepInfo = world->m_dynamicsStepInfo.m_stepInfo;
	dynStepInfo = stepInfo;
	world->m_collisionInput->m_stepInfo = stepInfo;
	world->m_maintenanceMgr->performMaintenance(world, stepInfo);
	hkWorldOperationUtil::cleanupDirtyIslands(world);
	hkEmptyHook();
	dynStepInfo = stepInfo;
	world->m_dynamicsStepInfo.m_solverInfo.m_deltaTime = stepInfo.m_deltaTime * world->m_dynamicsStepInfo.m_solverInfo.m_invNumSteps;
	world->m_dynamicsStepInfo.m_solverInfo.m_invDeltaTime = (hkReal)world->m_dynamicsStepInfo.m_solverInfo.m_numSteps * stepInfo.m_invDeltaTime;
	world->m_dynamicsStepInfo.m_solverInfo.m_globalAccelerationPerSubStep.setMul4(hkSimdReal(world->m_dynamicsStepInfo.m_solverInfo.m_deltaTime), world->m_gravity);
	world->m_dynamicsStepInfo.m_solverInfo.m_globalAccelerationPerStep.setMul4(hkSimdReal(stepInfo.m_deltaTime), world->m_gravity);
	}
	if (world->m_activeSimulationIslands.m_size > 0)
	{
		hkJobQueueEntry jobEntry;
		MtJob& job = *reinterpret_cast<MtJob*>(&jobEntry);
		job.m_a = world->m_activeSimulationIslands.m_size;
		job.m_type = 0;
		job.m_islandIndex = 0;
		m_jobQueue.addJob(jobEntry, 1);
	}
	m_jobQueue.m_criticalSection.leave();
	char threadStructureStorage[sizeof(hkMtThreadStructure)];  // no hkProcessCollisionInput default construction: the input is copied over
	hkMtThreadStructure& threadStructure = *reinterpret_cast<hkMtThreadStructure*>(threadStructureStorage);
	threadStructure.m_world = world;
	threadStructure.m_simulation = this;
	threadStructure.m_threadIndex = 0;
	threadStructure.m_collisionInput = *world->m_collisionInput;
	threadStructure.m_constraintQueryIn.m_substepDeltaTime = world->m_dynamicsStepInfo.m_solverInfo.m_deltaTime;
	threadStructure.m_constraintQueryIn.m_substepInvDeltaTime = world->m_dynamicsStepInfo.m_solverInfo.m_invDeltaTime;
	threadStructure.m_constraintQueryIn.m_frameInvDeltaTime = world->m_dynamicsStepInfo.m_stepInfo.m_invDeltaTime;
	threadStructure.m_constraintQueryIn.m_frameDeltaTime = world->m_dynamicsStepInfo.m_stepInfo.m_deltaTime;
	threadStructure.m_constraintQueryIn.m_invNumSteps = world->m_dynamicsStepInfo.m_solverInfo.m_invNumSteps;
	processNextJob(threadStructure);
	hkTypedBroadPhaseDispatcher::removeDuplicates(m_addedCrossIslandPairs, m_removedCrossIslandPairs);
	HK_ALIGN16( char outputStorage[sizeof(hkProcessCollisionOutput)] );
	hkProcessCollisionOutput& output = *reinterpret_cast<hkProcessCollisionOutput*>(outputStorage);
	output.m_toi = 3.40282346638528859812e+38F;
	for (int i = 0; i < m_addedCrossIslandPairs.m_size; i++)
	{
		hkTypedBroadPhaseHandlePair& pair = m_addedCrossIslandPairs.m_data[i];
		hkLinkedCollidable* collidableA = static_cast<hkLinkedCollidable*>(static_cast<hkTypedBroadPhaseHandle*>(pair.m_a)->getOwner());
		hkLinkedCollidable* collidableB = static_cast<hkLinkedCollidable*>(static_cast<hkTypedBroadPhaseHandle*>(pair.m_b)->getOwner());
		hkProcessCollisionInput* input = m_world->m_collisionInput;
		hkCollisionDispatcher* dispatcher = input->m_dispatcher;
		signed char quality = dispatcher->m_collisionQualityTable[collidableA->getBroadPhaseHandle()->m_objectQualityType][collidableB->getBroadPhaseHandle()->m_objectQualityType];
		if (quality)
		{
			input->m_createPredictiveAgents = dispatcher->m_collisionQualityInfo[quality].m_useContinuousPhysics;
			hkAgentNnEntry* entry = hkWorldAgentUtil::addAgent(collidableA, collidableB, *input);
			if (entry)
			{
				processAgentHelperFunc(entry, *m_world->m_collisionInput, output, this);
			}
		}
	}
	m_addedCrossIslandPairs.m_size = 0;
	for (int j = 0; j < m_removedCrossIslandPairs.m_size; j++)
	{
		hkTypedBroadPhaseHandlePair& pair = m_removedCrossIslandPairs.m_data[j];
		hkLinkedCollidable* collidableA = static_cast<hkLinkedCollidable*>(static_cast<hkTypedBroadPhaseHandle*>(pair.m_a)->getOwner());
		hkLinkedCollidable* collidableB = static_cast<hkLinkedCollidable*>(static_cast<hkTypedBroadPhaseHandle*>(pair.m_b)->getOwner());
		hkAgentNnEntry* entry = hkAgentNnMachine_FindAgent(collidableA, collidableB);
		if (entry)
		{
			hkWorldAgentUtil::removeAgent(entry);
		}
	}
	m_removedCrossIslandPairs.m_size = 0;
	m_crossIslandPairsCollectingActive = false;
	world->m_lockCount--;
	world->attemptToExecutePendingOperations();
	if (m_toiEvents.m_size != 0)
	{
		handleAllToisTill(world, world->m_timeOfNextPsi);
	}
	world->m_currentTime = world->m_timeOfNextPsi;
	if (world->m_worldPostSimulationListeners.m_size != 0)
	{
		HK_TIMER_BEGIN("PostSimulateCb", HK_NULL);
		hkStepInfo cbInfo(world->m_timeOfLastPsi, world->m_timeOfNextPsi);
		hkWorldCallbackUtil::firePostSimulationCallback(world, cbInfo);
		HK_TIMER_END();
	}
}
