// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkConstraintSolverSetup.obj).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_HKCONSTRAINTSOLVERSETUP_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_HKCONSTRAINTSOLVERSETUP_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkStepInfo;
class hkEntity;
class hkVelocityAccumulator;

class hkConstraintInstance;
class hkConstraintQueryIn;
class hkSimpleConstraintOwner;
class hkJacobianElement;
class hkJacobianSchema;
struct hkSolverInfo;
struct hkSolverElemTemp;

// Two schema buffers: index 0 for normal constraints, index 1 for priority >= 4 (TOI) constraints.
// Type location src: inferred.
struct hkConstraintSolverResources
{
    // Type location src: inferred.
    struct BufferState
    {
        hkJacobianSchema* m_begin;  // +0x0. Name src: FNV PDB
        hkJacobianSchema* m_end;  // +0x4. Name src: FNV PDB
        hkJacobianSchema* m_current;  // +0x8. Name src: FNV PDB
        hkJacobianSchema* m_lastProcessed;  // +0xC. Name src: FNV PDB
    };
    const hkStepInfo* m_stepInfo;  // +0x0. Name src: inferred
    const hkSolverInfo* m_solverInfo;  // +0x4. Name src: inferred
    hkConstraintQueryIn* m_constraintQueryInput;  // +0x8. Name src: inferred
    hkVelocityAccumulator* m_accumulators;  // +0xC. Name src: inferred
    hkVelocityAccumulator* m_accumulatorsEnd;  // +0x10. Name src: inferred
    hkJacobianElement* m_jacobians;  // +0x14. Name src: inferred
    hkJacobianElement* m_jacobiansEnd;  // +0x18. Name src: inferred
    hkSolverElemTemp* m_elemTemp;  // +0x1C. Name src: inferred
    hkSolverElemTemp* m_elemTempEnd;  // +0x20. Name src: inferred
    BufferState m_schemas[2];  // +0x24. Name src: inferred
    hkVelocityAccumulator* m_accumulatorsCurrent;  // +0x44. Name src: inferred
    hkJacobianElement* m_jacobiansCurrent;  // +0x48. Name src: inferred
    hkSolverElemTemp* m_elemTempCurrent;  // +0x4C. Name src: inferred
};


// One constraint queued for a TOI solve.
// Type location src: inferred.
struct hkConstraintSchemaInfo
{
    hkConstraintInstance* m_constraint;  // +0x0. Name src: inferred
    hkJacobianSchema* m_schema;  // +0x4. Name src: inferred
    hkReal m_allowedPenetrationDepth;  // +0x8. Name src: inferred
};

// Type location src: TDU PDB.
// CLASS hkConstraintSolverSetup. Name src: TDU PDB
class hkConstraintSolverSetup
{
public:
    // Name src: OR PDB.
    static void HK_CALL internalAddJacobianElements(hkConstraintSolverResources& resources, hkConstraintInstance** constraints, int numConstraints, hkArray<hkConstraintSchemaInfo>& constraintStatus);
    // Type location src: inferred.
    enum SolverMode
    {
        SOLVER_MODE_PROCESS_ALL = 0,
        SOLVER_MODE_INCREMENTAL_CONTINUE = 1
    };
    static void HK_CALL solve(const hkStepInfo& stepInfo, const hkSolverInfo& solverInfo, hkConstraintQueryIn& queryIn, hkSimpleConstraintOwner& owner, hkEntity** entities, int numEntities);
    static void HK_CALL initializeSolverState(hkStepInfo& stepInfo, hkSolverInfo& solverInfo, hkConstraintQueryIn& queryIn, char* buffer, int bufferSize, hkConstraintSolverResources& resources);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00923C80 XB1.2.1 0x8284AC98 PC1.2 0x0077BF70 PC1.1 0x0081C570 PC1.0 0x0081C510 XB1.0 ?.
    static void HK_CALL oneStepIntegrate(const hkStepInfo& stepInfo, hkEntity** entities, int numEntities, hkVelocityAccumulator* accumulatorsBegin);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00923C00 XB1.2.1 0x8284ABD8 PC1.2 0x0077BEF0 PC1.1 0x0081C4F0 PC1.0 0x0081C490 XB1.0 ?.
    static void HK_CALL subSolve(hkConstraintSolverResources& resources, SolverMode mode);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    static void HK_CALL shutdownSolver(hkConstraintSolverResources& resources);
    static void HK_CALL internalAddAccumulators(hkConstraintSolverResources& resources, hkEntity** entities, int numEntities);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00923D70 XB1.2.1 0x8284AE30 PC1.2 0x0077C060 PC1.1 0x0081C660 PC1.0 0x0081C600 XB1.0 ?.
    static hkBool HK_CALL internalIsMemoryOkForNewAccumulators(hkConstraintSolverResources& resources, hkEntity** entities, int numEntities);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00923F40 XB1.2.1 0x8284B068 PC1.2 0x0077C230 PC1.1 0x0081C830 PC1.0 0x0081C7D0 XB1.0 ?.
    static hkBool HK_CALL internalIsMemoryOkForNewJacobianElements(hkConstraintSolverResources& resources, hkConstraintInstance** constraints, int numConstraints);
};

#endif
