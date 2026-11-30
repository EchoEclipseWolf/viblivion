// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkmath/hkSweptTransformUtil.obj).
// On hkMotionState's swept transform.
#ifndef HK_MATH_SWEPT_TRANSFORM_UTIL_H
#define HK_MATH_SWEPT_TRANSFORM_UTIL_H
#include <string.h>
#include <hkmath/hkMath.h>
#include <hkmath/basetypes/hkStepInfo.h>

namespace hkSweptTransformUtil
{
	void HK_CALL setTimeInformation(hkReal startTime, hkReal invDeltaTime, hkMotionState& motionState);
	void HK_CALL freezeMotionState(hkReal time, hkMotionState& ms);
	void HK_CALL backStepMotionState(hkReal time, hkMotionState& ms);
	void HK_CALL setCentreOfRotationLocal(const hkVector4& newCenterOfRotation, hkMotionState& motionState);
	void HK_CALL warpToPosition(const hkVector4& position, hkMotionState& ms);
	void HK_CALL warpToRotation(const hkQuaternion& rotation, hkMotionState& ms);
	void HK_CALL warpTo(const hkVector4& position, const hkQuaternion& rotation, hkMotionState& ms);
	void HK_CALL warpTo(const hkTransform& transform, hkMotionState& ms);
	void HK_CALL lerp2(const hkSweptTransform& sweptTrans, hkReal t, hkTransform& transformOut);
	void HK_CALL lerp2Ha(const hkSweptTransform& sweptTrans, hkReal t, hkReal tAddOn, hkTransform& transformOut);

	// Name & args src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL lerp2Rel(const hkSweptTransform& sweptTrans, hkReal r, hkTransform& transformOut);
	HK_FORCE_INLINE void HK_CALL _lerp2(const hkSweptTransform& sweptTrans, hkReal t, hkQuaternion& quatOut);
	// Name & args src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL calcTransAtT0(const hkSweptTransform& sweptTrans, hkTransform& transformOut);
	// Name & args src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL calcTransAtT1(const hkSweptTransform& sweptTrans, hkTransform& transformOut);
	// Name & args src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL calcCenterOfMassAt(const hkMotionState& ms, hkReal t, hkVector4& centerOut);
	HK_FORCE_INLINE void HK_CALL calcAngularTimInfo(const hkMotionState& ms0, const hkMotionState& ms1, hkReal deltaTime, hkVector4& deltaAngleOut0, hkVector4& deltaAngleOut1);
	HK_FORCE_INLINE void HK_CALL getVelocity(const hkMotionState& ms, hkVector4& linearVelOut, hkVector4& angularVelOut);

	// Name + args src: TDU PDB
	HK_FORCE_INLINE void HK_CALL calcTimInfo(const hkMotionState& ms0, const hkMotionState& ms1, hkReal deltaTime, hkVector4& timInfo);

	// Name + args src: TDU PDB
	HK_FORCE_INLINE void HK_CALL _stepMotionState(const hkStepInfo& info, hkVector4& linearVelocity, hkVector4& angularVelocity, hkMotionState& ms);
}

#include <hkmath/linear/hkSweptTransformUtil.inl>

#endif
