// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkShapeCollectionAgent.obj).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_COMPOUNDAGENT_SHAPECOLLECTION_HKSHAPECOLLECTIONAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_COMPOUNDAGENT_SHAPECOLLECTION_HKSHAPECOLLECTIONAGENT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/htl/hkArray.h>
#include <hkcollide/agent/hkCollisionAgent.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
class hkCdBody;
class hkCdBodyPairCollector;
class hkCdPointCollector;
class hkCollisionDispatcher;
class hkContactMgr;
struct hkCollisionInput;
struct hkLinearCastCollisionInput;
struct hkProcessCollisionInput;
struct hkProcessCollisionOutput;

// FUNCTION PC1.2.1 0x0090A430 XB1.2.1 ? PC1.2 0x007625A0 PC1.1 0x007FC360 PC1.0 0x007FC1E0 XB1.0 ?.
// Type location src: TDU PDB.
// CLASS hkShapeCollectionAgent. Name src: TDU PDB
class hkShapeCollectionAgent : public hkCollisionAgent
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00905E50 XB1.2.1 0x82825F00 PC1.2 0x0075DFF0 PC1.1 0x007F7D00 PC1.0 0x007F7BC0 XB1.0 ?.
    static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00905510 XB1.2.1 0x82825278 PC1.2 0x0075D720 PC1.1 0x007F7430 PC1.0 0x007F72F0 XB1.0 ?.
    virtual void getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00904FD0 XB1.2.1 0x82824B68 PC1.2 0x0075D1E0 PC1.1 0x007F6EF0 PC1.0 0x007F6DB0 XB1.0 ?.
    virtual void getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00905250 XB1.2.1 0x82824ED0 PC1.2 0x0075D460 PC1.1 0x007F7170 PC1.0 0x007F7030 XB1.0 ?.
    virtual void linearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00904EB0 XB1.2.1 0x82824A08 PC1.2 0x0075D0C0 PC1.1 0x007F6DD0 PC1.0 0x007F6C90 XB1.0 ?.
    virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009057A0 XB1.2.1 0x82825620 PC1.2 0x0075D9B0 PC1.1 0x007F76C0 PC1.0 0x007F7580 XB1.0 ?.
    virtual void updateShapeCollectionFilter(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00909620 XB1.2.1 ? PC1.2 0x0075D010 PC1.1 0x007FB550 PC1.0 0x007FB3D0 XB1.0 ?.
    virtual void cleanup();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00904E30 XB1.2.1 0x82824918 PC1.2 0x0075D040 PC1.1 0x007F6D50 PC1.0 0x007F6C10 XB1.0 ?.
    virtual void invalidateTim(hkCollisionInput& input);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00904E60 XB1.2.1 0x82824980 PC1.2 0x0075D070 PC1.1 0x007F6D80 PC1.0 0x007F6C40 XB1.0 ?.
    virtual void warpTime(float oldTime, float newTime, hkCollisionInput& input);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00905C90 XB1.2.1 0x82825CD0 PC1.2 0x0075DEA0 PC1.1 0x007F7DD0 PC1.0 0x007F7A70 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createListBAgent(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkContactMgr*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00905E10 XB1.2.1 0x82825E88 PC1.2 0x0075DFB0 PC1.1 0x007F7CC0 PC1.0 0x007F7B80 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createListAAgent(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkContactMgr*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00905630 XB1.2.1 0x828253F8 PC1.2 0x0075D840 PC1.1 0x007F7550 PC1.0 0x007F7410 XB1.0 ?.
    static void HK_CALL staticGetPenetrations(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkCdBodyPairCollector&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009050F0 XB1.2.1 0x82824CC8 PC1.2 0x0075D300 PC1.1 0x007F7010 PC1.0 0x007F6ED0 XB1.0 ?.
    static void HK_CALL staticGetClosestPoints(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkCdPointCollector&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00905370 XB1.2.1 0x82825038 PC1.2 0x0075D580 PC1.1 0x007F7290 PC1.0 0x007F7150 XB1.0 ?.
    static void HK_CALL staticLinearCast(const hkCdBody&, const hkCdBody&, const hkLinearCastCollisionInput&, hkCdPointCollector&, hkCdPointCollector*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00905990 XB1.2.1 0x828258C0 PC1.2 0x0075DBA0 PC1.1 0x007F78B0 PC1.0 0x007F7770 XB1.0 ?.
    hkShapeCollectionAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);

    // Type location src: inferred.
    struct KeyAgentPair
    {
        hkShapeKey m_key;  // Name src: FNV PDB
        hkCollisionAgent* m_agent;  // Name src: FNV PDB
    };
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getAgentIndex(hkShapeKey key)
    {
        const int numAgents = m_agents.getSize();
        for (int i = 0; i < numAgents; i++)
        {
            if (m_agents[i].m_key == key)
            {
                return i;
            }
        }
        return -1;
    }
    hkInplaceArray<KeyAgentPair, 4> m_agents;  // +0xC. Name src: inferred
};


#endif
