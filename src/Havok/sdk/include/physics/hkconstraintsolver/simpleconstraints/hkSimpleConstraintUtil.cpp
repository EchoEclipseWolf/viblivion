// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkconstraintsolver/hkSimpleConstraintUtil.obj).

#include <hkbase/htl/hkAlgorithm.h>
#include <hkmath/linear/hkVector4Util.h>
#include <hkconstraintsolver/simpleconstraints/hkSimpleConstraintUtil.h>
#include <hkdynamics/constraint/response/hkSimpleCollisionResponse.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x0094FA50 XB1.2.1 ? PC1.2 0x007A7DF0 PC1.1 0x00843010 PC1.0 0x00842F10 XB1.0 ?.
void HK_CALL hkSimpleConstraintUtil_applyImpulse(const hkSimpleConstraintInfo& info, const hkVector4& impulse, hkBodyVelocity& velA, hkBodyVelocity& velB)
{
	hkVector4 worldImpulse;
	worldImpulse._setMul3(info.m_base, impulse);
	{
		hkVector4 d; d.setMul4(info.m_bodyInfo[0].m_invMass, worldImpulse);
		velA.m_linear.add4(d);
	}
	{
		hkVector4 d; d.setMul4(info.m_bodyInfo[1].m_invMass, worldImpulse);
		velB.m_linear.sub4(d);
	}
	{
		hkVector4 d; d._setMul3(info.m_bodyInfo[0].m_invIjac, impulse);
		velA.m_angular.add4(d);
	}
	{
		hkVector4 d; d._setMul3(info.m_bodyInfo[1].m_invIjac, impulse);
		velB.m_angular.sub4(d);
	}
	velA.m_angular(3) = 0.0f;
	velB.m_angular(3) = 0.0f;
	velA.m_linear(3) = 0.0f;
	velB.m_linear(3) = 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094FB80 XB1.2.1 0x8287D2B8 PC1.2 0x007A7F20 PC1.1 0x00843140 PC1.0 0x00843040 XB1.0 ?.
void HK_CALL hkSimpleConstraintUtil_getPointVelocity(const hkSimpleConstraintInfo& info, hkBodyVelocity& velA, hkBodyVelocity& velB, hkVector4& out)
{
	hkVector4 angA; angA._setMul3(info.m_bodyInfo[0].m_jacT, velA.m_angular);
	hkVector4 linear; linear.setSub4(velA.m_linear, velB.m_linear);
	hkVector4 angB; angB._setMul3(info.m_bodyInfo[1].m_jacT, velB.m_angular);
	hkVector4 lin; lin._setRotatedInverseDir(info.m_base, linear);
	out.setSub4(angA, angB);
	out.add4(lin);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094FC90 XB1.2.1 0x8287D380 PC1.2 0x007A8030 PC1.1 0x00843250 PC1.0 0x00843150 XB1.0 ?.
hkReal HK_CALL hkSimpleConstraintUtil_Collide(const hkSimpleConstraintInfo& info, hkSimpleConstraintUtilCollideParams& params, hkBodyVelocity& velA, hkBodyVelocity& velB)
{
	hkVector4 relVel;
	hkSimpleConstraintUtil_getPointVelocity(info, velA, velB, relVel);
	if (relVel(0) > params.m_externalSeperatingVelocity)
	{
		relVel(0) = params.m_externalSeperatingVelocity;
		if (params.m_externalSeperatingVelocity >= params.m_extraSeparation)
		{
			return 0.0f;
		}
	}
	relVel.setNeg4(relVel);
	relVel(0) = (params.m_restitution + 1.0f) * relVel(0) + params.m_extraSeparation;

	const hkMatrix3& inv = info.m_invMassMatrix;
	hkVector4 impulse; impulse._setMul3(info.m_massMatrix, relVel);
	hkVector4 sq; sq.setMul4(impulse, impulse);
	if (sq(1) + sq(2) > params.m_friction * params.m_friction * sq(0))
	{
		const hkReal absSum = hkMath::fabs(impulse(1)) + hkMath::fabs(impulse(2));
		impulse.setZero4();
		const hkReal normal = relVel(0) * info.getInvDetM00();
		impulse(0) += normal;
		relVel.subMul4(normal, inv.getColumn(0));
		const hkReal cross = relVel(2) * inv(1, 2);
		hkReal t1 = (relVel(1) * inv(1, 1) - cross) * info.getInvDetM12();
		hkReal t2 = (relVel(2) * inv(2, 2) - cross) * info.getInvDetM12();
		const hkReal tangentSq = t1 * t1 + t2 * t2;
		hkReal maxTangent = impulse(0) * params.m_friction;
		maxTangent = maxTangent * maxTangent;
		if (tangentSq > maxTangent)
		{
			const hkReal s = hkMath::sqrt(maxTangent / tangentSq);
			t1 *= s;
			t2 *= s;
		}
		impulse(1) = t1;
		impulse(2) = t2;
		relVel.subMul4(t1, inv.getColumn(1));
		relVel.subMul4(t2, inv.getColumn(2));
		hkReal extra = relVel(0) * info.getInvDetM00();
		if (0.0f > extra)
		{
			extra = 0.0f;
		}
		impulse(0) += extra;
		impulse(0) += absSum * params.m_rotateNormal;
	}
	hkSimpleConstraintUtil_applyImpulse(info, impulse, velA, velB);
	return impulse(0);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094F6B0 XB1.2.1 0x8287CE50 PC1.2 0x007A7A50 PC1.1 0x00842C70 PC1.0 0x00842B70 XB1.0 ?.
void HK_CALL hkSimpleConstraintUtil_InitInfo(const hkSimpleConstraintInfoInitInput& bodyA, const hkSimpleConstraintInfoInitInput& bodyB, const hkMatrix3& base, hkSimpleConstraintInfo& info)
{
	const hkReal sumInvMass = bodyA.m_invMass + bodyB.m_invMass;
	hkMatrix3& invMass = info.m_invMassMatrix;
	invMass.setZero();
	invMass(0, 0) = sumInvMass;
	invMass(1, 1) = sumInvMass;
	invMass(2, 2) = sumInvMass;
	info.m_base.getColumn(0) = base.getColumn(0);
	info.m_base.getColumn(1) = base.getColumn(1);
	info.m_base.getColumn(2) = base.getColumn(2);

	const hkSimpleConstraintInfoInitInput* in = &bodyA;
	hkMatrix3 jMinvJt;
	for (int b = 0; b < 2; b++)
	{
		hkSimpleConstraintInfo::BodyInfo* bi = &info.m_bodyInfo[b];
		hkRotation& jacT = bi->m_jacT;
		const hkVector4& massRelPos = in->m_massRelPos;
		jacT.getColumn(0).setCross(massRelPos, base.getColumn(0));
		jacT.getColumn(1).setCross(massRelPos, base.getColumn(1));
		jacT.getColumn(2).setCross(massRelPos, base.getColumn(2));
		hkVector4Util::rotatePoints(in->m_invInertia, &jacT.getColumn(0), 3, &bi->m_invIjac.getColumn(0));
		hkAlgorithm::swap(jacT(0, 1), jacT(1, 0));
		hkAlgorithm::swap(jacT(0, 2), jacT(2, 0));
		hkAlgorithm::swap(jacT(1, 2), jacT(2, 1));
		hkVector4Util::rotatePoints(jacT, &bi->m_invIjac.getColumn(0), 3, &jMinvJt.getColumn(0));
		invMass.getColumn(0).add4(jMinvJt.getColumn(0));
		invMass.getColumn(1).add4(jMinvJt.getColumn(1));
		invMass.getColumn(2).add4(jMinvJt.getColumn(2));
		const hkReal m = in->m_invMass;
		bi->m_invMass = m;
		bi->m_mass = 1.0f / (m + HK_REAL_EPSILON);
		in = &bodyB;
	}

	/* the mass matrix is the inverse of the (symmetric) inverse mass matrix */
	hkVector4 c0; c0.setCross(invMass.getColumn(1), invMass.getColumn(2));
	const hkVector4& r0 = invMass.getColumn(0);
	hkVector4 c1; c1.setCross(invMass.getColumn(2), r0);
	hkVector4 c2; c2.setCross(r0, invMass.getColumn(1));
	const hkSimdReal det = r0.dot3(c0);
	const hkSimdReal invDet = _mm_div_ss(_mm_set_ss(1.0f), _mm_add_ss(_mm_set_ss(1.6940659e-21f), det.getQuad()));
	info.m_massMatrix.getColumn(0).setMul4(invDet, c0);
	info.m_massMatrix.getColumn(1).setMul4(invDet, c1);
	info.m_massMatrix.getColumn(2).setMul4(invDet, c2);
	info.getInvDetM00() = 1.0f / (invMass(0, 0) + HK_REAL_EPSILON);
	info.getInvDetM12() = 1.0f / ((info.m_invMassMatrix(2, 2) * info.m_invMassMatrix(1, 1) - info.m_invMassMatrix(1, 2) * info.m_invMassMatrix(2, 1)) + HK_REAL_EPSILON);
}
