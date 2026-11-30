// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/world/hkmultithreadlock.h).
// Called from the hkWorld constructor for non-multithreaded simulation types. Name src: TDU PDB.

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

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DEBE0 XB1.2.1 ? PC1.2 0x00736E20 PC1.1 0x007C70D0 PC1.0 0x007C7030 XB1.0 ?.
void hkMultiThreadLock::disableChecks()
{
	m_threadId = DISABLED;
}

