// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkSpringDamperConstraintMotor.obj).
// 1. Name src: Havok 5.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_MOTOR_SPRINGDAMPER_HKSPRINGDAMPERCONSTRAINTMOTOR_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_MOTOR_SPRINGDAMPER_HKSPRINGDAMPERCONSTRAINTMOTOR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/constraint/motor/hkLimitedForceConstraintMotor.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
extern const hkClass hkSpringDamperConstraintMotorClass;
// Type location src: TDU PDB.
class hkSpringDamperConstraintMotor : public hkLimitedForceConstraintMotor
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkSpringDamperConstraintMotor() : m_springConstant(0.0f), m_springDamping(0.0f), m_maxPosForce(1000000.0f), m_maxNegForce(-1000000.0f) {}
    hkSpringDamperConstraintMotor(hkReal springConstant, hkReal springDamping, hkReal maxForce = HK_REAL_MAX);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00928200 XB1.2.1 ? PC1.2 F0x0076BF50 PC1.1 F0x00814C10 PC1.0 F0x00814FD0 XB1.0 ?.
    virtual void calcMotorData(const hkConstraintMotorInput& input, hkConstraintMotorOutput& output);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00928230 XB1.2.1 ? PC1.2 0x00780540 PC1.1 0x00814D80 PC1.0 0x00814CE0 XB1.0 ?.
    virtual hkConstraintMotor* clone();
public:
    hkReal m_springConstant;  // +0x08. Name src: inferred
    hkReal m_springDamping;   // +0x0C. Name src: inferred
    hkReal m_maxPosForce;        // +0x10. Name src: inferred
    hkReal m_maxNegForce;        // +0x14. Name src: inferred
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSpringDamperConstraintMotor(hkFinishLoadedObjectFlag f) : hkLimitedForceConstraintMotor(f) {}
};

#endif
