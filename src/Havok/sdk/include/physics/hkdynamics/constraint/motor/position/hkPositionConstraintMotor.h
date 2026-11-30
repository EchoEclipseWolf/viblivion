// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkPositionConstraintMotor.obj).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_MOTOR_POSITION_HKPOSITIONCONSTRAINTMOTOR_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_MOTOR_POSITION_HKPOSITIONCONSTRAINTMOTOR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/constraint/motor/hkLimitedForceConstraintMotor.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
extern const hkClass hkPositionConstraintMotorClass;
// Type location src: TDU PDB.
class hkPositionConstraintMotor : public hkLimitedForceConstraintMotor
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkPositionConstraintMotor(hkFinishLoadedObjectFlag f) : hkLimitedForceConstraintMotor(f) {}
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkPositionConstraintMotor() : hkLimitedForceConstraintMotor(), m_maxForce(1000000.0f), m_tau(0.8f), m_damping(1.0f), m_proportionalRecoveryVelocity(2.0f), m_constantRecoveryVelocity(1.0f) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00928200 XB1.2.1 ? PC1.2 F0x0076BF50 PC1.1 F0x00814C10 PC1.0 F0x00814FD0 XB1.0 ?.
    virtual void calcMotorData(const hkConstraintMotorInput& input, hkConstraintMotorOutput& output);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009283B0 XB1.2.1 ? PC1.2 0x007806C0 PC1.1 0x00814F00 PC1.0 0x00814E60 XB1.0 ?.
    virtual hkConstraintMotor* clone();
    hkReal m_maxForce;  // +0x8 (the output force limits are +m_maxForce / -m_maxForce, stored min first). Name src: inferred
    hkReal m_tau;  // +0xC. Name src: inferred
    hkReal m_damping;  // +0x10. Name src: inferred
    hkReal m_proportionalRecoveryVelocity;  // +0x14. Name src: inferred
    hkReal m_constantRecoveryVelocity;  // +0x18. Name src: inferred
};

#endif
