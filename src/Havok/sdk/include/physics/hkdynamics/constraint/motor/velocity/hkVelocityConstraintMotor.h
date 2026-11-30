// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkVelocityConstraintMotor.obj).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_MOTOR_VELOCITY_HKVELOCITYCONSTRAINTMOTOR_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_MOTOR_VELOCITY_HKVELOCITYCONSTRAINTMOTOR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/constraint/motor/hkLimitedForceConstraintMotor.h>

// Type location src: TDU PDB.
class hkVelocityConstraintMotor : public hkLimitedForceConstraintMotor
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkVelocityConstraintMotor() : hkLimitedForceConstraintMotor(), m_velocityTarget(1.0f), m_maxPosForce(1000000.0f), m_maxNegForce(-1000000.0f) { m_tau = 0.8f; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkVelocityConstraintMotor(hkFinishLoadedObjectFlag f) : hkLimitedForceConstraintMotor(f) {}
    virtual void calcMotorData(const hkConstraintMotorInput& input, hkConstraintMotorOutput& output);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009280C0 XB1.2.1 ? PC1.2 0x00780400 PC1.1 0x00814C40 PC1.0 0x00814BA0 XB1.0 ?.
    virtual hkConstraintMotor* clone();
    hkReal m_tau;  // +0x08 (0.8f). Name src: inferred
    hkReal m_velocityTarget;  // +0x0C. Name src: inferred
    hkReal m_maxPosForce;  // +0x10 (1e6f). Name src: inferred
    hkReal m_maxNegForce;  // +0x14 (-1e6f). Name src: inferred
};


#endif
