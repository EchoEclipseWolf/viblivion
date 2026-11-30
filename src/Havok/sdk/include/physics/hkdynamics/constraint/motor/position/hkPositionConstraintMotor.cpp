// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkPositionConstraintMotor.obj).

#include <hkdynamics/constraint/motor/position/hkPositionConstraintMotor.h>
#include <math.h>


// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00928200 XB1.2.1 ? PC1.2 F0x0076BF50 PC1.1 F0x00814C10 PC1.0 F0x00814FD0 XB1.0 ?.
// FUNCTION PC1.2.1 0x009282C0 XB1.2.1 ? PC1.2 0x007805D0 PC1.1 0x00814E10 PC1.0 0x00814D70 XB1.0 ?.
void hkPositionConstraintMotor::calcMotorData(const hkConstraintMotorInput& input, hkConstraintMotorOutput& output)
{
    output.m_maxNegForce = -(output.m_maxPosForce = m_maxForce);

    const float newTarget = input.m_targetPosition;
    const float deltaTarget = newTarget - *input.m_motorRuntimeData;
    const float distanceToTarget = *input.m_motorRuntimeData - input.m_currentPosition;
    *input.m_motorRuntimeData = newTarget;

    output.m_tau = m_tau;
    output.m_damping = m_damping;

    const float proportionalVelocity = m_proportionalRecoveryVelocity * input.m_stepInfo->m_frameDeltaTime * distanceToTarget;
    const float remainingVelocity = distanceToTarget - proportionalVelocity;
    const float constantVelocity = m_constantRecoveryVelocity * input.m_stepInfo->m_frameDeltaTime;

    float recoveryVelocity;
    if (fabs(remainingVelocity) > constantVelocity)
    {
        recoveryVelocity = proportionalVelocity + (remainingVelocity > 0.0f ? constantVelocity : -constantVelocity);
    }
    else
    {
        recoveryVelocity = distanceToTarget;
    }

    recoveryVelocity += input.m_lastResults.m_internalSolverData;
    const float maxVelocity = static_cast<float>(fabs(distanceToTarget));
    recoveryVelocity = hkMath::min2(recoveryVelocity, maxVelocity);
    recoveryVelocity = hkMath::max2(recoveryVelocity, -maxVelocity);

    output.m_targetVelocity = (recoveryVelocity - input.m_lastResults.m_internalSolverData + deltaTarget) * input.m_stepInfo->m_frameInvDeltaTime;
    output.m_targetPosition = input.m_lastResults.m_internalSolverData;
    output.m_onForceExceedFlags = hk1dConstraintMotorInfo::ON_FORCE_EXCEED_SCALE_POSITION;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009283B0 XB1.2.1 ? PC1.2 0x007806C0 PC1.1 0x00814F00 PC1.0 0x00814E60 XB1.0 ?.
hkConstraintMotor* hkPositionConstraintMotor::clone()
{
    hkPositionConstraintMotor* copy = new hkPositionConstraintMotor();
    copy->m_memSizeAndFlags = m_memSizeAndFlags;
    copy->m_referenceCount = m_referenceCount;
    copy->m_maxForce = m_maxForce;
    copy->m_tau = m_tau;
    copy->m_damping = m_damping;
    copy->m_proportionalRecoveryVelocity = m_proportionalRecoveryVelocity;
    copy->m_constantRecoveryVelocity = m_constantRecoveryVelocity;
    return copy;
}
