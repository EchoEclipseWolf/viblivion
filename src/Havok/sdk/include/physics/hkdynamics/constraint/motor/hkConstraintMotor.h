// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/motor/hkConstraintMotor.h).
#ifndef HK_SDK_HKDYNAMICS_CONSTRAINT_MOTOR_HKCONSTRAINTMOTOR_H
#define HK_SDK_HKDYNAMICS_CONSTRAINT_MOTOR_HKCONSTRAINTMOTOR_H
#include <hkbase/baseobject/hkReferencedObject.h>
#include <hkbase/hkBase.h>
#include <hkconstraintsolver/constraint/bilateral/hk1dBilateralConstraint.h>  /* hk1dBilateralConstraintStatus */
#include <hkconstraintsolver/solve/hkSolverResults.h>
#include <hkmath/hkMath.h>
class hkConstraintQueryStepInfo;
// Name src: OR PDB m_lastResults, m_motorRuntimeData.
// Type location src: inferred.
class hkConstraintMotorInput : public hk1dBilateralConstraintStatus
{
public:
    hkReal m_currentPosition;                     // +0x04. Name src: OR PDB
    hkReal m_targetPosition;                      // +0x08. Name src: OR PDB
    const hkConstraintQueryStepInfo* m_stepInfo;  // +0x0C. Name src: OR PDB
    hkSolverResults m_lastResults;                // +0x10 (the position motor reads m_internalSolverData). Name src: OR PDB
    hkReal* m_motorRuntimeData;                   // +0x18 (persistent last target position the position motor reads and updates). Name src: OR PDB
};
// Name src: OR PDB.
// Type location src: inferred.
class hkConstraintMotorOutput : public hk1dConstraintMotorInfo
{
};
class hkFinishLoadedObjectFlag;

// Type location src: TDU PDB.
class hkConstraintMotor : public hkReferencedObject
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CONSTRAINT)
    // Type location src: inferred.
    struct DefaultStruct
    {
    public:
    };
    hkConstraintMotor(hkConstraintMotor*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConstraintMotor(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkConstraintMotor() {}
    virtual void calcMotorData(const hkConstraintMotorInput&,hkConstraintMotorOutput&) = 0;
    virtual hkConstraintMotor* clone() = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkConstraintMotor() {}
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkConstraintMotor::hkConstraintMotor(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag)
{
}

#endif
