// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/constraint/constraintkit/hkconstraintconstructionkit.h).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkdynamics/constraint/constraintkit/hkConstraintConstructionKit.h>
#include <hkdynamics/constraint/constraintkit/hkConstraintModifier.h>
#include <hkdynamics/constraint/constraintkit/hkGenericConstraintData.h>
#include <hkdynamics/constraint/constraintkit/hkGenericConstraintScheme.h>
#include <hkdynamics/constraint/motor/hkConstraintMotor.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkmath/linear/hkMatrix3.h>
#include <hkmath/linear/hkVector4.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009132A0 XB1.2.1 0x82837708 PC1.2 0x0076B580 PC1.1 0x00805190 PC1.0 0x00805060 XB1.0 ?.
void hkConstraintConstructionKit::begin(hkGenericConstraintData* constraint)
{
    m_scheme = constraint->getScheme();
    m_constraint = constraint;
    m_stiffnessReference = 0;
    m_dampingReference = 0;
    m_linearDofSpecifiedA[0] = 0;
    m_linearDofSpecifiedA[1] = 0;
    m_linearDofSpecifiedA[2] = 0;
    m_linearDofSpecifiedB[0] = 0;
    m_linearDofSpecifiedB[1] = 0;
    m_linearDofSpecifiedB[2] = 0;
    m_pivotSpecifiedA = 0;
    m_pivotSpecifiedB = 0;
    m_angularBasisSpecifiedA = 0;
    m_angularBasisSpecifiedB = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00913370 XB1.2.1 0x82837870 PC1.2 0x0076B650 PC1.1 0x00805260 PC1.0 0x00805130 XB1.0 ?.
int hkConstraintConstructionKit::setAngularBasisA(const hkMatrix3& basis)
{
    m_scheme->m_commands.pushBack(8);
    int index = m_scheme->m_data.m_size;
    m_scheme->m_data.pushBack(basis.getColumn(0));
    m_scheme->m_data.pushBack(basis.getColumn(1));
    m_scheme->m_data.pushBack(basis.getColumn(2));
    m_angularBasisSpecifiedA = 1;
    return index;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00913460 XB1.2.1 0x828379B8 PC1.2 0x0076B740 PC1.1 0x00805350 PC1.0 0x00805220 XB1.0 ?.
int hkConstraintConstructionKit::setAngularBasisB(const hkMatrix3& basis)
{
    m_scheme->m_commands.pushBack(9);
    int index = m_scheme->m_data.m_size;
    m_scheme->m_data.pushBack(basis.getColumn(0));
    m_scheme->m_data.pushBack(basis.getColumn(1));
    m_scheme->m_data.pushBack(basis.getColumn(2));
    m_angularBasisSpecifiedB = 1;
    return index;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009135E0 XB1.2.1 0x82837BF0 PC1.2 0x0076B8C0 PC1.1 0x008054D0 PC1.0 0x008053A0 XB1.0 ?.
int hkConstraintConstructionKit::setPivotA(const hkVector4& pivotA)
{
    m_scheme->m_commands.pushBack(1);
    int index = m_scheme->m_data.m_size;
    m_scheme->m_data.pushBack(pivotA);
    m_pivotSpecifiedA = 1;
    return index;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00913660 XB1.2.1 0x82837CA8 PC1.2 0x0076B940 PC1.1 0x00805550 PC1.0 0x00805420 XB1.0 ?.
int hkConstraintConstructionKit::setPivotB(const hkVector4& pivotB)
{
    m_scheme->m_commands.pushBack(2);
    int index = m_scheme->m_data.m_size;
    m_scheme->m_data.pushBack(pivotB);
    m_pivotSpecifiedB = 1;
    return index;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009132E0 XB1.2.1 0x82837780 PC1.2 0x0076B5C0 PC1.1 0x008051D0 PC1.0 0x008050A0 XB1.0 ?.
void hkConstraintConstructionKit::constrainAllLinearDof()
{
    m_scheme->m_commands.pushBack(7);
    m_scheme->m_info.add(4, 0x30);
    m_scheme->m_info.add(4, 0x30);
    m_scheme->m_info.add(4, 0x30);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00913550 XB1.2.1 0x82837B00 PC1.2 0x0076B830 PC1.1 0x00805440 PC1.0 0x00805310 XB1.0 ?.
void hkConstraintConstructionKit::constrainAllAngularDof()
{
    m_scheme->m_commands.pushBack(13);
    m_scheme->m_info.add(4, 0x20);
    m_scheme->m_info.add(4, 0x20);
    m_scheme->m_info.add(4, 0x20);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009136E0 XB1.2.1 0x82837D60 PC1.2 0x0076B9C0 PC1.1 0x008055D0 PC1.0 0x008054A0 XB1.0 ?.
int hkConstraintConstructionKit::setStiffnessAndDamping(float stiffness, float damping)
{
    m_stiffnessReference++;
    m_scheme->m_commands.pushBack(22);
    hkVector4 v;
    v.set(stiffness, damping, 0.0f, 0.0f);
    const int index = m_scheme->m_data.getSize();
    m_scheme->m_data.pushBack(v);
    m_scheme->m_info.add(0xc, 0x30);
    return index;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009137B0 XB1.2.1 0x82837E78 PC1.2 0x0076BA90 PC1.1 0x008056A0 PC1.0 0x00805570 XB1.0 ?.
void hkConstraintConstructionKit::restoreStiffnessAndDamping()
{
    m_stiffnessReference--;
    m_scheme->m_commands.pushBack(23);
    m_scheme->m_info.add(4, 0x30);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00913810 XB1.2.1 0x82837F28 PC1.2 0x0076BAF0 PC1.1 0x00805700 PC1.0 0x008055D0 XB1.0 ?.
void hkConstraintConstructionKit::end()
{
    m_scheme->m_commands.pushBack(0);
}
