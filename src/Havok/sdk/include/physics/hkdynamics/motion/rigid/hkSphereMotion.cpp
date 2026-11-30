// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkSphereMotion.obj).

#include <hkconstraintsolver/accumulator/hkRigidAccumulator.h>
#include <hkmath/linear/hkSweptTransformUtil.h>
#include <hkdynamics/motion/rigid/hkSphereMotion.h>
#include <hkdynamics/motion/rigid/hkStabilizedSphereMotion.h>
#include <hkmath/basetypes/hkStepInfo.h>

// FUNCTION PC1.2.1 F0x008A9940 XB1.2.1 ? PC1.2 F0x007429C0 PC1.1 F0x007D11F0 PC1.0 F0x00751200 XB1.0 ?.
// FUNCTION PC1.2.1 0x008A95F0 XB1.2.1 ? PC1.2 0x00701A30 PC1.1 0x00750ED0 PC1.0 0x00750EB0 XB1.0 ?.
hkSphereMotion::hkSphereMotion(const hkVector4& position, const hkQuaternion& rotation)
	: hkRigidMotion(position, rotation)
{
}

// FUNCTION PC1.2.1 0x008A9610 XB1.2.1 ? PC1.2 0x00701A50 PC1.1 0x00750EF0 PC1.0 0x00750ED0 XB1.0 ?.
hkStabilizedSphereMotion::hkStabilizedSphereMotion(const hkVector4& position, const hkQuaternion& rotation)
	: hkSphereMotion(position, rotation)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E92E0 XB1.2.1 ? PC1.2 0x00741500 PC1.1 0x007CFD60 PC1.0 0x007CFD40 XB1.0 ?.
