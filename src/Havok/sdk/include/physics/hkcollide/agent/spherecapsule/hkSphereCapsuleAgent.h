// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/spherecapsule/hkSphereCapsuleAgent.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_SPHERECAPSULE_HKSPHERECAPSULEAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_SPHERECAPSULE_HKSPHERECAPSULEAGENT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/linearcast/hkIterativeLinearCastAgent.h>
class hkCdBody;
class hkCdBodyPairCollector;
class hkCdPointCollector;
class hkCollisionDispatcher;
class hkContactMgr;
class hkContactPoint;
struct hkCollisionInput;
struct hkProcessCollisionInput;
struct hkProcessCollisionOutput;
// Type location src: TDU PDB.
class hkSphereCapsuleAgent : public hkIterativeLinearCastAgent
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008FCE90 XB1.2.1 0x8281A9D8 PC1.2 0x00755060 PC1.1 0x007EED60 PC1.0 0x007EEC70 XB1.0 ?.
    static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008FC860 XB1.2.1 0x8281A2E0 PC1.2 0x00754A30 PC1.1 0x007EE730 PC1.0 0x007EE640 XB1.0 ?.
    static void HK_CALL staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008FCB50 XB1.2.1 0x8281A5F8 PC1.2 0x00754D20 PC1.1 0x007EEA20 PC1.0 0x007EE930 XB1.0 ?.
    static void HK_CALL staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector) { staticGetPenetrations(bodyA, bodyB, input, collector); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008FC220 XB1.2.1 0x82819C58 PC1.2 0x007543F0 PC1.1 0x007EE0F0 PC1.0 0x007EE000 XB1.0 ?.
    virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008FC570 XB1.2.1 0x82819FC8 PC1.2 0x00754740 PC1.1 0x007EE440 PC1.0 0x007EE350 XB1.0 ?.
    virtual void getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x008FA9A0 XB1.2.1 ? PC1.2 F0x00752B70 PC1.1 F0x007EC840 PC1.0 F0x007EC750 XB1.0 ?.
    virtual void cleanup();
protected:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkSphereCapsuleAgent(hkContactMgr* mgr) : hkIterativeLinearCastAgent(mgr) { m_contactPointId = HK_INVALID_CONTACT_POINT; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createSphereCapsuleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008FC1F0 XB1.2.1 0x82819BE8 PC1.2 0x007543C0 PC1.1 0x007EE0C0 PC1.0 0x007EDFD0 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createCapsuleSphereAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE hkBool getClosestPoint(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactPoint& contactOut);

    hkContactPointId m_contactPointId;  // Name src: inferred
};
#endif
