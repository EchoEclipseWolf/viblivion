// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkListAgent.obj).
/* Havok 3.1 hkListAgent (hkcollide/agent/compoundagent/list/hkListAgent.h): one child agent per hkListShape child.
   Layout: hkCollisionAgent (0xC) + inplace array of 4 child agents (+0xC), size 0x28. */
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_COMPOUNDAGENT_LIST_HKLISTAGENT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_COMPOUNDAGENT_LIST_HKLISTAGENT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/hkCollisionAgent.h>
#include <hkbase/htl/hkArray.h>
class hkCdBody;
class hkCdBodyPairCollector;
class hkCdPointCollector;
struct hkCollisionInput;
class hkContactMgr;
class hkCollisionDispatcher;
struct hkLinearCastCollisionInput;
struct hkProcessCollisionInput;
struct hkProcessCollisionOutput;

// FUNCTION PC1.2.1 0x00903910 XB1.2.1 0x82822BF0 PC1.2 0x0075BAF0 PC1.1 0x007F5840 PC1.0 0x007F5700 XB1.0 ?.
// Type location src: TDU PDB.
class hkListAgent : public hkCollisionAgent
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009037A0 XB1.2.1 0x82822A08 PC1.2 0x0075B980 PC1.1 0x007F56D0 PC1.0 0x007F5590 XB1.0 ?.
    hkListAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00903550 XB1.2.1 0x828226C0 PC1.2 0x0075B730 PC1.1 0x007F5480 PC1.0 0x007F5340 XB1.0 ?.
    virtual void getPenetrations(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkCdBodyPairCollector&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00903360 XB1.2.1 0x82822408 PC1.2 0x0075B540 PC1.1 0x007F5290 PC1.0 0x007F5150 XB1.0 ?.
    virtual void getClosestPoints(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkCdPointCollector&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00903450 XB1.2.1 0x82822560 PC1.2 0x0075B630 PC1.1 0x007F5380 PC1.0 0x007F5240 XB1.0 ?.
    virtual void linearCast(const hkCdBody&, const hkCdBody&, const hkLinearCastCollisionInput&, hkCdPointCollector&, hkCdPointCollector*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00903270 XB1.2.1 0x828222B0 PC1.2 0x0075B450 PC1.1 0x007F51A0 PC1.0 0x007F5060 XB1.0 ?.
    virtual void processCollision(const hkCdBody&, const hkCdBody&, const hkProcessCollisionInput&, hkProcessCollisionOutput&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009031C0 XB1.2.1 0x82822160 PC1.2 0x0075B3A0 PC1.1 0x007F50F0 PC1.0 0x007F4FB0 XB1.0 ?.
    virtual void cleanup();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00903650 XB1.2.1 0x82822840 PC1.2 0x0075B830 PC1.1 0x007F5580 PC1.0 0x007F5440 XB1.0 ?.
    virtual void updateShapeCollectionFilter(const hkCdBody&, const hkCdBody&, const hkCollisionInput&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009031F0 XB1.2.1 0x828221D0 PC1.2 0x0075B3D0 PC1.1 0x007F5120 PC1.0 0x007F4FE0 XB1.0 ?.
    virtual void invalidateTim(hkCollisionInput&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00903220 XB1.2.1 0x82822230 PC1.2 0x0075B400 PC1.1 0x007F5150 PC1.0 0x007F5010 XB1.0 ?.
    virtual void warpTime(float, float, hkCollisionInput&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00903C90 XB1.2.1 0x82823008 PC1.2 0x0075BE70 PC1.1 0x007F5BC0 PC1.0 0x007F5A80 XB1.0 ?.
    static void HK_CALL registerAgent(hkCollisionDispatcher* dispatcher);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00903AA0 XB1.2.1 0x82822DD8 PC1.2 0x0075BC80 PC1.1 0x007F59D0 PC1.0 0x007F5890 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createListAAgent(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkContactMgr*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00903C50 XB1.2.1 0x82822F90 PC1.2 0x0075BE30 PC1.1 0x007F5B80 PC1.0 0x007F5A40 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createListBAgent(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkContactMgr*);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x00905630 XB1.2.1 ? PC1.2 F0x0075D840 PC1.1 F0x007F7550 PC1.0 F0x007F7410 XB1.0 ?.
    static void HK_CALL staticGetPenetrations(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkCdBodyPairCollector&);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x009050F0 XB1.2.1 ? PC1.2 F0x0075D300 PC1.1 F0x007F7010 PC1.0 F0x007F6ED0 XB1.0 ?.
    static void HK_CALL staticGetClosestPoints(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkCdPointCollector&);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x00905370 XB1.2.1 ? PC1.2 F0x0075D580 PC1.1 F0x007F7290 PC1.0 F0x007F7150 XB1.0 ?.
    static void HK_CALL staticLinearCast(const hkCdBody&, const hkCdBody&, const hkLinearCastCollisionInput&, hkCdPointCollector&, hkCdPointCollector*);
    hkInplaceArray<hkCollisionAgent*, 4> m_childAgents;  // +0xC. Name src: inferred
};


#endif
