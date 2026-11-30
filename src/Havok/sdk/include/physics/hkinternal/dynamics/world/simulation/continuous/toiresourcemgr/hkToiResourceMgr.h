// File src: inferred.
// The interface hkContinuousSimulation asks for TOI-solve resources (m_toiResourceMgr +0x20), and the hkToiResources
// record it fills. Vtable order: ??_G, calcStatistics, markBeginningOfNewPsi, beginToiAndSetupResources, cannotSolve,
// resourcesDepleted, endToiAndFreeResources.
#ifndef HK_DYNAMICS_TOIRESOURCEMGR_H
#define HK_DYNAMICS_TOIRESOURCEMGR_H
#include <hkbase/hkBase.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>

struct hkToiEvent;

// Type location src: inferred.
enum hkToiResourceMgrResponse
{
    HK_TOI_RESOURCE_MGR_RESPONSE_CONTINUE = 0,
    HK_TOI_RESOURCE_MGR_RESPONSE_DO_NOT_EXPAND_AND_CONTINUE = 1,
    HK_TOI_RESOURCE_MGR_RESPONSE_BACKSTEP = 2
};

// Type location src: inferred.
struct hkToiResources
{
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkToiResources()
        : m_minPriorityToProcess(hkConstraintInstance::PRIORITY_TOI),
          m_maxNumEntities(1000), m_maxNumActiveEntities(1000), m_maxNumConstraints(1000),
          m_numToiSolverIterations(4), m_numForcedToiFinalSolverIterations(4),
          m_scratchpad(HK_NULL), m_scratchpadSize(0)
    {
    }

    hkConstraintInstance::ConstraintPriority m_minPriorityToProcess;  // +0x0. Name src: TH1 PDB
    int m_maxNumEntities;  // +0x4. Name src: TH1 PDB
    int m_maxNumActiveEntities;  // +0x8. Name src: TH1 PDB
    int m_maxNumConstraints;  // +0xC. Name src: TH1 PDB
    int m_numToiSolverIterations;  // +0x10. Name src: TH1 PDB
    int m_numForcedToiFinalSolverIterations;  // +0x14. Name src: TH1 PDB
    char* m_scratchpad;  // +0x18. Name src: TH1 PDB
    int m_scratchpadSize;  // +0x1C. Name src: TH1 PDB
};


// Type location src: TDU PDB.
class hkToiResourceMgr : public hkReferencedObject
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkToiResourceMgr() {}
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkToiResourceMgr() {}
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void markBeginningOfNewPsi() {}
    virtual hkResult beginToiAndSetupResources(const hkToiEvent& event, const hkArray<hkToiEvent>& otherEvents, hkToiResources& resourcesOut) = 0;
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual hkToiResourceMgrResponse cannotSolve() { return HK_TOI_RESOURCE_MGR_RESPONSE_CONTINUE; }
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x0091FEA0 XB1.2.1 ? PC1.2 F0x0060E1E0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
    virtual hkToiResourceMgrResponse resourcesDepleted() { return HK_TOI_RESOURCE_MGR_RESPONSE_DO_NOT_EXPAND_AND_CONTINUE; }
    virtual void endToiAndFreeResources(const hkToiEvent& event, const hkArray<hkToiEvent>& otherEvents, const hkToiResources& resources) = 0;
};

#endif
