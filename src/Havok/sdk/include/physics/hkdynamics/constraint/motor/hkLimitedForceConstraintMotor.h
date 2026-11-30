// File src: inferred.
// Abstract motor base with force limits.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_MOTOR_HKLIMITEDFORCECONSTRAINTMOTOR_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_MOTOR_HKLIMITEDFORCECONSTRAINTMOTOR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/constraint/motor/hkConstraintMotor.h>

// Type location src: TDU PDB.
class hkLimitedForceConstraintMotor : public hkConstraintMotor
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkLimitedForceConstraintMotor() {}
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkLimitedForceConstraintMotor(hkFinishLoadedObjectFlag f) : hkConstraintMotor(f) {}
};

#endif
