// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkVelocityConstraintMotor.obj).

#include <hkdynamics/constraint/motor/velocity/hkVelocityConstraintMotor.h>

// FUNCTION PC1.2.1 F0x00928200 XB1.2.1 ? PC1.2 F0x0076BF50 PC1.1 F0x00814C10 PC1.0 F0x00814FD0 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00928060 XB1.2.1 ? PC1.2 0x007803A0 PC1.1 0x00814BB0 PC1.0 0x00814B40 XB1.0 ?.
void hkVelocityConstraintMotor::calcMotorData(const hkConstraintMotorInput& input, hkConstraintMotorOutput& output)
{
    output.m_targetVelocity = m_velocityTarget;
    output.m_targetPosition = input.m_lastResults.m_internalSolverData;
    output.m_onForceExceedFlags = hk1dConstraintMotorInfo::ON_FORCE_EXCEED_SCALE_POSITION;
    output.m_tau = m_tau;
    output.m_damping = m_tau;
    output.m_maxPosForce = m_maxPosForce;
    output.m_maxNegForce = m_maxNegForce;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009280C0 XB1.2.1 ? PC1.2 0x00780400 PC1.1 0x00814C40 PC1.0 0x00814BA0 XB1.0 ?.
hkConstraintMotor* hkVelocityConstraintMotor::clone()
{
    hkVelocityConstraintMotor* copy = new hkVelocityConstraintMotor();
    copy->m_memSizeAndFlags = m_memSizeAndFlags;
    copy->m_referenceCount = m_referenceCount;
    copy->m_tau = m_tau;
    copy->m_velocityTarget = m_velocityTarget;
    copy->m_maxPosForce = m_maxPosForce;
    copy->m_maxNegForce = m_maxNegForce;
    return copy;
}
