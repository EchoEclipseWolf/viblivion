// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkBackstepSimulation.obj).

#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/simulation/backstep/hkBackstepSimulation.h>
#include <hkinternal/dynamics/world/simulation/continuous/hkContinuousSimulation.h>
#include <hkdynamics/world/util/hkWorldAgentUtil.h>
#include <hkdynamics/world/util/hkWorldOperationUtil.h>
#include <hkmath/basetypes/hkMotionState.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <hkmath/linear/hkSweptTransformUtil.h>

// Name src: TDU PDB. Instead of solving the toi, both non-keyframed bodies are stepped back.
// FUNCTION PC1.2.1 0x008D2CE0 XB1.2.1 0x827EEE90 PC1.2 0x0072AF50 PC1.1 0x007BC140 PC1.0 0x007BC090 XB1.0 ?.
// Instead of solving the toi, both non-keyframed bodies are stepped back
// to the toi time and frozen there, then re-collided (continuously in NON_PENETRATING mode, discretely in SIMPLE mode).
void hkBackstepSimulation::simulateToi(hkWorld* world, hkToiEvent& event, hkReal physicsDeltaTime)
{
	world->lockCriticalOperations();
	for (int i = 0; i < 2; i++)
	{
		hkEntity* entity = event.m_entities[i];
		hkMotionState* motionState = static_cast<hkRigidMotion*>(entity->m_motion)->getMotionState();
		if (!entity->m_isFixedOrKeyframed && motionState->getSweptTransform().m_centerOfMass1(3) != 0.0f)
		{
			hkSweptTransformUtil::backStepMotionState(event.m_time, *motionState);
			motionState->getSweptTransform().m_centerOfMass0 = motionState->getSweptTransform().m_centerOfMass1;
			motionState->getSweptTransform().m_rotation0 = motionState->getSweptTransform().m_rotation1;
			motionState->getSweptTransform().m_centerOfMass0(3) = event.m_time;
			motionState->getSweptTransform().m_centerOfMass1(3) = 0.0f;
			hkWorldAgentUtil::invalidateTim(entity, *world->m_collisionInput);
			if (m_backsteppingMode == NON_PENETRATING)
			{
				hkWorldOperationUtil::removeToiEventsOfEntity(this, entity);
				collideEntitiesNarrowPhaseContinuous(&entity, 1, *world->m_collisionInput);
			}
			else if (m_backsteppingMode == SIMPLE)
			{
				collideEntitiesDiscrete(&entity, 1, world, hkStepInfo(world->m_currentTime, world->m_timeOfNextPsi));
			}
		}
	}
	world->unlockAndAttemptToExecutePendingOperations();
}
