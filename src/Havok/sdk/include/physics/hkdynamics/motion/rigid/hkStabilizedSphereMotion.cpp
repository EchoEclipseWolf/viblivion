// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkStabilizedSphereMotion.obj).

#include <hkconstraintsolver/accumulator/hkRigidAccumulator.h>
#include <hkmath/linear/hkSweptTransformUtil.h>
#include <hkdynamics/motion/rigid/hkStabilizedSphereMotion.h>

// FUNCTION PC1.2.1 0x008A9940 XB1.2.1 ? PC1.2 0x007429C0 PC1.1 0x007D11F0 PC1.0 0x00751200 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E9D00 XB1.2.1 ? PC1.2 0x00741F80 PC1.1 0x007D07A0 PC1.0 0x007D0760 XB1.0 ?.
const hkVelocityAccumulator* hkStabilizedSphereMotion::applyAccumulator(const hkStepInfo& stepInfo, float factor, const hkVelocityAccumulator* accumulator)
{
	const hkRigidAccumulator* acc = static_cast<const hkRigidAccumulator*>(accumulator);
	m_linearVelocity.setMul4(factor, acc->m_scratch0);
	m_angularVelocity.setMul4(factor, acc->m_scratch1);
	m_motionState.m_deactivationCounter = hkUint16(acc->m_deactivationCounter);
	hkSweptTransformUtil::_stepMotionState(stepInfo, m_linearVelocity, m_angularVelocity, m_motionState);
	return acc + 1;
}
