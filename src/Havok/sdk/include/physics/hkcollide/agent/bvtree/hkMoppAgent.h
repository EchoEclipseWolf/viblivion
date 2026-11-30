// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkMoppAgent.obj).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_BVTREE_HKMOPPAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_BVTREE_HKMOPPAGENT_H
#include <hkcollide/agent/bvtree/hkBvTreeAgent.h>

// Type location src: TDU PDB.
class hkMoppAgent : public hkBvTreeAgent
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00906400 XB1.2.1 0x828267E8 PC1.2 0x0075E5A0 PC1.1 0x007F8260 PC1.0 0x007F81F0 XB1.0 ?.
    static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00906390 XB1.2.1 0x82826730 PC1.2 0x0075E530 PC1.1 0x007F81F0 PC1.0 0x007F8180 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createBvBvAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00906090 XB1.2.1 0x82826258 PC1.2 0x0075E230 PC1.1 0x007F7FC0 PC1.0 0x007F7E40 XB1.0 ?.
    static void HK_CALL staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& collector, hkCdPointCollector* startCollector);
protected:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMoppAgent(hkContactMgr* mgr) : hkBvTreeAgent(mgr) {}
};
#endif
