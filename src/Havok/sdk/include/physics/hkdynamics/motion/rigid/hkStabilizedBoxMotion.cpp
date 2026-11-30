// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkStabilizedBoxMotion.obj).

#include <hkconstraintsolver/accumulator/hkRigidAccumulator.h>
#include <hkmath/linear/hkSweptTransformUtil.h>
#include <hkdynamics/motion/rigid/hkStabilizedBoxMotion.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008A9940 XB1.2.1 ? PC1.2 F0x007429C0 PC1.1 F0x007D11F0 PC1.0 F0x00751200 XB1.0 ?.
// FUNCTION PC1.2.1 0x008EA750 XB1.2.1 ? PC1.2 0x007429A0 PC1.1 0x007D11D0 PC1.0 0x007D1190 XB1.0 ?.
hkStabilizedBoxMotion::hkStabilizedBoxMotion(const hkVector4& position, const hkQuaternion& rotation)
	: hkBoxMotion(position, rotation)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EA790 XB1.2.1 ? PC1.2 0x00742A10 PC1.1 0x007D1240 PC1.0 0x007D11D0 XB1.0 ?.
const hkVelocityAccumulator* hkStabilizedBoxMotion::applyAccumulator(const hkStepInfo& stepInfo, float factor, const hkVelocityAccumulator* accumulator)
{
	const hkRigidAccumulator* acc = static_cast<const hkRigidAccumulator*>(accumulator);
	m_linearVelocity.setMul4(factor, acc->m_scratch0);
	hkVector4 angVel; angVel._setRotatedDir(m_motionState.getTransform().getRotation(), acc->m_scratch1);
	m_angularVelocity.setMul4(factor, angVel);
	m_motionState.m_deactivationCounter = hkUint16(acc->m_deactivationCounter);
	hkSweptTransformUtil::_stepMotionState(stepInfo, m_linearVelocity, m_angularVelocity, m_motionState);
	return acc + 1;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x008EA740 XB1.2.1 ? PC1.2 F0x0074A4C0 PC1.1 F0x00686C40 PC1.0 F0x007A3C10 XB1.0 ?.
hkMotion::MotionType hkStabilizedBoxMotion::getType()
{
    return MOTION_STABILIZED_BOX_INERTIA;
}
