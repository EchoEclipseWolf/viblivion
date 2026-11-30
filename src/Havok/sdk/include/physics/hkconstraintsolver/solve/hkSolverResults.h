// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkconstraintsolver/solve/hkSolverResults.h).
#ifndef HK_SDK_PHYSICS_HKCONSTRAINTSOLVER_SOLVE_HKSOLVERRESULTS_H
#define HK_SDK_PHYSICS_HKCONSTRAINTSOLVER_SOLVE_HKSOLVERRESULTS_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: TDU PDB.
// CLASS hkSolverResults. Name src: TDU PDB
class hkSolverResults
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getImpulseApplied() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkSolverResults();
    float m_impulseApplied;  // +0x0. Name src: OR PDB
    float m_internalSolverData;  // +0x4. Name src: OR PDB
};


#include <hkconstraintsolver/solve/hkSolverResults.inl>

#endif
