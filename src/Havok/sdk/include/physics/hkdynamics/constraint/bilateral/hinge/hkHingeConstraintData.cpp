// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/constraint/bilateral/hinge/hkhingeconstraintdata.h).

#include <hkconstraintsolver/constraint/bilateral/hk1dBilateralConstraint.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkdynamics/constraint/bilateral/hinge/hkHingeConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00913900 XB1.2.1 ? PC1.2 0x0076BBE0 PC1.1 0x008057F0 PC1.0 0x008056C0 XB1.0 ?.
hkBool hkHingeConstraintData::isValid() const
{
    if (!(fabs(fabs(m_basisA.m_perpToAxle1.dot3(
              m_basisA.m_perpToAxle2))) < 1e-5f))
        return false;
    if (!(fabs(m_basisA.m_perpToAxle1.dot3(
              m_basisA.m_perpToAxle1) - 1.0f) < 1e-5f))
        return false;
    if (!(fabs(m_basisA.m_perpToAxle2.dot3(
              m_basisA.m_perpToAxle2) - 1.0f) < 1e-5f))
        return false;
    if (!(fabs(m_basisB.m_axle.dot3(m_basisB.m_axle) - 1.0f) < 1e-5f))
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00913A20 XB1.2.1 0x828381C8 PC1.2 0x0076BD00 PC1.1 0x00805910 PC1.0 0x008057E0 XB1.0 ?.
void hkHingeConstraintData::buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
    hkBeginConstraints(in, out, static_cast<hkSolverResults*>(in.m_constraintRuntime), 8);
    hkVector4 baseA[3];
    hkVector4Util::rotatePoints(in.m_transformA->getRotation(), &m_basisA.m_pivot, 3, baseA);
    baseA[0].add4(in.m_transformA->getTranslation());
    hkVector4 baseB[2];
    hkVector4Util::rotatePoints(in.m_transformB->getRotation(), &m_basisB.m_pivot, 2, baseB);
    baseB[0].add4(in.m_transformB->getTranslation());
    const hkVector4& pivotA = baseA[0];
    const hkVector4& perpA1 = baseA[1];
    const hkVector4& perpA2 = baseA[2];
    const hkVector4& pivotB = baseB[0];
    const hkVector4& axleB = baseB[1];

    hk1dAngularBilateralConstraintInfo bi;
    bi.m_constrainedDofW = perpA1;
    bi.m_zeroErrorAxisAinW = perpA2;
    bi.m_perpZeroErrorAxisBinW = axleB;
    hk1dAngularBilateralConstraintBuildJacobian(bi, in, out);

    bi.m_constrainedDofW = perpA2;
    bi.m_zeroErrorAxisAinW = perpA1;
    bi.m_perpZeroErrorAxisBinW.setNeg4(axleB);
    hk1dAngularBilateralConstraintBuildJacobian(bi, in, out);

    hkBallSocketConstraintBuildJacobian(pivotA, pivotB, in, out);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00913870 XB1.2.1 ? PC1.2 0x0076BB50 PC1.1 0x00805760 PC1.0 0x00805630 XB1.0 ?.
void hkHingeConstraintData::getConstraintInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x2c;
    info.m_sizeOfJacobians = 0xd0;
    info.m_numSolverResults = 5;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009138A0 XB1.2.1 ? PC1.2 0x0076BB80 PC1.1 0x00805790 PC1.0 0x00805660 XB1.0 ?.
void hkHingeConstraintData::getRuntimeInfo(hkBool wantRuntime, hkConstraintData::RuntimeInfo& info) const
{
    if (wantRuntime)
    {
        info.m_numSolverResults = 5;
        info.m_sizeOfExternalRuntime = 0x28;
    }
    else
    {
        info.m_numSolverResults = 0;
        info.m_sizeOfExternalRuntime = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009138D0 XB1.2.1 ? PC1.2 0x0076BBB0 PC1.1 0x008057C0 PC1.0 0x00805690 XB1.0 ?.
hkHingeConstraintData::hkHingeConstraintData()
{
    m_basisA.m_pivot.setZero4();
    m_basisA.m_perpToAxle1.setZero4();
    m_basisA.m_perpToAxle2.setZero4();
    m_basisB.m_pivot.setZero4();
    m_basisB.m_axle.setZero4();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008ECC50 XB1.2.1 ? PC1.2 F0x007455B0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
int hkHingeConstraintData::getType() const
{
    return HK_CONSTRAINT_TYPE_HINGE;
}
