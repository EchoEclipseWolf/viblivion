// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkBvTreeStreamAgent.obj).
// The 3.1 updateShapeCollectionFilter has no hkCollisionInput parameter.
#ifndef HK_SDK_HKCOLLIDE_AGENT_BVTREE_HKBVTREESTREAMAGENT_H
#define HK_SDK_HKCOLLIDE_AGENT_BVTREE_HKBVTREESTREAMAGENT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/hkCollisionAgent.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkbase/htl/hkArray.h>
#include <hkinternal/collide/agent3/machine/1n/hkAgent1nTrack.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/shape/bvTree/hkBvTreeShape.h>
#include <hkcollide/agent/bvtree/hkBvTreeAgent.h>
class hkCdBody;
class hkCollisionConstraintOwner;
class hkCdBodyPairCollector;
class hkCdPointCollector;
class hkCollisionDispatcher;
struct hkCollisionInput;
class hkContactMgr;
struct hkLinearCastCollisionInput;
struct hkProcessCollisionInput;
struct hkProcessCollisionOutput;
class hkStatisticsCollector;

// Type location src: TDU PDB.
class hkBvTreeStreamAgent : public hkCollisionAgent
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT)
    // FUNCTION PC1.2.1 F0x008F66B0 XB1.2.1 ? PC1.2 F0x0074E8B0 PC1.1 F0x007E8590 PC1.0 F0x007E84A0 XB1.0 ?.
    hkBvTreeStreamAgent(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkContactMgr*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F7180 XB1.2.1 0x82813548 PC1.2 0x0074F380 PC1.1 0x007E9060 PC1.0 0x007E8F70 XB1.0 ?.
    static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F7210 XB1.2.1 0x82813618 PC1.2 0x0074F410 PC1.1 0x007E90F0 PC1.0 0x007E9000 XB1.0 ?.
    static void HK_CALL registerConvexListAgent(hkCollisionDispatcher* dispatcher);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F72A0 XB1.2.1 0x828136E8 PC1.2 0x0074F4A0 PC1.1 0x007E9180 PC1.0 0x007E9090 XB1.0 ?.
    static void HK_CALL registerMultiRayAgent(hkCollisionDispatcher* dispatcher);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F7140 XB1.2.1 0x828134D0 PC1.2 0x0074F340 PC1.1 0x007E9020 PC1.0 0x007E8F30 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createBvTreeShapeAgent(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkContactMgr*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F6780 XB1.2.1 0x82812A58 PC1.2 0x0074E980 PC1.1 0x007E8660 PC1.0 0x007E8570 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createShapeBvAgent(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkContactMgr*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkBvTreeStreamAgent() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
    {
        hkBvTreeAgent::staticGetPenetrations(bodyA, bodyB, input, collector);
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
    {
        hkBvTreeAgent::staticGetClosestPoints(bodyA, bodyB, input, collector);
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void linearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& collector, hkCdPointCollector* startCollector)
    {
        hkBvTreeAgent::staticLinearCast(bodyA, bodyB, input, collector, startCollector);
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F67C0 XB1.2.1 0x82812AB8 PC1.2 0x0074E9C0 PC1.1 0x007E86A0 PC1.0 0x007E85B0 XB1.0 ?.
    virtual void processCollision(const hkCdBody&, const hkCdBody&, const hkProcessCollisionInput&, hkProcessCollisionOutput&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F6340 XB1.2.1 0x82812528 PC1.2 0x0074E540 PC1.1 0x007E8300 PC1.0 0x007E81D0 XB1.0 ?.
    virtual void cleanup();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void updateShapeCollectionFilter(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input)
    {
        m_cachedAabb.m_min.setZero4();
        m_cachedAabb.m_max.setZero4();
        hkAgent1nMachine_UpdateShapeCollectionFilter(m_agentTrack, &hkAgent1nMachine_VisitorInput(&bodyA, &bodyB, static_cast<const hkBvTreeShape*>(bodyB.getShape())->m_shapeCollection, &input, m_contactMgr));
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F6370 XB1.2.1 ? PC1.2 0x0074E570 PC1.1 0x007E8330 PC1.0 0x007E8200 XB1.0 ?.
    virtual void invalidateTim(hkCollisionInput&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F6390 XB1.2.1 ? PC1.2 0x0074E590 PC1.1 0x007E8350 PC1.0 0x007E8220 XB1.0 ?.
    virtual void warpTime(float, float, hkCollisionInput&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F6660 XB1.2.1 0x828128A0 PC1.2 0x0074E860 PC1.1 0x007E8540 PC1.0 0x007E8450 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    hkCollisionDispatcher* m_dispatcher;  // +0xC. Name src: inferred
    hkAabb m_cachedAabb;  // +0x10. Name src: inferred
    hkInplaceArray<hkAgent1nSector*, 1> m_agentTrack;  // +0x30. Name src: inferred
};



#endif
