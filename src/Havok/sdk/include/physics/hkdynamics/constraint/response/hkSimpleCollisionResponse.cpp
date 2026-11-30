// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkSimpleCollisionResponse.obj).

#include <hkconstraintsolver/accumulator/hkRigidAccumulator.h>
#include <hkconstraintsolver/simpleconstraints/hkSimpleConstraintUtil.h>
#include <hkdynamics/constraint/response/hkSimpleCollisionResponse.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/linear/hkSweptTransformUtil.h>
#include <hkmath/linear/hkVector4Util.h>

// Name src: TDU PDB. Body from the Havok 5.1 donor hkpSimpleCollisionResponse::solveSingleContact (DIFF:.
// FUNCTION PC1.2.1 0x0091F770 XB1.2.1 0x82846BF8 PC1.2 0x00777A70 PC1.1 0x00818060 PC1.0 0x00818000 XB1.0 ?.
void HK_CALL hkSimpleCollisionResponse::solveSingleContact(const hkContactPoint& cp, hkReal time, const hkSimpleConstraintUtilCollideParams& params, hkRigidMotion* motionA, hkRigidMotion* motionB, SolveSingleOutput& output)
{
	hkSimpleConstraintInfoInitInput initA;
	hkSimpleConstraintInfoInitInput initB;
	{
		hkVector4 center; hkSweptTransformUtil::calcCenterOfMassAt(*motionA->getMotionState(), time, center);
		initA.m_invMass = motionA->getMassInv();
		initA.m_massRelPos.setSub4(cp.getPosition(), center);
		motionA->getInertiaInvWorld(initA.m_invInertia);
	}
	{
		hkVector4 center; hkSweptTransformUtil::calcCenterOfMassAt(*motionB->getMotionState(), time, center);
		initB.m_invMass = motionB->getMassInv();
		initB.m_massRelPos.setSub4(cp.getPosition(), center);
		motionB->getInertiaInvWorld(initB.m_invInertia);
	}
	hkBodyVelocity velA; velA.m_linear = motionA->getLinearVelocity(); velA.m_angular = motionA->getAngularVelocity();
	hkBodyVelocity velB; velB.m_linear = motionB->getLinearVelocity(); velB.m_angular = motionB->getAngularVelocity();
	hkBodyVelocity keyframedA;
	const hkMotionState* stateA = motionA->getMotionState();
	hkSweptTransformUtil::getVelocity(*stateA, keyframedA.m_linear, keyframedA.m_angular);
	hkBodyVelocity keyframedB;
	const hkMotionState* stateB = motionB->getMotionState();
	hkSweptTransformUtil::getVelocity(*stateB, keyframedB.m_linear, keyframedB.m_angular);
	hkMatrix3 base;
	hkVector4Util::buildOrthonormal(cp.getNormal(), base);

	hkSimpleConstraintInfo info;
	hkSimpleConstraintUtil_InitInfo(initA, initB, base, info);
	output.m_impulse = hkSimpleConstraintUtil_Collide(info, const_cast<hkSimpleConstraintUtilCollideParams&>(params), velA, velB);
	{
		hkVector4 keyframedVelocityA;
		hkSimpleConstraintUtil_getPointVelocity(info, keyframedA, velB, keyframedVelocityA);
		hkVector4 keyframedVelocityB;
		hkSimpleConstraintUtil_getPointVelocity(info, velA, keyframedB, keyframedVelocityB);
		output.m_velocityKeyframedA = keyframedVelocityA(0);
		output.m_velocityKeyframedB = keyframedVelocityB(0);
	}
	motionA->setLinearVelocity(velA.m_linear);
	motionA->setAngularVelocity(velA.m_angular);
	motionB->setLinearVelocity(velB.m_linear);
	motionB->setAngularVelocity(velB.m_angular);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091FB20 XB1.2.1 0x82846FD8 PC1.2 0x00777E20 PC1.1 0x00818410 PC1.0 0x008183B0 XB1.0 ?.
// Solves one contact against the bodies' velocity accumulators (angular velocities and inertias in core space when
// the accumulator's matrix is not the identity) and writes the result back to both the accumulators and the rigid
// motions. Name src: TH1 PDB.
void HK_CALL hkSimpleCollisionResponse::solveSingleContact2(const hkContactPoint& cp, hkSimpleConstraintUtilCollideParams& params, hkRigidBody* bodyA, hkRigidBody* bodyB, hkVelocityAccumulator* accA, hkVelocityAccumulator* accB, SolveSingleOutput2& output)
{
	hkSimpleConstraintInfoInitInput init[2];
	hkBodyVelocity vel[2];
	hkRigidAccumulator* acc = static_cast<hkRigidAccumulator*>(accA);
	for (int i = 0; i < 2; i++)
	{
		hkSimpleConstraintInfoInitInput& in = init[i];
		in.m_invMass = acc->m_invMasses(3);
		in.m_massRelPos.setSub4(cp.getPosition(), acc->getCenterOfMassInWorld());
		vel[i].m_linear = acc->m_linearVel;
		if (acc->m_matrixIsIdentity)
		{
			vel[i].m_angular = acc->m_angularVel;
			in.m_invInertia.setZero();
			in.m_invInertia(0, 0) = acc->m_invMasses(0);
			in.m_invInertia(1, 1) = acc->m_invMasses(1);
			in.m_invInertia(2, 2) = acc->m_invMasses(2);
		}
		else
		{
			const hkRotation& coreFromWorld = acc->getCoreFromWorldMatrix();
			vel[i].m_angular._setRotatedInverseDir(coreFromWorld, acc->m_angularVel);
			hkMatrix3 scaled;
			hkVector4 m;
			const hkVector4& invMasses = acc->m_invMasses;
			m.setBroadcast(invMasses, 0); scaled.getColumn(0).setMul4(m, coreFromWorld.getColumn(0));
			m.setBroadcast(invMasses, 1); scaled.getColumn(1).setMul4(m, coreFromWorld.getColumn(1));
			m.setBroadcast(invMasses, 2); scaled.getColumn(2).setMul4(m, coreFromWorld.getColumn(2));
			in.m_invInertia.setMulInverse(scaled, coreFromWorld);
			in.m_invInertia.transpose();
		}
		acc = static_cast<hkRigidAccumulator*>(accB);
	}

	hkMatrix3 base;
	base.getColumn(0) = cp.getNormal();
	hkReal smaller = hkMath::fabs(cp.getNormal()(0));
	const hkReal y = hkMath::fabs(cp.getNormal()(1));
	const hkReal z = hkMath::fabs(cp.getNormal()(2));
	int a = 1;
	int b = 0;
	int c = 2;
	if (y < smaller)
	{
		a = 0;
		b = 1;
		smaller = y;
	}
	if (z < smaller)
	{
		c = b;
		b = 2;
	}
	hkVector4& perp = base.getColumn(1);
	perp(b) = 0.0f;
	perp(3) = 0.0f;
	const hkVector4& normal = cp.getNormal();
	perp(a) = normal(c);
	perp(c) = -normal(a);
	perp.normalize3();
	base.getColumn(2).setCross(cp.getNormal(), perp);
	hkSimpleConstraintInfo info;
	hkSimpleConstraintUtil_InitInfo(init[0], init[1], base, info);
	output.m_impulse = hkSimpleConstraintUtil_Collide(info, params, vel[0], vel[1]);

	hkRigidAccumulator* rA = static_cast<hkRigidAccumulator*>(accA);
	hkRigidAccumulator* rB = static_cast<hkRigidAccumulator*>(accB);
	rA->m_linearVel = vel[0].m_linear;
	bodyA->getRigidMotion()->m_linearVelocity = vel[0].m_linear;
	bodyA->getRigidMotion()->m_angularVelocity = vel[0].m_angular;
	rB->m_linearVel = vel[1].m_linear;
	bodyB->getRigidMotion()->m_linearVelocity = vel[1].m_linear;
	bodyB->getRigidMotion()->m_angularVelocity = vel[1].m_angular;

	acc = rA;
	for (int j = 0; j < 2; j++)
	{
		if (!acc->m_matrixIsIdentity)
		{
			acc->m_angularVel._setMul3(acc->getCoreFromWorldMatrix(), vel[j].m_angular);
		}
		else
		{
			acc->m_angularVel = vel[j].m_angular;
		}
		acc = rB;
	}
}
