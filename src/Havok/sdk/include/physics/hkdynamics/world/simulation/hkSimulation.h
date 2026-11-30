// File src: inferred.
// The abstract stepping interface hkWorld drives. Header-only in 3.1; the concrete classes are hkDiscreteSimulation
// and its subclasses hkAsynchronousSimulation, hkHalfstepSimulation and hkContinuousSimulation. Object layout:
// hkReferencedObject + m_currentTime at +0x8 (the discrete and asynchronous simulations are 0xC bytes). Vtable order
// (slot): 2 stepDeltaTime, 3 recoverFromStepFailure, 4 resetStepDeltaTime, 5 reintegrateAndRecollideEntities, 6
// collideEntitiesDiscrete, 7 resetCollisionInformationForEntities, 8 warpTime, 9 enterBroadphaseCriticalSection, 10
// leaveBroadphaseCriticalSection. Name src: TDU PDB.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_SIMULATION_HKSIMULATION_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_SIMULATION_HKSIMULATION_H
#include <hkbase/hkBase.h>

class hkEntity;
class hkWorld;
class hkStepInfo;

// hkStepResult: formerly the inferred hkbase/types/hkStepResult.h; the step functions of hkSimulation return it.
// Type location src: inferred.
enum hkStepResult 
{
    HK_STEP_RESULT_SUCCESS = 0, HK_STEP_RESULT_MEMORY_FAILURE_BEFORE_INTEGRATION = 1, HK_STEP_RESULT_MEMORY_FAILURE_AFTER_COLLIDE = 2
};

// Type location src: TDU PDB.
// CLASS hkSimulation. Name src: TDU PDB
class hkSimulation : public hkReferencedObject
{
public:
    virtual hkStepResult stepDeltaTime(hkWorld* world, hkReal physicsDeltaTime, hkReal frameDeltaTime) = 0;
    virtual hkStepResult recoverFromStepFailure(hkWorld* world, hkStepResult stepResult) = 0;
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void resetStepDeltaTime() {}
    virtual void reintegrateAndRecollideEntities(hkEntity** entityBatch, int numEntities, hkWorld* world) = 0;
    virtual void collideEntitiesDiscrete(hkEntity** entities, int numEntities, hkWorld* world, const hkStepInfo& stepInfo) = 0;
    virtual void resetCollisionInformationForEntities(hkEntity** entities, int numEntities, hkWorld* world) = 0;
    virtual void warpTime(hkWorld* world, hkReal timeShift) = 0;
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void enterBroadphaseCriticalSection() {}
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void leaveBroadphaseCriticalSection() {}

    hkReal m_currentTime;  // +0x8. Name src: inferred
};

#endif
