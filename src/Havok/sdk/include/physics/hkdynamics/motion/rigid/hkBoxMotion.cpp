// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkBoxMotion.obj).

#include <hkconstraintsolver/accumulator/hkRigidAccumulator.h>
#include <hkdynamics/motion/rigid/hkBoxMotion.h>
#include <hkmath/linear/hkSweptTransformUtil.h>
#include <hkmath/basetypes/hkStepInfo.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008A9940 XB1.2.1 ? PC1.2 F0x007429C0 PC1.1 F0x007D11F0 PC1.0 F0x00751200 XB1.0 ?.
// FUNCTION PC1.2.1 0x008EAD40 XB1.2.1 ? PC1.2 0x00742F50 PC1.1 0x007D17B0 PC1.0 0x007D1770 XB1.0 ?.
hkBoxMotion::hkBoxMotion(const hkVector4& position, const hkQuaternion& rotation)
    : hkRigidMotion(position, rotation)
{
    m_inertiaAndMassInv.set(1.0f, 1.0f, 1.0f, 1.0f);
    m_particleMinInertiaDiagInv = -1.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EAA90 XB1.2.1 ? PC1.2 0x00742D10 PC1.1 0x007D1540 PC1.0 0x007D14D0 XB1.0 ?.
void hkBoxMotion::setMass(float m)
{
    setMassInv(1.0f / m);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EAC60 XB1.2.1 ? PC1.2 0x00742ED0 PC1.1 0x007D16F0 PC1.0 0x007D1690 XB1.0 ?.
void hkBoxMotion::setMassInv(float mInv)
{
    m_massInv = mInv;
    m_inertiaAndMassInv(3) = mInv;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EAD90 XB1.2.1 ? PC1.2 0x00742FA0 PC1.1 0x007D1800 PC1.0 0x007D17C0 XB1.0 ?.
void hkBoxMotion::setInertiaLocal(const hkMatrix3& inertia)
{
    float y = 1.0f / inertia(1, 1);
    float z = 1.0f / inertia(2, 2);
    float x = 1.0f / inertia(0, 0);
    float w = m_inertiaAndMassInv(3);
    m_inertiaAndMassInv(0) = x; m_inertiaAndMassInv(1) = y; m_inertiaAndMassInv(2) = z; m_inertiaAndMassInv(3) = w;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EADE0 XB1.2.1 ? PC1.2 0x00742FF0 PC1.1 0x007D1850 PC1.0 0x007D1810 XB1.0 ?.
void hkBoxMotion::setInertiaInvLocal(const hkMatrix3& inertiaInv)
{
    float w = m_inertiaAndMassInv(3);
    float z = inertiaInv(2, 2);
    float y = inertiaInv(1, 1);
    float x = inertiaInv(0, 0);
    m_inertiaAndMassInv(0) = x; m_inertiaAndMassInv(1) = y; m_inertiaAndMassInv(2) = z; m_inertiaAndMassInv(3) = w;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EAF30 XB1.2.1 ? PC1.2 0x00743140 PC1.1 0x007D19A0 PC1.0 0x007D1960 XB1.0 ?.
void hkBoxMotion::applyAngularImpulse(const hkVector4& impulse)
{
    hkVector4 local;
    local._setRotatedInverseDir(m_motionState.getTransform().getRotation(), impulse);
    local.setMul4(m_inertiaAndMassInv, local);
    hkVector4 world;
    world._setRotatedDir(m_motionState.getTransform().getRotation(), local);
    m_angularVelocity.add4(world);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EAE10 XB1.2.1 ? PC1.2 0x00743020 PC1.1 0x007D1880 PC1.0 0x007D1840 XB1.0 ?.
void hkBoxMotion::applyPointImpulse(const hkVector4& impulse, const hkVector4& point)
{
    m_linearVelocity.addMul4(m_massInv, impulse);
    hkVector4 r; r.setSub4(point, getCenterOfMassInWorld());
    hkVector4 torque; torque.setCross(r, impulse);
    hkVector4 local;
    local._setRotatedInverseDir(m_motionState.getTransform().getRotation(), torque);
    local.setMul4(m_inertiaAndMassInv, local);
    hkVector4 world;
    world._setRotatedDir(m_motionState.getTransform().getRotation(), local);
    m_angularVelocity.add4(world);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EAAD0 XB1.2.1 ? PC1.2 0x00742D40 PC1.1 0x007D1560 PC1.0 0x007D1500 XB1.0 ?.
void hkBoxMotion::getInertiaLocal(hkMatrix3& inertiaOut) const
{
	const float x = 1.0f / m_inertiaAndMassInv(0);
	const float y = 1.0f / m_inertiaAndMassInv(1);
	const float z = 1.0f / m_inertiaAndMassInv(2);
	inertiaOut.setDiagonal(x, y, z);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EAB30 XB1.2.1 ? PC1.2 0x00742DA0 PC1.1 0x007D15C0 PC1.0 0x007D1560 XB1.0 ?.
void hkBoxMotion::getInertiaInvLocal(hkMatrix3& inertiaInvOut) const
{
	const float x = m_inertiaAndMassInv(0);
	const float y = m_inertiaAndMassInv(1);
	const float z = m_inertiaAndMassInv(2);
	inertiaInvOut.setDiagonal(x, y, z);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EAB80 XB1.2.1 ? PC1.2 0x00742DF0 PC1.1 0x007D1610 PC1.0 0x007D15B0 XB1.0 ?.
void hkBoxMotion::getInertiaInvWorld(hkMatrix3& inertiaInvOut) const
{
	hkMatrix3 scaled;
	scaled.getColumn(0).getQuad() = _mm_mul_ps(_mm_shuffle_ps(m_inertiaAndMassInv.getQuad(), m_inertiaAndMassInv.getQuad(), 0x00), getTransform().getRotation().getColumn(0).getQuad());
	scaled.getColumn(1).getQuad() = _mm_mul_ps(_mm_shuffle_ps(m_inertiaAndMassInv.getQuad(), m_inertiaAndMassInv.getQuad(), 0x55), getTransform().getRotation().getColumn(1).getQuad());
	scaled.getColumn(2).getQuad() = _mm_mul_ps(_mm_shuffle_ps(m_inertiaAndMassInv.getQuad(), m_inertiaAndMassInv.getQuad(), 0xaa), getTransform().getRotation().getColumn(2).getQuad());
	inertiaInvOut.setMulInverse(scaled, getTransform().getRotation());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EABF0 XB1.2.1 ? PC1.2 0x00742E60 PC1.1 0x007D1680 PC1.0 0x007D1620 XB1.0 ?.
void hkBoxMotion::getInertiaWorld(hkMatrix3& inertiaOut) const
{
	const float x = 1.0f / m_inertiaAndMassInv(0);
	const float y = 1.0f / m_inertiaAndMassInv(1);
	const float z = 1.0f / m_inertiaAndMassInv(2);
	inertiaOut.setDiagonal(x, y, z);
	inertiaOut.changeBasis(getTransform().getRotation());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EB320 XB1.2.1 ? PC1.2 0x00743530 PC1.1 0x007D1D90 PC1.0 0x007D1D50 XB1.0 ?.
hkVelocityAccumulator* hkBoxMotion::applyForcesAndBuildAccumulator(const hkStepInfo& stepInfo, hkVelocityAccumulator* accumulator)
{
	_applyForces(stepInfo.m_deltaTime);

	hkMotionState* ms = &m_motionState;
	hkRigidAccumulator* acc = static_cast<hkRigidAccumulator*>(accumulator);
	acc->getCoreFromWorldMatrix().setTranspose(ms->getTransform().getRotation());
	acc->m_type = hkVelocityAccumulator::HK_RIGID_BODY;
	acc->m_invMasses = m_inertiaAndMassInv;
	acc->m_linearVel = m_linearVelocity;

	const float interpolation = (stepInfo.m_startTime - ms->getSweptTransform().m_centerOfMass0(3)) * ms->getSweptTransform().m_centerOfMass1(3);
	acc->getCenterOfMassInWorld().setInterpolate4(ms->getSweptTransform().m_centerOfMass0, ms->getSweptTransform().m_centerOfMass1, interpolation);

	acc->m_angularVel._setMul4(acc->getCoreFromWorldMatrix(), m_angularVelocity);
	acc->m_matrixIsIdentity = false;
	acc->m_deactivationClass = m_motionState.m_deactivationClass;
	acc->m_deactivationCounter = m_motionState.m_deactivationCounter;
	return acc + 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EAFF0 XB1.2.1 ? PC1.2 0x00743200 PC1.1 0x007D1A60 PC1.0 0x007D1A20 XB1.0 ?.
void hkBoxMotion::applyForcesAndStep(const hkStepInfo& stepInfo, const hkVector4& deltaVelocity)
{
	m_linearVelocity.add4(deltaVelocity);
	_applyForces(stepInfo.m_deltaTime);
	hkSweptTransformUtil::_stepMotionState(stepInfo, m_linearVelocity, m_angularVelocity, m_motionState);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EB490 XB1.2.1 ? PC1.2 F0x00742A10 PC1.1 0x007D1F00 PC1.0 0x007D1EC0 XB1.0 ?.
const hkVelocityAccumulator* hkBoxMotion::applyAccumulator(const hkStepInfo& stepInfo, float factor, const hkVelocityAccumulator* accumulator)
{
	const hkRigidAccumulator* acc = static_cast<const hkRigidAccumulator*>(accumulator);
	m_linearVelocity.setMul4(factor, acc->m_scratch0);
	hkVector4 angVel; angVel._setRotatedDir(m_motionState.getTransform().getRotation(), acc->m_scratch1);
	m_angularVelocity.setMul4(factor, angVel);
	m_motionState.m_deactivationCounter = hkUint16(acc->m_deactivationCounter);
	hkSweptTransformUtil::_stepMotionState(stepInfo, m_linearVelocity, m_angularVelocity, m_motionState);
	m_linearVelocity = acc->m_linearVel;
	m_angularVelocity._setRotatedDir(m_motionState.getTransform().getRotation(), acc->m_angularVel);
	return acc + 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008E9500 XB1.2.1 ? PC1.2 F0x00742EF0 PC1.1 F0x007D1750 PC1.0 F0x007D1710 XB1.0 ?.
void hkBoxMotion::applyTorque(float deltaTime, const hkVector4& torque)
{
    hkVector4 imp;
    imp.setMul4(deltaTime, torque);
    applyAngularImpulse(imp);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EAC80 XB1.2.1 ? PC1.2 0x00741720 PC1.1 F0x007CFF80 PC1.0 0x007D16B0 XB1.0 ?.
void hkBoxMotion::applyForce(float deltaTime, const hkVector4& force)
{
    hkVector4 imp;
    imp.setMul4(deltaTime, force);
    m_linearVelocity.addMul4(m_massInv, imp);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EACE0 XB1.2.1 ? PC1.2 0x00741780 PC1.1 0x007D1710 PC1.0 F0x007CFF60 XB1.0 ?.
void hkBoxMotion::applyForce(float deltaTime, const hkVector4& force, const hkVector4& point)
{
    hkVector4 imp;
    imp.setMul4(deltaTime, force);
    applyPointImpulse(imp, point);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x008EAAC0 XB1.2.1 ? PC1.2 F0x0077CCC0 PC1.1 F0x00418600 PC1.0 F0x008A6780 XB1.0 ?.
hkMotion::MotionType hkBoxMotion::getType()
{
    return MOTION_BOX_INERTIA;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x008EAAB0 XB1.2.1 ? PC1.2 0x00742D30 PC1.1 F0x007CFD50 PC1.0 0x007D14F0 XB1.0 ?.
int hkBoxMotion::getAccumulatorSize()
{
    return sizeof(hkRigidAccumulator);
}
