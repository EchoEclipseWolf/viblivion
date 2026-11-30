// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkconstraintsolver/solve/hkSolve.h).
// The solver entry points used outside the solver. extern "C". Body: hkSolveGetToiViolatingConstraintVelocity.cpp.
#ifndef HK_CONSTRAINTSOLVER_SOLVE_H
#define HK_CONSTRAINTSOLVER_SOLVE_H
#include <hkbase/hkBase.h>

// Type location src: inferred.
struct hkSolverElemTemp
{
public:
    float m_impulseApplied;  // +0x0. Name src: TDU PDB
};


struct hkSolverInfo;
class hkJacobianSchema;
class hkVelocityAccumulator;

extern "C" int HK_CALL hkSolveConstraints(const hkSolverInfo& info, hkJacobianSchema* schemas, hkVelocityAccumulator* accumulators, hkSolverElemTemp* elemTemp);
extern "C" int HK_CALL hkSolveStepJacobians(const hkSolverInfo& info, hkJacobianSchema* schemas, hkVelocityAccumulator* accumulators, hkSolverElemTemp* elemTemp);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091FF70 XB1.2.1 ? PC1.2 0x00778260 PC1.1 0x00818860 PC1.0 0x00818800 XB1.0 ?.
extern "C" int HK_CALL hkSolveGetToiViolatingConstraintVelocity(hkSolverInfo& info, const hkJacobianSchema* schema, int maxNumVelocities, hkReal* velocitiesOut);

#endif
