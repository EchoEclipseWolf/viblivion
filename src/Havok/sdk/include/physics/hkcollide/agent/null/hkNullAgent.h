// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkNullAgent.obj).
// Agent used for shape pairs with no collision.
#ifndef HK_NULL_AGENT_H
#define HK_NULL_AGENT_H

#include <hkcollide/agent/hkCollisionAgent.h>

class hkCdPointCollector;
class hkCdBodyPairCollector;
struct hkLinearCastCollisionInput;

// Type location src: TDU PDB.
class hkNullAgent : public hkCollisionAgent
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkNullAgent();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E0970 XB1.2.1 ? PC1.2 0x00738BE0 PC1.1 0x007C8D70 PC1.0 0x007C8D00 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createNullAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x008E0970 XB1.2.1 ? PC1.2 F0x00738BE0 PC1.1 F0x007C8D70 PC1.0 F0x007C8D00 XB1.0 ?.
    static hkNullAgent* HK_CALL getNullAgent();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    static void HK_CALL staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    static void HK_CALL staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    static void HK_CALL staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& collector, hkCdPointCollector* startCollector);
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x008F7CC0 XB1.2.1 ? PC1.2 F0x0074FEC0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    virtual void getPenetrations(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkCdBodyPairCollector&) {}
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x008F7CC0 XB1.2.1 ? PC1.2 F0x0074FEC0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    virtual void getClosestPoints(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkCdPointCollector&) {}
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x00903DA0 XB1.2.1 ? PC1.2 F0x0075BF80 PC1.1 F0x005D61E0 PC1.0 F0x007C8D30 XB1.0 ?.
    virtual void linearCast(const hkCdBody&, const hkCdBody&, const hkLinearCastCollisionInput&, hkCdPointCollector&, hkCdPointCollector*) {}
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x008F7CC0 XB1.2.1 ? PC1.2 F0x0074FEC0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    virtual void processCollision(const hkCdBody&, const hkCdBody&, const hkProcessCollisionInput&, hkProcessCollisionOutput&) {}
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void cleanup() {}
    static hkNullAgent m_nullAgent;
};

#endif
