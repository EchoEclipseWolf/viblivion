// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkmath/hkSweptTransformUtil.obj).

// Name & args src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkSweptTransformUtil::_lerp2(const hkSweptTransform& sweptTrans, hkReal t, hkQuaternion& quatOut)
{
	hkVector4 rot0 = sweptTrans.m_rotation0.m_vec;
	hkVector4 rot1 = sweptTrans.m_rotation1.m_vec;
	{
		quatOut.m_vec.setAdd4(rot0, rot1);
		hkReal len2 = quatOut.m_vec.lengthSquared4();
		hkReal r = 0.75f - 0.125f * len2;
		r = r * (1.5f - 0.5f * len2 * r * r);
		quatOut.m_vec.mul4(r);
	}

	if (t < 0.5f)
	{
		quatOut.m_vec.setInterpolate4(rot0, quatOut.m_vec, 2.0f * t);
	}
	else
	{
		quatOut.m_vec.setInterpolate4(quatOut.m_vec, rot1, 2.0f * t - 1.0f);
	}
	quatOut.normalize();
}

// Name & args src: TDU PDB. Body: Havok 5.1 donor _lerp2(hkTransform&);.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkSweptTransformUtil::lerp2Rel(const hkSweptTransform& sweptTrans, hkReal r, hkTransform& transformOut)
{
	hkQuaternion qt;
	_lerp2(sweptTrans, r, qt);

	transformOut.getRotation().set(qt);
	transformOut.getTranslation().setInterpolate4(sweptTrans.m_centerOfMass0, sweptTrans.m_centerOfMass1, r);

	hkVector4 centerShift;
	centerShift._setRotatedDir(transformOut.getRotation(), sweptTrans.m_centerOfMassLocal);
	transformOut.getTranslation().sub4(centerShift);
}

// Name & args src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkSweptTransformUtil::calcTransAtT0(const hkSweptTransform& sweptTrans, hkTransform& transformOut)
{
	const hkQuaternion& qt = sweptTrans.m_rotation0;

	transformOut.getRotation().set(qt);

	hkVector4 centerShift;
	centerShift._setRotatedDir(transformOut.getRotation(), sweptTrans.m_centerOfMassLocal);
	transformOut.getTranslation().setSub4(sweptTrans.m_centerOfMass0, centerShift);
}

// Name & args src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkSweptTransformUtil::calcTransAtT1(const hkSweptTransform& sweptTrans, hkTransform& transformOut)
{
	const hkQuaternion& qt = sweptTrans.m_rotation1;

	transformOut.setRotation(qt);

	hkVector4 centerShift;
	centerShift._setRotatedDir(transformOut.getRotation(), sweptTrans.m_centerOfMassLocal);
	transformOut.getTranslation().setSub4(sweptTrans.m_centerOfMass1, centerShift);
}

// Name & args src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkSweptTransformUtil::getVelocity(const hkMotionState& ms, hkVector4& linearVelOut, hkVector4& angularVelOut)
{
    linearVelOut.setSub4(ms.getSweptTransform().m_centerOfMass1, ms.getSweptTransform().m_centerOfMass0);
    hkReal invDeltaTime = ms.getSweptTransform().getInvDeltaTime();
    linearVelOut.mul4(invDeltaTime);
    angularVelOut.setMul4(invDeltaTime, ms.m_deltaAngle);
}

// Name & args src: TDU PDB. Body: Havok 5.1 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkSweptTransformUtil::calcCenterOfMassAt(const hkMotionState& ms, hkReal t, hkVector4& centerOut)
{
	const hkSweptTransform& st = ms.getSweptTransform();
	centerOut.setInterpolate4(st.m_centerOfMass0, st.m_centerOfMass1, st.getInterpolationValue(t));
}

