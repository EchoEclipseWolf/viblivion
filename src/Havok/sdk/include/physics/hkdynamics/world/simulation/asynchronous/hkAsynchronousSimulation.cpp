// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkAsynchronousSimulation.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/maintenance/hkWorldMaintenanceMgr.h>
#include <hkdynamics/world/simulation/asynchronous/hkAsynchronousSimulation.h>
#include <hkdynamics/world/util/hkWorldCallbackUtil.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <math.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008A94B0 XB1.2.1 ? PC1.2 F0x00736E70 PC1.1 F0x0074C690 PC1.0 F0x007C8CD0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008D9AB0 XB1.2.1 0x827F0B18 PC1.2 0x00731CF0 PC1.1 0x007C2DB0 PC1.0 0x007C2D30 XB1.0 ?.
hkStepResult hkAsynchronousSimulation::recoverFromStepFailure(hkWorld* world, hkStepResult stepResult)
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
	return stepDeltaTime(world, 0.0f, m_currentTime);
}

// Name src: TDU PDB. As in the exe the physics step is the THIRD argument (stored as m_currentTime);.
// FUNCTION PC1.2.1 0x008D9B80 XB1.2.1 0x827F0C00 PC1.2 0x00731DC0 PC1.1 0x007C2E80 PC1.0 0x007C2E00 XB1.0 ?.
// Whole psi steps (integrate + collide) are taken until the next psi time passes the next frame time.
hkStepResult hkAsynchronousSimulation::stepDeltaTime(hkWorld* world, hkReal frameDeltaTime, hkReal physicsDeltaTime)
{
	HK_TIMER_BEGIN("Simulate", HK_NULL);
	m_currentTime = physicsDeltaTime;
	world->m_timeOfNextFrame = frameDeltaTime + world->m_timeOfNextFrame;
	while (world->m_timeOfNextPsi < world->m_timeOfNextFrame)
	{
		hkReal tolerance = physicsDeltaTime * 0.01f;
		if ((hkReal)fabs(world->m_timeOfNextFrame - world->m_timeOfNextPsi) < tolerance && frameDeltaTime / physicsDeltaTime > 0.1f)
		{
			world->m_timeOfNextFrame = world->m_timeOfNextPsi;
		}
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
		hkStepInfo stepInfo(world->m_timeOfLastPsi, world->m_timeOfNextPsi);
		world->m_maintenanceMgr->performMaintenance(world, stepInfo);
		world->m_currentTime = world->m_timeOfLastPsi;
		integrate(world, stepInfo);
		collide(world, stepInfo);
		if (hkMemory::getInstance().m_memoryState == hkMemory::MEMORY_STATE_OUT_OF_MEMORY)
		{
			HK_TIMER_END();
			return HK_STEP_RESULT_MEMORY_FAILURE_AFTER_COLLIDE;
		}
	}
	world->m_currentTime = world->m_timeOfNextFrame;
	HK_TIMER_BEGIN("PostSimulateCb", HK_NULL);
	{
		hkStepInfo cbInfo(world->m_timeOfNextFrame - frameDeltaTime, world->m_timeOfNextFrame);
		hkWorldCallbackUtil::firePostSimulationCallback(world, cbInfo);
	}
	HK_TIMER_END();
	HK_TIMER_END();
	return HK_STEP_RESULT_SUCCESS;
}
