// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkSpringDamperConstraintMotor.obj).

#include <hkdynamics/constraint/bilateral/pointtoplane/hkPointToPlaneConstraintData.h>
#include <hkdynamics/constraint/motor/springdamper/hkSpringDamperConstraintMotor.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00928200 XB1.2.1 ? PC1.2 F0x0076BF50 PC1.1 F0x00814C10 PC1.0 F0x00814FD0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00928150 XB1.2.1 ? PC1.2 0x00780490 PC1.1 0x00814CD0 PC1.0 0x00814C30 XB1.0 ?.
void hkSpringDamperConstraintMotor::calcMotorData(const hkConstraintMotorInput& input, hkConstraintMotorOutput& output)
{
    output.m_targetVelocity = 0.0f;
    output.m_targetPosition = input.m_targetPosition - input.m_currentPosition;
    const hkReal invVirtualMass = 1.0f / input.m_virtualMass;
    const hkReal deltaTime = input.m_stepInfo->m_substepDeltaTime;
    output.m_tau = hkMath::clamp(deltaTime * m_springConstant * deltaTime * invVirtualMass, 0.0f, 1.0f);
    output.m_damping = hkMath::clamp(deltaTime * m_springDamping * invVirtualMass, 0.0f, 1.0f);
    output.m_onForceExceedFlags = hk1dConstraintMotorInfo::ON_FORCE_EXCEED_SCALE_POSITION;
    output.m_maxPosForce = m_maxPosForce;
    output.m_maxNegForce = m_maxNegForce;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00928230 XB1.2.1 ? PC1.2 0x00780540 PC1.1 0x00814D80 PC1.0 0x00814CE0 XB1.0 ?.
hkConstraintMotor* hkSpringDamperConstraintMotor::clone()
{
    hkSpringDamperConstraintMotor* copy = new hkSpringDamperConstraintMotor();
    copy->m_memSizeAndFlags = m_memSizeAndFlags;
    copy->m_referenceCount = m_referenceCount;
    copy->m_springConstant = m_springConstant;
    copy->m_springDamping = m_springDamping;
    copy->m_maxPosForce = m_maxPosForce;
    copy->m_maxNegForce = m_maxNegForce;
    return copy;
}

// FUNCTION PC1.2.1 0x00928200 XB1.2.1 ? PC1.2 0x0076BF50 PC1.1 0x00814C10 PC1.0 0x00814FD0 XB1.0 ?.
inline hkPointToPlaneConstraintData::hkPointToPlaneConstraintData(hkFinishLoadedObjectFlag f) : hkConstraintData(f)
{
}
