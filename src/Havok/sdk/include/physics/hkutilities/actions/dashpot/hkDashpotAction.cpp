// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkDashpotAction.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <hkutilities/actions/dashpot/hkDashpotAction.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00910240 XB1.2.1 ? PC1.2 F0x007684C0 PC1.1 F0x00802170 PC1.0 F0x00801FF0 XB1.0 ?.
hkDashpotAction::hkDashpotAction(hkRigidBody* entityA, hkRigidBody* entityB, hkUint32 userData)
	: hkBinaryAction(reinterpret_cast<hkEntity*>(entityA), reinterpret_cast<hkEntity*>(entityB), userData),
	  m_strength(0.1f), m_damping(0.01f)
{
	m_point[0].setZero4();
	m_point[1].setZero4();
}

// FUNCTION PC1.2.1 0x00910040 XB1.2.1 0x82834018 PC1.2 0x007682C0 PC1.1 0x00801F70 PC1.0 0x00801DF0 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910290 XB1.2.1 0x828342C8 PC1.2 0x00768510 PC1.1 0x008021C0 PC1.0 0x00802040 XB1.0 ?.
hkAction* hkDashpotAction::clone(const hkArray<hkEntity*>& newEntities, const hkArray<hkPhantom*>& newPhantoms)
{
	if (newEntities.getSize() != 2) return HK_NULL;
	if (newPhantoms.getSize() != 0) return HK_NULL;

	hkDashpotAction* da = new hkDashpotAction(reinterpret_cast<hkRigidBody*>(newEntities[0]), reinterpret_cast<hkRigidBody*>(newEntities[1]), m_userData);
	da->m_point[0] = m_point[0];
	da->m_point[1] = m_point[1];
	da->m_strength = m_strength;
	da->m_damping = m_damping;
	da->m_impulse = m_impulse;
	return da;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910090 XB1.2.1 0x82834090 PC1.2 0x00768310 PC1.1 0x00801FC0 PC1.0 0x00801E40 XB1.0 ?.
void hkDashpotAction::applyAction(const hkStepInfo& stepInfo)
{
	HK_TIMER_BEGIN("Dashpot", HK_NULL);

	const hkReal dtscale = 151;
	hkReal dt = dtscale * (stepInfo.m_deltaTime);

	hkRigidBody* ra = static_cast<hkRigidBody*>( m_entityA );
	hkRigidBody* rb = static_cast<hkRigidBody*>( m_entityB );

	hkVector4 pa;
	pa.setTransformedPos(ra->getTransform(),m_point[0]);
	const hkVector4& va = ra->getLinearVelocity();

	hkVector4 pb;
	pb.setTransformedPos(rb->getTransform(),m_point[1]);
	const hkVector4& vb = rb->getLinearVelocity();

	{
		hkVector4 pab;
		hkVector4 vab;

		pab.setSub4(pa,pb);
		vab.setSub4(va,vb);

		m_impulse.setMul4(dt * m_strength, pab);
		vab.mul4(dt * m_damping);
		m_impulse.add4(vab);
	}

	{
		hkVector4 negImpulse;
		negImpulse.setMul4(-1,m_impulse);
		ra->applyPointImpulse(negImpulse, pa);
	}

	{
		rb->applyPointImpulse( m_impulse, pb);
	}

	HK_TIMER_END();
}
