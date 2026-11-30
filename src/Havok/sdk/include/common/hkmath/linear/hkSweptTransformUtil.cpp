// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkmath/hkSweptTransformUtil.obj).

#include <hkmath/basetypes/hkMotionState.h>
#include <hkmath/linear/hkQuaternion.h>
#include <hkmath/linear/hkSweptTransformUtil.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008DD970 XB1.2.1 0x827F4F88 PC1.2 0x00735BB0 PC1.1 0x007B3610 PC1.0 0x007B3780 XB1.0 ?.
void HK_CALL hkSweptTransformUtil::warpTo(const hkVector4& position, const hkQuaternion& rotation, hkMotionState& ms)
{
	hkSweptTransform& st = ms.getSweptTransform();
	ms.m_deltaAngle.setZero4();
	st.m_rotation0.m_vec = rotation.m_vec;
	st.m_rotation1.m_vec = rotation.m_vec;
	ms.getTransform().getRotation().set(rotation);
	ms.getTransform().getTranslation() = position;
	hkVector4 centerShift;
	centerShift._setRotatedDir(ms.getTransform().getRotation(), st.m_centerOfMassLocal);
	hkReal baseTime = st.m_centerOfMass0(3);
	st.m_centerOfMass0.setAdd4(position, centerShift);
	st.m_centerOfMass1.getQuad() = st.m_centerOfMass0.getQuad();
	st.m_centerOfMass0(3) = baseTime;
	st.m_centerOfMass1(3) = 0.0f;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008DDAC0 XB1.2.1 ? PC1.2 0x00735D00 PC1.1 0x007B3760 PC1.0 0x007B38D0 XB1.0 ?.
void HK_CALL hkSweptTransformUtil::warpToPosition(const hkVector4& position, hkMotionState& ms)
{
	hkSweptTransform& st = ms.getSweptTransform();
	ms.m_deltaAngle.setZero4();
	ms.getTransform().getTranslation() = position;
	hkVector4 centerShift;
	centerShift._setRotatedDir(ms.getTransform().getRotation(), st.m_centerOfMassLocal);
	hkReal baseTime = st.m_centerOfMass0(3);
	st.m_centerOfMass0.setAdd4(position, centerShift);
	st.m_centerOfMass1.getQuad() = st.m_centerOfMass0.getQuad();
	st.m_centerOfMass0(3) = baseTime;
	st.m_rotation0.m_vec = st.m_rotation1.m_vec;
	st.m_centerOfMass1(3) = 0.0f;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008DDB40 XB1.2.1 ? PC1.2 0x00735D80 PC1.1 0x007B37E0 PC1.0 0x007B3950 XB1.0 ?.
void HK_CALL hkSweptTransformUtil::warpToRotation(
    const hkQuaternion& rotation, hkMotionState& ms)
{
    warpTo(ms.getTransform().getTranslation(), rotation, ms);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008DD0C0 XB1.2.1 0x827F4718 PC1.2 0x00735300 PC1.1 0x007B2D60 PC1.0 0x007B2ED0 XB1.0 ?.
void HK_CALL hkSweptTransformUtil::setTimeInformation(hkReal startTime, hkReal invDeltaTime, hkMotionState& motionState)
{
	motionState.getSweptTransform().m_centerOfMass0(3) = startTime;
	motionState.getSweptTransform().m_centerOfMass1(3) = invDeltaTime;
}

// Name src: TDU PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x008DD0E0 XB1.2.1 ? PC1.2 0x00735320 PC1.1 0x007B2D80 PC1.0 0x007B2EF0 XB1.0 ?.
void HK_CALL hkSweptTransformUtil::setCentreOfRotationLocal(const hkVector4& newCenterOfRotation, hkMotionState& motionState)
{
	hkVector4 offset;
	offset.setSub4(newCenterOfRotation, motionState.getSweptTransform().m_centerOfMassLocal);
	motionState.getSweptTransform().m_centerOfMassLocal = newCenterOfRotation;
	hkVector4 offsetWs;
	offsetWs.setRotatedDir(motionState.getTransform().getRotation(), offset);
	offsetWs.zeroElement(3);
	motionState.getSweptTransform().m_centerOfMass0.add3clobberW(offsetWs);
	motionState.getSweptTransform().m_centerOfMass1.add3clobberW(offsetWs);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008DDA10 XB1.2.1 0x827F5040 PC1.2 0x00735C50 PC1.1 0x007B36B0 PC1.0 0x007B3820 XB1.0 ?.
void HK_CALL hkSweptTransformUtil::warpTo(const hkTransform& transform, hkMotionState& ms)
{
	hkSweptTransform& st = ms.getSweptTransform();
	ms.m_deltaAngle.setZero4();
	hkQuaternion rotation;
	rotation.set(transform.getRotation());
	ms.getTransform().getRotation().getColumn(0) = transform.getRotation().getColumn(0);
	ms.getTransform().getRotation().getColumn(1) = transform.getRotation().getColumn(1);
	ms.getTransform().getRotation().getColumn(2) = transform.getRotation().getColumn(2);
	ms.getTransform().getTranslation() = transform.getTranslation();
	st.m_rotation0.m_vec = rotation.m_vec;
	st.m_rotation1.m_vec = rotation.m_vec;
	hkVector4 centerShift;
	centerShift._setRotatedDir(transform.getRotation(), st.m_centerOfMassLocal);
	hkReal baseTime = st.m_centerOfMass0(3);
	st.m_centerOfMass0.setAdd4(transform.getTranslation(), centerShift);
	st.m_centerOfMass1.getQuad() = st.m_centerOfMass0.getQuad();
	st.m_centerOfMass0(3) = baseTime;
	st.m_centerOfMass1(3) = 0.0f;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008DD530 XB1.2.1 0x827F4B70 PC1.2 0x00735770 PC1.1 0x007B31D0 PC1.0 0x007B3340 XB1.0 ?.
void HK_CALL hkSweptTransformUtil::backStepMotionState(hkReal time, hkMotionState& motionState)
{
	hkSweptTransform& st = motionState.getSweptTransform();
	hkReal t = hkMath::max2(st.getInterpolationValue(time), 1.192092896e-07f);

	_lerp2(st, t, st.m_rotation1);
	hkReal newInvDeltaTime = st.getInvDeltaTime() / t;

	st.m_centerOfMass1.setInterpolate4(st.m_centerOfMass0, st.m_centerOfMass1, t);
	st.m_centerOfMass1(3) = newInvDeltaTime;
	motionState.m_deltaAngle.mul4(t);

	calcTransAtT1(st, motionState.getTransform());
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008DD750 XB1.2.1 0x827F4D88 PC1.2 0x00735990 PC1.1 0x007B33F0 PC1.0 0x007B3560 XB1.0 ?.
void HK_CALL hkSweptTransformUtil::freezeMotionState(hkReal time, hkMotionState& motionState)
{
	hkSweptTransform& st = motionState.getSweptTransform();

	time = hkMath::max2(time, st.getBaseTime());
	hkReal t = st.getInterpolationValue(time);

	_lerp2(st, t, st.m_rotation1);
	st.m_rotation0 = st.m_rotation1;

	st.m_centerOfMass1.setInterpolate4(st.m_centerOfMass0, st.m_centerOfMass1, t);
	st.m_centerOfMass0 = st.m_centerOfMass1;

	st.m_centerOfMass0(3) = time;
	st.m_centerOfMass1(3) = 0.0f;

	calcTransAtT1(st, motionState.getTransform());
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008DD150 XB1.2.1 0x827F47A8 PC1.2 0x00735390 PC1.1 0x007B2DF0 PC1.0 0x007B2F60 XB1.0 ?.
void HK_CALL hkSweptTransformUtil::lerp2(const hkSweptTransform& sweptTrans, hkReal t, hkTransform& transformOut)
{
	hkReal r = sweptTrans.getInterpolationValue(t);
	lerp2Rel(sweptTrans, r, transformOut);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008DD340 XB1.2.1 0x827F4988 PC1.2 0x00735580 PC1.1 0x007B2FE0 PC1.0 0x007B3150 XB1.0 ?.
void HK_CALL hkSweptTransformUtil::lerp2Ha(const hkSweptTransform& sweptTrans, hkReal t, hkReal tAddOn, hkTransform& transformOut)
{
	hkReal r = sweptTrans.getInterpolationValueHiAccuracy(t, tAddOn);
	lerp2Rel(sweptTrans, r, transformOut);
}
