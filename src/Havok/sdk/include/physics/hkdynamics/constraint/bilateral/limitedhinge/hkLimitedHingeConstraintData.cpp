// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/constraint/bilateral/limitedhinge/hklimitedhingeconstraintdata.h).

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkconstraintsolver/constraint/bilateral/hk1dBilateralConstraint.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkdynamics/constraint/bilateral/limitedhinge/hkLimitedHingeConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00928200 XB1.2.1 ? PC1.2 F0x0076BF50 PC1.1 F0x00814C10 PC1.0 F0x00814FD0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008B2320 XB1.2.1 ? PC1.2 0x0070A760 PC1.1 0x00759B10 PC1.0 0x00759B20 XB1.0 ?.
void hkLimitedHingeConstraintData::getConstraintInfo(hkConstraintInfo& infoOut) const
{
    infoOut.m_maxSizeOfJacobians = 0;
    infoOut.m_sizeOfSchemas = 0x44;
    infoOut.m_sizeOfJacobians = 0x110;
    infoOut.m_numSolverResults = 7;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B2390 XB1.2.1 0x827C06A0 PC1.2 0x0070A7B0 PC1.1 0x00759B90 PC1.0 0x00759B70 XB1.0 ?.
hkLimitedHingeConstraintData::hkLimitedHingeConstraintData()
{
    m_minAngle = -3.14159265358979f;
    m_maxAngle = 3.14159265358979f;
    m_maxFrictionTorque = 0.0f;
    m_basisA.m_pivot.setZero4();
    m_basisA.m_axle.setZero4();
    m_basisA.m_perpToAxle1.setZero4();
    m_basisA.m_perpToAxle2.setZero4();
    m_basisB.m_pivot.setZero4();
    m_basisB.m_axle.setZero4();
    m_basisB.m_perp2FreeAxis.setZero4();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B23E0 XB1.2.1 0x827C0750 PC1.2 0x0070A800 PC1.1 0x00759BE0 PC1.0 0x00759BC0 XB1.0 ?.
void hkLimitedHingeConstraintData::setInWorldSpace(const hkTransform& bodyATransform, const hkTransform& bodyBTransform, const hkVector4& pivot, const hkVector4& axis)
{
    hkVector4 axisNorm = axis;
    axisNorm.normalize3();

    m_basisA.m_axle.setRotatedInverseDir(bodyATransform.getRotation(), axisNorm);
    m_basisB.m_axle.setRotatedInverseDir(bodyBTransform.getRotation(), axisNorm);
    m_basisA.m_pivot.setTransformedInversePos(bodyATransform, pivot);
    m_basisB.m_pivot.setTransformedInversePos(bodyBTransform, pivot);

    hkVector4Util::calculatePerpendicularVector(m_basisA.m_axle, m_basisA.m_perpToAxle1);
    m_basisA.m_perpToAxle1.normalize3();
    m_basisA.m_perpToAxle2.setCross(m_basisA.m_axle, m_basisA.m_perpToAxle1);

    hkVector4 perpWorld;
    perpWorld.setRotatedDir(bodyATransform.getRotation(), m_basisA.m_perpToAxle2);
    m_basisB.m_perp2FreeAxis.setRotatedInverseDir(bodyBTransform.getRotation(), perpWorld);

    isValid();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B2820 XB1.2.1 0x827C0B50 PC1.2 0x0070AC40 PC1.1 0x0075A020 PC1.0 0x0075A000 XB1.0 ?.
void hkLimitedHingeConstraintData::buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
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

    Runtime* runtime = static_cast<Runtime*>(in.m_constraintRuntime);
    {
        hk1dAngularLimitInfo li;
        li.m_constrainedDofW = axleA;
        li.m_min = m_minAngle;
        li.m_max = m_maxAngle;

        const hkReal cosTheta = perpB.dot3(perpA1);
        hkVector4 c; c.setCross(perpB, axleB);
        const hkReal sinTheta = c.dot3(perpA1);
        li.m_computedAngle = hkMath::atan2fApproximation(cosTheta, sinTheta);
        if (runtime->m_lastAngle - li.m_computedAngle > 3.14159274f)
        {
            li.m_computedAngle += 6.28318548f;
        }
        else if (li.m_computedAngle - runtime->m_lastAngle > 3.14159274f)
        {
            li.m_computedAngle -= 6.28318548f;
        }
        runtime->m_lastAngle = li.m_computedAngle;
        hk1dAngularLimitBuildJacobian(li, in, out);
    }

    hkBallSocketConstraintBuildJacobian(pivotA, pivotB, in, out);

    if (m_maxFrictionTorque != 0.0f)
    {
        hk1dAngularFrictionInfo fi;
        fi.m_constrainedDofW = &axleA;
        fi.m_maxFrictionTorque = m_maxFrictionTorque;
        fi.m_numFriction = 1;
        fi.m_lastSolverResults = &runtime->m_solverResults[6];
        hk1dAngularFrictionBuildJacobian(fi, in, out);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B2620 XB1.2.1 ? PC1.2 0x0070AA40 PC1.1 0x00759E20 PC1.0 0x00759E00 XB1.0 ?.
hkBool hkLimitedHingeConstraintData::isValid() const
{
    if (!(hkMath::fabs(hkMath::fabs(m_basisA.m_perpToAxle1.dot3(m_basisA.m_perpToAxle2))) < 1e-5f)) return false;
    if (!(hkMath::fabs(hkMath::fabs(m_basisB.m_perp2FreeAxis.dot3(m_basisB.m_axle))) < 1e-5f)) return false;
    if (!(hkMath::fabs(hkReal(m_basisA.m_perpToAxle1.dot3(m_basisA.m_perpToAxle1)) - 1.0f) < 1e-5f)) return false;
    if (!(hkMath::fabs(hkReal(m_basisA.m_perpToAxle2.dot3(m_basisA.m_perpToAxle2)) - 1.0f) < 1e-5f)) return false;
    if (!(hkMath::fabs(hkReal(m_basisB.m_axle.dot3(m_basisB.m_axle)) - 1.0f) < 1e-5f)) return false;
    if (!hkMath::equal(m_basisA.m_axle.dot3(m_basisA.m_axle), 1.0f, 1e-5f)) return false;

    hkReal range;
    if (m_minAngle <= 0.0f && m_maxAngle <= 0.0f)
    {
        range = hkMath::fabs(m_minAngle) + m_maxAngle;
    }
    else
    {
        range = m_maxAngle - m_minAngle;
    }
    if (range > 6.28318530717959f) return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092AA60 XB1.2.1 ? PC1.2 F0x007414F0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
int hkLimitedHingeConstraintData::getType() const
{
    return HK_CONSTRAINT_TYPE_LIMITEDHINGE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008B2350 XB1.2.1 ? PC1.2 F0x00780860 PC1.1 F0x00759B40 PC1.0 F0x00815030 XB1.0 ?.
void hkLimitedHingeConstraintData::getRuntimeInfo(hkBool wantRuntime, hkConstraintData::RuntimeInfo& info) const
{
    info.m_numSolverResults = 7;
    info.m_sizeOfExternalRuntime = 0x3c;
}
