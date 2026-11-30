// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkHeightFieldAgent.obj).
// ). The virtual getPenetrations/getClosestPoints/linearCast forward to the static versions. Name src: TDU PDB
// createHeightFieldAAgent/createHeightFieldBAgent, protected virtual destructor.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HEIGHTFIELDAGENT_HKHEIGHTFIELDAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HEIGHTFIELDAGENT_HKHEIGHTFIELDAGENT_H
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
// CLASS hkHeightFieldAgent. Name src: TDU PDB
class hkHeightFieldAgent : public hkCollisionAgent
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00901A80 XB1.2.1 0x82820498 PC1.2 0x00759C30 PC1.1 0x007F3950 PC1.0 0x007F3860 XB1.0 ?.
    static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009011D0 XB1.2.1 0x8281FAD0 PC1.2 0x00759380 PC1.1 0x007F30A0 PC1.0 0x007F2FB0 XB1.0 ?.
    virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual inline void getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector) { staticGetPenetrations(bodyA, bodyB, input, collector); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00900420 XB1.2.1 0x8281E990 PC1.2 0x007585D0 PC1.1 0x007F22F0 PC1.0 0x007F2200 XB1.0 ?.
    static void HK_CALL staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual inline void getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector) { staticGetClosestPoints(bodyA, bodyB, input, collector); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00900770 XB1.2.1 0x8281EE20 PC1.2 0x00758920 PC1.1 0x007F2640 PC1.0 0x007F2550 XB1.0 ?.
    static void HK_CALL staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual inline void linearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector) { staticLinearCast(bodyA, bodyB, input, castCollector, startCollector); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00900CA0 XB1.2.1 0x8281F470 PC1.2 0x00758E50 PC1.1 0x007F2B70 PC1.0 0x007F2A80 XB1.0 ?.
    static void HK_CALL staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009003C0 XB1.2.1 0x8281E908 PC1.2 0x00758590 PC1.1 0x007F2290 PC1.0 0x007F21A0 XB1.0 ?.
    virtual void cleanup();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00901690 XB1.2.1 0x82820020 PC1.2 0x00759840 PC1.1 0x007F3560 PC1.0 0x007F3470 XB1.0 ?.
    hkHeightFieldAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009017B0 XB1.2.1 ? PC1.2 0x00759960 PC1.1 0x007F3680 PC1.0 0x007F3590 XB1.0 ?.
    virtual ~hkHeightFieldAgent();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00901730 XB1.2.1 0x82820100 PC1.2 0x007598E0 PC1.1 0x007F3600 PC1.0 0x007F3510 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createHeightFieldAAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00901A40 XB1.2.1 0x82820420 PC1.2 0x00759BF0 PC1.1 0x007F3910 PC1.0 0x007F3820 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createHeightFieldBAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);

    hkArray<hkContactPointId> m_contactPointId;  // +0xC. Name src: inferred
};


#endif
