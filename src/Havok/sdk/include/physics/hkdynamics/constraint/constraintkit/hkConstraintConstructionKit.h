// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/constraintkit/hkConstraintConstructionKit.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_CONSTRAINTKIT_HKCONSTRAINTCONSTRUCTIONKIT_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_CONSTRAINTKIT_HKCONSTRAINTCONSTRUCTIONKIT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkConstraintModifier;
class hkConstraintMotor;
class hkGenericConstraintData;
class hkGenericConstraintDataScheme;
class hkRigidBody;

// Type location src: TDU PDB.
// CLASS hkConstraintConstructionKit. Name src: TDU PDB
class hkConstraintConstructionKit
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009132A0 XB1.2.1 0x82837708 PC1.2 0x0076B580 PC1.1 0x00805190 PC1.0 0x00805060 XB1.0 ?.
    void begin(hkGenericConstraintData*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009132E0 XB1.2.1 0x82837780 PC1.2 0x0076B5C0 PC1.1 0x008051D0 PC1.0 0x008050A0 XB1.0 ?.
    void constrainAllLinearDof();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00913370 XB1.2.1 0x82837870 PC1.2 0x0076B650 PC1.1 0x00805260 PC1.0 0x00805130 XB1.0 ?.
    int setAngularBasisA(const hkMatrix3&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00913460 XB1.2.1 0x828379B8 PC1.2 0x0076B740 PC1.1 0x00805350 PC1.0 0x00805220 XB1.0 ?.
    int setAngularBasisB(const hkMatrix3&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00913550 XB1.2.1 0x82837B00 PC1.2 0x0076B830 PC1.1 0x00805440 PC1.0 0x00805310 XB1.0 ?.
    void constrainAllAngularDof();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009135E0 XB1.2.1 0x82837BF0 PC1.2 0x0076B8C0 PC1.1 0x008054D0 PC1.0 0x008053A0 XB1.0 ?.
    int setPivotA(const hkVector4&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00913660 XB1.2.1 0x82837CA8 PC1.2 0x0076B940 PC1.1 0x00805550 PC1.0 0x00805420 XB1.0 ?.
    int setPivotB(const hkVector4&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009136E0 XB1.2.1 0x82837D60 PC1.2 0x0076B9C0 PC1.1 0x008055D0 PC1.0 0x008054A0 XB1.0 ?.
    int setStiffnessAndDamping(float, float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009137B0 XB1.2.1 0x82837E78 PC1.2 0x0076BA90 PC1.1 0x008056A0 PC1.0 0x00805570 XB1.0 ?.
    void restoreStiffnessAndDamping();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00913810 XB1.2.1 0x82837F28 PC1.2 0x0076BAF0 PC1.1 0x00805700 PC1.0 0x008055D0 XB1.0 ?.
    void end();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkConstraintConstructionKit() {}
protected:
    hkGenericConstraintData* m_constraint;  // +0x0. Name src: OR PDB
    hkGenericConstraintDataScheme* m_scheme;  // +0x4. Name src: OR PDB
    int m_stiffnessReference;  // +0x8. Name src: OR PDB
    int m_dampingReference;  // +0xC. Name src: OR PDB
    hkBool m_linearDofSpecifiedA[3];  // +0x10. Name src: OR PDB
    hkBool m_linearDofSpecifiedB[3];  // +0x13. Name src: OR PDB
    hkBool m_angularBasisSpecifiedA;  // +0x16. Name src: OR PDB
    hkBool m_angularBasisSpecifiedB;  // +0x17. Name src: OR PDB
    hkBool m_pivotSpecifiedA;  // +0x18. Name src: OR PDB
    hkBool m_pivotSpecifiedB;  // +0x19. Name src: OR PDB
};


#endif
