// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkCapsuleCapsuleAgent.obj).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_CAPSULECAPSULE_HKCAPSULECAPSULEAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_CAPSULECAPSULE_HKCAPSULECAPSULEAGENT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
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
class hkCapsuleCapsuleAgent : public hkIterativeLinearCastAgent
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008FA950 XB1.2.1 0x828178F0 PC1.2 0x00752B20 PC1.1 0x007EC7F0 PC1.0 0x007EC700 XB1.0 ?.
    static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008FA3B0 XB1.2.1 0x828172C0 PC1.2 0x00752580 PC1.1 0x007EC250 PC1.0 0x007EC160 XB1.0 ?.
    virtual void getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008FA580 XB1.2.1 0x828174B0 PC1.2 0x00752750 PC1.1 0x007EC420 PC1.0 0x007EC330 XB1.0 ?.
    static void HK_CALL staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008FA750 XB1.2.1 0x828176A0 PC1.2 0x00752920 PC1.1 0x007EC5F0 PC1.0 0x007EC500 XB1.0 ?.
    static void HK_CALL staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008FA180 XB1.2.1 0x82817018 PC1.2 0x00752350 PC1.1 0x007EC020 PC1.0 0x007EBF30 XB1.0 ?.
    virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008FA930 XB1.2.1 0x828178D8 PC1.2 0x00752B00 PC1.1 0x007EC7D0 PC1.0 0x007EC6E0 XB1.0 ?.
    virtual void getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x008FA0D0 XB1.2.1 ? PC1.2 F0x007522D0 PC1.1 F0x007EB280 PC1.0 F0x007EBEB0 XB1.0 ?.
    virtual void cleanup();
protected:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCapsuleCapsuleAgent(hkContactMgr* mgr) : hkIterativeLinearCastAgent(mgr)
    {
        m_contactPointId[0] = HK_INVALID_CONTACT_POINT;
        m_contactPointId[1] = HK_INVALID_CONTACT_POINT;
        m_contactPointId[2] = HK_INVALID_CONTACT_POINT;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008FA110 XB1.2.1 0x82816F98 PC1.2 0x00752310 PC1.1 0x007EBFE0 PC1.0 0x007EBEF0 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createCapsuleCapsuleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
    hkContactPointId m_contactPointId[3];  // Name src: inferred
};
#endif
