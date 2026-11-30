// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/constraint/bilateral/ballandsocket/hkballandsocketconstraintdata.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/filter/group/hkGroupFilter.h>
#include <hkconstraintsolver/constraint/bilateral/hk1dBilateralConstraint.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkdynamics/constraint/bilateral/ballandsocket/hkBallAndSocketConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00913C50 XB1.2.1 ? PC1.2 0x0076BF30 PC1.1 0x00805B40 PC1.0 0x00805A20 XB1.0 ?.
void hkBallAndSocketConstraintData::setInBodySpace(
    const hkVector4& pivotA, const hkVector4& pivotB)
{
    m_pivotInA = pivotA;
    m_pivotInB = pivotB;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092A380 XB1.2.1 ? PC1.2 0x00725C70 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
int hkBallAndSocketConstraintData::getType() const { return HK_CONSTRAINT_TYPE_BALLANDSOCKET; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00913BB0 XB1.2.1 ? PC1.2 0x0076BE90 PC1.1 0x00805AA0 PC1.0 0x00805970 XB1.0 ?.
void hkBallAndSocketConstraintData::getConstraintInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x24;
    info.m_sizeOfJacobians = 0x90;
    info.m_numSolverResults = 3;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00913BE0 XB1.2.1 ? PC1.2 0x0076BEC0 PC1.1 0x00805AD0 PC1.0 0x008059A0 XB1.0 ?.
void hkBallAndSocketConstraintData::getRuntimeInfo(hkBool wantRuntime, hkConstraintData::RuntimeInfo& info) const
{
    if (wantRuntime)
    {
        info.m_numSolverResults = 3;
        info.m_sizeOfExternalRuntime = 0x18;
    }
    else
    {
        info.m_numSolverResults = 0;
        info.m_sizeOfExternalRuntime = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00913C70 XB1.2.1 0x828384C0 PC1.2 0x0076BF80 PC1.1 0x00805B60 PC1.0 0x00805A40 XB1.0 ?.
void hkBallAndSocketConstraintData::buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
    hkVector4 pivotAws;
    pivotAws._setTransformedPos(*in.m_transformA, m_pivotInA);
    hkVector4 pivotBws;
    pivotBws._setTransformedPos(*in.m_transformB, m_pivotInB);
    hkBeginConstraints(in, out, static_cast<hkSolverResults*>(in.m_constraintRuntime), 8);
    hkBallSocketConstraintBuildJacobian(pivotAws, pivotBws, in, out);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00913C30 XB1.2.1 ? PC1.2 0x0076BF10 PC1.1 0x00805B20 PC1.0 0x00805A00 XB1.0 ?.
hkBallAndSocketConstraintData::hkBallAndSocketConstraintData()
{
    m_pivotInA.setZero4();
    m_pivotInB.setZero4();
}

// FUNCTION PC1.2.1 0x0092A4E0 XB1.2.1 ? PC1.2 0x00782810 PC1.1 0x00817010 PC1.0 0x00816FD0 XB1.0 ?.
hkGroupFilter::hkGroupFilter()
{
}

// FUNCTION PC1.2.1 0x0092A390 XB1.2.1 ? PC1.2 0x007826C0 PC1.1 0x00816EC0 PC1.0 0x00816E80 XB1.0 ?.
// FUNCTION PC1.2.1 0x0092A3A0 XB1.2.1 ? PC1.2 0x007826D0 PC1.1 0x00816ED0 PC1.0 0x00816E90 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
hkBool hkBallAndSocketConstraintData::isValid() const
{
    return true;
}
