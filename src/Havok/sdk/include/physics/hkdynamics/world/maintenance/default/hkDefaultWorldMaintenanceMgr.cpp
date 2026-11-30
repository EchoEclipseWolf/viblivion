// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkDefaultWorldMaintenanceMgr.obj).

#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/world/hkMultiThreadLock.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/maintenance/hkWorldMaintenanceMgr.h>
#include <hkdynamics/world/simulation/hkSimulation.h>
#include <hkdynamics/world/util/hkWorldAgentUtil.h>
#include <hkdynamics/world/util/hkWorldOperationUtil.h>
#include <hkmath/basetypes/hkMotionState.h>
#include <hkmath/basetypes/hkStepInfo.h>

// FUNCTION PC1.2.1 F0x008A94B0 XB1.2.1 ? PC1.2 F0x00736E70 PC1.1 F0x0074C690 PC1.0 F0x007C8CD0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DEC10 XB1.2.1 ? PC1.2 0x00736E50 PC1.1 0x007C7100 PC1.0 0x007C7060 XB1.0 ?.
hkDefaultWorldMaintenanceMgr::hkDefaultWorldMaintenanceMgr()
{
	m_minAllowedTimeValue = 33.0f;
	m_maxAllowedTimeValue = 63.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DEBF0 XB1.2.1 ? PC1.2 0x00736E30 PC1.1 0x007C70E0 PC1.0 0x007C7040 XB1.0 ?.
void hkDefaultWorldMaintenanceMgr::init(hkWorld* world)
{
	world->m_currentTime = m_minAllowedTimeValue;
	world->m_timeOfNextFrame = m_minAllowedTimeValue;
	world->m_timeOfLastPsi = m_minAllowedTimeValue;
	world->m_timeOfNextPsi = m_minAllowedTimeValue;
}

// Name src: TDU PDB. Moves the.
// FUNCTION PC1.2.1 0x008DEC30 XB1.2.1 0x827F6AB0 PC1.2 0x00736EA0 PC1.1 0x007C7120 PC1.0 0x007C7080 XB1.0 ?.
// Moves the
// world's step window to m_minAllowedTimeValue, shifts every
// active entity's swept-transform base time, warps the agents and the simulation, and publishes the new step info.
void hkDefaultWorldMaintenanceMgr::resetWorldTime(hkWorld* world, hkStepInfo& previousStepInfo)
{
	hkReal deltaTime = previousStepInfo.m_endTime - previousStepInfo.m_startTime;
	hkStepInfo& stepInfo = world->m_dynamicsStepInfo.m_stepInfo;
	stepInfo.m_startTime = m_minAllowedTimeValue;
	stepInfo.m_endTime = deltaTime + m_minAllowedTimeValue;
	stepInfo.m_deltaTime = deltaTime;
	stepInfo.m_invDeltaTime = 1.0f / deltaTime;
	hkReal shift = stepInfo.m_startTime - previousStepInfo.m_startTime;
	world->m_currentTime += shift;
	world->m_timeOfNextFrame += shift;
	world->m_timeOfLastPsi = stepInfo.m_startTime;
	world->m_timeOfNextPsi = stepInfo.m_endTime;
	for (int i = 0; i < world->m_activeSimulationIslands.getSize(); i++)
	{
		hkSimulationIsland* island = world->m_activeSimulationIslands[i];
		for (int j = 0; j < island->m_entities.getSize(); j++)
		{
			hkMotionState* ms = static_cast<hkRigidMotion*>(island->m_entities[j]->m_motion)->getMotionState();
			ms->getSweptTransform().m_centerOfMass0(3) += shift;
		}
	}
	for (int k = 0; k < world->m_activeSimulationIslands.getSize(); k++)
	{
		hkWorldAgentUtil::warpTime(world->m_activeSimulationIslands[k], previousStepInfo.m_endTime, stepInfo.m_endTime, *world->m_collisionInput);
	}
	world->m_simulation->warpTime(world, shift);
	previousStepInfo = stepInfo;
	world->m_collisionInput->m_stepInfo = stepInfo;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008DED40 XB1.2.1 0x827F6C58 PC1.2 0x00736FB0 PC1.1 0x007C7230 PC1.0 0x007C7190 XB1.0 ?.
void hkDefaultWorldMaintenanceMgr::markIslandsForDeactivation(hkWorld* world, hkStepInfo& stepInfo)
{
	if (world->m_wantDeactivation)
	{
		for (int i = world->m_activeSimulationIslands.getSize() - 1; i >= 0; i--)
		{
			hkSimulationIsland* island = world->m_activeSimulationIslands[i];
			if (island->shouldDeactivate(stepInfo))
			{
				hkWorldOperationUtil::markIslandInactive(world, island);
			}
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DED90 XB1.2.1 0x827F6CF0 PC1.2 0x00737000 PC1.1 0x007C7280 PC1.0 0x007C71E0 XB1.0 ?.
void hkDefaultWorldMaintenanceMgr::performMaintenance(hkWorld* world, hkStepInfo& stepInfo)
{
	HK_TIMER_BEGIN_LIST("Maint", "Split");
	hkWorldOperationUtil::splitSimulationIslands(world);
	if (stepInfo.m_startTime >= m_maxAllowedTimeValue)
	{
		HK_TIMER_SPLIT_LIST("ResetTime");
		resetWorldTime(world, stepInfo);
	}
	HK_TIMER_SPLIT_LIST("CheckDeact");
	markIslandsForDeactivation(world, stepInfo);
	HK_TIMER_END_LIST();
}
