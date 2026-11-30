// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/world/hksimulationisland.h).

#include <hkbase/sort/hkUnionFind.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkdynamics/action/hkAction.h>
#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkEntityDeactivator.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkinternal/collide/agent3/machine/hkAgentMachineUtil.h>
#include <hkinternal/collide/agent3/machine/nn/hkLinkedCollidable.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
#include <hkdynamics/constraint/hkSimpleConstraintOwner.h>
#include <hkmath/hkMath.h>


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DDB60 XB1.2.1 0x827F51D0 PC1.2 0x00735DA0 PC1.1 0x007C6050 PC1.0 0x007C5FC0 XB1.0 ?.
void hkSimulationIsland::removeConstraint(hkConstraintInstance* constraint)
{
    m_world->removeConstraint(constraint);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DDC20 XB1.2.1 0x827F52B8 PC1.2 0x00735E60 PC1.1 0x007C6110 PC1.0 0x007C6070 XB1.0 ?.
void hkSimulationIsland::internalRemoveEntity(hkEntity* entity)
{
    m_entities[entity->m_storageIndex] = m_entities[m_entities.getSize() - 1];
    m_entities[entity->m_storageIndex]->m_storageIndex = entity->m_storageIndex;
    m_entities.popBack();
    entity->m_simulationIsland = HK_NULL;
    entity->m_storageIndex = 0xffff;
    addMotionInfo(-entity->m_motion->getAccumulatorSize());
    m_splitCheckRequested = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DDCD0 XB1.2.1 0x827F53C8 PC1.2 0x00735F10 PC1.1 0x007C61C0 PC1.0 0x007C6120 XB1.0 ?.
hkBool hkSimulationIsland::shouldDeactivate(const hkStepInfo& stepInfo)
{
	m_timeSinceLastHighFrequencyCheck += stepInfo.m_deltaTime;
	m_timeSinceLastLowFrequencyCheck += stepInfo.m_deltaTime;

	hkBool highFrequencyCheck = m_timeSinceLastHighFrequencyCheck > m_world->m_highFrequencyDeactivationPeriod;
	hkBool lowFrequencyCheck = m_timeSinceLastLowFrequencyCheck > m_world->m_lowFrequencyDeactivationPeriod;

	if (highFrequencyCheck)
	{
		m_timeSinceLastHighFrequencyCheck -= m_world->m_highFrequencyDeactivationPeriod;
		hkBool deactivate = true;
		for (int i = 0; i < m_entities.getSize(); i++)
		{
			hkEntity* entity = m_entities[i];
			if (!entity->getDeactivator() || !entity->getDeactivator()->shouldDeactivateHighFrequency(entity))
			{
				deactivate = false;
			}
		}
		if (deactivate)
		{
			if (++m_highFrequencyDeactivationCounter >= 5)
			{
				m_highFrequencyDeactivationCounter = 0;
				return true;
			}
		}
		else
		{
			m_highFrequencyDeactivationCounter = 0;
			return false;
		}
	}
	else if (lowFrequencyCheck)
	{
		m_timeSinceLastLowFrequencyCheck -= m_world->m_lowFrequencyDeactivationPeriod;
		hkBool deactivate = true;
		for (int i = 0; i < m_entities.getSize(); i++)
		{
			if (!m_entities[i]->getDeactivator() || !m_entities[i]->getDeactivator()->shouldDeactivateLowFrequency(m_entities[i]))
			{
				deactivate = false;
			}
		}
		if (deactivate)
		{
			if (++m_lowFrequencyDeactivationCounter >= 5)
			{
				m_lowFrequencyDeactivationCounter = 0;
				return true;
			}
		}
		else
		{
			m_lowFrequencyDeactivationCounter = 0;
		}
	}
	return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DDE30 XB1.2.1 0x827F55F8 PC1.2 0x00736070 PC1.1 0x007C6320 PC1.0 0x007C6280 XB1.0 ?.
void hkSimulationIsland::internalAddEntity(hkEntity* entity)
{
    entity->m_simulationIsland = this;
    entity->m_storageIndex = (unsigned short)m_entities.getSize();
    m_entities.pushBack(entity);
    addMotionInfo(entity->m_motion->getAccumulatorSize());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DDE90 XB1.2.1 0x827F5690 PC1.2 0x007360D0 PC1.1 0x007C6380 PC1.0 0x007C62E0 XB1.0 ?.
void hkSimulationIsland::calcStatistics(hkStatisticsCollector* collector) const
{
	collector->beginObject(0, hkStatisticsCollector::MEMORY_RUNTIME, this);
	collector->addArray("EntityPtrs", hkStatisticsCollector::MEMORY_RUNTIME, m_entities);
	for (int i = 0; i < m_entities.m_size; i++)
	{
		const hkEntity* entity = m_entities.m_data[i];
		collector->addChildObject("Entity", hkStatisticsCollector::MEMORY_INSTANCE, entity);
		collector->pushDir("Constraints");
		collector->addArray("ConMstPtr", hkStatisticsCollector::MEMORY_RUNTIME, entity->m_constraintsMaster);
		collector->addArray("ConSlvPtr", hkStatisticsCollector::MEMORY_RUNTIME, entity->m_constraintsSlave);
		for (int j = 0; j < entity->m_constraintsMaster.m_size; j++)
		{
			collector->addChildObject("ConInstance", hkStatisticsCollector::MEMORY_INSTANCE, entity->m_constraintsMaster.m_data[j].m_constraint);
			collector->addChildObject("ConData", hkStatisticsCollector::MEMORY_SHARED, entity->m_constraintsMaster.m_data[j].m_data);
		}
		collector->addArray("Runtime", hkStatisticsCollector::MEMORY_ENGINE, entity->m_constraintRuntime);
		collector->popDir();
	}
	collector->addArray("ActionPtrs", hkStatisticsCollector::MEMORY_RUNTIME, m_actions);
	for (int k = 0; k < m_actions.m_size; k++)
	{
		collector->addChildObject("Actions", hkStatisticsCollector::MEMORY_INSTANCE, m_actions.m_data[k]);
	}
	hkAgentMachineUtil::calcNnStatisticsContactMgrsOnly(m_agentTrack, collector);
	collector->pushDir("CollAgents");
	hkAgentMachineUtil::calcNnStatistics(m_agentTrack, collector);
	collector->popDir();
	collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DDC90 XB1.2.1 0x827F5370 PC1.2 0x00735ED0 PC1.1 0x007C6180 PC1.0 0x007C60E0 XB1.0 ?.
void hkSimulationIsland::removeAction(hkAction* act)
{
	int index = m_actions.indexOf(act);
	m_actions[index] = HK_NULL;
	act->m_island = HK_NULL;
	m_splitCheckRequested = true;
	m_actionListCleanupNeeded = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DE080 XB1.2.1 0x827F59C8 PC1.2 0x007362C0 PC1.1 0x007C6570 PC1.0 0x007C64D0 XB1.0 ?.
void hkSimulationIsland::addAction(hkAction* act)
{
	m_actions.pushBack(act);
	act->m_island = this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkConstraintOwner::hkConstraintOwner() {}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkSimpleConstraintOwner::hkSimpleConstraintOwner()
    : m_maxSizeOfJacobians(0), m_sumSizeOfJacobians(0), m_sumSizeOfSchemas(0), m_sumSizeOfMotions(0), m_sumNumSolverResults(0) {}
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DE400 XB1.2.1 0x827F5F28 PC1.2 0x00736640 PC1.1 0x007C68F0 PC1.0 0x007C6850 XB1.0 ?.
hkSimulationIsland::hkSimulationIsland(hkWorld* world)
    : m_world(world),
      m_dirtyListIndex(0xffff),
      m_highFrequencyDeactivationCounter(0),
      m_lowFrequencyDeactivationCounter(0),
      m_splitCheckRequested(false),
      m_actionListCleanupNeeded(false),
      m_active(true),
      m_isInActiveIslandsArray(true),
      m_timeSinceLastHighFrequencyCheck(0),
      m_timeSinceLastLowFrequencyCheck(0),
      m_agentTrack(world->m_collisionDispatcher->m_agent3AgentSize, world->m_collisionDispatcher->m_agent3SectorSize),
      m_timeOfDeactivation(-10.0f)
{
}

// FUNCTION PC1.2.1 0x008DE350 XB1.2.1 0x827F5E08 PC1.2 0x00736590 PC1.1 0x007C6840 PC1.0 0x007C67A0 XB1.0 ?.
hkSimulationIsland::~hkSimulationIsland()
{
    // Every action must already be removed (release-build assert body; the game keeps the empty loop).
    for (int i = 0; i < m_actions.getSize(); i++)
    {
    }
}

// FUNCTION PC1.2.1 0x008DE4B0 XB1.2.1 0x827F6010 PC1.2 0x007366F0 PC1.1 0x007C69A0 PC1.0 0x007C6900 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DE0C0 XB1.2.1 0x827F5A28 PC1.2 0x00736300 PC1.1 0x007C65B0 PC1.0 0x007C6510 XB1.0 ?.
hkBool hkSimulationIsland::isFullyConnected(hkUnionFind& checkConnectivityOut)
{
	{
		for (int e = 0; e < m_entities.getSize(); e++)
		{
			hkLinkedCollidable* collidable = &m_entities[e]->m_collidable;
			for (int i = 0; i < collidable->m_collisionEntries.getSize(); i++)
			{
				hkLinkedCollidable* partnerCollidable = collidable->m_collisionEntries[i].m_partner;
				hkEntity* partnerEntity = static_cast<hkEntity*>(partnerCollidable->getOwner());
				if (!partnerEntity->isFixed())
				{
					int idx = partnerEntity->m_storageIndex;
					checkConnectivityOut.addEdge(e, idx);
					if (checkConnectivityOut.isOneGroup())
					{
						return true;
					}
				}
			}
		}
	}
	{
		for (int e = 0; e < m_entities.getSize(); e++)
		{
			hkEntity* entity = m_entities[e];
			for (int i = 0; i < entity->m_constraintsMaster.getSize(); ++i)
			{
				hkConstraintInternal* con = &entity->m_constraintsMaster[i];
				if (!con->m_entities[0]->isFixed() && !con->m_entities[1]->isFixed())
				{
					int a = con->m_entities[0]->m_storageIndex;
					int b = con->m_entities[1]->m_storageIndex;
					checkConnectivityOut.addEdge(a, b);
					if (checkConnectivityOut.isOneGroup())
					{
						return true;
					}
				}
			}
		}
	}
	{
		hkInplaceArray<hkEntity*, 10> actionEntities;
		for (int i = 0; i < m_actions.getSize(); ++i)
		{
			if (m_actions[i] != HK_NULL)
			{
				actionEntities.clear();
				m_actions[i]->getEntities(actionEntities);
				int j = 0;
				int firstUnfixed = -1;
				while ((firstUnfixed == -1) && (j < actionEntities.getSize()))
				{
					if (!actionEntities[j]->isFixed())
					{
						firstUnfixed = j;
					}
					j++;
				}
				for (; j < actionEntities.getSize(); ++j)
				{
					if (!actionEntities[j]->isFixed())
					{
						int a = actionEntities[firstUnfixed]->m_storageIndex;
						int b = actionEntities[j]->m_storageIndex;
						checkConnectivityOut.addEdge(a, b);
						if (checkConnectivityOut.isOneGroup())
						{
							return true;
						}
					}
				}
			}
		}
	}
	return checkConnectivityOut.isOneGroup();
}

/* Havok 3.1 hkSimpleConstraintOwner (hkdynamics/constraint/hkSimpleConstraintOwner.h). */


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DDB80 XB1.2.1 ? PC1.2 0x00735DC0 PC1.1 0x007C6070 PC1.0 0x007C5FE0 XB1.0 ?.
void hkSimpleConstraintOwner::subConstraintInfo(hkConstraintInstance* instance, hkConstraintInfo& info)
{
    m_sumSizeOfJacobians -= info.m_sizeOfJacobians;
    m_sumSizeOfSchemas -= info.m_sizeOfSchemas;
    m_sumNumSolverResults -= info.m_numSolverResults;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DDBB0 XB1.2.1 ? PC1.2 0x00735DF0 PC1.1 0x007C60A0 PC1.0 F0x0044CD90 XB1.0 ?.
void hkSimpleConstraintOwner::addMotionInfo(int size)
{
    m_sumSizeOfMotions += size;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DDBC0 XB1.2.1 ? PC1.2 0x00735E00 PC1.1 0x007C60B0 PC1.0 0x007C6010 XB1.0 ?.
void hkSimpleConstraintOwner::subMotionInfo(int size)
{
    m_sumSizeOfMotions -= size;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DDBD0 XB1.2.1 ? PC1.2 0x00735E10 PC1.1 0x007C60C0 PC1.0 0x007C6020 XB1.0 ?.
void hkSimpleConstraintOwner::addConstraintInfo(hkConstraintInstance* instance, hkConstraintInfo& info)
{
    m_maxSizeOfJacobians = hkMath::max2(m_maxSizeOfJacobians, info.m_maxSizeOfJacobians);
    m_maxSizeOfJacobians = hkMath::max2(m_maxSizeOfJacobians, info.m_sizeOfJacobians);
    m_sumSizeOfJacobians += info.m_sizeOfJacobians;
    m_sumSizeOfSchemas += info.m_sizeOfSchemas;
    m_sumNumSolverResults += info.m_numSolverResults;
}
