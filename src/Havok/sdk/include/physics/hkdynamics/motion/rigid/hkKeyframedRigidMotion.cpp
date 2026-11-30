// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkKeyframedRigidMotion.obj).

#include <hkconstraintsolver/accumulator/hkRigidAccumulator.h>
#include <hkdynamics/motion/rigid/hkKeyframedRigidMotion.h>
#include <hkmath/linear/hkSweptTransformUtil.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <hkmath/linear/hkQuaternion.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EA140 XB1.2.1 0x82803D10 PC1.2 0x007423A0 PC1.1 0x007D0BD0 PC1.0 0x007D0B90 XB1.0 ?.
hkKeyframedRigidMotion::hkKeyframedRigidMotion(const hkVector4& position, const hkQuaternion& rotation)
	: hkRigidMotion(position, rotation), m_savedMotion(HK_NULL)
{
	m_particleMinInertiaDiagInv = 0.0f;
	m_massInv = 0.0f;
}

/* keyframed bodies: infinite mass, the current velocities and an identity core matrix */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EA1A0 XB1.2.1 ? PC1.2 0x00742400 PC1.1 0x007D0C30 PC1.0 0x007D0BF0 XB1.0 ?.
hkVelocityAccumulator* hkKeyframedRigidMotion::applyForcesAndBuildAccumulator(const hkStepInfo&, hkVelocityAccumulator* accumulator)
{
	hkRigidAccumulator* acc = static_cast<hkRigidAccumulator*>(accumulator);
	acc->m_type = hkVelocityAccumulator::HK_KEYFRAMED_RIGID_BODY;
	acc->m_invMasses.setZero4();
	acc->getCenterOfMassInWorld() = getCenterOfMassInWorld();
	acc->m_angularVel = m_angularVelocity;
	acc->m_linearVel = m_linearVelocity;
	acc->getCoreFromWorldMatrix().setIdentity();
	acc->m_matrixIsIdentity = true;
	return acc + 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EA180 XB1.2.1 ? PC1.2 0x007423E0 PC1.1 0x007D0C10 PC1.0 0x007D0BD0 XB1.0 ?.
// FOLDED: getInertiaWorld, getInertiaInvLocal and getInertiaInvWorld are byte-identical and share 0x008EA180 (ICF).
void hkKeyframedRigidMotion::getInertiaLocal(hkMatrix3& inertiaOut) const
{
	inertiaOut.setZero();
}

// Name src: EXE.
// FUNCTION PC1.2.1 F0x008EA180 XB1.2.1 ? PC1.2 F0x007423E0 PC1.1 F0x007D0C10 PC1.0 F0x007D0BD0 XB1.0 ?.
void hkKeyframedRigidMotion::getInertiaWorld(hkMatrix3& inertiaOut) const
{
	inertiaOut.setZero();
}

// Name src: EXE.
// FUNCTION PC1.2.1 F0x008EA180 XB1.2.1 ? PC1.2 F0x007423E0 PC1.1 F0x007D0C10 PC1.0 F0x007D0BD0 XB1.0 ?.
void hkKeyframedRigidMotion::getInertiaInvLocal(hkMatrix3& inertiaInvOut) const
{
	inertiaInvOut.setZero();
}

// Name src: EXE.
// FUNCTION PC1.2.1 F0x008EA180 XB1.2.1 ? PC1.2 F0x007423E0 PC1.1 F0x007D0C10 PC1.0 F0x007D0BD0 XB1.0 ?.
void hkKeyframedRigidMotion::getInertiaInvWorld(hkMatrix3& inertiaInvOut) const
{
	inertiaInvOut.setZero();
}

// Name src: TDU PDB. Keyframed bodies.
// FUNCTION PC1.2.1 0x008EA4B0 XB1.2.1 ? PC1.2 0x00742710 PC1.1 0x007D0F40 PC1.0 0x007D0F00 XB1.0 ?.
// Keyframed bodies ignore the gravity/delta velocity and only integrate their
// current velocities.
void hkKeyframedRigidMotion::applyForcesAndStep(const hkStepInfo& stepInfo, const hkVector4& deltaVelocity)
{
	hkSweptTransformUtil::_stepMotionState(stepInfo, m_linearVelocity, m_angularVelocity, m_motionState);
}

// Name src: TDU PDB. The solver result is ignored; the.
// FUNCTION PC1.2.1 0x008EA220 XB1.2.1 ? PC1.2 0x00742480 PC1.1 0x007D0CB0 PC1.0 0x007D0C70 XB1.0 ?.
// HkKeyframedRigidMotion override, slot 6. The solver result is ignored; the
// motion integrates its own velocities and skips its accumulator.
const hkVelocityAccumulator* hkKeyframedRigidMotion::applyAccumulator(const hkStepInfo& stepInfo, float, const hkVelocityAccumulator* accumulator)
{
	hkSweptTransformUtil::_stepMotionState(stepInfo, m_linearVelocity, m_angularVelocity, m_motionState);
	return static_cast<const hkRigidAccumulator*>(accumulator) + 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00911780 XB1.2.1 ? PC1.2 F0x0076CB90 PC1.1 F0x00417FB0 PC1.0 F0x00803500 XB1.0 ?.
hkMotion::MotionType hkKeyframedRigidMotion::getType()
{
	return MOTION_KEYFRAMED;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x008EAAB0 XB1.2.1 ? PC1.2 F0x00742D30 PC1.1 F0x007CFD50 PC1.0 F0x007D14F0 XB1.0 ?.
int hkKeyframedRigidMotion::getAccumulatorSize()
{
	return 0x80;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkKeyframedRigidMotion::setMass(float)
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkKeyframedRigidMotion::setMassInv(float)
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkKeyframedRigidMotion::setInertiaLocal(const hkMatrix3&)
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkKeyframedRigidMotion::setInertiaInvLocal(const hkMatrix3&)
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkKeyframedRigidMotion::applyLinearImpulse(const hkVector4&)
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x008EA060 XB1.2.1 ? PC1.2 F0x00742390 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void hkKeyframedRigidMotion::applyPointImpulse(const hkVector4&, const hkVector4&)
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkKeyframedRigidMotion::applyAngularImpulse(const hkVector4&)
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x008EA060 XB1.2.1 ? PC1.2 F0x00742390 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void hkKeyframedRigidMotion::applyForce(float, const hkVector4&)
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00948CA0 XB1.2.1 ? PC1.2 F0x00781C80 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void hkKeyframedRigidMotion::applyForce(float, const hkVector4&, const hkVector4&)
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x008EA060 XB1.2.1 ? PC1.2 F0x00742390 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void hkKeyframedRigidMotion::applyTorque(float, const hkVector4&)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
hkKeyframedRigidMotion::~hkKeyframedRigidMotion()
{
}

// Name src: EXE.
// FUNCTION PC1.2.1 F0x008EA060 XB1.2.1 ? PC1.2 F0x00742390 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void hkKeyframedRigidMotion::setStepPosition(float,float)
{
}
