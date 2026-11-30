// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkDefaultToiResourceMgr.obj).

#include <hkconstraintsolver/accumulator/hkRigidAccumulator.h>
#include <hkconstraintsolver/jacobian/hkJacobianElement.h>
#include <hkconstraintsolver/jacobian/hkJacobianSchema.h>
#include <hkconstraintsolver/solve/hkSolve.h>
#include <hkconstraintsolver/solve/hkSolverInfo.h>
#include <hkconstraintsolver/solve/hkSolverResults.h>
#include <hkinternal/dynamics/world/simulation/continuous/toiresourcemgr/default/hkDefaultToiResourceMgr.h>
#include <hkmath/hkMath.h>

// FUNCTION PC1.2.1 0x0091FEB0 XB1.2.1 ? PC1.2 0x007781A0 PC1.1 0x008187A0 PC1.0 0x00818740 XB1.0 ?.
hkDefaultToiResourceMgr::hkDefaultToiResourceMgr()
{
    m_defaultScratchpadSize = 0x20000;
}

// FUNCTION PC1.2.1 0x00953580 XB1.2.1 ? PC1.2 0x007AB8D0 PC1.1 F0x0074C690 PC1.0 F0x007C8CD0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091FED0 XB1.2.1 0x8284A9D8 PC1.2 0x007781C0 PC1.1 0x008187C0 PC1.0 0x00818760 XB1.0 ?.
hkResult hkDefaultToiResourceMgr::beginToiAndSetupResources(const hkToiEvent& event, const hkArray<hkToiEvent>& otherEvents, hkToiResources& resourcesOut)
{
    int size = m_defaultScratchpadSize;
    resourcesOut.m_scratchpadSize = size;
    resourcesOut.m_scratchpad = static_cast<char*>(hkThreadMemory::getInstance().allocateStack(size));
    resourcesOut.m_maxNumActiveEntities = 1000;
    resourcesOut.m_maxNumConstraints = 1000;
    resourcesOut.m_maxNumEntities = 1000;
    resourcesOut.m_numToiSolverIterations = 3;
    resourcesOut.m_numForcedToiFinalSolverIterations = 4;
    resourcesOut.m_minPriorityToProcess = hkConstraintInstance::PRIORITY_TOI;
    return HK_SUCCESS;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091FF40 XB1.2.1 0x8284AA80 PC1.2 0x00778230 PC1.1 0x00818830 PC1.0 0x008187D0 XB1.0 ?.
void hkDefaultToiResourceMgr::endToiAndFreeResources(const hkToiEvent& event, const hkArray<hkToiEvent>& otherEvents, const hkToiResources& resources)
{
    char* scratchpad = resources.m_scratchpad;
    hkThreadMemory::getInstance().deallocateStack(scratchpad);
}
