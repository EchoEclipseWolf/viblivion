// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkMotorAction.obj).

#include <hkdynamics/entity/hkRigidBody.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <hkutilities/actions/motor/hkMotorAction.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910330 XB1.2.1 ? PC1.2 0x007685B0 PC1.1 0x00802260 PC1.0 0x008020E0 XB1.0 ?.
void hkMotorAction::applyAction(const hkStepInfo& stepInfo)
{
	if (!m_active)
	{
		return;
	}
	hkRigidBody* rb = static_cast<hkRigidBody*>(getEntity());
	const hkTransform& trans = rb->getTransform();

	hkVector4 currentAngVel;
	currentAngVel.setRotatedInverseDir(trans.getRotation(), rb->getAngularVelocity());
	const hkReal currentRate = m_axis.dot3(currentAngVel);
	const hkReal diff = m_spinRate - currentRate;

	hkVector4 newTorque;
	newTorque.setMul4(diff * m_gain, m_axis);

	hkMatrix3 inertia;
	rb->getInertiaLocal(inertia);
	newTorque.setMul3(inertia, newTorque);
	newTorque.setRotatedDir(trans.getRotation(), newTorque);

	rb->applyTorque(stepInfo.m_deltaTime, newTorque);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910410 XB1.2.1 0x82834508 PC1.2 0x00768690 PC1.1 0x00802340 PC1.0 0x008021C0 XB1.0 ?.
hkAction* hkMotorAction::clone(const hkArray<hkEntity*>& newEntities, const hkArray<hkPhantom*>& newPhantoms)
{
	if (newEntities.getSize() != 1) return HK_NULL;
	if (newPhantoms.getSize() != 0) return HK_NULL;

	hkMotorAction* ma = new hkMotorAction(reinterpret_cast<hkRigidBody*>(newEntities[0]), m_axis, m_spinRate, m_gain);
	ma->m_active = m_active;
	ma->m_userData = m_userData;
	return ma;
}
