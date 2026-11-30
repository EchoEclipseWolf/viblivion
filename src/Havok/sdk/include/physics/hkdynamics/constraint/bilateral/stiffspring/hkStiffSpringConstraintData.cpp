// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/constraint/bilateral/stiffspring/hkstiffspringconstraintdata.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkconstraintsolver/constraint/bilateral/hk1dBilateralConstraint.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkdynamics/constraint/bilateral/stiffspring/hkStiffSpringConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008F3440 XB1.2.1 ? PC1.2 0x00769040 PC1.1 F0x004185F0 PC1.0 F0x00802B80 XB1.0 ?.
int hkStiffSpringConstraintData::getType() const
{
    return HK_CONSTRAINT_TYPE_STIFFSPRING;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910DC0 XB1.2.1 ? PC1.2 0x00769020 PC1.1 0x00802CC0 PC1.0 0x00802B60 XB1.0 ?.
hkBool hkStiffSpringConstraintData::isValid() const
{
    if (m_springLength <= 0.0f)
    {
        return false;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910D90 XB1.2.1 ? PC1.2 0x00768FF0 PC1.1 0x00802C90 PC1.0 0x00814EE0 XB1.0 ?.
void hkStiffSpringConstraintData::getRuntimeInfo(
    hkBool wantRuntime, hkConstraintData::RuntimeInfo& info) const
{
    if (wantRuntime.m_bool)
    {
        info.m_numSolverResults = 1;
        info.m_sizeOfExternalRuntime = 8;
    }
    else
    {
        info.m_numSolverResults = 0;
        info.m_sizeOfExternalRuntime = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910D60 XB1.2.1 0x82835038 PC1.2 0x00780740 PC1.1 0x00814F80 PC1.0 0x00802B30 XB1.0 ?.
void hkStiffSpringConstraintData::getConstraintInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x1c;
    info.m_sizeOfJacobians = 0x30;
    info.m_numSolverResults = 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910E00 XB1.2.1 ? PC1.2 0x00769070 PC1.1 0x00802D00 PC1.0 0x00802BB0 XB1.0 ?.
hkStiffSpringConstraintData::hkStiffSpringConstraintData()
{
    m_springLength = 0.0f;
    m_pivotInA.setZero4();
    m_pivotInB.setZero4();
}

extern "C" void HK_CALL hkReplacePreviousRhs(hkReal rhs, const hkConstraintQueryIn& in, hkConstraintQueryOut& out, int numJacobiansBack);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910E30 XB1.2.1 ? PC1.2 0x007690A0 PC1.1 0x00802D30 PC1.0 0x00802BE0 XB1.0 ?.
void hkStiffSpringConstraintData::buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
    hkBeginConstraints(in, out, static_cast<hkSolverResults*>(in.m_constraintRuntime), 8);

    hk1dLinearBilateralConstraintInfo bp;
    bp.m_pivotA.setTransformedPos(*in.m_transformA, m_pivotInA);
    bp.m_pivotB.setTransformedPos(*in.m_transformB, m_pivotInB);

    hkVector4 sepDist;
    sepDist.setSub4(bp.m_pivotA, bp.m_pivotB);
    hkVector4 dir = sepDist;
    hkReal distance = dir.normalizeWithLength3();
    if (distance > 0.0f)
    {
        bp.m_constrainedDofW = dir;
    }
    else
    {
        bp.m_constrainedDofW = hkTransform::getIdentity().getColumn(0);
        distance = 0.0f;
    }
    hk1dLinearBilateralConstraintBuildJacobian(bp, in, out);

    hkReplacePreviousRhs(m_springLength - distance, in, out, 1);
}
