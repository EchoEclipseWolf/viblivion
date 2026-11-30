// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkmath/basetypes/hkmotionstate.h).

#include <hkmath/basetypes/hkMotionState.h>
#include <hkmath/hkMath.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008E7B20 XB1.2.1 ? PC1.2 0x0073FCF0 PC1.1 0x007B3980 PC1.0 0x007B3AF0 XB1.0 ?.
void hkMotionState::initMotionState(const hkVector4& position, const hkQuaternion& rotation)
{
	m_sweptTransform.initSweptTransform(position, rotation);
	m_transform.getRotation().set(rotation);
	m_transform.getTranslation() = position;
	m_deltaAngle.setZero4();
	m_objectRadius = 1.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089DF00 XB1.2.1 ? PC1.2 0x006F6320 PC1.1 0x0072B2B0 PC1.0 0x0072B560 XB1.0 ?.
hkMotionState& hkMotionState::operator=(const hkMotionState& other)
{
	m_transform = other.m_transform;
	m_sweptTransform = other.m_sweptTransform;
	m_deltaAngle = other.m_deltaAngle;
	m_objectRadius = other.m_objectRadius;
	m_maxLinearVelocity = other.m_maxLinearVelocity;
	m_maxAngularVelocity = other.m_maxAngularVelocity;
	m_deactivationClass = other.m_deactivationClass;
	m_deactivationCounter = other.m_deactivationCounter;
	return *this;
}
