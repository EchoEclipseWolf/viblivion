// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkPoweredHingeConstraintData.obj).

#include <hkconstraintsolver/constraint/bilateral/hk1dBilateralConstraint.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryOut.h>
#include <hkconstraintsolver/jacobian/hkJacobianElement.h>
#include <hkdynamics/constraint/bilateral/poweredhinge/hkPoweredHingeConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>
#include <new>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009249B0 XB1.2.1 ? PC1.2 0x0077CCA0 PC1.1 0x00812720 PC1.0 0x00812670 XB1.0 ?.
void hkPoweredHingeConstraintData::getRuntimeInfo(hkBool wantRuntime, hkConstraintData::RuntimeInfo& info) const
{
    info.m_numSolverResults = 7;
    info.m_sizeOfExternalRuntime = 0x44;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00924A30 XB1.2.1 ? PC1.2 0x0077CD30 PC1.1 0x008127A0 PC1.0 0x008126F0 XB1.0 ?.
void hkPoweredHingeConstraintData::getConstraintInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x58;
    info.m_sizeOfJacobians = 0x110;
    info.m_numSolverResults = 7;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00924930 XB1.2.1 0x8284BD98 PC1.2 0x0077CC20 PC1.1 0x008126A0 PC1.0 0x008125F0 XB1.0 ?.
hkPoweredHingeConstraintData::hkPoweredHingeConstraintData()
{
    m_motorActive = true;
    m_ignoreLimits = true;
    m_targetAngle = 0;
    m_motor = HK_NULL;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00924960 XB1.2.1 0x8284BE78 PC1.2 0x0077CC50 PC1.1 0x008126D0 PC1.0 0x00812620 XB1.0 ?.
void hkPoweredHingeConstraintData::setMotor(hkConstraintMotor* motor)
{
    if (motor)
    {
        motor->addReference();
    }
    if (m_motor)
    {
        m_motor->removeReference();
    }
    m_motor = motor;
}

extern "C" void HK_CALL hk1dAngularVelocityMotorCommitJacobian(hk1dConstraintMotorInfo& info, const hkConstraintQueryIn& in, hkConstraintQueryOut& out);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00924A60 XB1.2.1 0x8284BFB8 PC1.2 0x0077CD60 PC1.1 0x008127D0 PC1.0 0x00812720 XB1.0 ?.
void hkPoweredHingeConstraintData::buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
    hkBeginConstraints(in, out, static_cast<hkSolverResults*>(in.m_constraintRuntime), 8);
    hkVector4 baseA[4];
    hkVector4Util::rotatePoints(in.m_transformA->getRotation(), &m_basisA.m_pivot, 4, baseA);
    baseA[0].add4(in.m_transformA->getTranslation());
    hkVector4 baseB[3];
    hkVector4Util::rotatePoints(in.m_transformB->getRotation(), &m_basisB.m_pivot, 3, baseB);
    baseB[0].add4(in.m_transformB->getTranslation());
    const hkVector4& pivotA = baseA[0];
    const hkVector4& axleA = baseA[1];
    const hkVector4& perpA1 = baseA[2];
    const hkVector4& perpA2 = baseA[3];
    const hkVector4& pivotB = baseB[0];
    const hkVector4& axleB = baseB[1];
    const hkVector4& perpB = baseB[2];

    {
        hk1dAngularBilateralConstraintInfo bi;
        bi.m_constrainedDofW = perpA1;
        bi.m_zeroErrorAxisAinW = perpA2;
        bi.m_perpZeroErrorAxisBinW = axleB;
        hk1dAngularBilateralConstraintBuildJacobian(bi, in, out);

        bi.m_constrainedDofW = perpA2;
        bi.m_zeroErrorAxisAinW = perpA1;
        bi.m_perpZeroErrorAxisBinW.setNeg4(axleB);
        hk1dAngularBilateralConstraintBuildJacobian(bi, in, out);
    }

    hkBallSocketConstraintBuildJacobian(pivotA, pivotB, in, out);

    hk1dAngularLimitInfo li;
    li.m_constrainedDofW = axleA;
    Runtime* runtime = static_cast<Runtime*>(in.m_constraintRuntime);
    {
        li.m_min = m_minAngle;
        li.m_max = m_maxAngle;
        const hkReal cosTheta = perpB.dot3(perpA1);
        hkVector4 c; c.setCross(perpB, axleB);
        const hkReal sinTheta = c.dot3(perpA1);
        li.m_computedAngle = hkMath::atan2fApproximation(-cosTheta, -sinTheta) + 3.14159274f;
        const hkReal delta = li.m_computedAngle - runtime->m_lastAngle;
        if (delta < -3.14159265f)
        {
            runtime->m_rotations += 1.0f;
        }
        else if (delta > 3.14159274f)
        {
            runtime->m_rotations -= 1.0f;
        }
        runtime->m_lastAngle = li.m_computedAngle;
        li.m_computedAngle = runtime->m_rotations * 6.28318548f + li.m_computedAngle;
    }

    if (m_motor && getMotorActive())
    {
        hkConstraintMotorInput input;
        input.m_lastResults.m_impulseApplied = 0.0f;
        input.m_lastResults.m_internalSolverData = 0.0f;
        hk1dAngularBuildConstraintMatrixBlock(axleA, in, *out.m_jacobians->as2Ang(), input);
        input.m_lastResults = runtime->m_solverResults[SOLVER_RESULT_MOTOR];
        input.m_stepInfo = &in;
        input.m_currentPosition = li.m_computedAngle;
        input.m_targetPosition = m_targetAngle;
        input.m_motorRuntimeData = &runtime->m_motorRuntimeData;
        hkConstraintMotorOutput output;
        m_motor->calcMotorData(input, output);
        hk1dAngularVelocityMotorCommitJacobian(output, in, out);
    }
    else if (m_maxFrictionTorque != 0.0f)
    {
        hk1dAngularFrictionInfo fi;
        fi.m_constrainedDofW = &axleA;
        fi.m_maxFrictionTorque = m_maxFrictionTorque;
        fi.m_numFriction = 1;
        fi.m_lastSolverResults = &runtime->m_solverResults[SOLVER_RESULT_FRICTION];
        hk1dAngularFrictionBuildJacobian(fi, in, out);
    }

    if (!m_ignoreLimits)
    {
        hk1dAngularLimitBuildJacobian(li, in, out);
    }
}

// FUNCTION PC1.2.1 0x009249D0 XB1.2.1 ? PC1.2 0x0077CCD0 PC1.1 0x00812740 PC1.0 0x00812690 XB1.0 ?.
inline hkPoweredHingeConstraintData::hkPoweredHingeConstraintData(hkFinishLoadedObjectFlag f) : hkLimitedHingeConstraintData(f)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008EAAC0 XB1.2.1 ? PC1.2 0x0077CCC0 PC1.1 F0x00418600 PC1.0 F0x008A6780 XB1.0 ?.
int hkPoweredHingeConstraintData::getType() const
{
    return HK_CONSTRAINT_TYPE_POWEREDHINGE;
}
