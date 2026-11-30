// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/constraint/malleable/hkmalleableconstraintdata.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkconstraintsolver/constraint/bilateral/hk1dBilateralConstraint.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
#include <hkdynamics/constraint/malleable/hkMalleableConstraintData.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009104A0 XB1.2.1 ? PC1.2 0x00768720 PC1.1 0x008023D0 PC1.0 0x00802250 XB1.0 ?.
void hkMalleableConstraintData::getRuntimeInfo(
    hkBool wantRuntime,
    hkConstraintData::RuntimeInfo& infoOut) const
{
    m_constraintData->getRuntimeInfo(wantRuntime, infoOut);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910580 XB1.2.1 0x828346A0 PC1.2 0x00768810 PC1.1 F0x00802430 PC1.0 F0x008022B0 XB1.0 ?.
hkBool hkMalleableConstraintData::isValid() const
{
    return m_constraintData->isValid();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008E8710 XB1.2.1 ? PC1.2 F0x00768780 PC1.1 F0x00848840 PC1.0 F0x008022D0 XB1.0 ?.
// FOLDED: vtable 0x00A98750 slot = 0x008E8710 (ICF with hkConvexListShape::getType, annotated there); 0x00955880 belongs to the MOPP class at vtable 0x00AA352C
int hkMalleableConstraintData::getType() const
{
    return HK_CONSTRAINT_TYPE_MALLEABLE;
}

// Name src: inferred.
// FUNCTION PC1.2.1 ? XB1.2.1 ? PC1.2 F0x00717430 PC1.1 0x0078FFF0 PC1.0 0x00790280 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910520 XB1.2.1 ? PC1.2 0x007687B0 PC1.1 0x00802470 PC1.0 0x00802300 XB1.0 ?.
hkMalleableConstraintData::~hkMalleableConstraintData()
{
    m_constraintData->removeReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00910470 XB1.2.1 0x828345B0 PC1.2 0x007686F0 PC1.1 0x008023A0 PC1.0 0x00802220 XB1.0 ?.
void hkMalleableConstraintData::getConstraintInfo(hkConstraintInfo& info) const
{
    m_constraintData->getConstraintInfo(info);
    info.m_sizeOfSchemas += 0x40;
    info.m_numSolverResults += 2;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009104B0 XB1.2.1 0x82834620 PC1.2 0x00768730 PC1.1 0x008023E0 PC1.0 0x00802260 XB1.0 ?.
void hkMalleableConstraintData::buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
    hkBeginConstraints(in, out, HK_NULL, 0);
    hkSetTauAndDamping(m_tau, m_damping, out);
    m_constraintData->buildJacobian(in, out);
    hkBeginConstraints(in, out, HK_NULL, 0);
    hkRestoreTauAndDamping(out);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0088D370 XB1.2.1 ? PC1.2 F0x00714430 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
hkConstraintData* hkMalleableConstraintData::getWrappedConstraintData()
{
    return m_constraintData;
}
