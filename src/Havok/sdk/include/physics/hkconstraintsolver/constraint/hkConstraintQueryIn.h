// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkconstraintsolver/constraint/hkConstraintQueryIn.h).
#ifndef HK_SDK_PHYSICS_HKCONSTRAINTSOLVER_CONSTRAINT_HKCONSTRAINTQUERYIN_H
#define HK_SDK_PHYSICS_HKCONSTRAINTSOLVER_CONSTRAINT_HKCONSTRAINTQUERYIN_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkVelocityAccumulator;

// Type location src: inferred.
class hkConstraintQueryStepInfo
{
public:
    float m_substepDeltaTime;  // +0x0. Name src: OR PDB
    float m_substepInvDeltaTime;  // +0x4. Name src: OR PDB
    float m_frameDeltaTime;  // +0x8. Name src: OR PDB
    float m_frameInvDeltaTime;  // +0xC. Name src: OR PDB
    float m_invNumSteps;  // +0x10. Name src: OR PDB
};


// Type location src: TDU PDB.
// CLASS hkConstraintQueryIn. Name src: TDU PDB
class hkConstraintQueryIn : public hkConstraintQueryStepInfo
{
public:
    hkVelocityAccumulator* m_bodyA;  // +0x14. Name src: OR PDB
    hkVelocityAccumulator* m_bodyB;  // +0x18. Name src: OR PDB
    const hkTransform* m_transformA;  // +0x1C. Name src: OR PDB
    const hkTransform* m_transformB;  // +0x20. Name src: OR PDB
    void* m_constraintInstance;  // +0x24. Name src: OR PDB
    void* m_constraintRuntime;  // +0x28. Name src: OR PDB
};


#endif
