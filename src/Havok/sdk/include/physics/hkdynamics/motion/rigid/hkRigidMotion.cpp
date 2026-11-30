// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/motion/rigid/hkrigidmotion.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <hkmath/linear/hkSweptTransformUtil.h>
#include <hkmath/linear/hkVector4.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089DA50 XB1.2.1 ? PC1.2 0x006F5E70 PC1.1 0x0072AE00 PC1.0 0x0072B0B0 XB1.0 ?.
void hkRigidMotion::setMass(float m)
{
	float mInv = (m == 0.0f) ? 0.0f : 1.0f / m;
	setMassInv(mInv);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089DA90 XB1.2.1 0x82457068 PC1.2 0x006F5EB0 PC1.1 0x0072AE40 PC1.0 0x0072B0F0 XB1.0 ?.
float hkRigidMotion::getMass() const
{
	float massInv = m_massInv;
	if (massInv == 0.0f)
	{
		return 0.0f;
	}
	return 1.0f / massInv;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089DAC0 XB1.2.1 ? PC1.2 0x006F5EE0 PC1.1 0x0072AE70 PC1.0 0x0072B120 XB1.0 ?.
void hkRigidMotion::setMassInv(float mInv)
{
	m_massInv = mInv;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089DB90 XB1.2.1 ? PC1.2 0x006F5FB0 PC1.1 0x0072AF40 PC1.0 0x0072B1F0 XB1.0 ?.
void hkRigidMotion::setLinearVelocity(const hkVector4& newVel)
{
	m_linearVelocity = newVel;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089DBB0 XB1.2.1 ? PC1.2 0x006F5FD0 PC1.1 0x0072AF60 PC1.0 0x0072B210 XB1.0 ?.
void hkRigidMotion::setAngularVelocity(const hkVector4& newVel)
{
	m_angularVelocity = newVel;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089DFB0 XB1.2.1 0x827A9260 PC1.2 0x006F63D0 PC1.1 0x0072B360 PC1.0 0x0072B610 XB1.0 ?.
void hkRigidMotion::getMotionStateAndVelocities(hkRigidMotion* motionOut)
{
    motionOut->m_motionState = m_motionState;
    motionOut->m_linearVelocity = m_linearVelocity;
    motionOut->m_angularVelocity = m_angularVelocity;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089DC10 XB1.2.1 0x827A8DF8 PC1.2 0x006F6030 PC1.1 0x0072AFC0 PC1.0 0x0072B270 XB1.0 ?.
hkRigidMotion::hkRigidMotion(
	const hkVector4& position, const hkQuaternion& rotation)
{
	m_linearVelocity.setZero4();
	m_angularVelocity.setZero4();
	m_motionState.initMotionState(position, rotation);
	m_linearDamping = 0.0f;
	m_angularDamping = 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089DC70 XB1.2.1 ? PC1.2 0x006F6090 PC1.1 0x0072B020 PC1.0 0x0072B2D0 XB1.0 ?.
void hkRigidMotion::step(const hkStepInfo& stepInfo)
{
	hkSweptTransformUtil::_stepMotionState(stepInfo, m_linearVelocity, m_angularVelocity, m_motionState);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089DAD0 XB1.2.1 ? PC1.2 0x006F5EF0 PC1.1 0x0072AE80 PC1.0 0x0072B130 XB1.0 ?.
void hkRigidMotion::setCenterOfMassInLocal(const hkVector4& centerOfMass)
{
	hkSweptTransformUtil::setCentreOfRotationLocal(centerOfMass, m_motionState);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089DAF0 XB1.2.1 ? PC1.2 0x006F5F10 PC1.1 0x0072AEA0 PC1.0 0x0072B150 XB1.0 ?.
void hkRigidMotion::setPosition(const hkVector4& position)
{
	hkSweptTransformUtil::warpToPosition(position, m_motionState);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089DB10 XB1.2.1 ? PC1.2 0x006F5F30 PC1.1 0x0072AEC0 PC1.0 0x0072B170 XB1.0 ?.
void hkRigidMotion::setRotation(const hkQuaternion& rotation)
{
	hkSweptTransformUtil::warpToRotation(rotation, m_motionState);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089DB30 XB1.2.1 ? PC1.2 0x006F5F50 PC1.1 0x0072AEE0 PC1.0 0x0072B190 XB1.0 ?.
void hkRigidMotion::setPositionAndRotation(const hkVector4& position, const hkQuaternion& rotation)
{
	hkSweptTransformUtil::warpTo(position, rotation, m_motionState);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089DB50 XB1.2.1 ? PC1.2 0x006F5F70 PC1.1 0x0072AF00 PC1.0 0x0072B1B0 XB1.0 ?.
void hkRigidMotion::setTransform(const hkTransform& transform)
{
	hkSweptTransformUtil::warpTo(transform, m_motionState);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089DB70 XB1.2.1 ? PC1.2 0x006F5F90 PC1.1 0x0072AF20 PC1.0 0x0072B1D0 XB1.0 ?.
void hkRigidMotion::approxTransformAt(hkReal time, hkTransform& transformOut)
{
	m_motionState.getSweptTransform().approxTransformAt(time, transformOut);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089DBD0 XB1.2.1 ? PC1.2 0x006F5FF0 PC1.1 0x0072AF80 PC1.0 0x0072B230 XB1.0 ?.
void hkRigidMotion::applyLinearImpulse(const hkVector4& imp)
{
	m_linearVelocity.addMul4(m_massInv, imp);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089DB80 XB1.2.1 0x827A8DA0 PC1.2 0x006F5FA0 PC1.1 0x0072AF30 PC1.0 0x0072B1E0 XB1.0 ?.
void hkRigidMotion::setDeactivationClass(int deactivationClass)
{
	m_motionState.m_deactivationClass = static_cast<hkUint16>(deactivationClass);
}
