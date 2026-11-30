// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkCapsuleTriangleAgent.obj).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_CAPSULETRIANGLE_HKCAPSULETRIANGLEAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_CAPSULETRIANGLE_HKCAPSULETRIANGLEAGENT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/linearcast/hkIterativeLinearCastAgent.h>
#include <hkinternal/collide/util/hkCollideTriangleUtil.h>
class hkCdBody;
class hkCollisionDispatcher;
class hkCdPointCollector;
class hkCdBodyPairCollector;
class hkContactMgr;
class hkContactPoint;
struct hkCollisionInput;

// Type location src: TDU PDB.
class hkCapsuleTriangleAgent : public hkIterativeLinearCastAgent
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008FA040 XB1.2.1 0x82816EC8 PC1.2 0x00752240 PC1.1 0x007EBF50 PC1.0 0x007EBE20 XB1.0 ?.
    static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F9470 XB1.2.1 0x82816118 PC1.2 0x00751670 PC1.1 0x007EB380 PC1.0 0x007EB250 XB1.0 ?.
    virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F96A0 XB1.2.1 0x828163B8 PC1.2 0x007518A0 PC1.1 0x007EB5B0 PC1.0 0x007EB480 XB1.0 ?.
    virtual void getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F98C0 XB1.2.1 0x82816618 PC1.2 0x00751AC0 PC1.1 0x007EB7D0 PC1.0 0x007EB6A0 XB1.0 ?.
    static void HK_CALL staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F9AF0 XB1.2.1 0x82816890 PC1.2 0x00751CF0 PC1.1 0x007EBA00 PC1.0 0x007EB8D0 XB1.0 ?.
    virtual void getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F9CC0 XB1.2.1 0x82816AA0 PC1.2 0x00751EC0 PC1.1 0x007EBBD0 PC1.0 0x007EBAA0 XB1.0 ?.
    static void HK_CALL staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
    virtual void cleanup();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F92C0 XB1.2.1 0x82815F10 PC1.2 0x007515B0 PC1.1 0x007EB2C0 PC1.0 0x007EB0A0 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createCapsuleTriangleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F9410 XB1.2.1 0x82816080 PC1.2 0x00751610 PC1.1 0x007EB320 PC1.0 0x007EB1F0 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createTriangleCapsuleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCapsuleTriangleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
private:
    // Name src: TDU PDB; params from TH1 PDB getClosestPointsPublic.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE void HK_CALL getClosestPointsInl(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCollideTriangleUtil::PointTriangleDistanceCache& cache, int searchManifold, hkContactPoint* points);
public:
    hkUint16 m_contactPointId[3];  // +0x0C. Name src: inferred
    hkCollideTriangleUtil::PointTriangleDistanceCache m_triangleCache;  // +0x14. Name src: inferred
};

#endif
