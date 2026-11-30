// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/world/hkWorldCinfo.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_HKWORLDCINFO_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_HKWORLDCINFO_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkCollisionFilter;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkWorldMemoryWatchDog;

// Type location src: TDU PDB.
// CLASS hkWorldCinfo. Name src: TDU PDB
class hkWorldCinfo : public hkReferencedObject
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    // Type location src: inferred.
    enum SolverType 
    {
        SOLVER_TYPE_INVALID = 0, SOLVER_TYPE_2ITERS_SOFT = 1, SOLVER_TYPE_2ITERS_MEDIUM = 2, SOLVER_TYPE_2ITERS_HARD = 3, SOLVER_TYPE_4ITERS_SOFT = 4, SOLVER_TYPE_4ITERS_MEDIUM = 5, SOLVER_TYPE_4ITERS_HARD = 6, SOLVER_TYPE_8ITERS_SOFT = 7, SOLVER_TYPE_8ITERS_MEDIUM = 8, SOLVER_TYPE_8ITERS_HARD = 9, SOLVER_TYPE_MAX_ID = 10
    };
    // Type location src: inferred.
    enum SimulationType 
    {
        SIMULATION_TYPE_INVALID = 0, SIMULATION_TYPE_DISCRETE = 1, SIMULATION_TYPE_ASYNCHRONOUS = 2, SIMULATION_TYPE_HALFSTEP = 3, SIMULATION_TYPE_CONTINUOUS = 4, SIMULATION_TYPE_CONTINUOUS_HALFSTEP = 5, SIMULATION_TYPE_CONTINUOUS_ONE_THIRD_STEP = 6, SIMULATION_TYPE_BACKSTEP_SIMPLE = 7, SIMULATION_TYPE_BACKSTEP_NON_PENETRATING = 8, SIMULATION_TYPE_MULTITHREADED = 9
    };
    // Type location src: inferred.
    enum ContactPointGeneration 
    {
        CONTACT_POINT_ACCEPT_ALWAYS = 0, CONTACT_POINT_REJECT_DUBIOUS = 1, CONTACT_POINT_REJECT_MANY = 2
    };
    // Type location src: inferred.
    enum BroadPhaseBorderBehaviour 
    {
        BROADPHASE_BORDER_ASSERT = 0, BROADPHASE_BORDER_FIX_ENTITY = 1, BROADPHASE_BORDER_REMOVE_ENTITY = 2, BROADPHASE_BORDER_DO_NOTHING = 3
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkWorldCinfo(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A9510 XB1.2.1 0x827B2EE0 PC1.2 0x00701950 PC1.1 0x00750DF0 PC1.0 0x00750DD0 XB1.0 ?.
    hkWorldCinfo();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A9460 XB1.2.1 ? PC1.2 0x007018D0 PC1.1 0x00750D70 PC1.0 0x00750D50 XB1.0 ?.
    void setBroadPhaseWorldSize(float);
    // Implicit destructor: the deleting destructor stores only hkBaseObject's vtable.
    hkVector4 m_gravity;  // +0x10. Name src: OR PDB
    int m_broadPhaseQuerySize;  // +0x20. Name src: OR PDB
    float m_contactRestingVelocity;  // +0x24. Name src: OR PDB
    hkEnum<hkWorldCinfo::BroadPhaseBorderBehaviour,signed char> m_broadPhaseBorderBehaviour;  // +0x28. Name src: OR PDB
    hkAabb m_broadPhaseWorldAabb;  // +0x30. Name src: OR PDB
    float m_collisionTolerance;  // +0x50. Name src: OR PDB
    hkCollisionFilter* m_collisionFilter;  // +0x54. Name src: OR PDB
    float m_expectedMaxLinearVelocity;  // +0x58. Name src: OR PDB
    float m_expectedMinPsiDeltaTime;  // +0x5C. Name src: OR PDB
    hkWorldMemoryWatchDog* m_memoryWatchDog;  // +0x60. Name src: OR PDB
    int m_broadPhaseNumMarkers;  // +0x64. Name src: OR PDB
    hkEnum<hkWorldCinfo::ContactPointGeneration,signed char> m_contactPointGeneration;  // +0x68. Name src: OR PDB
    float m_solverTau;  // +0x6C. Name src: OR PDB
    float m_solverDamp;  // +0x70. Name src: OR PDB
    int m_solverIterations;  // +0x74. Name src: OR PDB
    unsigned int m_unusedPadding;  // +0x78. Name src: OR PDB
    float m_iterativeLinearCastEarlyOutDistance;  // +0x7C. Name src: OR PDB
    int m_iterativeLinearCastMaxIterations;  // +0x80. Name src: OR PDB
    float m_highFrequencyDeactivationPeriod;  // +0x84. Name src: OR PDB
    float m_lowFrequencyDeactivationPeriod;  // +0x88. Name src: OR PDB
    hkBool m_shouldActivateOnRigidBodyTransformChange;  // +0x8C. Name src: OR PDB
    float m_toiCollisionResponseRotateNormal;  // +0x90. Name src: OR PDB
    hkBool m_enableDeactivation;  // +0x94. Name src: OR PDB
    hkEnum<hkWorldCinfo::SimulationType,signed char> m_simulationType;  // +0x95. Name src: OR PDB
    hkBool m_enableSimulationIslands;  // +0x96. Name src: OR PDB
};


#endif
