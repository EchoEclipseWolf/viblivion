// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkHalfstepSimulation.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/maintenance/hkWorldMaintenanceMgr.h>
#include <hkdynamics/world/simulation/halfstep/hkHalfstepSimulation.h>
#include <hkdynamics/world/util/hkWorldCallbackUtil.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <math.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008A94B0 XB1.2.1 ? PC1.2 F0x00736E70 PC1.1 F0x0074C690 PC1.0 F0x007C8CD0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008E0420 XB1.2.1 0x827F8AF0 PC1.2 0x00738690 PC1.1 0x007C8820 PC1.0 0x007C8780 XB1.0 ?.
hkStepResult hkHalfstepSimulation::recoverFromStepFailure(hkWorld* world, hkStepResult stepResult)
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
	m_inSecondHalfstep = 0;
	world->m_currentTime = (world->m_timeOfNextPsi + world->m_timeOfLastPsi) * 0.5f;
	return stepDeltaTime(world, 0.0f, m_currentTime);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E0950 XB1.2.1 ? PC1.2 0x00738BC0 PC1.1 0x007C8D50 PC1.0 0x007C8CB0 XB1.0 ?.
hkHalfstepSimulation::hkHalfstepSimulation()
{
	m_inSecondHalfstep = 0;
}

// Name src: TDU PDB. The physics step argument is doubled: each full psi is taken as two halves, an.
// FUNCTION PC1.2.1 0x008E0500 XB1.2.1 0x827F8C00 PC1.2 0x00738770 PC1.1 0x007C8900 PC1.0 0x007C8860 XB1.0 ?.
// The physics step argument is doubled: each full psi is taken as two halves, an integrate over the whole psi first, then (once the middle of the
// psi lies before the next frame time) the collide, which leaves the world time at the middle.
hkStepResult hkHalfstepSimulation::stepDeltaTime(hkWorld* world, hkReal frameDeltaTime, hkReal physicsDeltaTime)
{
	HK_TIMER_BEGIN("Simulate", HK_NULL);
	m_currentTime = physicsDeltaTime;
	physicsDeltaTime = physicsDeltaTime + physicsDeltaTime;
	world->m_timeOfNextFrame = frameDeltaTime + world->m_timeOfNextFrame;
	for (;;)
	{
		if ((hkReal)fabs(world->m_timeOfNextFrame - world->m_timeOfNextPsi) < physicsDeltaTime * 0.01f && frameDeltaTime / physicsDeltaTime > 0.1f)
		{
			world->m_timeOfNextFrame = world->m_timeOfNextPsi;
		}
		hkStepInfo stepInfo(world->m_timeOfLastPsi, world->m_timeOfNextPsi);
		const hkReal nextPsi = world->m_timeOfNextPsi;
		if (m_inSecondHalfstep == 0)
		{
			if (nextPsi < world->m_timeOfNextFrame)
			{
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
			stepInfo = hkStepInfo(world->m_timeOfLastPsi, world->m_timeOfNextPsi);
			world->m_maintenanceMgr->performMaintenance(world, stepInfo);
			world->m_currentTime = world->m_timeOfLastPsi;
			integrate(world, stepInfo);
			m_inSecondHalfstep = 1;
			continue;
			}
		}
		else
		{
			if ((nextPsi + world->m_timeOfLastPsi) * 0.5f < world->m_timeOfNextFrame)
			{
			stepInfo = hkStepInfo(world->m_timeOfLastPsi, world->m_timeOfNextPsi);
			collide(world, stepInfo);
			if (hkMemory::getInstance().m_memoryState == hkMemory::MEMORY_STATE_OUT_OF_MEMORY)
			{
				HK_TIMER_END();
				return HK_STEP_RESULT_MEMORY_FAILURE_AFTER_COLLIDE;
			}
			m_inSecondHalfstep = 0;
			world->m_currentTime = (world->m_timeOfLastPsi + world->m_timeOfNextPsi) * 0.5f;
			continue;
			}
		}
		break;
	}
	world->m_currentTime = world->m_timeOfNextFrame;
	HK_TIMER_BEGIN("PostSimulateCb", HK_NULL);
	{
		hkStepInfo cbInfo(world->m_timeOfNextFrame - frameDeltaTime, world->m_timeOfNextFrame);
		hkWorldCallbackUtil::firePostSimulationCallback(world, cbInfo);
		HK_TIMER_END();
		HK_TIMER_END();
	}
	return HK_STEP_RESULT_SUCCESS;
}
