// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/constraintkit/hkGenericConstraintParameters.h).
#ifndef HK_HKDYNAMICS_CONSTRAINT_CONSTRAINTKIT_HKGENERICCONSTRAINTPARAMETERS_H
#define HK_HKDYNAMICS_CONSTRAINT_CONSTRAINTKIT_HKGENERICCONSTRAINTPARAMETERS_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: inferred.
// CLASS hkGenericConstraintDataParameters. Name src: TDU PDB
class hkGenericConstraintDataParameters
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkGenericConstraintDataParameters() {}
    hkVector4 m_pivotAw;  // +0x0. Name src: OR PDB
    hkVector4 m_pivotBw;  // +0x10. Name src: OR PDB
    hkRotation m_linearBasisW;  // +0x20. Name src: OR PDB
    hkRotation m_angularBasisAw;  // +0x50. Name src: OR PDB
    hkRotation m_angularBasisBw;  // +0x80. Name src: OR PDB
    const hkTransform* m_rbA;  // +0xB0. Name src: OR PDB
    const hkTransform* m_rbB;  // +0xB4. Name src: OR PDB
    int m_currentResult;  // +0xB8. Name src: OR PDB
};


#endif
