// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/entity/hkrigidbodycinfo.h).

#include <hkdynamics/entity/hkRigidBodyCinfo.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DF420 XB1.2.1 0x827F75A8 PC1.2 0x00737690 PC1.1 0x007B6A40 PC1.0 0x007B6990 XB1.0 ?.
hkRigidBodyCinfo::hkRigidBodyCinfo()
{
	m_position.setZero4();
	m_rotation.setIdentity();
	m_linearVelocity.setZero4();
	m_angularVelocity.setZero4();
	m_inertiaTensor.setIdentity();
	m_mass = 1.0f;
	m_centerOfMass.setZero4();
	m_linearDamping = 0.0f;
	m_maxLinearVelocity = 200.0f;
	m_maxAngularVelocity = 200.0f;
	m_angularDamping = 0.05f;
	m_friction = 0.5f;
	m_restitution = 0.4f;
	m_allowedPenetrationDepth = -1.0f;
	m_motionType = hkMotion::MOTION_DYNAMIC;
	m_rigidBodyDeactivatorType = hkRigidBodyDeactivator::DEACTIVATOR_SPATIAL;
	m_solverDeactivation = SOLVER_DEACTIVATION_LOW;
	m_qualityType = HK_COLLIDABLE_QUALITY_INVALID;
	m_collisionResponse = hkMaterial::RESPONSE_SIMPLE_CONTACT;
	m_processContactCallbackDelay = 0xffff;
	m_collisionFilterInfo = 0;
	m_shape = HK_NULL;
	m_autoRemoveLevel = 0;
}
