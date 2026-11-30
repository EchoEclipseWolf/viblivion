// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/constraintkit/hkConstraintModifier.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_CONSTRAINTKIT_HKCONSTRAINTMODIFIER_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_CONSTRAINTKIT_HKCONSTRAINTMODIFIER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkGenericConstraintDataParameters;

// Type location src: TDU PDB.
// CLASS hkConstraintModifier. Name src: TDU PDB
class hkConstraintModifier
{
public:
    virtual void modify(hkGenericConstraintDataParameters&, int);
    virtual float modifyRhs(hkGenericConstraintDataParameters&, int);
};


#endif
