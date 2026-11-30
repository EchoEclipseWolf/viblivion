// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/constraintkit/hkGenericConstraintScheme.h).
#ifndef HK_HKDYNAMICS_CONSTRAINT_CONSTRAINTKIT_HKGENERICCONSTRAINTSCHEME_H
#define HK_HKDYNAMICS_CONSTRAINT_CONSTRAINTKIT_HKGENERICCONSTRAINTSCHEME_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
class hkConstraintModifier;
class hkConstraintMotor;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

// Type location src: inferred.
// CLASS hkGenericConstraintDataScheme. Name src: TDU PDB
class hkGenericConstraintDataScheme
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    enum 
    {
        e_endScheme = 0, e_setPivotA = 1, e_setPivotB = 2, e_setLinearDofA = 3, e_setLinearDofB = 4, e_setLinearDofW = 5, e_constrainLinearW = 6, e_constrainAllLinearW = 7, e_setAngularBasisA = 8, e_setAngularBasisB = 9, e_setAngularBasisAidentity = 10, e_setAngularBasisBidentity = 11, e_constrainToAngularW = 12, e_constrainAllAngularW = 13, e_setAngularMotor = 14, e_setLinearMotor = 15, e_setLinearLimit = 16, e_setAngularLimit = 17, e_setConeLimit = 18, e_setTwistLimit = 19, e_setAngularFriction = 20, e_setLinearFriction = 21, e_setTauAndDamping = 22, e_restoreTauAndDamping = 23, e_doConstraintModifier = 24, e_doRhsModifier = 25, e_numCommands = 26
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkGenericConstraintDataScheme(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkGenericConstraintDataScheme() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009130B0 XB1.2.1 0x82837400 PC1.2 0x0076B390 PC1.1 0x00804FA0 PC1.0 0x00804E70 XB1.0 ?.
    ~hkGenericConstraintDataScheme();
    hkConstraintInfo m_info;  // +0x0. Name src: OR PDB
    hkArray<hkVector4> m_data;  // +0x10. Name src: OR PDB
    hkArray<int> m_commands;  // +0x1C. Name src: OR PDB
    hkArray<hkConstraintModifier*> m_modifiers;  // +0x28. Name src: OR PDB
    hkArray<hkConstraintMotor*> m_motors;  // +0x34. Name src: OR PDB
};


#endif
