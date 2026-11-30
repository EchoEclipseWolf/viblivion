// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkSpatialRigidBodyDeactivator.obj).

#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkSpatialRigidBodyDeactivator.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E9120 XB1.2.1 ? PC1.2 0x00741300 PC1.1 0x007B6880 PC1.0 0x007B67D0 XB1.0 ?.
hkBool hkSpatialRigidBodyDeactivator::shouldDeactivateHighFrequency(const hkEntity* entity)
{
	const hkMotionState& motionState = static_cast<const hkRigidMotion*>(entity->m_motion)->m_motionState;
	const hkVector4& position = motionState.getSweptTransform().m_centerOfMass1;
	const hkQuaternion& rotation = motionState.getSweptTransform().m_rotation1;
	hkVector4 positionDifference;
	positionDifference.setSub4(m_highFrequencySample.m_refPosition, position);
	const hkReal translationSquared = positionDifference.lengthSquared3();
	hkVector4 rotationDifference;
	rotationDifference.setSub4(m_highFrequencySample.m_refRotation.m_vec, rotation.m_vec);
	const hkReal rotationSquared = rotationDifference.lengthSquared4();
	const hkReal objectRadius = motionState.m_objectRadius;
	if (translationSquared < m_minHighFrequencyTranslation * m_minHighFrequencyTranslation &&
		rotationSquared * objectRadius * objectRadius < m_minHighFrequencyRotation * m_minHighFrequencyRotation)
	{
		return true;
	}
	m_highFrequencySample.m_refPosition.getQuad() = position.getQuad();
	m_highFrequencySample.m_refRotation.m_vec.getQuad() = rotation.m_vec.getQuad();
	return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E91F0 XB1.2.1 ? PC1.2 0x007413D0 PC1.1 0x007B6950 PC1.0 0x007B68A0 XB1.0 ?.
hkBool hkSpatialRigidBodyDeactivator::shouldDeactivateLowFrequency(const hkEntity* entity)
{
	const hkMotionState& motionState = static_cast<const hkRigidMotion*>(entity->m_motion)->m_motionState;
	const hkVector4& position = motionState.getSweptTransform().m_centerOfMass1;
	const hkQuaternion& rotation = motionState.getSweptTransform().m_rotation1;
	hkVector4 positionDifference;
	positionDifference.setSub4(m_lowFrequencySample.m_refPosition, position);
	const hkReal translationSquared = positionDifference.lengthSquared3();
	hkVector4 rotationDifference;
	rotationDifference.setSub4(m_lowFrequencySample.m_refRotation.m_vec, rotation.m_vec);
	const hkReal rotationSquared = rotationDifference.lengthSquared4();
	const hkReal objectRadius = motionState.m_objectRadius;
	if (translationSquared < m_minLowFrequencyTranslation * m_minLowFrequencyTranslation &&
		rotationSquared * objectRadius * objectRadius < m_minLowFrequencyRotation * m_minLowFrequencyRotation)
	{
		return true;
	}
	m_lowFrequencySample.m_refPosition.getQuad() = position.getQuad();
	m_lowFrequencySample.m_refRotation.m_vec.getQuad() = rotation.m_vec.getQuad();
	return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092AA60 XB1.2.1 ? PC1.2 F0x007414F0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
hkRigidBodyDeactivator::DeactivatorType hkSpatialRigidBodyDeactivator::getRigidBodyDeactivatorType() const
{
    return hkRigidBodyDeactivator::DEACTIVATOR_SPATIAL;
}
