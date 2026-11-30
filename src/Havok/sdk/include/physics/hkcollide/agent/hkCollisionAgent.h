// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/hkCollisionAgent.h).
#ifndef HK_SDK_HKCOLLIDE_AGENT_HKCOLLISIONAGENT_H
#define HK_SDK_HKCOLLIDE_AGENT_HKCOLLISIONAGENT_H
#include <hkbase/baseobject/hkReferencedObject.h>
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkCdBody;
class hkCollisionConstraintOwner;
class hkCdBodyPairCollector;
class hkCdPointCollector;
struct hkCollisionInput;
class hkContactMgr;
struct hkLinearCastCollisionInput;
struct hkProcessCollisionInput;
struct hkProcessCollisionOutput;

// Type location src: TDU PDB.
class __declspec(novtable) hkCollisionAgent : public hkReferencedObject
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT)
protected:
    HK_FORCE_INLINE hkCollisionAgent(hkContactMgr* mgr);
public:
    virtual void getPenetrations(const hkCdBody&,const hkCdBody&,const hkCollisionInput&,hkCdBodyPairCollector&) = 0;
    virtual void getClosestPoints(const hkCdBody&,const hkCdBody&,const hkCollisionInput&,hkCdPointCollector&) = 0;
    virtual void linearCast(const hkCdBody&,const hkCdBody&,const hkLinearCastCollisionInput&,hkCdPointCollector&,hkCdPointCollector*);
    virtual void processCollision(const hkCdBody&,const hkCdBody&,const hkProcessCollisionInput&,hkProcessCollisionOutput&) = 0;
    virtual void cleanup() = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00948CA0 XB1.2.1 ? PC1.2 F0x00781C80 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void updateShapeCollectionFilter(const hkCdBody&,const hkCdBody&,const hkCollisionInput&) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void invalidateTim(hkCollisionInput&) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00948CA0 XB1.2.1 ? PC1.2 F0x00781C80 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void warpTime(float,float,hkCollisionInput&) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void removePoint(unsigned short) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void commitPotential(unsigned short) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void createZombie(unsigned short) {}
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkCollisionAgent() {}
    hkContactMgr* m_contactMgr;  // x64 +0x10. Name src: OR PDB
};

#include <hkcollide/agent/hkCollisionAgent.inl>

#endif
