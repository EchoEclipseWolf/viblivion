// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/constraint/bilateral/prismatic/hkprismaticconstraintdata.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkconstraintsolver/constraint/bilateral/hk1dBilateralConstraint.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryOut.h>
#include <hkconstraintsolver/jacobian/hkJacobianElement.h>
#include <hkdynamics/constraint/bilateral/prismatic/hkPrismaticConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
#include <hkdynamics/constraint/motor/hkConstraintMotor.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>
#include <new>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00911780 XB1.2.1 ? PC1.2 0x0076CB90 PC1.1 F0x00417FB0 PC1.0 F0x00803500 XB1.0 ?.
int hkPrismaticConstraintData::getType() const { return HK_CONSTRAINT_TYPE_PRISMATIC; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00911880 XB1.2.1 ? PC1.2 0x00769AE0 PC1.1 0x00803740 PC1.0 0x00803600 XB1.0 ?.
hkBool hkPrismaticConstraintData::isValid() const
{
    if (!(fabs(fabs(m_basisB.m_shaft.dot3(
              m_basisB.m_perpToShaft))) < 1e-5f))
        return false;
    if (!(fabs(m_basisB.m_perpToShaft.dot3(
              m_basisB.m_perpToShaft) - 1.0f) < 1e-5f))
        return false;
    if (!(fabs(m_basisB.m_shaft.dot3(m_basisB.m_shaft) - 1.0f) <
          1e-5f))
        return false;
    if (m_minLimit > m_maxLimit)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00911850 XB1.2.1 0x82835C48 PC1.2 0x00769AB0 PC1.1 0x00803710 PC1.0 0x008035D0 XB1.0 ?.
void hkPrismaticConstraintData::getConstraintInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x54;
    info.m_sizeOfJacobians = 0x120;
    info.m_numSolverResults = 7;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B2350 XB1.2.1 ? PC1.2 0x00780860 PC1.1 0x00759B40 PC1.0 F0x00815030 XB1.0 ?.
void hkPrismaticConstraintData::getRuntimeInfo(hkBool wantRuntime, hkConstraintData::RuntimeInfo& info) const
{
    info.m_numSolverResults = 7;
    info.m_sizeOfExternalRuntime = 0x3c;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009117E0 XB1.2.1 0x82835B70 PC1.2 0x00769A40 PC1.1 0x008036A0 PC1.0 0x00803560 XB1.0 ?.
hkPrismaticConstraintData::hkPrismaticConstraintData()
{
    m_minLimit = -HK_REAL_MAX;
    m_maxLimit = HK_REAL_MAX;
    m_basisA.m_pivot.setZero4();
    m_basisB.m_pivot.setZero4();
    m_basisA.m_shaft.setZero4();
    m_basisB.m_shaft.setZero4();
    m_basisB.m_perpToShaft.setZero4();
    m_maxFrictionForce = 0.0f;
    m_basisA.m_BtoAoffsetRotation.setIdentity();
    m_motorTargetPosition = 0.0f;
    m_motor = HK_NULL;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094D1B0 XB1.2.1 ? PC1.2 0x007A5550 PC1.1 0x008401F0 PC1.0 0x008400D0 XB1.0 ?.
float hkPrismaticConstraintData::getMinLinearLimit() const
{
	return m_minLimit;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094D1C0 XB1.2.1 ? PC1.2 0x007A5560 PC1.1 0x00840200 PC1.0 0x008400E0 XB1.0 ?.
float hkPrismaticConstraintData::getMaxLinearLimit() const
{
	return m_maxLimit;
}

extern "C" void HK_CALL hk1dLinearVelocityMotorCommitJacobian(hk1dConstraintMotorInfo& info, const hkConstraintQueryIn& in, hkConstraintQueryOut& out);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009119A0 XB1.2.1 0x82835DA0 PC1.2 0x00769C00 PC1.1 0x00803860 PC1.0 0x00803720 XB1.0 ?.
void hkPrismaticConstraintData::buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
    hkBeginConstraints(in, out, static_cast<hkSolverResults*>(in.m_constraintRuntime), 8);
    hkVector4 baseA[5];
    hkVector4Util::rotatePoints(in.m_transformA->getRotation(), &m_basisA.m_pivot, 5, baseA);
    baseA[0].add4(in.m_transformA->getTranslation());
    const hkTransform& transformB = *in.m_transformB;
    hkVector4 baseB[3];
    hkVector4Util::rotatePoints(transformB.getRotation(), &m_basisB.m_pivot, 3, baseB);
    baseB[0].add4(transformB.getTranslation());
    const hkVector4& pivotA = baseA[0];
    const hkVector4& pivotB = baseB[0];
    const hkVector4& shaftB = baseB[1];
    const hkVector4& perpB = baseB[2];

    {
        hk1dAngularBilateralConstraintInfo bi;
        bi.m_zeroErrorAxisAinW = baseA[2];
        bi.m_perpZeroErrorAxisBinW = transformB.getRotation().getColumn(1);
        bi.m_constrainedDofW = baseA[4];
        hk1dAngularBilateralConstraintBuildJacobian(bi, in, out);

        hk1dAngularBilateralConstraintInfo bi2;
        bi2.m_zeroErrorAxisAinW = baseA[3];
        bi2.m_perpZeroErrorAxisBinW = transformB.getRotation().getColumn(2);
        bi2.m_constrainedDofW = bi.m_zeroErrorAxisAinW;
        hk1dAngularBilateralConstraintBuildJacobian(bi2, in, out);

        bi2.m_constrainedDofW = bi2.m_zeroErrorAxisAinW;
        bi2.m_zeroErrorAxisAinW = bi.m_constrainedDofW;
        bi2.m_perpZeroErrorAxisBinW = transformB.getRotation().getColumn(0);
        hk1dAngularBilateralConstraintBuildJacobian(bi2, in, out);
    }

    hkReal currentPosition;
    {
        hkVector4 diff; diff.setSub4(pivotA, pivotB);
        const hkSimdReal pos = diff.dot3(shaftB);
        currentPosition = pos;
        hk1dLinearBilateralConstraintInfo li;
        li.m_pivotA = pivotA;
        li.m_pivotB.setAddMul4(pivotB, shaftB, pos);
        li.m_constrainedDofW = perpB;
        hk1dLinearBilateralConstraintBuildJacobian(li, in, out);
        li.m_constrainedDofW.setCross(shaftB, li.m_constrainedDofW);
        hk1dLinearBilateralConstraintBuildJacobian(li, in, out);
    }

    {
        hk1dLinearLimitInfo limit;
        limit.m_min = m_minLimit;
        limit.m_max = m_maxLimit;
        limit.m_pivotA = pivotA;
        limit.m_pivotB = pivotB;
        limit.m_constrainedDofW = shaftB;
        hk1dLinearLimitBuildJacobian(limit, in, out);
    }

    Runtime* runtime = static_cast<Runtime*>(in.m_constraintRuntime);
    if (m_motor)
    {
        hkConstraintMotorInput input;
        hk1dLinearBuildConstraintMatrixBlock(shaftB, pivotA, in, *out.m_jacobians->as1Lin2Ang(), input);
        input.m_lastResults = runtime->m_solverResults[6];
        input.m_stepInfo = &in;
        input.m_currentPosition = currentPosition;
        input.m_targetPosition = m_motorTargetPosition;
        input.m_motorRuntimeData = &runtime->m_motorRuntimeData;
        hkConstraintMotorOutput output;
        m_motor->calcMotorData(input, output);
        hk1dLinearVelocityMotorCommitJacobian(output, in, out);
    }
    else if (m_maxFrictionForce > 0.0f)
    {
        hk1dLinearFrictionInfo fi;
        fi.m_pivot = pivotA;
        fi.m_constrainedDofW = shaftB;
        fi.m_maxFrictionForce = m_maxFrictionForce;
        fi.m_lastSolverResults = &runtime->m_solverResults[6];
        hk1dLinearFrictionBuildJacobian(fi, in, out);
    }
}

// FUNCTION PC1.2.1 0x00911790 XB1.2.1 0x82835B08 PC1.2 0x007699F0 PC1.1 0x00803650 PC1.0 0x00803510 XB1.0 ?.
inline hkPrismaticConstraintData::hkPrismaticConstraintData(hkFinishLoadedObjectFlag f) : hkConstraintData(f)
{
}
