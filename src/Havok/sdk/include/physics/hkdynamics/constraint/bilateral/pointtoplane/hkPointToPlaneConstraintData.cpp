// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkPointToPlaneConstraintData.obj).

#include <hkconstraintsolver/constraint/bilateral/hk1dBilateralConstraint.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkdynamics/constraint/bilateral/pointtoplane/hkPointToPlaneConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00928430 XB1.2.1 ? PC1.2 0x00780770 PC1.1 0x00814FB0 PC1.0 0x00814F10 XB1.0 ?.
hkBool hkPointToPlaneConstraintData::isValid() const
{
    return m_planeNormalA.isNormalized3(0.0001f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00928450 XB1.2.1 ? PC1.2 0x00780790 PC1.1 F0x008171E0 PC1.0 F0x00814F30 XB1.0 ?.
int hkPointToPlaneConstraintData::getType() const
{
    return 0xE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00928480 XB1.2.1 ? PC1.2 0x007807C0 PC1.1 0x00814FF0 PC1.0 0x00814F60 XB1.0 ?.
void hkPointToPlaneConstraintData::buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
    hkBeginConstraints(in, out, static_cast<hkSolverResults*>(in.m_constraintRuntime), 8);
    hk1dLinearBilateralConstraintInfo info;
    info.m_pivotA.setTransformedPos(*in.m_transformA, m_pivotInA);
    info.m_pivotB.setTransformedPos(*in.m_transformB, m_pivotInB);
    info.m_constrainedDofW.setRotatedDir(in.m_transformA->getRotation(), m_planeNormalA);
    hk1dLinearBilateralConstraintBuildJacobian(info, in, out);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00910D60 XB1.2.1 ? PC1.2 F0x00780740 PC1.1 F0x00814F80 PC1.0 F0x00802B30 XB1.0 ?.
void hkPointToPlaneConstraintData::getConstraintInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x1c;
    info.m_sizeOfJacobians = 0x30;
    info.m_numSolverResults = 1;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00910D90 XB1.2.1 ? PC1.2 F0x00768FF0 PC1.1 F0x00802C90 PC1.0 F0x00814EE0 XB1.0 ?.
void hkPointToPlaneConstraintData::getRuntimeInfo(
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
