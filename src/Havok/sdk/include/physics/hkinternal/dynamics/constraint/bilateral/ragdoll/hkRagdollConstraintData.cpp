// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkinternal/dynamics/constraint/bilateral/ragdoll/hkragdollconstraintdata.h).

#include <hkconstraintsolver/constraint/bilateral/hk1dBilateralConstraint.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
#include <hkdynamics/constraint/util/hkInternalConstraintUtils.h>
#include <hkinternal/dynamics/constraint/bilateral/ragdoll/hkRagdollConstraintData.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00911280 XB1.2.1 ? PC1.2 0x007694F0 PC1.1 0x00803180 PC1.0 0x00803030 XB1.0 ?.
hkBool hkRagdollConstraintData::isValid() const
{
    if (!(fabs(m_basisA.m_planeAxis.dot3(m_basisA.m_planeAxis) - 1.0f) <
          1e-5f))
        return false;
    if (!(fabs(m_basisB.m_planeAxis.dot3(m_basisB.m_planeAxis) - 1.0f) <
          1e-5f))
        return false;
    if (!(fabs(m_basisA.m_twistAxis.dot3(m_basisA.m_twistAxis) - 1.0f) <
          1e-5f))
        return false;
    if (!(fabs(m_basisB.m_twistAxis.dot3(m_basisB.m_twistAxis) - 1.0f) <
          1e-5f))
        return false;
    if (fabs(m_coneMinAngle) > 1.0f)
        return false;
    if (m_planeMinAngle > m_planeMaxAngle)
        return false;
    if (m_twistMinAngle > m_twistMaxAngle)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910F70 XB1.2.1 0x82835200 PC1.2 0x007691E0 PC1.1 0x00802E70 PC1.0 0x00802D20 XB1.0 ?.
void hkRagdollConstraintData::getConstraintInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x6c;
    info.m_sizeOfJacobians = 0x150;
    info.m_numSolverResults = 9;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910FA0 XB1.2.1 0x82835228 PC1.2 0x00769210 PC1.1 0x00802EA0 PC1.0 0x00802D50 XB1.0 ?.
void hkRagdollConstraintData::getRuntimeInfo(hkBool wantRuntime, hkConstraintData::RuntimeInfo& info) const
{
    info.m_numSolverResults = 9;
    info.m_sizeOfExternalRuntime = 0x48;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00911000 XB1.2.1 ? PC1.2 0x00769270 PC1.1 0x00802F00 PC1.0 0x00802DB0 XB1.0 ?.
hkRagdollConstraintData::hkRagdollConstraintData()
{
    m_coneMinAngle = 1.0f;
    m_planeMinAngle = -0.025f;
    m_planeMaxAngle = 0.025f;
    m_twistMinAngle = -0.5236f;
    m_twistMaxAngle = 0.5236f;
    m_maxFrictionTorque = 0.0f;
    m_basisA.m_pivot.setZero4();
    m_basisA.m_planeAxis.setZero4();
    m_basisA.m_twistAxis.setZero4();
    m_basisB.m_pivot.setZero4();
    m_basisB.m_planeAxis.setZero4();
    m_basisB.m_twistAxis.setZero4();
    m_anglesAreNotStoredInHavok30Format = true;
}

extern "C" bool processFlyingColors(int component);
// Name src: inferred
// GLOBAL PC1.2.1 0x00BA8350 XB1.2.1 0x82AEC898 PC1.2 0x00B9CD50 PC1.1 0x00B673A8 PC1.0 0x00B4D720 XB1.0 ?. Name src: inferred
bool hkRagdollConstraintData_licensed;

// Cone limit between the twist axes and the plane limit of twist A against plane B.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00911060 XB1.2.1 0x82835368 PC1.2 0x007692D0 PC1.1 0x00802F60 PC1.0 0x00802E10 XB1.0 ?.
void hkRagdollConstraintData::buildLimits(const hkVector4& twistAxisA, const hkVector4& twistAxisB, const hkVector4& planeAxisB, const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
    hk1dAngularLimitInfo limit;
    hkVector4 dir; dir.setCross(twistAxisA, twistAxisB);
    const hkReal coneMin = -m_coneMinAngle;
    hkReal len2 = dir.lengthSquared3();
    if (!(len2 < 1.192092896e-07f))
    {
        const hkReal len = hkMath::sqrt(len2);
        const hkReal angle = -hkMath::atan2fApproximation(len, twistAxisA.dot3(twistAxisB));
        limit.m_constrainedDofW.setMul4(hkSimdReal(1.0f / len), dir);
        limit.m_min = coneMin;
        limit.m_max = 100.0f;
        limit.m_computedAngle = angle;
        hk1dAngularLimitBuildJacobian(limit, in, out);
    }
    const hkReal planeMax = m_planeMaxAngle;
    const hkReal planeMin = m_planeMinAngle;
    dir.setCross(twistAxisA, planeAxisB);
    len2 = dir.lengthSquared3();
    if (!(len2 < 1.192092896e-07f))
    {
        const hkReal len = hkMath::sqrt(len2);
        const hkReal angle = hkMath::atan2fApproximation(twistAxisA.dot3(planeAxisB), len);
        limit.m_constrainedDofW.setMul4(hkSimdReal(1.0f / len), dir);
        limit.m_min = planeMin;
        limit.m_max = planeMax;
        limit.m_computedAngle = angle;
        hk1dAngularLimitBuildJacobian(limit, in, out);
    }
}

/* ball-socket, cone/plane limits, the twist limit about the averaged twist axis and the optional angular friction */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00911480 XB1.2.1 0x82835798 PC1.2 0x007696F0 PC1.1 0x00803350 PC1.0 0x00803200 XB1.0 ?.
void hkRagdollConstraintData::buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
    if (!hkRagdollConstraintData_licensed && !(hkRagdollConstraintData_licensed = processFlyingColors(1)))
    {
        return;
    }
    hkBeginConstraints(in, out, static_cast<hkSolverResults*>(in.m_constraintRuntime), 8);

    hkVector4 baseA[3];
    hkVector4Util::rotatePoints(in.m_transformA->getRotation(), &m_basisA.m_pivot, 3, baseA);
    baseA[0].add4(in.m_transformA->getTranslation());
    hkVector4 baseB[3];
    hkVector4Util::rotatePoints(in.m_transformB->getRotation(), &m_basisB.m_pivot, 3, baseB);
    baseB[0].add4(in.m_transformB->getTranslation());
    const hkVector4& planeA = baseA[1];
    const hkVector4& planeB = baseB[1];

    buildLimits(baseA[2], baseB[2], planeB, in, out);

    {
        hk1dAngularLimitInfo twist;
        twist.m_min = m_twistMinAngle;
        twist.m_max = m_twistMaxAngle;
        twist.m_constrainedDofW = baseA[2];
        hkInternalConstraintUtils::inlineCalcRelativeAngle(baseA[2], baseB[2], planeA, planeB, twist.m_constrainedDofW, twist.m_computedAngle);
        hk1dAngularLimitBuildJacobian(twist, in, out);
    }

    hkBallSocketConstraintBuildJacobian(baseA[0], baseB[0], in, out);

    if (m_maxFrictionTorque > 0.0f)
    {
        hk1dAngularFrictionInfo friction;
        friction.m_maxFrictionTorque = m_maxFrictionTorque;
        friction.m_constrainedDofW = &in.m_transformA->getRotation().getColumn(0);
        friction.m_numFriction = 3;
        friction.m_lastSolverResults = static_cast<const hkSolverResults*>(in.m_constraintRuntime) + 6;
        hk1dAngularFrictionBuildJacobian(friction, in, out);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004059C0 XB1.2.1 ? PC1.2 F0x004129A0 PC1.1 F0x00412350 PC1.0 F0x0079F2E0 XB1.0 ?.
int hkRagdollConstraintData::getType() const
{
    return HK_CONSTRAINT_TYPE_RAGDOLL;
}
