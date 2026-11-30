// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkconstraintsolver/hk1dBilateralConstraintBuildJacobian.obj).
// Bracket helpers. The schema records are written straight into hkConstraintQueryOut's schema stream; layouts from
// the game stores.

#include <hkconstraintsolver/accumulator/hkRigidAccumulator.h>
#include <hkconstraintsolver/constraint/bilateral/hk1dBilateralConstraint.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryOut.h>
#include <hkconstraintsolver/jacobian/hkJacobianElement.h>
#include <hkconstraintsolver/jacobian/hkJacobianSchema.h>
#include <hkconstraintsolver/solve/hkSolverResults.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F0F20 XB1.2.1 0x8280A6D0 PC1.2 0x00749150 PC1.1 0x007D7970 PC1.0 0x007D7920 XB1.0 ?.
void HK_CALL hkSetTauAndDamping(hkReal tau, hkReal damping, hkConstraintQueryOut& out)
{
	hkJacobianSetStiffnessDampingSchema* schema = reinterpret_cast<hkJacobianSetStiffnessDampingSchema*>(out.m_jacobianSchemas);
	schema->initSetStiffnessAndDamping(tau, damping);
	out.m_jacobianSchemas = schema + 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F0F50 XB1.2.1 ? PC1.2 0x00749180 PC1.1 0x007D79A0 PC1.0 0x007D7950 XB1.0 ?.
void HK_CALL hkRestoreTauAndDamping(hkConstraintQueryOut& out)
{
	hkJacobianRestoreStiffnessDampingSchema* schema = reinterpret_cast<hkJacobianRestoreStiffnessDampingSchema*>(out.m_jacobianSchemas);
	schema->initRestoreStiffnessAndDamping();
	out.m_jacobianSchemas = schema + 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F0F70 XB1.2.1 ? PC1.2 0x007491A0 PC1.1 0x007D79C0 PC1.0 0x007D7970 XB1.0 ?.
void HK_CALL hkBeginConstraints(const hkConstraintQueryIn& in, hkConstraintQueryOut& out, hkSolverResults* sr, int solverResultStriding)
{
	hkJacobianHeaderSchema* schema = reinterpret_cast<hkJacobianHeaderSchema*>(out.m_jacobianSchemas);
	schema->initHeader(in.m_bodyA, in.m_bodyB, out.m_jacobians, sr, solverResultStriding);
	out.m_jacobianSchemas = schema + 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F0EF0 XB1.2.1 ? PC1.2 0x00749120 PC1.1 0x007D7940 PC1.0 0x007D78F0 XB1.0 ?.
// Rewrites the rhs of the jacobian numJacobiansBack 1Lin2Ang
// jacobians before the write cursor.
extern "C" void HK_CALL hkReplacePreviousRhs(hkReal rhs, const hkConstraintQueryIn& in, hkConstraintQueryOut& out, int numJacobiansBack)
{
	hk1Lin2AngJacobian* jac = out.m_jacobians->as1Lin2Ang() - numJacobiansBack;
	jac->getRHS() = rhs * in.m_substepInvDeltaTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F0FB0 XB1.2.1 0x8280B008 PC1.2 0x007491E0 PC1.1 0x007D7A00 PC1.0 0x007D79B0 XB1.0 ?.
extern "C" void HK_CALL hk1dAngularVelocityMotorCommitJacobian(hk1dConstraintMotorInfo& info, const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
	hk2AngJacobian* jac = out.m_jacobians->as2Ang();
	hkJacobian1dAngularMotorSchema* schema = reinterpret_cast<hkJacobian1dAngularMotorSchema*>(out.m_jacobianSchemas);
	schema->m_maxImpulse = info.m_maxPosForce * in.m_substepDeltaTime;
	schema->m_minImpulse = info.m_maxNegForce * in.m_substepDeltaTime;
	schema->m_targetVelocity = info.m_targetVelocity;
	schema->m_onForceExceedFlags = info.m_onForceExceedFlags;
	schema->m_tau = info.m_tau;
	schema->m_damping = info.m_damping;
	schema->init1dAngularMotor();
	jac->getAngularRhs() = info.m_targetPosition * in.m_substepInvDeltaTime;
	out.m_jacobians = reinterpret_cast<hkJacobianElement*>(jac + 1);
	out.m_jacobianSchemas = schema + 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F1010 XB1.2.1 ? PC1.2 0x00749240 PC1.1 0x007D7A60 PC1.0 0x007D7A10 XB1.0 ?.
extern "C" void HK_CALL hk1dLinearVelocityMotorCommitJacobian(hk1dConstraintMotorInfo& info, const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
	hk1Lin2AngJacobian* jac = out.m_jacobians->as1Lin2Ang();
	hkJacobian1dLinearMotorSchema* schema = reinterpret_cast<hkJacobian1dLinearMotorSchema*>(out.m_jacobianSchemas);
	schema->m_maxImpulse = info.m_maxPosForce * in.m_substepDeltaTime;
	schema->m_minImpulse = info.m_maxNegForce * in.m_substepDeltaTime;
	schema->m_targetVelocity = info.m_targetVelocity;
	schema->m_onForceExceedFlags = info.m_onForceExceedFlags;
	schema->m_tau = info.m_tau;
	schema->m_damping = info.m_damping;
	schema->init1dLinearMotor();
	jac->getRHS() = info.m_targetPosition * in.m_substepInvDeltaTime;
	out.m_jacobians = reinterpret_cast<hkJacobianElement*>(jac + 1);
	out.m_jacobianSchemas = schema + 1;
}

/* core-from-world rotation of a column-major 3x3 (the rotated vector is built before the store) */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F1460 XB1.2.1 0x8280B270 PC1.2 0x00749690 PC1.1 0x007D7EB0 PC1.0 0x007D7E60 XB1.0 ?.
// One 2Ang jacobian and one friction schema per axis;
// the jacobian w components carry the effective-mass inverse and the previous step's solver data as rhs.
extern "C" void HK_CALL hk1dAngularFrictionBuildJacobian(const hk1dAngularFrictionInfo& info, const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
	hk2AngJacobian* jac = out.m_jacobians->as2Ang();
	hkJacobian1dAngularFrictionSchema* schema = reinterpret_cast<hkJacobian1dAngularFrictionSchema*>(out.m_jacobianSchemas);
	const hkVector4* axis = info.m_constrainedDofW;
	const hkSolverResults* results = info.m_lastSolverResults;
	for (int i = info.m_numFriction - 1; i >= 0; i--)
	{
		const hkRigidAccumulator* bodyA = reinterpret_cast<const hkRigidAccumulator*>(in.m_bodyA);
		const hkRigidAccumulator* bodyB = reinterpret_cast<const hkRigidAccumulator*>(in.m_bodyB);
		if (!bodyA->m_matrixIsIdentity)
		{
			jac->m_angular[0]._setRotatedDir(bodyA->getCoreFromWorldMatrix(), *axis);
		}
		else
		{
			jac->m_angular[0] = *axis;
		}
		if (bodyB->m_matrixIsIdentity)
		{
			jac->m_angular[1].setNeg4(*axis);
		}
		else
		{
			hkVector4 t;
			t.setNeg4(*axis);
			jac->m_angular[1]._setRotatedDir(bodyB->getCoreFromWorldMatrix(), t);
		}
		hkVector4 y; y.setMul4(jac->m_angular[1], jac->m_angular[1]); y.setMul4(y, bodyB->m_invMasses);
		hkVector4 x; x.setMul4(jac->m_angular[0], jac->m_angular[0]); x.setMul4(x, bodyA->m_invMasses);
		hkVector4 sum; sum.setAdd4(x, y);
		jac->getInvJacDiag() = 1.0f / (sum.horizontalAdd3() + 1.1920929e-07f);
		schema->init1dAngularFriction(info.m_maxFrictionTorque * in.m_substepDeltaTime);
		jac->getAngularRhs() = results->m_internalSolverData * in.m_substepInvDeltaTime;
		results++; schema++; axis++; jac++;
	}
	out.m_jacobians = reinterpret_cast<hkJacobianElement*>(jac);
	out.m_jacobianSchemas = schema;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F1070 XB1.2.1 0x8280A400 PC1.2 0x007492A0 PC1.1 0x007D7AC0 PC1.0 0x007D7A70 XB1.0 ?.
extern "C" void HK_CALL hk1dAngularBuildConstraintMatrixBlock(const hkVector4& direction, const hkConstraintQueryIn& in, hk2AngJacobian& jac, hk1dBilateralConstraintStatus& status)
{
	const hkRigidAccumulator* bodyA = reinterpret_cast<const hkRigidAccumulator*>(in.m_bodyA);
	const hkRigidAccumulator* bodyB = reinterpret_cast<const hkRigidAccumulator*>(in.m_bodyB);
	if (!bodyA->m_matrixIsIdentity)
	{
		hkVector4 t = direction;
		t._setRotatedDir(bodyA->getCoreFromWorldMatrix(), t);
		jac.m_angular[0] = t;
	}
	else
	{
		jac.m_angular[0] = direction;
	}
	if (bodyB->m_matrixIsIdentity)
	{
		jac.m_angular[1].setNeg4(direction);
	}
	else
	{
		hkVector4 t;
		t.setNeg4(direction);
		t._setRotatedDir(bodyB->getCoreFromWorldMatrix(), t);
		jac.m_angular[1] = t;
	}
	hkVector4 y; y.setMul4(jac.m_angular[1], jac.m_angular[1]); y.setMul4(y, bodyB->m_invMasses);
	hkVector4 x; x.setMul4(jac.m_angular[0], jac.m_angular[0]); x.setMul4(x, bodyA->m_invMasses);
	hkVector4 sum; sum.setAdd4(x, y);
	jac.getInvJacDiag() = 1.0f / (sum.horizontalAdd3() + 1.1920929e-07f);
	status.m_virtualMass = jac.getInvJacDiag();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F1190 XB1.2.1 ? PC1.2 0x007493C0 PC1.1 0x007D7BE0 PC1.0 0x007D7B90 XB1.0 ?.
extern "C" void HK_CALL hk1dLinearBuildConstraintMatrixBlock(const hkVector4& direction, const hkVector4& pivot, const hkConstraintQueryIn& in, hk1Lin2AngJacobian& jac, hk1dBilateralConstraintStatus& status)
{
	const hkRigidAccumulator* bodyA = reinterpret_cast<const hkRigidAccumulator*>(in.m_bodyA);
	const hkRigidAccumulator* bodyB = reinterpret_cast<const hkRigidAccumulator*>(in.m_bodyB);
	jac.m_linear0 = direction;
	hkVector4 armA; armA.setSub4(pivot, bodyA->m_scratch0);
	hkVector4 armB; armB.setSub4(pivot, bodyB->m_scratch0);
	hkVector4 crossA; crossA.setCross(armA, direction);
	if (!bodyA->m_matrixIsIdentity)
	{
		hkVector4 t = crossA;
		t._setRotatedDir(bodyA->getCoreFromWorldMatrix(), t);
		jac.m_angular[0] = t;
	}
	else
	{
		jac.m_angular[0] = crossA;
	}
	hkVector4 crossB; crossB.setCross(direction, armB);
	if (!bodyB->m_matrixIsIdentity)
	{
		hkVector4 t = crossB;
		t._setRotatedDir(bodyB->getCoreFromWorldMatrix(), t);
		jac.m_angular[1] = t;
	}
	else
	{
		jac.m_angular[1] = crossB;
	}
	const hkReal mass = bodyB->m_invMasses(3) + bodyA->m_invMasses(3) + 1.1920929e-07f;
	hkVector4 y; y.setMul4(jac.m_angular[1], jac.m_angular[1]); y.setMul4(y, bodyB->m_invMasses);
	hkVector4 x; x.setMul4(jac.m_angular[0], jac.m_angular[0]); x.setMul4(x, bodyA->m_invMasses);
	hkVector4 sum; sum.setAdd4(x, y);
	const hkReal denom = mass + sum.horizontalAdd3();
	jac.getUserValue() = denom;
	jac.getInvJacDiag() = 1.0f / denom;
	status.m_virtualMass = jac.getInvJacDiag();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F1310 XB1.2.1 0x8280B0F8 PC1.2 0x00749540 PC1.1 0x007D7D60 PC1.0 0x007D7D10 XB1.0 ?.
void HK_CALL hk1dAngularBilateralConstraintBuildJacobian(const hk1dAngularBilateralConstraintInfo& info, const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
	hk2AngJacobian* jac = out.m_jacobians->as2Ang();
	const hkVector4& axis = info.m_constrainedDofW; // Name src: FNV PDB
	const hkRigidAccumulator* bodyA = reinterpret_cast<const hkRigidAccumulator*>(in.m_bodyA);
	const hkRigidAccumulator* bodyB = reinterpret_cast<const hkRigidAccumulator*>(in.m_bodyB);
	if (!bodyA->m_matrixIsIdentity)
	{
		hkVector4 t = axis;
		t._setRotatedDir(bodyA->getCoreFromWorldMatrix(), t);
		jac->m_angular[0] = t;
	}
	else
	{
		jac->m_angular[0] = axis;
	}
	if (bodyB->m_matrixIsIdentity)
	{
		jac->m_angular[1].setNeg4(axis);
	}
	else
	{
		hkVector4 t;
		t.setNeg4(axis);
		t._setRotatedDir(bodyB->getCoreFromWorldMatrix(), t);
		jac->m_angular[1] = t;
	}
	hkVector4 y; y.setMul4(jac->m_angular[1], jac->m_angular[1]); y.setMul4(y, bodyB->m_invMasses);
	hkVector4 x; x.setMul4(jac->m_angular[0], jac->m_angular[0]); x.setMul4(x, bodyA->m_invMasses);
	hkVector4 sum; sum.setAdd4(x, y);
	jac->getInvJacDiag() = 1.0f / (sum.horizontalAdd3() + 1.1920929e-07f);
	const hkReal dot = info.m_perpZeroErrorAxisBinW.dot3fpu(info.m_zeroErrorAxisAinW);
	hkJacobian1dAngularSchema* schema = reinterpret_cast<hkJacobian1dAngularSchema*>(out.m_jacobianSchemas);
	schema->init1dAngular();
	out.m_jacobians = reinterpret_cast<hkJacobianElement*>(jac + 1);
	out.m_jacobianSchemas = schema + 1;
	jac->getAngularRhs() = (-dot) * in.m_substepInvDeltaTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F15F0 XB1.2.1 0x8280A7E0 PC1.2 0x00749820 PC1.1 0x007D8040 PC1.0 0x007D7FF0 XB1.0 ?.
extern "C" void HK_CALL hk1dLinearFrictionBuildJacobian(const hk1dLinearFrictionInfo& info, const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
	const hkRigidAccumulator* bodyA = reinterpret_cast<const hkRigidAccumulator*>(in.m_bodyA);
	hk1Lin2AngJacobian* jac = out.m_jacobians->as1Lin2Ang();
	const hkRigidAccumulator* bodyB = reinterpret_cast<const hkRigidAccumulator*>(in.m_bodyB);
	jac->m_linear0 = info.m_constrainedDofW;
	hkVector4 armA; armA.setSub4(info.m_pivot, bodyA->m_scratch0);
	hkVector4 armB; armB.setSub4(info.m_pivot, bodyB->m_scratch0);
	hkVector4 crossA; crossA.setCross(armA, info.m_constrainedDofW);
	if (!bodyA->m_matrixIsIdentity)
	{
		hkVector4 t = crossA;
		t._setRotatedDir(bodyA->getCoreFromWorldMatrix(), t);
		jac->m_angular[0] = t;
	}
	else
	{
		jac->m_angular[0] = crossA;
	}
	hkVector4 crossB; crossB.setCross(info.m_constrainedDofW, armB);
	if (!bodyB->m_matrixIsIdentity)
	{
		hkVector4 t = crossB;
		t._setRotatedDir(bodyB->getCoreFromWorldMatrix(), t);
		jac->m_angular[1] = t;
	}
	else
	{
		jac->m_angular[1] = crossB;
	}
	const hkReal mass = bodyB->m_invMasses(3) + bodyA->m_invMasses(3) + 1.1920929e-07f;
	hkVector4 y; y.setMul4(jac->m_angular[1], jac->m_angular[1]); y.setMul4(y, bodyB->m_invMasses);
	hkVector4 x; x.setMul4(jac->m_angular[0], jac->m_angular[0]); x.setMul4(x, bodyA->m_invMasses);
	hkVector4 sum; sum.setAdd4(x, y);
	const hkReal denom = mass + sum.horizontalAdd3();
	jac->getUserValue() = denom;
	jac->getInvJacDiag() = 1.0f / denom;
	const hkReal lastData = info.m_lastSolverResults->m_internalSolverData;
	hkJacobian1dFrictionSchema* schema = reinterpret_cast<hkJacobian1dFrictionSchema*>(out.m_jacobianSchemas);
	const hkReal maxImpulse = info.m_maxFrictionForce * in.m_substepDeltaTime;
	schema->init1dFriction(maxImpulse);
	out.m_jacobians = reinterpret_cast<hkJacobianElement*>(jac + 1);
	out.m_jacobianSchemas = schema + 1;
	jac->getRHS() = lastData * in.m_substepInvDeltaTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F1790 XB1.2.1 0x8280A998 PC1.2 0x007499C0 PC1.1 0x007D81E0 PC1.0 0x007D8190 XB1.0 ?.
void HK_CALL hk1dLinearBilateralConstraintBuildJacobian(const hk1dLinearBilateralConstraintInfo& info, const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
	const hkRigidAccumulator* bodyA = reinterpret_cast<const hkRigidAccumulator*>(in.m_bodyA);
	const hkRigidAccumulator* bodyB = reinterpret_cast<const hkRigidAccumulator*>(in.m_bodyB);
	hk1Lin2AngJacobian* jac = out.m_jacobians->as1Lin2Ang();
	hkJacobian1dBilateralSchema* schema = reinterpret_cast<hkJacobian1dBilateralSchema*>(out.m_jacobianSchemas);
	jac->m_linear0 = info.m_constrainedDofW;
	hkVector4 armA; armA.setSub4(info.m_pivotA, bodyA->m_scratch0);
	hkVector4 armB; armB.setSub4(info.m_pivotB, bodyB->m_scratch0);
	hkVector4 crossA; crossA.setCross(armA, info.m_constrainedDofW);
	if (!bodyA->m_matrixIsIdentity)
	{
		hkVector4 t = crossA;
		t._setRotatedDir(bodyA->getCoreFromWorldMatrix(), t);
		jac->m_angular[0] = t;
	}
	else
	{
		jac->m_angular[0] = crossA;
	}
	hkVector4 crossB; crossB.setCross(info.m_constrainedDofW, armB);
	if (!bodyB->m_matrixIsIdentity)
	{
		hkVector4 t = crossB;
		t._setRotatedDir(bodyB->getCoreFromWorldMatrix(), t);
		jac->m_angular[1] = t;
	}
	else
	{
		jac->m_angular[1] = crossB;
	}
	const hkReal mass = bodyB->m_invMasses(3) + bodyA->m_invMasses(3) + 1.1920929e-07f;
	hkVector4 y; y.setMul4(jac->m_angular[1], jac->m_angular[1]); y.setMul4(y, bodyB->m_invMasses);
	hkVector4 x; x.setMul4(jac->m_angular[0], jac->m_angular[0]); x.setMul4(x, bodyA->m_invMasses);
	hkVector4 sum; sum.setAdd4(x, y);
	const hkReal denom = mass + sum.horizontalAdd3();
	jac->getUserValue() = denom;
	jac->getInvJacDiag() = 1.0f / denom;
	hkVector4 diff; diff.setSub4(info.m_pivotB, info.m_pivotA);
	hkVector4 prod; prod.setMul4(diff, info.m_constrainedDofW);
	jac->getRHS() = prod.horizontalAdd3() * in.m_substepInvDeltaTime;
	schema->init1dBilateral();
	out.m_jacobians = reinterpret_cast<hkJacobianElement*>(jac + 1);
	out.m_jacobianSchemas = schema + 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F1970 XB1.2.1 0x8280AB30 PC1.2 0x00749BA0 PC1.1 0x007D83C0 PC1.0 0x007D8370 XB1.0 ?.
void HK_CALL hk1dLinearLimitBuildJacobian(const hk1dLinearLimitInfo& info, const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
	const hkRigidAccumulator* bodyA = reinterpret_cast<const hkRigidAccumulator*>(in.m_bodyA);
	hk1Lin2AngJacobian* jac = out.m_jacobians->as1Lin2Ang();
	const hkRigidAccumulator* bodyB = reinterpret_cast<const hkRigidAccumulator*>(in.m_bodyB);
	jac->m_linear0 = info.m_constrainedDofW;
	hkVector4 armA; armA.setSub4(info.m_pivotA, bodyA->m_scratch0);
	hkVector4 armB; armB.setSub4(info.m_pivotB, bodyB->m_scratch0);
	hkVector4 crossA; crossA.setCross(armA, info.m_constrainedDofW);
	if (!bodyA->m_matrixIsIdentity)
	{
		hkVector4 t = crossA;
		t._setRotatedDir(bodyA->getCoreFromWorldMatrix(), t);
		jac->m_angular[0] = t;
	}
	else
	{
		jac->m_angular[0] = crossA;
	}
	hkVector4 crossB; crossB.setCross(info.m_constrainedDofW, armB);
	if (!bodyB->m_matrixIsIdentity)
	{
		hkVector4 t = crossB;
		t._setRotatedDir(bodyB->getCoreFromWorldMatrix(), t);
		jac->m_angular[1] = t;
	}
	else
	{
		jac->m_angular[1] = crossB;
	}
	const hkReal mass = bodyB->m_invMasses(3) + bodyA->m_invMasses(3) + 1.1920929e-07f;
	hkVector4 y; y.setMul4(jac->m_angular[1], jac->m_angular[1]); y.setMul4(y, bodyB->m_invMasses);
	hkVector4 x; x.setMul4(jac->m_angular[0], jac->m_angular[0]); x.setMul4(x, bodyA->m_invMasses);
	hkVector4 sum; sum.setAdd4(x, y);
	const hkReal denom = mass + sum.horizontalAdd3();
	jac->getUserValue() = denom;
	jac->getInvJacDiag() = 1.0f / denom;
	hkVector4 diff; diff.setSub4(info.m_pivotB, info.m_pivotA);
	hkVector4 prod; prod.setMul4(diff, info.m_constrainedDofW);
	jac->getRHS() = prod.horizontalAdd3() * in.m_substepInvDeltaTime;
	const hkReal scale = -in.m_substepInvDeltaTime;
	const hkReal minRhs = scale * info.m_min;
	const hkReal maxRhs = scale * info.m_max;
	hkJacobian1dLinearLimitsSchema* schema = reinterpret_cast<hkJacobian1dLinearLimitsSchema*>(out.m_jacobianSchemas);
	schema->setType(0x0b, sizeof(hkJacobian1dLinearLimitsSchema), 3);
	schema->m_minRhs = minRhs;
	schema->m_maxRhs = maxRhs;
	out.m_jacobians = reinterpret_cast<hkJacobianElement*>(jac + 1);
	out.m_jacobianSchemas = schema + 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F1B60 XB1.2.1 0x8280ACE8 PC1.2 0x00749D90 PC1.1 0x007D85B0 PC1.0 0x007D8560 XB1.0 ?.
void HK_CALL hk1dAngularLimitBuildJacobian(const hk1dAngularLimitInfo& info, const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
	hk2AngJacobian* jac = out.m_jacobians->as2Ang();
	hkJacobian1dAngularLimitsSchema* schema = reinterpret_cast<hkJacobian1dAngularLimitsSchema*>(out.m_jacobianSchemas);
	const hkRigidAccumulator* bodyB = reinterpret_cast<const hkRigidAccumulator*>(in.m_bodyB);
	const hkRigidAccumulator* bodyA = reinterpret_cast<const hkRigidAccumulator*>(in.m_bodyA);
	const hkBool aIdentity = bodyA->m_matrixIsIdentity;
	if (!bodyA->m_matrixIsIdentity)
	{
		hkVector4 t = info.m_constrainedDofW;
		t._setRotatedDir(bodyA->getCoreFromWorldMatrix(), t);
		jac->m_angular[0] = t;
	}
	else
	{
		jac->m_angular[0] = info.m_constrainedDofW;
	}
	if (bodyB->m_matrixIsIdentity)
	{
		jac->m_angular[1].setNeg4(info.m_constrainedDofW);
	}
	else
	{
		hkVector4 t;
		t.setNeg4(info.m_constrainedDofW);
		t._setRotatedDir(bodyB->getCoreFromWorldMatrix(), t);
		jac->m_angular[1] = t;
	}
	hkVector4 y; y.setMul4(jac->m_angular[1], jac->m_angular[1]); y.setMul4(y, bodyB->m_invMasses);
	hkVector4 x; x.setMul4(jac->m_angular[0], jac->m_angular[0]); x.setMul4(x, bodyA->m_invMasses);
	hkVector4 sum; sum.setAdd4(x, y);
	jac->getInvJacDiag() = 1.0f / (sum.horizontalAdd3() + 1.1920929e-07f);
	const hkReal scale = -in.m_substepInvDeltaTime;
	const hkReal minRhs = scale * info.m_min;
	const hkReal maxRhs = scale * info.m_max;
	schema->init1dAngularLimits(minRhs, maxRhs, 0.5f);
	out.m_jacobianSchemas = schema + 1;
	out.m_jacobians = reinterpret_cast<hkJacobianElement*>(jac + 1);
	jac->getAngularRhs() = scale * info.m_computedAngle;
	jac->getInvJacDiag() = jac->getInvJacDiag() * 0.5f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F1CC0 XB1.2.1 0x8280AE68 PC1.2 0x00749EF0 PC1.1 0x007D8710 PC1.0 0x007D86C0 XB1.0 ?.
void HK_CALL hkBallSocketConstraintBuildJacobian(const hkVector4& pivotAws, const hkVector4& pivotBws, const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
	const hkRigidAccumulator* bodyA = reinterpret_cast<const hkRigidAccumulator*>(in.m_bodyA);
	const hkRigidAccumulator* bodyB = reinterpret_cast<const hkRigidAccumulator*>(in.m_bodyB);
	hk1Lin2AngJacobian* jac = out.m_jacobians->as1Lin2Ang();
	hkJacobian1dBilateralSchema* schema = reinterpret_cast<hkJacobian1dBilateralSchema*>(out.m_jacobianSchemas);
	const hkVector4* axis = &hkTransform::getIdentity().getColumn(0);
	for (int i = 2; i >= 0; i--)
	{
		jac->m_linear0 = *axis;
		hkVector4 armA; armA.setSub4(pivotAws, bodyA->m_scratch0);
		hkVector4 armB; armB.setSub4(pivotBws, bodyB->m_scratch0);
		hkVector4 crossA; crossA.setCross(armA, *axis);
		if (!bodyA->m_matrixIsIdentity)
		{
			hkVector4 t = crossA;
			t._setRotatedDir(bodyA->getCoreFromWorldMatrix(), t);
			jac->m_angular[0] = t;
		}
		else
		{
			jac->m_angular[0] = crossA;
		}
		hkVector4 crossB; crossB.setCross(*axis, armB);
		if (!bodyB->m_matrixIsIdentity)
		{
			hkVector4 t = crossB;
			t._setRotatedDir(bodyB->getCoreFromWorldMatrix(), t);
			jac->m_angular[1] = t;
		}
		else
		{
			jac->m_angular[1] = crossB;
		}
		const hkReal mass = bodyB->m_invMasses(3) + bodyA->m_invMasses(3) + 1.1920929e-07f;
		hkVector4 y; y.setMul4(jac->m_angular[1], jac->m_angular[1]); y.setMul4(y, bodyB->m_invMasses);
		hkVector4 x; x.setMul4(jac->m_angular[0], jac->m_angular[0]); x.setMul4(x, bodyA->m_invMasses);
		hkVector4 sum; sum.setAdd4(x, y);
		const hkReal denom = mass + sum.horizontalAdd3();
		jac->getUserValue() = denom;
		jac->getInvJacDiag() = 1.0f / denom;
		hkVector4 diff; diff.setSub4(pivotBws, pivotAws);
		hkVector4 prod; prod.setMul4(diff, *axis);
		jac->getRHS() = prod.horizontalAdd3() * in.m_substepInvDeltaTime;
		schema->init1dBilateral();
		schema++;
		jac++;
		axis++;
	}
	out.m_jacobians = reinterpret_cast<hkJacobianElement*>(jac);
	out.m_jacobianSchemas = schema;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008F0EE0 XB1.2.1 ? PC1.2 0x00749110 PC1.1 0x007D7930 PC1.0 0x007D78E0 XB1.0 ?.
hkJacobianElement* hk1Lin2AngJacobian::next(int numElements)
{
    return reinterpret_cast<hkJacobianElement*>(this + numElements);
}
