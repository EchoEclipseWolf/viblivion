// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkDefaultToiResourceMgr.obj).
#ifndef HK_DYNAMICS_DEFAULTTOIRESOURCEMGR_H
#define HK_DYNAMICS_DEFAULTTOIRESOURCEMGR_H
#include <hkinternal/dynamics/world/simulation/continuous/toiresourcemgr/hkToiResourceMgr.h>

// Type location src: TDU PDB.
class hkDefaultToiResourceMgr : public hkToiResourceMgr
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_BASE_CLASS)
    // FUNCTION PC1.2.1 0x0091FEB0 XB1.2.1 ? PC1.2 0x007781A0 PC1.1 0x008187A0 PC1.0 0x00818740 XB1.0 ?.
    hkDefaultToiResourceMgr();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091FED0 XB1.2.1 0x8284A9D8 PC1.2 0x007781C0 PC1.1 0x008187C0 PC1.0 0x00818760 XB1.0 ?.
    virtual hkResult beginToiAndSetupResources(const hkToiEvent& event, const hkArray<hkToiEvent>& otherEvents, hkToiResources& resourcesOut);
    // Name src: TDU PDB. Bodies equal the hkToiResourceMgr defaults: the exe vtable
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void markBeginningOfNewPsi() {}
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual hkToiResourceMgrResponse cannotSolve() { return HK_TOI_RESOURCE_MGR_RESPONSE_CONTINUE; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x0091FEA0 XB1.2.1 ? PC1.2 F0x0060E1E0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
    virtual hkToiResourceMgrResponse resourcesDepleted() { return HK_TOI_RESOURCE_MGR_RESPONSE_DO_NOT_EXPAND_AND_CONTINUE; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091FF40 XB1.2.1 0x8284AA80 PC1.2 0x00778230 PC1.1 0x00818830 PC1.0 0x008187D0 XB1.0 ?.
    virtual void endToiAndFreeResources(const hkToiEvent& event, const hkArray<hkToiEvent>& otherEvents, const hkToiResources& resources);

    int m_defaultScratchpadSize;  // +0x8. Name src: inferred
};


#endif
