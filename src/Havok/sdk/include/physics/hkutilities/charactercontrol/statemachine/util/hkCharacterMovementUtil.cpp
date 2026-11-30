// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/charactercontrol/statemachine/util/hkCharacterMovementUtil.h).
#include <hkmath/linear/hkRotation.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/charactercontrol/statemachine/util/hkCharacterMovementUtil.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091F430 XB1.2.1 0x82846880 PC1.2 0x00777730 PC1.1 0x00811250 PC1.0 0x00811180 XB1.0 ?.
void HK_CALL hkCharacterMovementUtil::calculateMovement(
    const hkMovementUtilInput& input, hkVector4& velocityOut)
{
    hkRotation surfaceFrame;
    hkVector4 binorm;
    binorm.setCross(input.m_forward, input.m_up);
    if (binorm.lengthSquared3() < 1.1920928955078125e-07f)
        return;
    binorm.normalize3();

    hkVector4 tangent;
    tangent.setCross(binorm, input.m_surfaceNormal);
    binorm.setCross(tangent, input.m_surfaceNormal);
    surfaceFrame.setCols(tangent, binorm, input.m_surfaceNormal);

    hkVector4 relative;
    relative.setSub4(input.m_currentVelocity, input.m_surfaceVelocity);
    relative.setRotatedInverseDir(surfaceFrame, relative);

    hkVector4 diff;
    diff.setSub4(input.m_desiredVelocity, relative);
    if (diff.lengthSquared3() * input.m_gain >
        input.m_maxVelocityDelta * input.m_maxVelocityDelta)
    {
        diff.normalize3();
        diff.mul4(hkSimdReal(input.m_maxVelocityDelta / input.m_gain));
    }

    relative.setAddMul4(relative, diff, hkSimdReal(input.m_gain));
    velocityOut.setRotatedDir(surfaceFrame, relative);
    velocityOut.add4(input.m_surfaceVelocity);
}