// Name & args src: TDU PDB. Body: Havok 5.1 donor (pointer outs there).
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkSweptTransformUtil::calcAngularTimInfo(const hkMotionState& ms0, const hkMotionState& ms1, hkReal deltaTime, hkVector4& deltaAngleOut0, hkVector4& deltaAngleOut1)
{
	const hkReal tA = deltaTime * ms0.getSweptTransform().getInvDeltaTime();
	const hkReal tB = deltaTime * ms1.getSweptTransform().getInvDeltaTime();
	deltaAngleOut0.setMul4(tA, ms0.m_deltaAngle);
	deltaAngleOut1.setMul4(tB, ms1.m_deltaAngle);
}

// Name & args src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkSweptTransformUtil::calcTimInfo(const hkMotionState& ms0, const hkMotionState& ms1, hkReal deltaTime, hkVector4& timInfo)
{
	const hkSweptTransform& st0 = ms0.getSweptTransform();
	const hkSweptTransform& st1 = ms1.getSweptTransform();
	hkVector4 diff0; diff0.setSub4(st0.m_centerOfMass0, st0.m_centerOfMass1);
	hkVector4 diff1; diff1.setSub4(st1.m_centerOfMass1, st1.m_centerOfMass0);
	hkReal f0 = deltaTime * st0.getInvDeltaTime();
	hkReal f1 = deltaTime * st1.getInvDeltaTime();
	timInfo.setMul4(f0, diff0);
	timInfo.addMul4(f1, diff1);
	timInfo(3) = f0 * ms0.m_deltaAngle(3) * ms0.m_objectRadius + f1 * ms1.m_deltaAngle(3) * ms1.m_objectRadius;
}

// Name & args src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkSweptTransformUtil::_stepMotionState(const hkStepInfo& info, hkVector4& linearVelocity, hkVector4& angularVelocity, hkMotionState& ms)
{
	hkSweptTransform& st = ms.getSweptTransform();
	st.m_centerOfMass0 = st.m_centerOfMass1;
	st.m_centerOfMass0(3) = info.m_startTime;
	{
		const hkReal linearSquared = linearVelocity.lengthSquared3();
		if (linearSquared > ms.m_maxLinearVelocity * ms.m_maxLinearVelocity)
		{
			const hkReal f = ms.m_maxLinearVelocity / hkMath::sqrt(linearSquared);
			linearVelocity.mul4(f);
		}
	}
	st.m_centerOfMass1.addMul4(info.m_deltaTime, linearVelocity);
	st.m_centerOfMass1(3) = info.m_invDeltaTime;

	hkQuaternion rotation;
	memcpy(&rotation, &st.m_rotation1, sizeof(rotation));
	st.m_rotation0 = rotation;

	hkQuaternion delta;
	delta.m_vec.setMul4(info.m_deltaTime * 0.5f, angularVelocity);
	hkReal dx2 = delta.m_vec.lengthSquared3() * 0.40528470f;
	const hkReal a = 0.822948f;
	const hkReal b = 0.130529f;
	const hkReal c = 0.044408f;
	const hkReal maxAnglePerStep = hkMath::min2(0.9f, info.m_deltaTime * ms.m_maxAngularVelocity);
	if (dx2 <= maxAnglePerStep * maxAnglePerStep)
	{
		const hkReal dx4 = dx2 * dx2;
		const hkReal w = 1.0f - a * dx2 - b * dx4 - c * dx2 * dx4;
		delta.m_vec(3) = w;
	}
	else
	{
		hkReal factor = maxAnglePerStep * hkMath::sqrtInverse(dx2);
		angularVelocity.mul4(factor);
		delta.m_vec.mul4(factor);
		dx2 = maxAnglePerStep * maxAnglePerStep;
		const hkReal dx4 = dx2 * dx2;
		const hkReal w = 1.0f - a * dx2 - b * dx4 - c * dx2 * dx4;
		delta.m_vec(3) = w;
	}
	rotation.setMul(delta, rotation);
	rotation.m_vec.normalize4();

	ms.m_deltaAngle.setAdd4(delta.m_vec, delta.m_vec);
	ms.m_deltaAngle(3) = hkMath::sqrt(dx2) * HK_REAL_PI;
	st.m_rotation1 = rotation;
	calcTransAtT1(ms.getSweptTransform(), ms.getTransform());
}
