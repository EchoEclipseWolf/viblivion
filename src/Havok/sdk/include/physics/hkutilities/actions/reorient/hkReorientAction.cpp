// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkReorientAction.obj).

#include <hkdynamics/entity/hkRigidBody.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <hkutilities/actions/reorient/hkReorientAction.h>

// FUNCTION PC1.2.1 F0x008B8AB0 XB1.2.1 ? PC1.2 F0x0077F1B0 PC1.1 F0x00813A40 PC1.0 F0x0076E270 XB1.0 ?.
hkReorientAction::hkReorientAction(hkRigidBody* body, const hkVector4& rotationAxis, const hkVector4& upAxis, hkReal strength, hkReal damping)
	: hkUnaryAction(reinterpret_cast<hkEntity*>(body))
{
	m_rotationAxis = rotationAxis;
	m_upAxis = upAxis;
	m_strength = strength;
	m_damping = damping;
}

// FUNCTION PC1.2.1 0x00926E80 XB1.2.1 ? PC1.2 0x0077F170 PC1.1 0x00813A00 PC1.0 0x00813960 XB1.0 ?.
// Name src: TDU PDB; body from 5.1 donor hkpReorientAction::applyAction.
// FUNCTION PC1.2.1 0x00926EC0 XB1.2.1 ? PC1.2 0x0077F1E0 PC1.1 0x00813A70 PC1.0 0x008139A0 XB1.0 ?.
void hkReorientAction::applyAction(const hkStepInfo& stepInfo)
{
	hkRigidBody* rb = static_cast<hkRigidBody*>(m_entity);

	const hkVector4 upAxis = m_upAxis;
	hkVector4 bodyUpAxis;		bodyUpAxis.setRotatedDir(rb->getRotation(), upAxis);
	const hkVector4 rotationAxis = m_rotationAxis;
	hkVector4 projectedUpAxis = upAxis;
	hkVector4 bodyRotationAxis;	bodyRotationAxis.setRotatedDir(rb->getRotation(), rotationAxis);

	const hkReal distance = projectedUpAxis.dot3(bodyRotationAxis);
	projectedUpAxis.addMul4(-distance, bodyRotationAxis);
	projectedUpAxis.normalize3();

	hkReal angle = hkMath::acos(bodyUpAxis.dot3(projectedUpAxis));

	hkVector4 calculatedRotationAxis; calculatedRotationAxis.setCross(bodyUpAxis, projectedUpAxis);
	hkReal cra	= calculatedRotationAxis(calculatedRotationAxis.getMajorAxis());
	hkReal ra	= bodyRotationAxis(bodyRotationAxis.getMajorAxis());
	if( !(hkMath::isNegative( cra ) == hkMath::isNegative( ra )) )
	{
		angle = -angle;
	}

	hkVector4 av;
	av.setMul4(m_damping * stepInfo.m_invDeltaTime, rb->getAngularVelocity());

	hkVector4 impulse;
	impulse.setMul4(angle * (m_strength * stepInfo.m_invDeltaTime), bodyRotationAxis);
	impulse.sub4(av);

	rb->applyAngularImpulse(impulse);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00927310 XB1.2.1 ? PC1.2 0x0077F630 PC1.1 0x00813EC0 PC1.0 0x00813DF0 XB1.0 ?.
hkAction* hkReorientAction::clone(const hkArray<hkEntity*>& newEntities, const hkArray<hkPhantom*>& newPhantoms)
{
	if (newEntities.getSize() != 1) return HK_NULL;
	if (newPhantoms.getSize() != 0) return HK_NULL;

	hkReorientAction* ra = new hkReorientAction(reinterpret_cast<hkRigidBody*>(newEntities[0]), m_rotationAxis, m_upAxis, m_strength, m_damping);
	ra->m_userData = m_userData;
	return ra;
}
