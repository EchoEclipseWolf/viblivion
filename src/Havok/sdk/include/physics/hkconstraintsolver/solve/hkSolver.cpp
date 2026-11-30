// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkconstraintsolver/hkSolver.obj).
// Solver entry points.

#include <hkconstraintsolver/accumulator/hkRigidAccumulator.h>
#include <hkconstraintsolver/jacobian/hkJacobianElement.h>
#include <hkconstraintsolver/jacobian/hkJacobianSchema.h>
#include <hkconstraintsolver/solve/hkSolve.h>
#include <hkconstraintsolver/solve/hkSolverInfo.h>
#include <hkconstraintsolver/solve/hkSolverResults.h>
#include <hkmath/hkMath.h>

// ---- the solver pass as the game runs it ---- Accumulator: linear velocity +0x10, angular velocity +0x20, inverse
// masses +0x30 (w = inverse mass). Jacobian w components: linear.w / angular[1].w = rhs, angular[0].w = inverse
// effective mass (for the coupled pairs angular[1].w holds the diagonal of the inverse 2x2 matrix).

namespace hkSolver
{
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReal HK_CALL getVelocity0(const hk1Lin2AngJacobian& jac, const hkRigidAccumulator& mA, const hkRigidAccumulator& mB)
	{
		hkVector4 lin; lin.setSub4(mA.m_linearVel, mB.m_linearVel); lin.mul4(jac.m_linear0);
		hkVector4 ang; ang.setMul4(mA.m_angularVel, jac.m_angular[0]);
		hkVector4 angB; angB.setMul4(mB.m_angularVel, jac.m_angular[1]);
		ang.add4(angB);
		ang.add4(lin);
		return ang.horizontalAdd3();
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL applyImpulse0(hkReal impulse, const hk1Lin2AngJacobian& jac, hkRigidAccumulator& mA, hkRigidAccumulator& mB, hkSolverElemTemp& elemTemp)
	{
		hkVector4 ia; ia.setMul4(impulse, mA.m_invMasses);
		hkVector4 ib; ib.setMul4(impulse, mB.m_invMasses);
		hkVector4 linearA; linearA.setBroadcast(ia, 3);
		hkVector4 linearB; linearB.setBroadcast(ib, 3);
		linearA.mul4(jac.m_linear0);
		linearB.mul4(jac.m_linear0);
		mA.m_linearVel.add4(linearA);
		mB.m_linearVel.sub4(linearB);
		ia.mul4(jac.m_angular[0]);
		ib.mul4(jac.m_angular[1]);
		mA.m_angularVel.add4(ia);
		mB.m_angularVel.add4(ib);
		elemTemp.m_impulseApplied += impulse;
	}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL applyAngularImpulse0(hkReal impulse, const hk2AngJacobian& jac, hkRigidAccumulator& mA, hkRigidAccumulator& mB, hkSolverElemTemp& elemTemp)
	{
		hkVector4 ia; ia.setMul4(impulse, mA.m_invMasses);
		hkVector4 ib; ib.setMul4(impulse, mB.m_invMasses);
		ia.mul4(jac.m_angular[0]);
		ib.mul4(jac.m_angular[1]);
		mA.m_angularVel.add4(ia);
		mB.m_angularVel.add4(ib);
		elemTemp.m_impulseApplied += impulse;
	}
	// Name src: TDU PDB; body from the Godfather XBE copy.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReal HK_CALL getAngularVelocity0(const hk2AngJacobian& jac, const hkRigidAccumulator& mA, const hkRigidAccumulator& mB)
	{
		hkVector4 a; a.setMul4(mA.m_angularVel, jac.m_angular[0]);
		hkVector4 b; b.setMul4(mB.m_angularVel, jac.m_angular[1]);
		a.add4(b);
		return a.horizontalAdd3();
	}

	// Rhs updates: bodies and the per-kind do/while structure of updateRHS from the Godfather XBE copies.
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL updateSingleRHS(const hkRigidAccumulator& mA, const hkRigidAccumulator& mB, hk1Lin2AngJacobian* jac)
	{
		jac->getRHS() = jac->getRHS() - getVelocity0(*jac, mA, mB);
	}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL update1AngularRHS(const hkRigidAccumulator& mA, const hkRigidAccumulator& mB, hk2AngJacobian* jac)
	{
		jac->getAngularRhs() = jac->getAngularRhs() - getAngularVelocity0(*jac, mA, mB);
	}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL updatePairRHS(const hkRigidAccumulator& mA, const hkRigidAccumulator& mB, hk1Lin2AngJacobian* jac)
	{
		const hkReal v0 = getVelocity0(jac[0], mA, mB);
		const hkReal v1 = getVelocity0(jac[1], mA, mB);
		jac[0].getRHS() = jac[0].getRHS() - v0;
		jac[1].getRHS() = jac[1].getRHS() - v1;
	}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL updateRHS(const hkSolverInfo& info, hkJacobianSchema* schemas)
	{
		hkJacobianSchema* schema = schemas;
		hkVector4* jac;
		const hkRigidAccumulator* bodyA;
		const hkRigidAccumulator* bodyB;
	nextHeader:
		{
			const hkJacobianHeaderSchema* h = static_cast<const hkJacobianHeaderSchema*>(schema);
			bodyA = h->m_bodyA;
			bodyB = h->m_bodyB;
			jac = reinterpret_cast<hkVector4*>(h->m_jacobians);
			schema = hkAddByteOffset(schema, sizeof(hkJacobianHeaderSchema));
		}
		for (;;)
		{
			switch (schema->getJacobianType())
			{
			case 1:
				goto nextHeader;
			case 5:
				updatePairRHS(*bodyA, *bodyB, reinterpret_cast<hk1Lin2AngJacobian*>(jac));
				jac += 6;
				schema = hkAddByteOffset(schema, schema->getSchemaSize());
				if (schema->getJacobianType() != 5) break;
				updatePairRHS(*bodyA, *bodyB, reinterpret_cast<hk1Lin2AngJacobian*>(jac));
				jac += 6;
				schema = hkAddByteOffset(schema, schema->getSchemaSize());
				if (schema->getJacobianType() != 6) break;
				// Fall through to the friction rows following the second pair.
			case 6:
			{
				hkJacTriple2Bil1ang* rows = reinterpret_cast<hkJacTriple2Bil1ang*>(jac);
				updatePairRHS(*bodyA, *bodyB, rows->m_bil);
				update1AngularRHS(*bodyA, *bodyB, &rows->m_ang);
				jac = hkAddByteOffset(jac, sizeof(*rows));
				schema = hkAddByteOffset(schema, schema->getSchemaSize());
				if (schema->m_schemaType == 1)
				{
					goto nextHeader;
				}
				break;
			}
			case 3:
				do
				{
					updateSingleRHS(*bodyA, *bodyB, reinterpret_cast<hk1Lin2AngJacobian*>(jac));
					jac += 3;
					schema = hkAddByteOffset(schema, schema->getSchemaSize());
				}
				while (schema->getJacobianType() == 3);
				break;
			case 4:
				do
				{
					update1AngularRHS(*bodyA, *bodyB, reinterpret_cast<hk2AngJacobian*>(jac));
					jac += 2;
					schema = hkAddByteOffset(schema, schema->getSchemaSize());
				}
				while (schema->getJacobianType() == 4);
				break;
			case 2:
				schema = hkAddByteOffset(schema, schema->getSchemaSize());
				break;
			default:
				HK_BREAKPOINT(0);
			case 0:
				return;
			}
		}
	}

	// Name src: TDU PDB; TH1 hkSolverExport::exportImpulsesAndRhs.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL exportImpulsesAndRhs(const hkSolverInfo& info, hkJacobianSchema* schemas, const hkSolverElemTemp* elemTemp)
	{
		hkJacobianSchema* s = schemas;
		const hkSolverElemTemp* imp = elemTemp;
		hkSolverResults* results;
		int stride;
		hkJacobianElement* jac;
	nextHeader:
		{
			const hkJacobianHeaderSchema* h = static_cast<const hkJacobianHeaderSchema*>(s);
			results = h->m_solverResults;
			jac = h->m_jacobians;
			stride = h->m_solverResultStriding;
			s = hkAddByteOffset(s, sizeof(hkJacobianHeaderSchema));
			if (!results)
			{
				/* nothing to export for this constraint: skip its rows */
				while (s->getSchemaType() > 1)
				{
					const hkInt8 jt = s->m_jacobianType;
					if (jt >= 3)
					{
						imp++;
						if (jt >= 5)
						{
							imp++;
							if (jt == 6)
							{
								imp++;
							}
						}
					}
					s = hkAddByteOffset(s, s->getSchemaSize());
				}
			}
		}
		for (;;)
		{
			const int type = s->m_schemaType;
			switch (type)
			{
			case 0:
				return;
			case 1:
				goto nextHeader;
			case 3:
			{
				hk1Lin2AngJacobian* j = jac->as1Lin2Ang();
				results->m_impulseApplied = imp[0].m_impulseApplied;
				results->m_internalSolverData = j[0].getRHS() * info.m_deltaTime;
				results = hkAddByteOffset(results, stride);
				results->m_impulseApplied = imp[1].m_impulseApplied;
				results->m_internalSolverData = j[1].getRHS() * info.m_deltaTime;
				results = hkAddByteOffset(results, stride);
				jac = j->next(2);
				imp += 2;
				s = hkAddByteOffset(s, sizeof(hkJacobianPairContactSchema));
				break;
			}
			case 2: case 5: case 6: case 11: case 13:
				do
				{
					hk1Lin2AngJacobian* j = jac->as1Lin2Ang();
					results->m_impulseApplied = imp[0].m_impulseApplied;
					results->m_internalSolverData = j->getRHS() * info.m_deltaTime;
					results = hkAddByteOffset(results, stride);
					jac = j->next(1);
					s = hkAddByteOffset(s, s->getSchemaSize());
					imp++;
				} while (s->m_schemaType == type);
				break;
			case 4: case 9: case 10: case 12:
				do
				{
					hk2AngJacobian* j = jac->as2Ang();
					results->m_impulseApplied = imp[0].m_impulseApplied;
					results->m_internalSolverData = j->getAngularRhs() * info.m_deltaTime;
					results = hkAddByteOffset(results, stride);
					jac = j->next(1);
					s = hkAddByteOffset(s, s->getSchemaSize());
					imp++;
				} while (s->m_schemaType == type);
				break;
			case 7:
			{
				/* the friction schemas carry their own results pointer (+4) and striding (+0x10) */
				hk1Lin2AngJacobian* j = jac->as1Lin2Ang();
				const hkJacobian2dFrictionSchema* fs = static_cast<const hkJacobian2dFrictionSchema*>(s);
				hkSolverResults* r = fs->m_solverResults;
				r->m_impulseApplied = imp[0].m_impulseApplied;
				r->m_internalSolverData = j[0].getRHS() * info.m_deltaTime;
				r = hkAddByteOffset(r, fs->m_solverResultStriding);
				r->m_impulseApplied = imp[1].m_impulseApplied;
				r->m_internalSolverData = j[1].getRHS() * info.m_deltaTime;
				jac = j->next(2);
				imp += 2;
				s = hkAddByteOffset(s, sizeof(hkJacobian2dFrictionSchema));
				break;
			}
			case 8:
			{
				hkJacTriple2Bil1ang* rows = reinterpret_cast<hkJacTriple2Bil1ang*>(jac);
				const hkJacobian3dFrictionSchema* fs = static_cast<const hkJacobian3dFrictionSchema*>(s);
				hkSolverResults* r = fs->m_solverResults;
				r->m_impulseApplied = imp[0].m_impulseApplied;
				r->m_internalSolverData = rows->m_bil[0].getRHS() * info.m_deltaTime;
				r = hkAddByteOffset(r, fs->m_solverResultStriding);
				r->m_impulseApplied = imp[1].m_impulseApplied;
				r->m_internalSolverData = rows->m_bil[1].getRHS() * info.m_deltaTime;
				r = hkAddByteOffset(r, fs->m_solverResultStriding);
				r->m_impulseApplied = imp[2].m_impulseApplied;
				r->m_internalSolverData = rows->m_ang.getAngularRhs() * info.m_deltaTime;
				jac = rows->m_ang.next(1);
				imp += 3;
				s = hkAddByteOffset(s, sizeof(hkJacobian3dFrictionSchema));
				break;
			}
			case 14: case 15: case 16:
				s = hkAddByteOffset(s, s->getSchemaSize());
				break;
			}
		}
	}

	/* adds a velocity to every rigid accumulator (type 0); type 1 is skipped, type 2 ends the list */
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL applyVelField(const hkSolverInfo& info, const hkVector4& velField, hkVelocityAccumulator* accumulators)
	{
		hkVelocityAccumulator* acc = accumulators;
		for (;;)
		{
			switch (acc->m_type)
			{
			case hkVelocityAccumulator::HK_RIGID_BODY:
				do
				{
					hkRigidAccumulator* a = static_cast<hkRigidAccumulator*>(acc);
					a->m_linearVel.add4(velField);
					acc = hkAddByteOffset(acc, sizeof(hkRigidAccumulator));
				}
				while (acc->m_type == hkVelocityAccumulator::HK_RIGID_BODY);
				break;
			case hkVelocityAccumulator::HK_KEYFRAMED_RIGID_BODY:
				acc = hkAddByteOffset(acc, sizeof(hkRigidAccumulator));
				break;
			case hkVelocityAccumulator::HK_END:
				return;
			default:
				HK_BREAKPOINT(0);
			}
		}
	}
	// Name src: TDU PDB; Godfather map has the 3.0 copy.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL integrateVelocitiesFirst(const hkSolverInfo& info, hkVelocityAccumulator* accumulators)
	{
		hkVelocityAccumulator* acc = accumulators;
		for (;;)
		{
			switch (acc->m_type)
			{
			case hkVelocityAccumulator::HK_RIGID_BODY:
				do
				{
					hkRigidAccumulator* a = static_cast<hkRigidAccumulator*>(acc);
					a->m_scratch1.setZero4();
					a->m_scratch0.setZero4();
					const hkSolverInfo::DeactivationInfo& di = info.m_deactivationInfo[a->m_deactivationClass];
					hkVector4 scaledVelocity;
					hkVector4 angular;
					scaledVelocity.setAbs4(a->m_linearVel);
					angular.setAbs4(a->m_angularVel);
					scaledVelocity.mul4(hkSimdReal(di.m_linearVelocityThresholdInv));
					angular.mul4(hkSimdReal(di.m_angularVelocityThresholdInv));
					scaledVelocity.add4(angular);
					hkVector4 one; one.setAll(info.m_one);
					if ((one.compareLessThan4(scaledVelocity) & HK_VECTOR3_COMPARE_MASK_XYZ) == 0)
					{
						hkVector4 sleep; sleep.setAll(di.m_relativeSleepVelocityThreshold);
						if ((sleep.compareLessThan4(scaledVelocity) & HK_VECTOR3_COMPARE_MASK_XYZ) == 0)
						{
							if (a->m_deactivationCounter > 0)
							{
								a->m_deactivationCounter--;
							}
							a->m_angularVel.setZero4();
							a->m_linearVel.setZero4();
							goto next;
						}
						a->m_angularVel.mul4(hkSimdReal(di.m_slowObjectVelocityMultiplier));
						a->m_linearVel.mul4(hkSimdReal(di.m_slowObjectVelocityMultiplier));
					}
					a->m_deactivationCounter = di.m_stepsToDeactivate;
					a->m_scratch1.add4(a->m_angularVel);
					a->m_scratch0.add4(a->m_linearVel);
				next:
					acc = hkAddByteOffset(acc, sizeof(hkRigidAccumulator));
				}
				while (acc->m_type == hkVelocityAccumulator::HK_RIGID_BODY);
				break;
			case hkVelocityAccumulator::HK_KEYFRAMED_RIGID_BODY:
				acc = hkAddByteOffset(acc, sizeof(hkRigidAccumulator));
				break;
			case hkVelocityAccumulator::HK_END:
				return;
			}
		}
	}
	// Name src: TDU PDB; Godfather map has the 3.0 copy.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL integrateVelocities(const hkSolverInfo& info, hkVelocityAccumulator* accumulators)
	{
		hkVelocityAccumulator* acc = accumulators;
		for (;;)
		{
			switch (acc->m_type)
			{
			case hkVelocityAccumulator::HK_RIGID_BODY:
				do
				{
					hkRigidAccumulator* a = static_cast<hkRigidAccumulator*>(acc);
					const hkSolverInfo::DeactivationInfo& di = info.m_deactivationInfo[a->m_deactivationClass];
					hkVector4 scaledVelocity;
					hkVector4 angular;
					scaledVelocity.setAbs4(a->m_linearVel);
					angular.setAbs4(a->m_angularVel);
					scaledVelocity.mul4(hkSimdReal(di.m_linearVelocityThresholdInv));
					angular.mul4(hkSimdReal(di.m_angularVelocityThresholdInv));
					scaledVelocity.add4(angular);
					hkVector4 one; one.setAll(info.m_one);
					if ((one.compareLessThan4(scaledVelocity) & HK_VECTOR3_COMPARE_MASK_XYZ) == 0)
					{
						hkVector4 sleep; sleep.setAll(di.m_relativeSleepVelocityThreshold);
						if ((sleep.compareLessThan4(scaledVelocity) & HK_VECTOR3_COMPARE_MASK_XYZ) == 0)
						{
							if (a->m_deactivationCounter > 0)
							{
								a->m_deactivationCounter--;
							}
							a->m_angularVel.setZero4();
							a->m_linearVel.setZero4();
							goto next;
						}
						a->m_angularVel.mul4(hkSimdReal(di.m_slowObjectVelocityMultiplier));
						a->m_linearVel.mul4(hkSimdReal(di.m_slowObjectVelocityMultiplier));
					}
					a->m_deactivationCounter = di.m_stepsToDeactivate;
					a->m_scratch1.add4(a->m_angularVel);
					a->m_scratch0.add4(a->m_linearVel);
				next:
					acc = hkAddByteOffset(acc, sizeof(hkRigidAccumulator));
				}
				while (acc->m_type == hkVelocityAccumulator::HK_RIGID_BODY);
				break;
			case hkVelocityAccumulator::HK_KEYFRAMED_RIGID_BODY:
				acc = hkAddByteOffset(acc, sizeof(hkRigidAccumulator));
				break;
			case hkVelocityAccumulator::HK_END:
				return;
			}
		}
	}

	// Per-schema solvers. Each takes the schema, its jacobian rows, both accumulators, the schema's element temps and an
	// additional hkSolverElemTemp*&. Bodies: the cases of the game stepJacobian.
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL solveSingleContact(const hkSolverInfo& info, const hkJacobianSingleContactSchema& schema, const hk1Lin2AngJacobian* jac, hkRigidAccumulator& mA, hkRigidAccumulator& mB, hkSolverElemTemp* elemTemp, hkSolverElemTemp*& elemTempOut)
	{
		/* contact: push only */
		const float r = jac->getRHS() * info.m_tau - getVelocity0(*jac, mA, mB) * info.m_damping;
		if (r > 0.0f)
		{
			const float x = r * jac->getInvJacDiag();
			applyImpulse0(x, *jac, mA, mB, elemTemp[0]);
		}
		elemTempOut = elemTemp + 1;
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL solvePairContact(const hkSolverInfo& info, const hkJacobianPairContactSchema& schema, const hk1Lin2AngJacobian* jac, hkRigidAccumulator& mA, hkRigidAccumulator& mB, hkSolverElemTemp* elemTemp, hkSolverElemTemp*& elemTempOut)
	{
		/* coupled contact pair, inverse 2x2 mass matrix: diagonal in the user values, off-diagonal in the schema */
		const hk1Lin2AngJacobian* jac1 = jac + 1;
		const float v0 = getVelocity0(*jac, mA, mB);
		const float v1 = getVelocity0(*jac1, mA, mB);
		const float r0 = jac->getRHS() * info.m_tau - v0 * info.m_damping;
		const float r1 = jac1->getRHS() * info.m_tau - v1 * info.m_damping;
		const float x0 = r0 * jac->getUserValue() + r1 * schema.m_invJac01;
		const float x1 = r1 * jac1->getUserValue() + r0 * schema.m_invJac01;
		const float s0 = r0 * jac->getInvJacDiag();
		const float s1 = r1 * jac1->getInvJacDiag();

		float secondImpulse;
		if (x0 > 0.0f && x1 > 0.0f)
		{
			applyImpulse0(x0, *jac, mA, mB, elemTemp[0]);
			secondImpulse = x1;
		}
		else if (!(x0 > 0.0f) && !(s1 <= 0.0f))
		{
			secondImpulse = s1;
		}
		else
		{
			if (s0 > 0.0f)
			{
				applyImpulse0(s0, *jac, mA, mB, elemTemp[0]);
			}
			elemTempOut = elemTemp + 2;
			return;
		}
		applyImpulse0(secondImpulse, *jac1, mA, mB, elemTemp[1]);
		elemTempOut = elemTemp + 2;
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL solve2dFriction(const hkSolverInfo& info, const hkJacobian2dFrictionSchema& schema, hk1Lin2AngJacobian* jac, hkRigidAccumulator& mA, hkRigidAccumulator& mB, hkSolverElemTemp* elemTemp, hkSolverElemTemp*& elemTempOut)
	{
		/* 2d friction, coupled; clamped to a circle of radius max */
		hk1Lin2AngJacobian* jac1 = jac + 1;
		const float v0 = getVelocity0(*jac, mA, mB);
		const float v1 = getVelocity0(*jac1, mA, mB);
		const float r0 = jac->getRHS() * info.m_frictionTau - v0 * info.m_damping;
		const float r1 = jac1->getRHS() * info.m_frictionTau - v1 * info.m_damping;
		const float maxImpulse = schema.m_maxImpulse;
		const float maxSq = maxImpulse * maxImpulse;
		float x0 = r0 * jac->getUserValue() + r1 * schema.m_invJac01;
		float x1 = r1 * jac1->getUserValue() + r0 * schema.m_invJac01;
		const float lenSq = x0 * x0 + x1 * x1;
		if (lenSq > maxSq)
		{
			const float f = hkMath::sqrt(maxSq / lenSq);
			x0 *= f;
			x1 *= f;
			jac->getRHS() *= f;
			jac1->getRHS() *= f;
		}
		applyImpulse0(x0, *jac, mA, mB, elemTemp[0]);
		applyImpulse0(x1, *jac1, mA, mB, elemTemp[1]);
		elemTempOut = elemTemp + 2;
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL solve3dFriction(const hkSolverInfo& info, const hkJacobian3dFrictionSchema& schema, hkJacTriple2Bil1ang* jac, hkRigidAccumulator& mA, hkRigidAccumulator& mB, hkSolverElemTemp* elemTemp, hkSolverElemTemp*& elemTempOut)
	{
		/* 2d friction plus angular friction about the normal, clamped together to a sphere of radius max */
		hk1Lin2AngJacobian* jac0 = &jac->m_bil[0];
		hk1Lin2AngJacobian* jac1 = &jac->m_bil[1];
		hk2AngJacobian* jac2 = &jac->m_ang;
		const float maxImpulse = schema.m_maxImpulse;
		const float v0 = getVelocity0(*jac0, mA, mB);
		const float v1 = getVelocity0(*jac1, mA, mB);
		const float v2 = getAngularVelocity0(*jac2, mA, mB);
		float x2 = (jac2->getAngularRhs() * info.m_frictionTau - v2 * info.m_damping) * jac2->getInvJacDiag();
		const float r0 = jac0->getRHS() * info.m_frictionTau - v0 * info.m_damping;
		const float r1 = jac1->getRHS() * info.m_frictionTau - v1 * info.m_damping;
		float x0 = r0 * jac0->getUserValue() + r1 * schema.m_invJac01;
		float x1 = r1 * jac1->getUserValue() + r0 * schema.m_invJac01;
		const float lenSq = x2 * x2 + x1 * x1 + x0 * x0;
		if (lenSq > maxImpulse * maxImpulse)
		{
			const float f = schema.m_maxImpulse / hkMath::sqrt(lenSq);
			x0 *= f;
			x1 *= f;
			x2 *= f;
			jac0->getRHS() *= f;
			jac1->getRHS() *= f;
			jac2->getAngularRhs() *= f;
		}
		x2 *= schema.m_contactRadius;
		applyImpulse0(x0, *jac0, mA, mB, elemTemp[0]);
		applyImpulse0(x1, *jac1, mA, mB, elemTemp[1]);
		applyAngularImpulse0(x2, *jac2, mA, mB, elemTemp[2]);
		elemTempOut = elemTemp + 3;
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL solve1dAngFriction(const hkSolverInfo& info, const hkJacobian1dAngularFrictionSchema& schema, hk2AngJacobian* jac, hkRigidAccumulator& mA, hkRigidAccumulator& mB, hkSolverElemTemp* elemTemp, hkSolverElemTemp*& elemTempOut)
	{
		/* angular friction, |impulse| <= max (the rhs scaled along) */
		const float maxImpulse = schema.m_maxImpulse;
		float x = (jac->getAngularRhs() * info.m_frictionTau - getAngularVelocity0(*jac, mA, mB) * info.m_damping) * jac->getInvJacDiag();
		const float ax = hkMath::fabs(x);
		if (ax > maxImpulse)
		{
			const float f = maxImpulse / ax;
			x *= f;
			jac->getAngularRhs() *= f;
		}
		applyAngularImpulse0(x, *jac, mA, mB, elemTemp[0]);
		elemTempOut = elemTemp + 1;
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL solve1dAngLimits(const hkSolverInfo& info, const hkJacobian1dAngularLimitsSchema& schema, const hk2AngJacobian* jac, hkRigidAccumulator& mA, hkRigidAccumulator& mB, hkSolverElemTemp* elemTemp, hkSolverElemTemp*& elemTempOut)
	{
		/* angular limit: push back in at the min side, pull back in at the max side */
		const float vd = getAngularVelocity0(*jac, mA, mB) * info.m_damping;
		const float lo = (jac->getAngularRhs() - schema.m_minRhs) * schema.m_tau - vd;
		if (lo > 0.0f)
		{
			applyAngularImpulse0(lo * jac->getInvJacDiag(), *jac, mA, mB, elemTemp[0]);
		}
		else
		{
			const float hi = (jac->getAngularRhs() - schema.m_maxRhs) * schema.m_tau - vd;
			if (hi < 0.0f)
			{
				applyAngularImpulse0(hi * jac->getInvJacDiag(), *jac, mA, mB, elemTemp[0]);
			}
		}
		elemTempOut = elemTemp + 1;
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL solve1dAngularMotor(const hkSolverInfo& info, const hkJacobian1dAngularMotorSchema& schema, hk2AngJacobian* jac, hkRigidAccumulator& mA, hkRigidAccumulator& mB, hkSolverElemTemp* elemTemp, hkSolverElemTemp*& elemTempOut)
	{
		/* Scale the accumulated angular RHS when an impulse exceeds a limit and the force-exceed flags are set. */
		float& rhs = jac->getAngularRhs();
		const float v = getAngularVelocity0(*jac, mA, mB);
		float a = schema.m_targetVelocity + rhs;
		float x = (a * schema.m_tau - v * schema.m_damping) * jac->getInvJacDiag();
		if (x > schema.m_maxImpulse)
		{
			if (schema.m_onForceExceedFlags)
			{
				const float scale = schema.m_maxImpulse / x;
				a *= scale;
			}
			x = schema.m_maxImpulse;
		}
		else if (x < schema.m_minImpulse)
		{
			if (schema.m_onForceExceedFlags)
			{
				const float scale = schema.m_minImpulse / x;
				a *= scale;
			}
			x = schema.m_minImpulse;
		}
		rhs = a;
		applyAngularImpulse0(x, *jac, mA, mB, elemTemp[0]);
		elemTempOut = elemTemp + 1;
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL solve1dAngular(const hkSolverInfo& info, const hkJacobian1dBilateralSchema& schema, const hk2AngJacobian* jac, hkRigidAccumulator& mA, hkRigidAccumulator& mB, hkSolverElemTemp* elemTemp, hkSolverElemTemp*& elemTempOut)
	{
		const float x = (jac->getAngularRhs() * info.m_tau - getAngularVelocity0(*jac, mA, mB) * info.m_damping) * jac->getInvJacDiag();
		applyAngularImpulse0(x, *jac, mA, mB, elemTemp[0]);
		elemTempOut = elemTemp + 1;
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL solve1dBilateral(const hkSolverInfo& info, const hkJacobian1dBilateralSchema& schema, const hk1Lin2AngJacobian* jac, hkRigidAccumulator& mA, hkRigidAccumulator& mB, hkSolverElemTemp* elemTemp, hkSolverElemTemp*& elemTempOut)
	{
		const float x = (jac->getRHS() * info.m_tau - getVelocity0(*jac, mA, mB) * info.m_damping) * jac->getInvJacDiag();
		applyImpulse0(x, *jac, mA, mB, elemTemp[0]);
		elemTempOut = elemTemp + 1;
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL solve1dFriction(const hkSolverInfo& info, const hkJacobian1dFrictionSchema& schema, hk1Lin2AngJacobian* jac, hkRigidAccumulator& mA, hkRigidAccumulator& mB, hkSolverElemTemp* elemTemp, hkSolverElemTemp*& elemTempOut)
	{
		/* linear friction, |impulse| <= max (the rhs scaled along) */
		const float maxImpulse = schema.m_maxImpulse;
		float x = (jac->getRHS() * info.m_tau - getVelocity0(*jac, mA, mB) * info.m_damping) * jac->getInvJacDiag();
		const float ax = hkMath::fabs(x);
		if (ax > maxImpulse)
		{
			const float f = maxImpulse / ax;
			x *= f;
			jac->getRHS() *= f;
		}
		applyImpulse0(x, *jac, mA, mB, elemTemp[0]);
		elemTempOut = elemTemp + 1;
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL solve1dLinLimits(const hkSolverInfo& info, const hkJacobian1dLinearLimitsSchema& schema, const hk1Lin2AngJacobian* jac, hkRigidAccumulator& mA, hkRigidAccumulator& mB, hkSolverElemTemp* elemTemp, hkSolverElemTemp*& elemTempOut)
	{
		/* linear limit: push back in at the min side, pull back in at the max side */
		const float vd = getVelocity0(*jac, mA, mB) * info.m_damping;
		const float lo = (jac->getRHS() - schema.m_minRhs) * info.m_tau - vd;
		if (lo > 0.0f)
		{
			applyImpulse0(lo * jac->getInvJacDiag(), *jac, mA, mB, elemTemp[0]);
		}
		const float hi = (jac->getRHS() - schema.m_maxRhs) * info.m_tau - vd;
		if (hi < 0.0f)
		{
			applyImpulse0(hi * jac->getInvJacDiag(), *jac, mA, mB, elemTemp[0]);
		}
		elemTempOut = elemTemp + 1;
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL solve1dLinearMotor(const hkSolverInfo& info, const hkJacobian1dLinearMotorSchema& schema, hk1Lin2AngJacobian* jac, hkRigidAccumulator& mA, hkRigidAccumulator& mB, hkSolverElemTemp* elemTemp, hkSolverElemTemp*& elemTempOut)
	{
		/* Scale the accumulated linear RHS when an impulse exceeds a limit and the force-exceed flags are set. */
		float& rhs = jac->getRHS();
		const float v = getVelocity0(*jac, mA, mB);
		float a = schema.m_targetVelocity + rhs;
		float x = (a * schema.m_tau - v * schema.m_damping) * jac->getInvJacDiag();
		if (x > schema.m_maxImpulse)
		{
			if (schema.m_onForceExceedFlags)
			{
				a *= schema.m_maxImpulse / x;
			}
			x = schema.m_maxImpulse;
		}
		else if (x < schema.m_minImpulse)
		{
			if (schema.m_onForceExceedFlags)
			{
				a *= schema.m_minImpulse / x;
			}
			x = schema.m_minImpulse;
		}
		rhs = a;
		applyImpulse0(x, *jac, mA, mB, elemTemp[0]);
		elemTempOut = elemTemp + 1;
	}

	/* one pass over the schema stream; the stiffness schemas (15/16) write tau/damping into info itself */
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE int HK_CALL stepJacobian(hkSolverInfo& info, hkJacobianSchema* schemas, hkSolverElemTemp* elemTemp)
	{
		float tauSave = info.m_tau;
		float dampingSave = info.m_damping;
		hkJacobianSchema* schema = schemas;
		hkJacobianElement* jac;
		hkRigidAccumulator* bodyA;
		hkRigidAccumulator* bodyB;
		hkSolverElemTemp* imp = elemTemp;
		/* the stream starts with a header: it is read before the first dispatch, and every later header jumps back here */
	nextHeader:
		{
			const hkJacobianHeaderSchema* h = static_cast<const hkJacobianHeaderSchema*>(schema);
			bodyA = const_cast<hkRigidAccumulator*>(h->m_bodyA);
			bodyB = const_cast<hkRigidAccumulator*>(h->m_bodyB);
			jac = h->m_jacobians;
			schema = hkAddByteOffset(schema, sizeof(hkJacobianHeaderSchema));
		}
		for (;;)
		{
			const int type = schema->m_schemaType;
			switch (type)
			{
			case 1:
				goto nextHeader;
			case 3:
			// Godfather XBE stepJacobian and the game: pair body, cmp 3 into a second pair body, cmp 8 falling into case 8.
				solvePairContact(info, *static_cast<const hkJacobianPairContactSchema*>(schema), jac->as1Lin2Ang(), *bodyA, *bodyB, imp, imp);
				schema = hkAddByteOffset(schema, sizeof(hkJacobianPairContactSchema));
				jac = hkAddByteOffset(jac, 2 * sizeof(hk1Lin2AngJacobian));
				if (schema->m_schemaType != 3) break;
				solvePairContact(info, *static_cast<const hkJacobianPairContactSchema*>(schema), jac->as1Lin2Ang(), *bodyA, *bodyB, imp, imp);
				schema = hkAddByteOffset(schema, sizeof(hkJacobianPairContactSchema));
				jac = hkAddByteOffset(jac, 2 * sizeof(hk1Lin2AngJacobian));
				if (schema->m_schemaType != 8) break;
				// Fall through to the friction rows following the second pair.
			case 8:
				solve3dFriction(info, *static_cast<const hkJacobian3dFrictionSchema*>(schema), reinterpret_cast<hkJacTriple2Bil1ang*>(jac), *bodyA, *bodyB, imp, imp);
				jac = hkAddByteOffset(jac, sizeof(hkJacTriple2Bil1ang));
				schema = hkAddByteOffset(schema, sizeof(hkJacobian3dFrictionSchema));
				if (schema->m_schemaType == 1)
				{
					goto nextHeader;
				}
				break;
			case 7:
				solve2dFriction(info, *static_cast<const hkJacobian2dFrictionSchema*>(schema), jac->as1Lin2Ang(), *bodyA, *bodyB, imp, imp);
				jac = hkAddByteOffset(jac, 2 * sizeof(hk1Lin2AngJacobian));
				schema = hkAddByteOffset(schema, sizeof(hkJacobian2dFrictionSchema));
				if (schema->m_schemaType == 1)
				{
					goto nextHeader;
				}
				break;
			case 2:
				do
				{
					solveSingleContact(info, *static_cast<const hkJacobianSingleContactSchema*>(schema), jac->as1Lin2Ang(), *bodyA, *bodyB, imp, imp);
					schema = hkAddByteOffset(schema, sizeof(hkJacobianSingleContactSchema));
					jac = hkAddByteOffset(jac, sizeof(hk1Lin2AngJacobian));
				}
				while (schema->m_schemaType == 2);
				break;
			case 9:
				do
				{
					solve1dAngFriction(info, *static_cast<const hkJacobian1dAngularFrictionSchema*>(schema), jac->as2Ang(), *bodyA, *bodyB, imp, imp);
					jac = hkAddByteOffset(jac, sizeof(hk2AngJacobian));
					schema = hkAddByteOffset(schema, sizeof(hkJacobian1dAngularFrictionSchema));
				}
				while (schema->m_schemaType == 9);
				break;
			case 10:
				do
				{
					solve1dAngLimits(info, *static_cast<const hkJacobian1dAngularLimitsSchema*>(schema), jac->as2Ang(), *bodyA, *bodyB, imp, imp);
					jac = hkAddByteOffset(jac, sizeof(hk2AngJacobian));
					schema = hkAddByteOffset(schema, sizeof(hkJacobian1dAngularLimitsSchema));
				}
				while (schema->m_schemaType == 10);
				break;
			case 4:
				do
				{
					solve1dAngularMotor(info, *static_cast<const hkJacobian1dAngularMotorSchema*>(schema), jac->as2Ang(), *bodyA, *bodyB, imp, imp);
					jac = hkAddByteOffset(jac, sizeof(hk2AngJacobian));
					schema = hkAddByteOffset(schema, sizeof(hkJacobian1dAngularMotorSchema));
				}
				while (schema->m_schemaType == 4);
				break;
			case 12:
				do
				{
					solve1dAngular(info, *static_cast<const hkJacobian1dBilateralSchema*>(schema), jac->as2Ang(), *bodyA, *bodyB, imp, imp);
					jac = hkAddByteOffset(jac, sizeof(hk2AngJacobian));
					schema = hkAddByteOffset(schema, sizeof(hkJacobian1dAngularSchema));
				}
				while (schema->m_schemaType == 12);
				break;
			case 13:
				do
				{
					solve1dBilateral(info, *static_cast<const hkJacobian1dBilateralSchema*>(schema), jac->as1Lin2Ang(), *bodyA, *bodyB, imp, imp);
					jac = hkAddByteOffset(jac, sizeof(hk1Lin2AngJacobian));
					schema = hkAddByteOffset(schema, sizeof(hkJacobian1dBilateralSchema));
				}
				while (schema->m_schemaType == 13);
				break;
			case 6:
				do
				{
					solve1dFriction(info, *static_cast<const hkJacobian1dFrictionSchema*>(schema), jac->as1Lin2Ang(), *bodyA, *bodyB, imp, imp);
					jac = hkAddByteOffset(jac, sizeof(hk1Lin2AngJacobian));
					schema = hkAddByteOffset(schema, sizeof(hkJacobian1dFrictionSchema));
				}
				while (schema->m_schemaType == 6);
				break;
			case 11:
				do
				{
					solve1dLinLimits(info, *static_cast<const hkJacobian1dLinearLimitsSchema*>(schema), jac->as1Lin2Ang(), *bodyA, *bodyB, imp, imp);
					jac = jac->as1Lin2Ang()->next(1);
					schema = hkAddByteOffset(schema, sizeof(hkJacobian1dLinearLimitsSchema));
				}
				while (schema->m_schemaType == 11);
				break;
			case 5:
				do
				{
					solve1dLinearMotor(info, *static_cast<const hkJacobian1dLinearMotorSchema*>(schema), jac->as1Lin2Ang(), *bodyA, *bodyB, imp, imp);
					jac = jac->as1Lin2Ang()->next(1);
					schema = hkAddByteOffset(schema, sizeof(hkJacobian1dLinearMotorSchema));
				}
				while (schema->m_schemaType == 5);
				break;
			case 15:
				dampingSave = info.m_damping;
				tauSave = info.m_tau;
				info.m_damping = static_cast<const hkJacobianSetStiffnessDampingSchema*>(schema)->m_damping;
				info.m_tau = static_cast<const hkJacobianSetStiffnessDampingSchema*>(schema)->m_tau;
				schema = hkAddByteOffset(schema, sizeof(hkJacobianSetStiffnessDampingSchema));
				break;
			case 16:
				info.m_tau = tauSave;
				info.m_damping = dampingSave;
				schema = hkAddByteOffset(schema, sizeof(hkJacobianRestoreStiffnessDampingSchema));
				break;
			case 14:
			{
				/* user callback: func(jacobians, schema data) */
				typedef void (HK_CALL *SchemaFunc)(hkJacobianElement* jacobians, void* data);
				SchemaFunc func = *reinterpret_cast<SchemaFunc*>(hkAddByteOffset(schema, 4));
				func(jac, hkAddByteOffset(schema, 8));
				schema = hkAddByteOffset(schema, schema->getSchemaSize());
				break;
			}
			default:
				HK_BREAKPOINT(0);
			case 0:
				return type;
			}
		}
	}

	// The substep loop.
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL solve(hkSolverInfo& info, hkJacobianSchema* schemas, hkVelocityAccumulator* accumulators, hkSolverElemTemp* elemTemp)
	{
		for (int step = 0; step < info.m_numSteps; step++)
		{
			applyVelField(info, info.m_globalAccelerationPerSubStep, accumulators);

			stepJacobian(info, schemas, elemTemp);

			/* deactivation: slow bodies are damped, resting ones stopped; the velocities of the moving ones are summed */
			if (step == 0)
			{
				integrateVelocitiesFirst(info, accumulators);
			}
			else
			{
				integrateVelocities(info, accumulators);
			}

			updateRHS(info, schemas);
		}


		exportImpulsesAndRhs(info, schemas, elemTemp);
	}
}

// Name src: OR PDB. One solver pass over the schema stream: each opcode updates the accumulators of its.
// FUNCTION PC1.2.1 0x009202A0 XB1.2.1 0x82847640 PC1.2 0x00778590 PC1.1 0x00818B90 PC1.0 0x00818B30 XB1.0 ?.
// One solver pass over the schema stream: each opcode updates the accumulators of its
// header's bodies with the clamped impulse of its rows (sequential impulses, accumulated in elemTemp).
extern "C" int HK_CALL hkSolveStepJacobians(const hkSolverInfo& info, hkJacobianSchema* schemas, hkVelocityAccumulator* accumulators, hkSolverElemTemp* elemTemp)
{
	return hkSolver::stepJacobian(const_cast<hkSolverInfo&>(info), schemas, elemTemp);
}

extern "C" bool processFlyingColors(int component);
/* set once the solver keycode component (0) has been validated */
// GLOBAL PC1.2.1 0x00BA84F8 XB1.2.1 ? PC1.2 0x00B9CEF8 PC1.1 0x00B6868C PC1.0 0x00B4EA0C XB1.0 ?. Name src: OR PDB
bool HK_flyingcolors_solver;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00921A40 XB1.2.1 0x828488A0 PC1.2 0x00779D30 PC1.1 0x0081A330 PC1.0 0x0081A2D0 XB1.0 ?.
// Runs one solver pass per substep;
// returns 1 so the caller integrates the accumulators into the motions.
extern "C" int HK_CALL hkSolveConstraints(const hkSolverInfo& info, hkJacobianSchema* schemas, hkVelocityAccumulator* accumulators, hkSolverElemTemp* elemTemp)
{
	if (!HK_flyingcolors_solver && !(HK_flyingcolors_solver = processFlyingColors(0)))
	{
		return 0;
	}
	hkSolver::solve(const_cast<hkSolverInfo&>(info), schemas, accumulators, elemTemp);
	return 1;
}

struct hkSolverInfo;

// Matching notes:
// * Rows store the *violating* (negative) part: `(0.0f < v) ? 0.0f : v`.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091FF70 XB1.2.1 ? PC1.2 0x00778260 PC1.1 0x00818860 PC1.0 0x00818800 XB1.0 ?.
extern "C" int HK_CALL hkSolveGetToiViolatingConstraintVelocity(
    hkSolverInfo&, const hkJacobianSchema* schemas,
    int maxNumVelocities, hkReal* velocitiesOut)
{
    const hkJacobianHeaderSchema* header = static_cast<const hkJacobianHeaderSchema*>(schemas);
    const hk1Lin2AngJacobian* jacobian = reinterpret_cast<const hk1Lin2AngJacobian*>(header->m_jacobians);
    const hkRigidAccumulator* bodyA = header->m_bodyA;
    const hkRigidAccumulator* bodyB = header->m_bodyB;
    int numVelocities = 0;
    const hkJacobianSchema* schema = reinterpret_cast<const hkJacobianSchema*>(header + 1);
    int oneRowLimit = 1;
    int twoRowLimit = 2;

    for (;;)
    {
        const int type = schema->getSchemaType();
        switch (type)
        {
        case 0: return numVelocities;
        case 1: return numVelocities;
        case 7: return numVelocities;
        case 8: return numVelocities;

        case 4: case 9: case 10:
            do { schema = hkAddByteOffsetConst(schema, schema->getSchemaSize());
                 jacobian = reinterpret_cast<const hk1Lin2AngJacobian*>(reinterpret_cast<const hk2AngJacobian*>(jacobian) + 1);
            } while (schema->getSchemaType() == type);
            break;

        case 5: case 6: case 11:
            do { schema = hkAddByteOffsetConst(schema, schema->getSchemaSize());
                 ++jacobian;
            } while (schema->getSchemaType() == type);
            break;

        case 2:
        {
            if (oneRowLimit > maxNumVelocities)
                return numVelocities;
            ++numVelocities; ++twoRowLimit; ++oneRowLimit;
            float velocity = hkSolver::getVelocity0(*jacobian, *bodyA, *bodyB);
            *velocitiesOut++ = (0.0f < velocity) ? 0.0f : velocity;
            ++jacobian;
            schema = hkAddByteOffsetConst(schema, schema->getSchemaSize());
            break;
        }

        case 3:
        {
            if (twoRowLimit > maxNumVelocities)
                return numVelocities;
            numVelocities += 2; twoRowLimit += 2; oneRowLimit += 2;
            float velocity0 = hkSolver::getVelocity0(jacobian[0], *bodyA, *bodyB);
            *velocitiesOut++ = (0.0f < velocity0) ? 0.0f : velocity0;
            float velocity1 = hkSolver::getVelocity0(jacobian[1], *bodyA, *bodyB);
            *velocitiesOut++ = (0.0f < velocity1) ? 0.0f : velocity1;
            jacobian += 2;
            schema = hkAddByteOffsetConst(schema, schema->getSchemaSize());
            break;
        }

        case 12:
            jacobian = reinterpret_cast<const hk1Lin2AngJacobian*>(reinterpret_cast<const hk2AngJacobian*>(jacobian) + 1);
            schema = hkAddByteOffsetConst(schema, schema->getSchemaSize());
            break;

        case 13:
        {
            if (oneRowLimit > maxNumVelocities)
                return numVelocities;
            ++numVelocities; ++twoRowLimit; ++oneRowLimit;
            *velocitiesOut++ = hkSolver::getVelocity0(*jacobian, *bodyA, *bodyB);
            ++jacobian;
        }
        case 14: case 15: case 16:
            schema = hkAddByteOffsetConst(schema, schema->getSchemaSize());
            break;
        }
    }
}
