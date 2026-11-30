// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkWheelConstraintData.obj).

#include <hkconstraintsolver/constraint/bilateral/hk1dBilateralConstraint.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkdynamics/constraint/bilateral/wheel/hkWheelConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910820 XB1.2.1 ? PC1.2 0x00768AB0 PC1.1 0x00802750 PC1.0 0x008025F0 XB1.0 ?.
hkBool hkWheelConstraintData::isValid() const
{
    if (!(fabs(fabs(m_basisB.m_suspensionAxis.dot3(m_basisB.m_perpToSuspensionAxis))) < 1e-5f))
        return false;
    if (!(fabs(fabs(m_basisB.m_steeringAxis.dot3(m_basisB.m_perpToSteeringAxis))) < 1e-5f))
        return false;
    if (!(fabs(m_basisB.m_perpToSuspensionAxis.dot3(m_basisB.m_perpToSuspensionAxis) - 1.0f) < 1e-5f))
        return false;
    if (!(fabs(m_basisB.m_steeringAxis.dot3(m_basisB.m_steeringAxis) - 1.0f) < 1e-5f))
        return false;
    if (!(fabs(m_basisB.m_suspensionAxis.dot3(m_basisB.m_suspensionAxis) - 1.0f) < 1e-5f))
        return false;
    if (!hkMath::equal(m_basisA.m_axle.dot3(m_basisA.m_axle), 1.0f, 0.00001f))
        return false;
    if (!hkMath::equal(m_basisB.m_referenceAxle.dot3(m_basisB.m_referenceAxle), 1.0f, 0.00001f))
        return false;
    if (m_suspensionMinLimit > m_suspensionMaxLimit)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009107B0 XB1.2.1 ? PC1.2 0x00768A40 PC1.1 F0x00405350 PC1.0 0x00802580 XB1.0 ?.
int hkWheelConstraintData::getType() const
{
    return HK_CONSTRAINT_TYPE_WHEEL;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910750 XB1.2.1 0x82834A18 PC1.2 0x007689E0 PC1.1 0x00802690 PC1.0 0x00802520 XB1.0 ?.
void hkWheelConstraintData::getConstraintInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x48;
    info.m_sizeOfJacobians = 0x100;
    info.m_numSolverResults = 8;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910780 XB1.2.1 0x82834A40 PC1.2 0x00768A10 PC1.1 0x008026C0 PC1.0 0x00802550 XB1.0 ?.
void hkWheelConstraintData::getRuntimeInfo(hkBool wantRuntime, hkConstraintData::RuntimeInfo& info) const
{
    if (wantRuntime)
    {
        info.m_numSolverResults = 6;
        info.m_sizeOfExternalRuntime = 0x30;
    }
    else
    {
        info.m_numSolverResults = 0;
        info.m_sizeOfExternalRuntime = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009107C0 XB1.2.1 ? PC1.2 0x00768A50 PC1.1 0x008026F0 PC1.0 0x00802590 XB1.0 ?.
hkWheelConstraintData::hkWheelConstraintData()
{
    m_suspensionMinLimit = -0.5f;
    m_suspensionMaxLimit = 0.5f;
    m_suspensionStrength = 0.0f;
    m_suspensionDamping = 0.0f;
    m_basisA.m_pivot.setZero4();
    m_basisB.m_pivot.setZero4();
    m_basisB.m_steeringAxis.setZero4();
    m_basisB.m_perpToSteeringAxis.setZero4();
    m_basisA.m_axle.setZero4();
    m_basisB.m_referenceAxle.setZero4();
    m_basisB.m_suspensionAxis.setZero4();
    m_basisB.m_perpToSuspensionAxis.setZero4();
}

/* Two angular rows keep the axle perpendicular to the steering axis (and aligned with the reference axle), two linear rows keep the
   pivot on the suspension line, then the suspension limit and the soft suspension spring. */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910A40 XB1.2.1 0x82834D78 PC1.2 0x00768CD0 PC1.1 0x00802970 PC1.0 0x00802810 XB1.0 ?.
void hkWheelConstraintData::buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
    hkBeginConstraints(in, out, static_cast<hkSolverResults*>(in.m_constraintRuntime), 8);

    hkVector4 baseA[2];
    hkVector4Util::rotatePoints(in.m_transformA->getRotation(), &m_basisA.m_pivot, 2, baseA);
    baseA[0].add4(in.m_transformA->getTranslation());
    hkVector4 baseB[6];
    hkVector4Util::rotatePoints(in.m_transformB->getRotation(), &m_basisB.m_pivot, 6, baseB);
    baseB[0].add4(in.m_transformB->getTranslation());
    const hkVector4& pivotA = baseA[0];
    const hkVector4& axleA = baseA[1];
    const hkVector4& pivotB = baseB[0];
    const hkVector4& steeringB = baseB[1];
    const hkVector4& perpSteeringB = baseB[2];
    const hkVector4& suspensionB = baseB[3];
    const hkVector4& perpSuspensionB = baseB[4];

    {
        hk1dAngularBilateralConstraintInfo bi;
        bi.m_constrainedDofW.setCross(axleA, steeringB);
        bi.m_zeroErrorAxisAinW = axleA;
        bi.m_perpZeroErrorAxisBinW = steeringB;
        hk1dAngularBilateralConstraintBuildJacobian(bi, in, out);
    }
    {
        hk1dAngularBilateralConstraintInfo bi;
        bi.m_constrainedDofW.setNeg4(steeringB);
        bi.m_zeroErrorAxisAinW = axleA;
        bi.m_perpZeroErrorAxisBinW = perpSteeringB;
        hk1dAngularBilateralConstraintBuildJacobian(bi, in, out);
    }
    {
        hkVector4 diff; diff.setSub4(pivotA, pivotB);
        const hkReal d = diff.dot3(suspensionB);
        hk1dLinearBilateralConstraintInfo bp;
        bp.m_pivotA = pivotA;
        bp.m_pivotB.setAddMul4(pivotB, suspensionB, hkSimdReal(d));
        bp.m_constrainedDofW = perpSuspensionB;
        hk1dLinearBilateralConstraintBuildJacobian(bp, in, out);
        bp.m_constrainedDofW.setCross(suspensionB, bp.m_constrainedDofW);
        hk1dLinearBilateralConstraintBuildJacobian(bp, in, out);
    }
    {
        hk1dLinearLimitInfo li;
        li.m_pivotA = pivotA;
        li.m_pivotB = pivotB;
        li.m_min = m_suspensionMinLimit;
        li.m_max = m_suspensionMaxLimit;
        li.m_constrainedDofW = suspensionB;
        hk1dLinearLimitBuildJacobian(li, in, out);
    }
    hkSetTauAndDamping(m_suspensionStrength, m_suspensionDamping, out);
    {
        hk1dLinearBilateralConstraintInfo bp;
        bp.m_pivotA = pivotA;
        bp.m_pivotB = pivotB;
        bp.m_constrainedDofW = suspensionB;
        hk1dLinearBilateralConstraintBuildJacobian(bp, in, out);
    }
    hkRestoreTauAndDamping(out);
}
