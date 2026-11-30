// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkconstraintsolver/simplex/hkSimplexSolver.h).
#ifndef HK_HKCONSTRAINTSOLVER_SIMPLEX_HKSIMPLEXSOLVER_H
#define HK_HKCONSTRAINTSOLVER_SIMPLEX_HKSIMPLEXSOLVER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

/* hkSimplexSolverOutput, hkSurfaceConstraintInfo, hkSurfaceConstraintInteraction: formerly inferred headers; the PDBs list only hksimplexsolver.h in simplex/ */
// Type location src: inferred.
struct hkSurfaceConstraintInfo
{
    hkVector4 m_plane;  // +0x0. Name src: OR PDB
    hkVector4 m_velocity;  // +0x10. Name src: OR PDB
    float m_staticFriction;  // +0x20. Name src: OR PDB
    float m_extraUpStaticFriction;  // +0x24. Name src: OR PDB
    float m_extraDownStaticFriction;  // +0x28. Name src: OR PDB
    float m_dynamicFriction;  // +0x2C. Name src: OR PDB
    int m_priority;  // +0x30. Name src: OR PDB
};


// Type location src: inferred.
struct hkSurfaceConstraintInteraction
{
    // Type location src: inferred.
    enum hkStatus 
    {
        HK_STATUS_OK = 0, HK_STATUS_3D_FAILURE = 1, HK_STATUS_2D_FAILURE = 2
    };
    unsigned char m_touched;  // +0x0. Name src: OR PDB
    unsigned char m_stopped;  // +0x1. Name src: OR PDB
    float m_surfaceTime;  // +0x4. Name src: OR PDB
    float m_penaltyDistance;  // +0x8. Name src: OR PDB
    hkSurfaceConstraintInteraction::hkStatus m_status;  // +0xC. Name src: OR PDB
};


// Type location src: inferred.
struct hkSimplexSolverOutput
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkSimplexSolverOutput() {}
    hkVector4 m_position;  // +0x0. Name src: OR PDB
    hkVector4 m_velocity;  // +0x10. Name src: OR PDB
    float m_deltaTime;  // +0x20. Name src: OR PDB
    hkSurfaceConstraintInteraction* m_planeInteractions;  // +0x24. Name src: OR PDB
};


// Type location src: inferred.
// CLASS hkSimplexSolverInput. Name src: TDU PDB
struct hkSimplexSolverInput
{
    /* Havok 5.1 extlib hkpSimplexSolver.h constructor */
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkSimplexSolverInput()
    {
        m_upVector.set(0.0f, 1.0f, 0.0f, 0.0f);
        m_maxSurfaceVelocity.setAll(HK_REAL_EPSILON);
        m_position.setZero4();
    }
    hkVector4 m_position;  // +0x0. Name src: OR PDB
    hkVector4 m_velocity;  // +0x10. Name src: OR PDB
    hkVector4 m_maxSurfaceVelocity;  // +0x20. Name src: OR PDB
    hkVector4 m_upVector;  // +0x30. Name src: OR PDB
    float m_deltaTime;  // +0x40. Name src: OR PDB
    float m_minDeltaTime;  // +0x44. Name src: OR PDB
    hkSurfaceConstraintInfo* m_constraints;  // +0x48. Name src: OR PDB
    int m_numConstraints;  // +0x4C. Name src: OR PDB
};


#endif
