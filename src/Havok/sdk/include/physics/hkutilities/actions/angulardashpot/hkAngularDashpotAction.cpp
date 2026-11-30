// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkAngularDashpotAction.obj).

#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <hkutilities/actions/angulardashpot/hkAngularDashpotAction.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00910240 XB1.2.1 ? PC1.2 F0x007684C0 PC1.1 F0x00802170 PC1.0 F0x00801FF0 XB1.0 ?.
hkAngularDashpotAction::hkAngularDashpotAction(hkRigidBody* entityA, hkRigidBody* entityB, hkUint32 userData)
	: hkBinaryAction(reinterpret_cast<hkEntity*>(entityA), reinterpret_cast<hkEntity*>(entityB), userData),
	  m_strength(0.1f), m_damping(0.01f)
{
	m_rotation.setIdentity();
}

// FUNCTION PC1.2.1 0x0090FDF0 XB1.2.1 0x82833CD8 PC1.2 0x00768070 PC1.1 0x00801D20 PC1.0 0x00801BA0 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090FE40 XB1.2.1 0x82833D48 PC1.2 0x007680C0 PC1.1 0x00801D70 PC1.0 0x00801BF0 XB1.0 ?.
void hkAngularDashpotAction::applyAction(const hkStepInfo& stepInfo)
{
	const hkReal dtscale = 200; // to keep constants sensible around 1
	const hkReal dt = dtscale * (stepInfo.m_deltaTime);

	hkRigidBody* rbA = static_cast<hkRigidBody*>(m_entityA);
	hkRigidBody* rbB = static_cast<hkRigidBody*>(m_entityB);

	hkQuaternion q;
	q.setMul(rbB->getRotation(), m_rotation);

	hkQuaternion inv;
	inv.setInverse(q);

	hkQuaternion rrot;
	rrot.setMul(rbA->getRotation(), inv);

	hkVector4 avel;
	avel.setSub4(rbA->getAngularVelocity(), rbB->getAngularVelocity());

	hkReal angle = rrot.getAngle();
	hkVector4 axis; axis.setZero4();

	if (hkMath::fabs(angle) > 0.001f)
	{
		axis.setMul4(angle, rrot.getImag());
	}

	axis.mul4(dt * m_strength);
	avel.mul4(dt * m_damping);

	hkVector4 impulse;
	impulse.setAdd4(axis, avel);

	rbB->applyAngularImpulse(impulse);
	impulse.setNeg4(impulse);
	rbA->applyAngularImpulse(impulse);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090FFD0 XB1.2.1 0x82833F68 PC1.2 0x00768250 PC1.1 0x00801F00 PC1.0 0x00801D80 XB1.0 ?.
hkAction* hkAngularDashpotAction::clone(const hkArray<hkEntity*>& newEntities, const hkArray<hkPhantom*>& newPhantoms)
{
	if (newEntities.getSize() != 2) return HK_NULL;
	if (newPhantoms.getSize() != 0) return HK_NULL;

	hkAngularDashpotAction* da = new hkAngularDashpotAction(reinterpret_cast<hkRigidBody*>(newEntities[0]), reinterpret_cast<hkRigidBody*>(newEntities[1]), m_userData);
	da->m_rotation = m_rotation;
	da->m_strength = m_strength;
	da->m_damping = m_damping;
	return da;
}