void hkSphereMotion::getInertiaLocal(hkMatrix3& inertiaOut) const
{
	const float inertiaDiagonal = 1.0f / m_particleMinInertiaDiagInv;
	inertiaOut.getColumn(0).setZero4();
	inertiaOut.getColumn(1).setZero4();
	inertiaOut.getColumn(2).setZero4();
	inertiaOut.getColumn(0)(0) = inertiaDiagonal;
	inertiaOut.getColumn(1)(1) = inertiaDiagonal;
	inertiaOut.getColumn(2)(2) = inertiaDiagonal;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E9320 XB1.2.1 ? PC1.2 0x00741540 PC1.1 0x007CFDA0 PC1.0 0x007CFD80 XB1.0 ?.
void hkSphereMotion::setInertiaLocal(const hkMatrix3& inertia)
{
	float m = hkMath::max2(inertia(0, 0), inertia(1, 1));
	m = hkMath::max2(m, inertia(2, 2));
	if (m > 0.0f)
		m_particleMinInertiaDiagInv = 1.0f / m;
	else
		m_particleMinInertiaDiagInv = 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E9390 XB1.2.1 ? PC1.2 0x007415B0 PC1.1 0x007CFE10 PC1.0 0x007CFDF0 XB1.0 ?.
void hkSphereMotion::setInertiaInvLocal(const hkMatrix3& inertiaInv)
{
	m_particleMinInertiaDiagInv = hkMath::min2(hkMath::min2(inertiaInv(0, 0), inertiaInv(1, 1)), inertiaInv(2, 2));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E93E0 XB1.2.1 ? PC1.2 0x00741600 PC1.1 0x007CFE60 PC1.0 0x007CFE40 XB1.0 ?.
void hkSphereMotion::getInertiaInvWorld(hkMatrix3& inertiaOut) const
{
	inertiaOut.setDiagonal(m_particleMinInertiaDiagInv, m_particleMinInertiaDiagInv, m_particleMinInertiaDiagInv);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E9420 XB1.2.1 ? PC1.2 0x00741640 PC1.1 0x007CFEA0 PC1.0 0x007CFE80 XB1.0 ?.
void hkSphereMotion::applyPointImpulse(const hkVector4& imp, const hkVector4& point)
{
	m_linearVelocity.addMul4(m_massInv, imp);
	hkVector4 rel;
	rel.setSub4(point, m_motionState.getSweptTransform().m_centerOfMass1);
	hkVector4 c;
	c.setCross(rel, imp);
	m_angularVelocity.addMul4(m_particleMinInertiaDiagInv, c);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E94C0 XB1.2.1 ? PC1.2 0x007416E0 PC1.1 0x007CFF40 PC1.0 0x007CFF20 XB1.0 ?.
void hkSphereMotion::applyAngularImpulse(const hkVector4& imp)
{
	m_angularVelocity.addMul4(m_particleMinInertiaDiagInv, imp);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E9540 XB1.2.1 ? PC1.2 0x007417C0 PC1.1 0x007CFFE0 PC1.0 0x007CFFA0 XB1.0 ?.
hkVelocityAccumulator* hkSphereMotion::applyForcesAndBuildAccumulator(const hkStepInfo& stepInfo, hkVelocityAccumulator* accumulator)
{
	_applyForces(stepInfo.m_deltaTime);

	hkRigidAccumulator* acc = static_cast<hkRigidAccumulator*>(accumulator);
	acc->m_type = hkVelocityAccumulator::HK_RIGID_BODY;
	acc->m_invMasses.setAll(m_particleMinInertiaDiagInv);
	acc->m_invMasses(3) = m_massInv;

	const float interpolation = (stepInfo.m_startTime - m_motionState.getSweptTransform().m_centerOfMass0(3)) * m_motionState.getSweptTransform().m_centerOfMass1(3);
	acc->getCenterOfMassInWorld().setInterpolate4(m_motionState.getSweptTransform().m_centerOfMass0, m_motionState.getSweptTransform().m_centerOfMass1, interpolation);

	acc->m_angularVel = m_angularVelocity;
	acc->m_linearVel = m_linearVelocity;
	acc->getCoreFromWorldMatrix().setDiagonal(1.0f, 1.0f, 1.0f);
	acc->m_matrixIsIdentity = true;
	acc->m_deactivationClass = m_motionState.m_deactivationClass;
	acc->m_deactivationCounter = m_motionState.m_deactivationCounter;
	return acc + 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EAAB0 XB1.2.1 ? PC1.2 F0x00742D30 PC1.1 0x007CFD50 PC1.0 F0x007D14F0 XB1.0 ?.
int hkSphereMotion::getAccumulatorSize()
{
	return sizeof(hkRigidAccumulator);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E96C0 XB1.2.1 ? PC1.2 0x00741940 PC1.1 0x007D0160 PC1.0 0x007D0120 XB1.0 ?.
void hkSphereMotion::applyForcesAndStep(const hkStepInfo& stepInfo, const hkVector4& deltaVelocity)
{
	m_linearVelocity.add4(deltaVelocity);
	_applyForces(stepInfo.m_deltaTime);
	hkSweptTransformUtil::_stepMotionState(stepInfo, m_linearVelocity, m_angularVelocity, m_motionState);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E99F0 XB1.2.1 ? PC1.2 0x00741C70 PC1.1 0x007D0490 PC1.0 0x007D0450 XB1.0 ?.
const hkVelocityAccumulator* hkSphereMotion::applyAccumulator(const hkStepInfo& stepInfo, float factor, const hkVelocityAccumulator* accumulator)
{
	const hkRigidAccumulator* acc = static_cast<const hkRigidAccumulator*>(accumulator);
	m_linearVelocity.setMul4(factor, acc->m_scratch0);
	m_angularVelocity.setMul4(factor, acc->m_scratch1);
	m_motionState.m_deactivationCounter = hkUint16(acc->m_deactivationCounter);
	hkSweptTransformUtil::_stepMotionState(stepInfo, m_linearVelocity, m_angularVelocity, m_motionState);
	m_linearVelocity = acc->m_linearVel;
	m_angularVelocity = acc->m_angularVel;
	return acc + 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E9500 XB1.2.1 ? PC1.2 0x00742EF0 PC1.1 0x007D1750 PC1.0 0x007D1710 XB1.0 ?.
void hkSphereMotion::applyTorque(float deltaTime, const hkVector4& torque)
{
    hkVector4 imp;
    imp.setMul4(deltaTime, torque);
    applyAngularImpulse(imp);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008EAC80 XB1.2.1 ? PC1.2 F0x00741720 PC1.1 0x007CFF80 PC1.0 F0x007D16B0 XB1.0 ?.
void hkSphereMotion::applyForce(float deltaTime, const hkVector4& force)
{
    hkVector4 imp;
    imp.setMul4(deltaTime, force);
    m_linearVelocity.addMul4(m_massInv, imp);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008EACE0 XB1.2.1 ? PC1.2 F0x00741780 PC1.1 F0x007D1710 PC1.0 0x007CFF60 XB1.0 ?.
void hkSphereMotion::applyForce(float deltaTime, const hkVector4& force, const hkVector4& point)
{
    hkVector4 imp;
    imp.setMul4(deltaTime, force);
    applyPointImpulse(imp, point);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x0092AA60 XB1.2.1 ? PC1.2 F0x007414F0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
hkMotion::MotionType hkSphereMotion::getType()
{
    return MOTION_SPHERE_INERTIA;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092B530 XB1.2.1 ? PC1.2 F0x00780880 PC1.1 F0x0081E460 PC1.0 F0x00632E30 XB1.0 ?.
hkMotion::MotionType hkStabilizedSphereMotion::getType()
{
    return MOTION_STABILIZED_SPHERE_INERTIA;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x008E92E0 XB1.2.1 ? PC1.2 F0x00741500 PC1.1 F0x007CFD60 PC1.0 F0x007CFD40 XB1.0 ?.
void hkSphereMotion::getInertiaWorld(hkMatrix3& inertiaOut) const
{
	const float inertiaDiagonal = 1.0f / m_particleMinInertiaDiagInv;
	inertiaOut.getColumn(0).setZero4();
	inertiaOut.getColumn(1).setZero4();
	inertiaOut.getColumn(2).setZero4();
	inertiaOut.getColumn(0)(0) = inertiaDiagonal;
	inertiaOut.getColumn(1)(1) = inertiaDiagonal;
	inertiaOut.getColumn(2)(2) = inertiaDiagonal;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x008E93E0 XB1.2.1 ? PC1.2 F0x00741600 PC1.1 F0x007CFE60 PC1.0 F0x007CFE40 XB1.0 ?.
void hkSphereMotion::getInertiaInvLocal(hkMatrix3& inertiaOut) const
{
	inertiaOut.setDiagonal(m_particleMinInertiaDiagInv, m_particleMinInertiaDiagInv, m_particleMinInertiaDiagInv);
}
