// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkMultiSphereAgent.obj).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_DEPRECATED_MULTISPHERE_HKMULTISPHEREAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_DEPRECATED_MULTISPHERE_HKMULTISPHEREAGENT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/htl/hkArray.h>
#include <hkcollide/agent/hkCollisionAgent.h>
class hkCdBody;
class hkCdBodyPairCollector;
class hkCdPointCollector;
class hkCollisionDispatcher;
class hkContactMgr;
struct hkCollisionInput;
struct hkLinearCastCollisionInput;
struct hkProcessCollisionInput;
struct hkProcessCollisionOutput;

// Type location src: TDU PDB.
// CLASS hkMultiSphereAgent. Name src: TDU PDB
class hkMultiSphereAgent : public hkCollisionAgent
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090A720 XB1.2.1 0x8282BA30 PC1.2 0x00762900 PC1.1 0x007FC6C0 PC1.0 0x007FC540 XB1.0 ?.
    static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00909DE0 XB1.2.1 0x8282AF60 PC1.2 0x00761F50 PC1.1 0x007FBD10 PC1.0 0x007FBB90 XB1.0 ?.
    virtual void getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009097D0 XB1.2.1 0x8282A7C8 PC1.2 0x00761940 PC1.1 0x007FB700 PC1.0 0x007FB580 XB1.0 ?.
    virtual void getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00909AD0 XB1.2.1 0x8282AB90 PC1.2 0x00761C40 PC1.1 0x007FBA00 PC1.0 0x007FB880 XB1.0 ?.
    virtual void linearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00909650 XB1.2.1 0x8282A5D0 PC1.2 0x007617C0 PC1.1 0x007FB580 PC1.0 0x007FB400 XB1.0 ?.
    virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00909F50 XB1.2.1 0x8282B148 PC1.2 0x007620C0 PC1.1 0x007FBE80 PC1.0 0x007FBD00 XB1.0 ?.
    static void HK_CALL staticGetPenetrations(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkCdBodyPairCollector&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00909940 XB1.2.1 0x8282A998 PC1.2 0x00761AB0 PC1.1 0x007FB870 PC1.0 0x007FB6F0 XB1.0 ?.
    static void HK_CALL staticGetClosestPoints(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkCdPointCollector&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00909C40 XB1.2.1 0x8282AD60 PC1.2 0x00761DB0 PC1.1 0x007FBB70 PC1.0 0x007FB9F0 XB1.0 ?.
    static void HK_CALL staticLinearCast(const hkCdBody&, const hkCdBody&, const hkLinearCastCollisionInput&, hkCdPointCollector&, hkCdPointCollector*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090A5A0 XB1.2.1 0x8282B868 PC1.2 0x00762710 PC1.1 0x007FC4D0 PC1.0 0x007FC350 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createListBAgent(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkContactMgr*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090A6E0 XB1.2.1 0x8282B9B8 PC1.2 0x007628C0 PC1.1 0x007FC680 PC1.0 0x007FC500 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createListAAgent(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkContactMgr*);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x00909620 XB1.2.1 ? PC1.2 F0x0075D010 PC1.1 F0x007FB550 PC1.0 F0x007FB3D0 XB1.0 ?.
    virtual void cleanup();
    // FUNCTION PC1.2.1 F0x0090A430 XB1.2.1 ? PC1.2 F0x007625A0 PC1.1 F0x007FC360 PC1.0 F0x007FC1E0 XB1.0 ?.
    virtual ~hkMultiSphereAgent();
    hkMultiSphereAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);

    // Type location src: inferred.
    struct KeyAgentPair
    {
        unsigned int m_key;  // Name src: FNV PDB
        hkCollisionAgent* m_agent;  // Name src: FNV PDB
    };
    hkInplaceArray<KeyAgentPair, 4> m_agents;  // +0xC. Name src: inferred
};


#endif
