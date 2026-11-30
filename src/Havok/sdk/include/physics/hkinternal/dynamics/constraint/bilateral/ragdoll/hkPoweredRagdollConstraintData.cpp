// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkPoweredRagdollConstraintData.obj).

#include <hkconstraintsolver/constraint/bilateral/hk1dBilateralConstraint.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryOut.h>
#include <hkconstraintsolver/jacobian/hkJacobianElement.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
#include <hkdynamics/constraint/motor/hkConstraintMotor.h>
#include <hkdynamics/constraint/util/hkInternalConstraintUtils.h>
#include <hkinternal/dynamics/constraint/bilateral/ragdoll/hkPoweredRagdollConstraintData.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>
#include <new>
extern "C" bool processFlyingColors(int component);
extern "C" void HK_CALL hk1dAngularVelocityMotorCommitJacobian(hk1dConstraintMotorInfo& info, const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
/* set once the keycode component (1) has been validated for the powered ragdoll */
// GLOBAL PC1.2.1 0x00BA8508 XB1.2.1 0x82AEC9B0 PC1.2 0x00B9CF08 PC1.1 0x00B6776C PC1.0 0x00B4DAEC XB1.0 ?. Name src: inferred
bool hkPoweredRagdollConstraintData_licensed;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00924E10 XB1.2.1 ? PC1.2 0x0077D110 PC1.1 0x00812B80 PC1.0 0x00812AD0 XB1.0 ?.
void hkPoweredRagdollConstraintData::getRuntimeInfo(hkBool wantRuntime, hkConstraintData::RuntimeInfo& info) const
{
    info.m_numSolverResults = 9;
    info.m_sizeOfExternalRuntime = 0x54;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00924E30 XB1.2.1 ? PC1.2 F0x006C07F0 PC1.1 F0x00686C40 PC1.0 F0x007A3C10 XB1.0 ?.
int hkPoweredRagdollConstraintData::getType() const
{
    return HK_CONSTRAINT_TYPE_POWEREDRAGDOLL;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00924EC0 XB1.2.1 ? PC1.2 0x0077D1B0 PC1.1 0x00812C20 PC1.0 0x00812B70 XB1.0 ?.
void hkPoweredRagdollConstraintData::getConstraintInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0xa8;
    info.m_sizeOfJacobians = 0x150;
    info.m_numSolverResults = 9;
}

// FUNCTION PC1.2.1 0x00924E40 XB1.2.1 ? PC1.2 0x0077D130 PC1.1 0x00812BA0 PC1.0 0x00812AF0 XB1.0 ?.
hkPoweredRagdollConstraintData::~hkPoweredRagdollConstraintData()
{
    if (m_twistMotor) m_twistMotor->removeReference();
    if (m_coneMotor) m_coneMotor->removeReference();
    if (m_planeMotor) m_planeMotor->removeReference();
}

/* the ragdoll limits plus three angular velocity motors (twist, cone, plane) driving the relative orientation towards m_targetFrameAinB */
// 0.5 * r * (3 - x * r * r) with r = rsqrt(x), x = |v|^2 (SSE, as the game normalizes the cone perpendiculars).
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00924F40 XB1.2.1 0x8284C570 PC1.2 0x0077D230 PC1.1 0x00812CA0 PC1.0 0x00812BF0 XB1.0 ?.
void hkPoweredRagdollConstraintData::buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
    if (!hkPoweredRagdollConstraintData_licensed && !(hkPoweredRagdollConstraintData_licensed = processFlyingColors(1)))
    {
        return;
    }
    hkBeginConstraints(in, out, static_cast<hkSolverResults*>(in.m_constraintRuntime), 8);

    ConstraintBasisA baseA;
    {
        hkVector4Util::rotatePoints(in.m_transformA->getRotation(), &m_basisA.m_pivot, 3, &baseA.m_pivot);
        baseA.m_pivot.add4(in.m_transformA->getTranslation());
    }
    ConstraintBasisB baseB;
    {
        hkVector4Util::rotatePoints(in.m_transformB->getRotation(), &m_basisB.m_pivot, 3, &baseB.m_pivot);
        baseB.m_pivot.add4(in.m_transformB->getTranslation());
    }

    /* cone and plane limits, then the twist limit */
    buildLimits(baseA.m_twistAxis, baseB.m_twistAxis, baseB.m_planeAxis, in, out);
    {
        hk1dAngularLimitInfo twist;
        twist.m_min = m_twistMinAngle;
        twist.m_max = m_twistMaxAngle;
        twist.m_constrainedDofW = baseA.m_twistAxis;
        hkInternalConstraintUtils::calcRelativeAngle(baseA.m_twistAxis, baseB.m_twistAxis, baseA.m_planeAxis, baseB.m_planeAxis, twist.m_constrainedDofW, twist.m_computedAngle);
        hk1dAngularLimitBuildJacobian(twist, in, out);
    }
    hkBallSocketConstraintBuildJacobian(baseA.m_pivot, baseB.m_pivot, in, out);

    if (m_motorsActive)
    {
        /* the target frame of A in world space: column 0 twist, 1 plane, 2 the cone reference */
        hkMatrix3 target;
        target.setMul(in.m_transformB->getRotation(), m_targetFrameAinB);
        Runtime* runtime = getRuntime(in.m_constraintRuntime);
        hkConstraintMotorInput input;
        input.m_stepInfo = &in;
        if (m_twistMotor)
        {
            hkVector4 axis;
            hkConstraintMotorOutput output;
            hkInternalConstraintUtils::calcRelativeAngle(baseA.m_twistAxis, baseB.m_twistAxis, baseA.m_planeAxis, baseB.m_planeAxis, axis, input.m_currentPosition);
            hkInternalConstraintUtils::calcRelativeAngle(target.getColumn(0), baseB.m_twistAxis, target.getColumn(1), baseB.m_planeAxis, axis, input.m_targetPosition);
            hk1dAngularBuildConstraintMatrixBlock(axis, in, *out.m_jacobians->as2Ang(), input);
            input.m_lastResults = runtime->m_solverResults[6];
            input.m_motorRuntimeData = &runtime->m_motorRuntimeData[0];
            m_twistMotor->calcMotorData(input, output);
            hk1dAngularVelocityMotorCommitJacobian(output, in, out);
        }
        if (m_planeMotor)
        {
            hkVector4 axis;
            hkConstraintMotorOutput output;
            hkInternalConstraintUtils::calcRelativeAngle(baseA.m_planeAxis, baseB.m_planeAxis, baseA.m_twistAxis, baseB.m_twistAxis, axis, input.m_currentPosition);
            hkInternalConstraintUtils::calcRelativeAngle(target.getColumn(1), baseB.m_planeAxis, target.getColumn(0), baseB.m_twistAxis, axis, input.m_targetPosition);
            input.m_lastResults = runtime->m_solverResults[7];
            input.m_motorRuntimeData = &runtime->m_motorRuntimeData[1];
            hk1dAngularBuildConstraintMatrixBlock(axis, in, *out.m_jacobians->as2Ang(), input);
            m_planeMotor->calcMotorData(input, output);
            hk1dAngularVelocityMotorCommitJacobian(output, in, out);
        }
        if (m_coneMotor)
        {
            /* the cone motor turns about the normalized perpendiculars of the twist and plane axes */
            hkVector4 perpA; perpA.setCross(baseA.m_twistAxis, baseA.m_planeAxis);
            perpA.normalize3();
            hkVector4 perpB; perpB.setCross(baseB.m_twistAxis, baseB.m_planeAxis);
            perpB.normalize3();
            hkVector4 coneAxis;
            hkConstraintMotorOutput output;
            hkInternalConstraintUtils::calcRelativeAngle(perpA, perpB, baseA.m_twistAxis, baseB.m_twistAxis, coneAxis, input.m_currentPosition);
            hkInternalConstraintUtils::calcRelativeAngle(target.getColumn(2), perpB, target.getColumn(0), baseB.m_twistAxis, coneAxis, input.m_targetPosition);
            hk1dAngularBuildConstraintMatrixBlock(coneAxis, in, *out.m_jacobians->as2Ang(), input);
            input.m_lastResults = runtime->m_solverResults[8];
            input.m_motorRuntimeData = &runtime->m_motorRuntimeData[2];
            m_coneMotor->calcMotorData(input, output);
            hk1dAngularVelocityMotorCommitJacobian(output, in, out);
        }
    }
    else if (m_maxFrictionTorque > 0.0f)
    {
        hk1dAngularFrictionInfo friction;
        friction.m_maxFrictionTorque = m_maxFrictionTorque;
        friction.m_constrainedDofW = &in.m_transformA->getRotation().getColumn(0);
        friction.m_numFriction = 3;
        friction.m_lastSolverResults = static_cast<hkSolverResults*>(in.m_constraintRuntime) + 6;
        hk1dAngularFrictionBuildJacobian(friction, in, out);
    }
}

// FUNCTION PC1.2.1 0x00924EF0 XB1.2.1 ? PC1.2 0x0077D1E0 PC1.1 0x00812C50 PC1.0 0x00812BA0 XB1.0 ?.
inline hkPoweredRagdollConstraintData::hkPoweredRagdollConstraintData(hkFinishLoadedObjectFlag f) : hkRagdollConstraintData(f)
{
}
