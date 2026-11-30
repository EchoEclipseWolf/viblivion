// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkconstraintsolver/solve/hkSolverInfo.h).
#ifndef HK_SDK_PHYSICS_HKCONSTRAINTSOLVER_SOLVE_HKSOLVERINFO_H
#define HK_SDK_PHYSICS_HKCONSTRAINTSOLVER_SOLVE_HKSOLVERINFO_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: TDU PDB.
// CLASS hkSolverInfo. Name src: TDU PDB
struct hkSolverInfo
{
    // Type location src: inferred.
    enum DeactivationClass 
    {
        DEACTIVATION_CLASS_INVALID = 0, DEACTIVATION_CLASS_OFF = 1, DEACTIVATION_CLASS_LOW = 2, DEACTIVATION_CLASS_MEDIUM = 3, DEACTIVATION_CLASS_HIGH = 4, DEACTIVATION_CLASS_AGGRESSIVE = 5, DEACTIVATION_CLASSES_END = 6
    };
    // Type location src: inferred.
    struct DeactivationInfo
    {
    public:
        float m_linearVelocityThresholdInv;  // +0x0. Name src: OR PDB
        float m_angularVelocityThresholdInv;  // +0x4. Name src: OR PDB
        float m_slowObjectVelocityMultiplier;  // +0x8. Name src: OR PDB
        float m_relativeSleepVelocityThreshold;  // +0xC. Name src: OR PDB
        unsigned int m_stepsToDeactivate;  // +0x10. Name src: OR PDB
        unsigned int m_padding[3];  // +0x14. Name src: OR PDB
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkSolverInfo() {}
    float m_one;  // +0x0. Name src: OR PDB
    float m_tau;  // +0x4. Name src: OR PDB
    float m_damping;  // +0x8. Name src: OR PDB
    float m_frictionTau;  // +0xC. Name src: OR PDB
    hkVector4 m_globalAccelerationPerSubStep;  // +0x10. Name src: OR PDB
    hkVector4 m_globalAccelerationPerStep;  // +0x20. Name src: OR PDB
    float m_contactRestingVelocity;  // +0x30. Name src: OR PDB
    hkSolverInfo::DeactivationInfo m_deactivationInfo[6];  // +0x34. Name src: OR PDB
    float m_deltaTime;  // +0xF4. Name src: OR PDB
    float m_invDeltaTime;  // +0xF8. Name src: OR PDB
    int m_numSteps;  // +0xFC. Name src: OR PDB
    float m_invNumSteps;  // +0x100. Name src: OR PDB
};


#endif
