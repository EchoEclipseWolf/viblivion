// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkMoppBvTreeStreamAgent.obj).
// Registers hkBvTreeStreamAgent for MOPP vs convex shapes with the MOPP linear cast. Name src: TDU map.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_BVTREE_HKMOPPBVTREESTREAMAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_BVTREE_HKMOPPBVTREESTREAMAGENT_H
#include <hkcollide/agent/bvtreestream/hkBvTreeStreamAgent.h>

// Type location src: TDU PDB.
class hkMoppBvTreeStreamAgent : public hkBvTreeStreamAgent
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00905FD0 XB1.2.1 0x82826158 PC1.2 0x0075E170 PC1.1 0x007F7F00 PC1.0 0x007F7D80 XB1.0 ?.
    static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
};
#endif
