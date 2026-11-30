// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkTransformAgent.obj).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_MISCAGENT_TRANSFORM_HKTRANSFORMAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_MISCAGENT_TRANSFORM_HKTRANSFORMAGENT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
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
// CLASS hkTransformAgent. Name src: TDU PDB
class hkTransformAgent : public hkCollisionAgent
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00904DA0 XB1.2.1 0x828247D0 PC1.2 0x0075CF80 PC1.1 0x007F6CC0 PC1.0 0x007F6B80 XB1.0 ?.
    static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009046E0 XB1.2.1 0x82823F50 PC1.2 0x0075C8C0 PC1.1 0x007F6600 PC1.0 0x007F64C0 XB1.0 ?.
    virtual void getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009047D0 XB1.2.1 0x82824098 PC1.2 0x0075C9B0 PC1.1 0x007F66F0 PC1.0 0x007F65B0 XB1.0 ?.
    static void HK_CALL staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009044F0 XB1.2.1 0x82823C80 PC1.2 0x0075C6D0 PC1.1 0x007F6410 PC1.0 0x007F62D0 XB1.0 ?.
    virtual void getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009045E0 XB1.2.1 0x82823DC8 PC1.2 0x0075C7C0 PC1.1 0x007F6500 PC1.0 0x007F63C0 XB1.0 ?.
    static void HK_CALL staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00904300 XB1.2.1 0x828239A0 PC1.2 0x0075C4E0 PC1.1 0x007F6220 PC1.0 0x007F60E0 XB1.0 ?.
    virtual void linearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009043F0 XB1.2.1 0x82823AF0 PC1.2 0x0075C5D0 PC1.1 0x007F6310 PC1.0 0x007F61D0 XB1.0 ?.
    static void HK_CALL staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00904130 XB1.2.1 0x828236E0 PC1.2 0x0075C310 PC1.1 0x007F6050 PC1.0 0x007F5F10 XB1.0 ?.
    virtual void processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
    virtual void cleanup();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009048D0 XB1.2.1 0x82824220 PC1.2 0x0075CAB0 PC1.1 0x007F67F0 PC1.0 0x007F66B0 XB1.0 ?.
    virtual void updateShapeCollectionFilter(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00910550 XB1.2.1 ? PC1.2 0x007687E0 PC1.1 0x008024A0 PC1.0 0x00802330 XB1.0 ?.
    virtual void invalidateTim(hkCollisionInput& input);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00903F60 XB1.2.1 ? PC1.2 0x0075C140 PC1.1 0x007F5E80 PC1.0 0x007F5D40 XB1.0 ?.
    virtual void warpTime(float oldTime, float newTime, hkCollisionInput& input);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00903F70 XB1.2.1 ? PC1.2 0x0075C150 PC1.1 0x007F5E90 PC1.0 0x007F5D50 XB1.0 ?.
    virtual void removePoint(unsigned short idToRemove);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00903F80 XB1.2.1 ? PC1.2 0x0075C160 PC1.1 0x007F5EA0 PC1.0 0x007F5D60 XB1.0 ?.
    virtual void commitPotential(unsigned short newId);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00903F90 XB1.2.1 ? PC1.2 0x0075C170 PC1.1 0x007F5EB0 PC1.0 0x007F5D70 XB1.0 ?.
    virtual void createZombie(unsigned short idToBecomeZombie);

    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkTransformAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00904040 XB1.2.1 0x828235A0 PC1.2 0x0075C220 PC1.1 0x007F5F60 PC1.0 0x007F5E20 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createTransformAAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00904CB0 XB1.2.1 0x82824680 PC1.2 0x0075CE90 PC1.1 0x007F6BD0 PC1.0 0x007F6A90 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createTransformBAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);

    hkCollisionAgent* m_childAgent;  // +0xC. Name src: inferred
};


#endif
