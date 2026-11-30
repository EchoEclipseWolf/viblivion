// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/charactercontrol/statemachine/util/hkCharacterMovementUtil.h).
#ifndef HK_SDK_HKUTILITIES_CHARACTERCONTROL_STATEMACHINE_UTIL_HKCHARACTERMOVEMENTUTIL_H
#define HK_SDK_HKUTILITIES_CHARACTERCONTROL_STATEMACHINE_UTIL_HKCHARACTERMOVEMENTUTIL_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>

// Type location src: OR PDB.
class hkCharacterMovementUtil
{
public:
    // Type location src: inferred.
    struct hkMovementUtilInput
    {
    public:
        float m_gain;  // x64 +0x0. Name src: OR PDB
        hkVector4 m_forward;  // x64 +0x10. Name src: OR PDB
        hkVector4 m_up;  // x64 +0x20. Name src: OR PDB
        hkVector4 m_surfaceNormal;  // x64 +0x30. Name src: OR PDB
        hkVector4 m_currentVelocity;  // x64 +0x40. Name src: OR PDB
        hkVector4 m_desiredVelocity;  // x64 +0x50. Name src: OR PDB
        float m_maxVelocityDelta;  // x64 +0x60. Name src: OR PDB
        hkVector4 m_surfaceVelocity;  // x64 +0x70. Name src: OR PDB
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091F430 XB1.2.1 0x82846880 PC1.2 0x00777730 PC1.1 0x00811250 PC1.0 0x00811180 XB1.0 ?.
    static void HK_CALL calculateMovement(const hkMovementUtilInput& input, hkVector4& velocityOut);
};

#endif
