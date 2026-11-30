// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/world/hkworldcinfo.h).

#include <hkdynamics/world/hkWorldCinfo.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A9460 XB1.2.1 ? PC1.2 0x007018D0 PC1.1 0x00750D70 PC1.0 0x00750D50 XB1.0 ?.
void hkWorldCinfo::setBroadPhaseWorldSize(float sideLength)
{
    m_broadPhaseWorldAabb.m_min.setAll(-0.5f * sideLength);
    m_broadPhaseWorldAabb.m_max.setAll( 0.5f * sideLength);
}

/* compiler-generated: emitted here with the vtable, from the constructor below */
// FUNCTION PC1.2.1 0x008A94B0 XB1.2.1 ? PC1.2 0x00736E70 PC1.1 0x0074C690 PC1.0 0x007C8CD0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A9510 XB1.2.1 0x827B2EE0 PC1.2 0x00701950 PC1.1 0x00750DF0 PC1.0 0x00750DD0 XB1.0 ?.
hkWorldCinfo::hkWorldCinfo()
{
	m_gravity.set(0.0f, -9.8f, 0.0f);
	m_enableSimulationIslands = true;
	m_broadPhaseQuerySize = 1024;
	m_broadPhaseWorldAabb.m_min.set(-500.0f, -500.0f, -500.0f);
	m_broadPhaseWorldAabb.m_max.set(500.0f, 500.0f, 500.0f);
	m_collisionFilter = HK_NULL;
	m_broadPhaseNumMarkers = 0;
	m_solverTau = 0.6f;
	m_solverDamp = 1.0f;
	m_contactRestingVelocity = 0.2f;
	m_collisionTolerance = 0.1f;
	m_solverIterations = 4;
	m_broadPhaseBorderBehaviour = BROADPHASE_BORDER_ASSERT;
	m_toiCollisionResponseRotateNormal = 0.2f;
	m_expectedMaxLinearVelocity = 200.0f;
	m_expectedMinPsiDeltaTime = 1.0f / 30.0f;
	m_iterativeLinearCastEarlyOutDistance = 0.01f;
	m_iterativeLinearCastMaxIterations = 20;
	m_enableDeactivation = true;
	m_shouldActivateOnRigidBodyTransformChange = true;
	m_highFrequencyDeactivationPeriod = 0.1f;
	m_lowFrequencyDeactivationPeriod = 1.0f;
	m_contactPointGeneration = CONTACT_POINT_REJECT_MANY;
	m_simulationType = SIMULATION_TYPE_CONTINUOUS;
	m_memoryWatchDog = HK_NULL;
}
