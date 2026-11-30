// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/bv/hkBvAgent.h).
#ifndef HK_SDK_HKCOLLIDE_AGENT_BV_HKBVAGENT_H
#define HK_SDK_HKCOLLIDE_AGENT_BV_HKBVAGENT_H
#include <hkbase/hkBase.h>
#include <hkcollide/agent/hkCollisionAgent.h>
#include <hkmath/hkMath.h>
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

// Type location src: TDU PDB.
class hkBvAgent : public hkCollisionAgent
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090B8F0 XB1.2.1 0x8282D360 PC1.2 0x00763AD0 PC1.1 0x007FD890 PC1.0 0x007FD710 XB1.0 ?.
    static void HK_CALL registerAgent(hkCollisionDispatcher*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090ADA0 XB1.2.1 0x8282C3F8 PC1.2 0x00762F80 PC1.1 0x007FCD40 PC1.0 0x007FCBC0 XB1.0 ?.
    static void HK_CALL staticLinearCast(const hkCdBody&,const hkCdBody&,const hkLinearCastCollisionInput&,hkCdPointCollector&,hkCdPointCollector*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090B150 XB1.2.1 0x8282C958 PC1.2 0x00763330 PC1.1 0x007FD0F0 PC1.0 0x007FCF70 XB1.0 ?.
    static void HK_CALL staticGetClosestPoints(const hkCdBody&,const hkCdBody&,const hkCollisionInput&,hkCdPointCollector&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090B3C0 XB1.2.1 0x8282CCE8 PC1.2 0x007635A0 PC1.1 0x007FD360 PC1.0 0x007FD1E0 XB1.0 ?.
    static void HK_CALL staticGetPenetrations(const hkCdBody&,const hkCdBody&,const hkCollisionInput&,hkCdBodyPairCollector&);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090A8B0 XB1.2.1 0x8282BCF0 PC1.2 0x00762A90 PC1.1 0x007FC850 PC1.0 0x007FC6D0 XB1.0 ?.
    hkBvAgent(const hkCdBody&,const hkCdBody&,const hkCollisionInput&,hkContactMgr*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090A960 XB1.2.1 0x8282BDF0 PC1.2 0x00762B40 PC1.1 0x007FC900 PC1.0 0x007FC780 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createBvShapeAgent(const hkCdBody&,const hkCdBody&,const hkCollisionInput&,hkContactMgr*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090B8B0 XB1.2.1 0x8282D2E8 PC1.2 0x00763A90 PC1.1 0x007FD850 PC1.0 0x007FD6D0 XB1.0 ?.
    static hkCollisionAgent* HK_CALL createShapeBvAgent(const hkCdBody&,const hkCdBody&,const hkCollisionInput&,hkContactMgr*);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090A9A0 XB1.2.1 0x8282BE50 PC1.2 0x00762B80 PC1.1 0x007FC940 PC1.0 0x007FC7C0 XB1.0 ?.
    virtual void processCollision(const hkCdBody&,const hkCdBody&,const hkProcessCollisionInput&,hkProcessCollisionOutput&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090AB90 XB1.2.1 0x8282C118 PC1.2 0x00762D70 PC1.1 0x007FCB30 PC1.0 0x007FC9B0 XB1.0 ?.
    virtual void linearCast(const hkCdBody&,const hkCdBody&,const hkLinearCastCollisionInput&,hkCdPointCollector&,hkCdPointCollector*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090AF60 XB1.2.1 0x8282C688 PC1.2 0x00763140 PC1.1 0x007FCF00 PC1.0 0x007FCD80 XB1.0 ?.
    virtual void getClosestPoints(const hkCdBody&,const hkCdBody&,const hkCollisionInput&,hkCdPointCollector&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090B2F0 XB1.2.1 0x8282CBD0 PC1.2 0x007634D0 PC1.1 0x007FD290 PC1.0 0x007FD110 XB1.0 ?.
    virtual void getPenetrations(const hkCdBody&,const hkCdBody&,const hkCollisionInput&,hkCdBodyPairCollector&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090A7B0 XB1.2.1 0x8282BB00 PC1.2 0x00762990 PC1.1 0x007FC750 PC1.0 0x007FC5D0 XB1.0 ?.
    virtual void cleanup();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090B4B0 XB1.2.1 0x8282CE60 PC1.2 0x00763690 PC1.1 0x007FD450 PC1.0 0x007FD2D0 XB1.0 ?.
    virtual void updateShapeCollectionFilter(const hkCdBody&,const hkCdBody&,const hkCollisionInput&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090A7E0 XB1.2.1 0x8282BB78 PC1.2 0x007629C0 PC1.1 0x007FC780 PC1.0 0x007FC600 XB1.0 ?.
    virtual void invalidateTim(hkCollisionInput&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090A810 XB1.2.1 0x8282BBE8 PC1.2 0x007629F0 PC1.1 0x007FC7B0 PC1.0 0x007FC630 XB1.0 ?.
    virtual void warpTime(float,float,hkCollisionInput&);
    virtual void removePoint(unsigned short);
    virtual void commitPotential(unsigned short);
    virtual void createZombie(unsigned short);
protected:
    // FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
    virtual ~hkBvAgent() {}
    hkCollisionAgent* m_boundingVolumeAgent;  // x64 +0x18. Name src: OR PDB
    hkCollisionAgent* m_childAgent;  // x64 +0x20. Name src: OR PDB
};

#endif
