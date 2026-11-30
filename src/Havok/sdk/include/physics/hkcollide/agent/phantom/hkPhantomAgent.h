// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkPhantomAgent.obj).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_MISCAGENT_PHANTOM_HKPHANTOMAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_MISCAGENT_PHANTOM_HKPHANTOMAGENT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/hkCollisionAgent.h>
#include <hkcollide/shape/hkShapeType.h>
class hkCdBody;
class hkCdBodyPairCollector;
class hkCdPointCollector;
class hkCollidable;
class hkCollisionDispatcher;
class hkContactMgr;
class hkPhantomCallbackShape;
struct hkCollisionInput;
struct hkLinearCastCollisionInput;
struct hkProcessCollisionInput;
struct hkProcessCollisionOutput;

// Type location src: TDU PDB.
// CLASS hkPhantomAgent. Name src: TDU PDB
class hkPhantomAgent : public hkCollisionAgent
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00903EE0 XB1.2.1 0x82823398 PC1.2 0x0075C0C0 PC1.1 0x007F5E00 PC1.0 0x007F5CC0 XB1.0 ?.
    static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00903D60 XB1.2.1 0x82823168 PC1.2 0x0075BF40 PC1.1 0x007F5C90 PC1.0 0x007F5B50 XB1.0 ?.
    virtual void getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00903D80 XB1.2.1 ? PC1.2 0x0075BF60 PC1.1 0x007F5CB0 PC1.0 0x007F5B70 XB1.0 ?.
    static void HK_CALL staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
    virtual void getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
    static void HK_CALL staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00903DA0 XB1.2.1 ? PC1.2 0x0075BF80 PC1.1 F0x005D61E0 PC1.0 F0x007C8D30 XB1.0 ?.
    virtual void linearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void HK_CALL staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector);
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x008F7CC0 XB1.2.1 ? PC1.2 F0x0074FEC0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
    virtual void cleanup();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkPhantomAgent() {}

    // FUNCTION PC1.2.1 0x00903DB0 XB1.2.1 ? PC1.2 0x0075BF90 PC1.1 0x007F5CD0 PC1.0 0x007F5B90 XB1.0 ?.
    hkPhantomAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactMgr* mgr);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00903E20 XB1.2.1 0x82823268 PC1.2 0x0075C000 PC1.1 0x007F5D40 PC1.0 0x007F5C00 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createPhantomAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
    static hkCollisionAgent* HK_CALL createNoPhantomAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);

    const hkCollidable* m_collidableA;  // +0xC. Name src: inferred
    const hkCollidable* m_collidableB;  // +0x10. Name src: inferred
    hkPhantomCallbackShape* m_shapeA;  // +0x14. Name src: inferred
    hkPhantomCallbackShape* m_shapeB;  // +0x18. Name src: inferred
    hkShapeType m_bodyTypeA;  // +0x1C. Name src: inferred
    hkShapeType m_bodyTypeB;  // +0x20. Name src: inferred
};


#endif
