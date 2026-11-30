// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkInternalConstraintUtils.obj).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_UTIL_HKINTERNALCONSTRAINTUTILS_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_UTIL_HKINTERNALCONSTRAINTUTILS_H
#include <hkmath/hkMath.h>

namespace hkInternalConstraintUtils
{
    void HK_CALL calcRelativeAngle(const hkVector4& twistAxisA, const hkVector4& twistAxisB, const hkVector4& planeAxisA, const hkVector4& planeAxisB, hkVector4& twistAxisOut, hkReal& angleOut);

    // Name src: TDU PDB; body = calcRelativeAngle 0x00943230 (5.1 hkInternalConstraintUtils_inlineCalcRelativeAngle).
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void inlineCalcRelativeAngle(const hkVector4& twistAxisA, const hkVector4& twistAxisB, const hkVector4& planeAxisA, const hkVector4& planeAxisB, hkVector4& twistAxisOut, hkReal& angleOut)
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
}

#endif
