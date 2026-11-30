// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkMultiRayConvexAgent.obj).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_MISCAGENT_MULTIRAYCONVEX_HKMULTIRAYCONVEXAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_MISCAGENT_MULTIRAYCONVEX_HKMULTIRAYCONVEXAGENT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/htl/hkArray.h>
#include <hkcollide/agent/linearcast/hkIterativeLinearCastAgent.h>
class hkCdBody;
class hkCdBodyPairCollector;
class hkCdPointCollector;
class hkCollisionDispatcher;
class hkContactMgr;
struct hkCollisionInput;
struct hkProcessCollisionInput;
struct hkProcessCollisionOutput;

// Type location src: TDU PDB.
// CLASS hkMultiRayConvexAgent. Name src: TDU PDB
class hkMultiRayConvexAgent : public hkIterativeLinearCastAgent
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F7C30 XB1.2.1 0x828143B8 PC1.2 0x0074FE30 PC1.1 0x007E9C00 PC1.0 0x007E9A20 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createMultiRayConvexAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x008F7E20 XB1.2.1 0x82814590 PC1.2 0x00750020 PC1.1 0x007E9DE0 PC1.0 0x007E9C00 XB1.0 ?.
    static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F7F20 XB1.2.1 0x82814680 PC1.2 0x00750120 PC1.1 0x007E9EE0 PC1.0 0x007E9D00 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createConvexMultiRayAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    static void HK_CALL staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F7610 XB1.2.1 0x82813C18 PC1.2 0x0074F810 PC1.1 0x007E95E0 PC1.0 0x007E9400 XB1.0 ?.
    static void HK_CALL staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F7970 XB1.2.1 0x82814020 PC1.2 0x0074FB70 PC1.1 0x007E9940 PC1.0 0x007E9760 XB1.0 ?.
    virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x008F7CC0 XB1.2.1 ? PC1.2 F0x0074FEC0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    virtual void getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector) {}
    virtual void getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F7330 XB1.2.1 0x828137B8 PC1.2 0x0074F530 PC1.1 0x007E9210 PC1.0 0x007E9120 XB1.0 ?.
    virtual void cleanup();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F78F0 XB1.2.1 0x82813F68 PC1.2 0x0074FAF0 PC1.1 0x007E98C0 PC1.0 0x007E96E0 XB1.0 ?.
    hkMultiRayConvexAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);

    hkInplaceArray<unsigned short, 4> m_contactPointIds;  // +0xC. Name src: inferred
};


#endif
