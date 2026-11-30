// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkSpringAction.obj).

#include <hkdynamics/entity/hkRigidBody.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <hkutilities/actions/spring/hkSpringAction.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090FA70 XB1.2.1 0x82833848 PC1.2 0x00767CF0 PC1.1 0x008019A0 PC1.0 0x00801820 XB1.0 ?.
hkSpringAction::hkSpringAction(hkRigidBody* entityA, hkRigidBody* entityB, hkUint32 userData)
	: hkBinaryAction(entityA, entityB, userData),
	  m_restLength(1.0f), m_strength(1000.0f), m_damping(0.1f),
	  m_onCompression(true), m_onExtension(true)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090FB60 XB1.2.1 0x82833968 PC1.2 0x00767DE0 PC1.1 0x00801A90 PC1.0 0x00801910 XB1.0 ?.
void hkSpringAction::applyAction(const hkStepInfo& stepInfo)
{
	hkRigidBody* rbA = reinterpret_cast<hkRigidBody*>(m_entityA);
	hkRigidBody* rbB = reinterpret_cast<hkRigidBody*>(m_entityB);

	hkVector4 posA; posA.setTransformedPos(rbA->getTransform(), m_positionAinA);
	hkVector4 posB; posB.setTransformedPos(rbB->getTransform(), m_positionBinB);

	hkVector4 dirAtoB; dirAtoB.setSub4(posB, posA);
	const hkReal length = dirAtoB.length3();
	if (!(length < 0.001f))
	{
	}
	else
	{
		return;
	}
	hkVector4 dir; dir.setMul4(1.0f / length, dirAtoB);

	if (!m_onCompression && length < m_restLength) return;
	if (!m_onExtension && length > m_restLength) return;

	hkVector4 velA; rbA->getPointVelocity(posA, velA);
	hkVector4 velB; rbB->getPointVelocity(posB, velB);
	hkVector4 relVel; relVel.setSub4(velB, velA);
	const hkReal relSpeed = relVel.dot3(dir);

	const hkReal force = (length - m_restLength) * m_strength + relSpeed * m_damping;

	m_lastForce.setMul4(-force, dir);
	rbB->applyForce(stepInfo.m_deltaTime, m_lastForce, posB);
	m_lastForce.setMul4(force, dir);
	rbA->applyForce(stepInfo.m_deltaTime, m_lastForce, posA);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090FD50 XB1.2.1 0x82833BE0 PC1.2 0x00767FD0 PC1.1 0x00801C80 PC1.0 0x00801B00 XB1.0 ?.
hkAction* hkSpringAction::clone(const hkArray<hkEntity*>& newEntities, const hkArray<hkPhantom*>& newPhantoms)
{
	if (newEntities.getSize() != 2) return HK_NULL;
	if (newPhantoms.getSize() != 0) return HK_NULL;

	hkSpringAction* sa = new hkSpringAction(reinterpret_cast<hkRigidBody*>(newEntities[0]), reinterpret_cast<hkRigidBody*>(newEntities[1]), m_userData);
	sa->m_positionAinA = m_positionAinA;
	sa->m_positionBinB = m_positionBinB;
	sa->m_restLength = m_restLength;
	sa->m_strength = m_strength;
	sa->m_damping = m_damping;
	sa->m_onCompression = m_onCompression;
	sa->m_onExtension = m_onExtension;
	return sa;
}

// FUNCTION PC1.2.1 0x00910240 XB1.2.1 ? PC1.2 0x007684C0 PC1.1 0x00802170 PC1.0 0x00801FF0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090FAC0 XB1.2.1 0x828338B8 PC1.2 0x00767D40 PC1.1 0x008019F0 PC1.0 0x00801870 XB1.0 ?.
void hkSpringAction::setPositionsInBodySpace(const hkVector4& pivotA, const hkVector4& pivotB)
{
	hkRigidBody* rbA = reinterpret_cast<hkRigidBody*>(m_entityA);
	hkRigidBody* rbB = reinterpret_cast<hkRigidBody*>(m_entityB);
	m_positionAinA = pivotA;
	m_positionBinB = pivotB;
	hkVector4 posA; posA.setTransformedPos(rbA->getTransform(), pivotA);
	hkVector4 posB; posB.setTransformedPos(rbB->getTransform(), pivotB);
	hkVector4 diff; diff.setSub4(posA, posB);
	m_restLength = diff.length3();
}
