// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/bvtree/hkBvTreeAgent.h).
// A hkArray of (shape key, user info, child agent) records at +0x0C and a cached aabb at +0x20, timer "BvTreeAgt".
// Distinct from the agent3-track based hkBvTreeStreamAgent.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_BVTREE_HKBVTREEAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_BVTREE_HKBVTREEAGENT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/htl/hkArray.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkcollide/agent/hkCollisionAgent.h>
class hkCdBody;
class hkCdBodyPairCollector;
class hkCdPointCollector;
class hkCollisionDispatcher;
struct hkProcessCollisionInput;
struct hkProcessCollisionOutput;
class hkStatisticsCollector;
struct hkCollisionInput;
struct hkLinearCastCollisionInput;

// Type location src: TDU PDB.
class hkBvTreeAgent : public hkCollisionAgent
{
public:
    // Name src: OR PDB.
    // Type location src: inferred.
    struct hkBvAgentEntryInfo
    {
        hkUint32 m_key;  // Name src: OR PDB
        int m_userInfo;  // Name src: OR PDB
        hkCollisionAgent* m_collisionAgent;  // Name src: OR PDB
    public:
	unsigned int& getKey();
public:
	void setKey(unsigned int&);
};
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00906730 XB1.2.1 0x82826CA0 PC1.2 0x0075E8D0 PC1.1 0x007F8590 PC1.0 0x007F8520 XB1.0 ?.
    hkBvTreeAgent(hkContactMgr* mgr);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00906210 XB1.2.1 0x82826448 PC1.2 0x0075E3B0 PC1.1 0x007F8140 PC1.0 0x007F7FC0 XB1.0 ?.
    virtual ~hkBvTreeAgent();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00909050 XB1.2.1 0x82829E60 PC1.2 0x007611F0 PC1.1 0x007FAEE0 PC1.0 0x007FAE90 XB1.0 ?.
    virtual void getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00908C70 XB1.2.1 0x828299B0 PC1.2 0x00760E10 PC1.1 0x007FAB00 PC1.0 0x007FAAB0 XB1.0 ?.
    virtual void getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009088D0 XB1.2.1 0x82829510 PC1.2 0x00760A70 PC1.1 0x007FA760 PC1.0 0x007FA710 XB1.0 ?.
    virtual void linearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00907B30 XB1.2.1 0x82828568 PC1.2 0x0075FCD0 PC1.1 0x007F99C0 PC1.0 0x007F9970 XB1.0 ?.
    virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
    static void HK_CALL staticGetPenetrations(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkCdBodyPairCollector&);
    static void HK_CALL staticGetClosestPoints(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkCdPointCollector&);
    static void HK_CALL staticLinearCast(const hkCdBody&, const hkCdBody&, const hkLinearCastCollisionInput&, hkCdPointCollector&, hkCdPointCollector*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009064C0 XB1.2.1 0x828268E8 PC1.2 0x0075E660 PC1.1 0x007F8320 PC1.0 0x007F82B0 XB1.0 ?.
    virtual void cleanup();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00906590 XB1.2.1 0x82826AA8 PC1.2 0x0075E730 PC1.1 0x007F83F0 PC1.0 0x007F8380 XB1.0 ?.
    virtual void updateShapeCollectionFilter(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00906500 XB1.2.1 0x82826960 PC1.2 0x0075E6A0 PC1.1 0x007F8360 PC1.0 0x007F82F0 XB1.0 ?.
    virtual void invalidateTim(hkCollisionInput& input);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00906540 XB1.2.1 0x828269C0 PC1.2 0x0075E6E0 PC1.1 0x007F83A0 PC1.0 0x007F8330 XB1.0 ?.
    virtual void warpTime(float oldTime, float newTime, hkCollisionInput& input);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00906860 XB1.2.1 0x82826E50 PC1.2 0x0075EA00 PC1.1 0x007F86C0 PC1.0 0x007F8650 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector* collector) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009069E0 XB1.2.1 0x82827130 PC1.2 0x0075EB80 PC1.1 0x007F8870 PC1.0 0x007F8820 XB1.0 ?.
    void prepareCollisionPartners(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void prepareCollisionPartnersProcess(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009072C0 XB1.2.1 0x82827C20 PC1.2 0x0075F460 PC1.1 0x007F9150 PC1.0 0x007F9100 XB1.0 ?.
    void prepareCollisionPartnersLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input);
protected:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE void HK_CALL staticCalcAabb(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkAabb& aabbOut);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009067E0 XB1.2.1 0x82826DB0 PC1.2 0x0075E980 PC1.1 0x007F8640 PC1.0 0x007F85D0 XB1.0 ?.
    static void HK_CALL calcAabbLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkAabb& output);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE hkResult HK_CALL calcAabbAndQueryTree(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkTransform& bTa, const hkVector4& linearTimInfo, const hkProcessCollisionInput& input, hkAabb* cachedAabb, hkArray<unsigned int>& hitListOut);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00909560 XB1.2.1 0x8282A4D0 PC1.2 0x00761700 PC1.1 0x007FB490 PC1.0 0x007FB310 XB1.0 ?.
    static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00906940 XB1.2.1 0x82826FF0 PC1.2 0x0075EAE0 PC1.1 0x007F87D0 PC1.0 0x007F8780 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createBvBvAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00906780 XB1.2.1 0x82826D00 PC1.2 0x0075E920 PC1.1 0x007F85E0 PC1.0 0x007F8570 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createShapeBvAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009068E0 XB1.2.1 0x82826F38 PC1.2 0x0075EA80 PC1.1 0x007F8770 PC1.0 0x007F8720 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createBvTreeShapeAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBvTreeAgent(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkContactMgr* mgr) : hkCollisionAgent(mgr) { m_cachedAabb.m_max.setAll(3.402823466e+38F); m_cachedAabb.m_min.setAll(3.402823466e+38F); }
public:
    static hkBool m_useFastUpdate;
protected:
    static hkBool m_useAabbCaching;
    hkArray<hkBvAgentEntryInfo> m_collisionPartners;  // +0x0C. Name src: OR PDB
    hkAabb m_cachedAabb;  // +0x20. Name src: OR PDB
public:
public:
protected:
};
#include <hkcollide/agent/bvtree/hkBvTreeAgent.inl>

#endif
