// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkInternalConstraintUtils.obj).
// Shared by the generic and powered-ragdoll constraint code.

#include <hkdynamics/constraint/util/hkInternalConstraintUtils.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>

// Name src: TDU PDB. Twist axis = normalised sum of the two.
// FUNCTION PC1.2.1 0x00943230 XB1.2.1 0x82870F10 PC1.2 0x0079B5C0 PC1.1 0x008361D0 PC1.0 0x008360D0 XB1.0 ?.
// Twist axis = normalised sum of the two
// twist axes; the angle is measured in the frame (axis, axis x planeB, (axis x planeB) x axis).
void HK_CALL hkInternalConstraintUtils::calcRelativeAngle(const hkVector4& twistAxisA, const hkVector4& twistAxisB, const hkVector4& planeAxisA, const hkVector4& planeAxisB, hkVector4& twistAxisOut, hkReal& angleOut)
{
	hkVector4 twistAxis;
	twistAxis = twistAxisB;
	twistAxis.add4(twistAxisA);
	hkReal length = twistAxis.length3();
	if (length > 1e-16f)
	{
		length = 1.0f / length;
		const hkQuadReal scalar = _mm_set_ss(length);
		twistAxis.mul4(hkSimdReal(scalar));
	}
	else
	{
		twistAxis = twistAxisB;
	}
	hkVector4 frame[3];
	frame[0] = twistAxis;
	frame[1].setCross(twistAxis, planeAxisB);
	frame[2].setCross(frame[1], frame[0]);
	const hkReal y = frame[1].dot3(planeAxisA);
	const hkReal x = frame[2].dot3(planeAxisA);
	angleOut = hkMath::atan2fApproximation(y, x);
	twistAxisOut = twistAxis;
}
