// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/hkContactMgr.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKCONTACTMGR_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKCONTACTMGR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkCdBody;
class hkCollidable;
class hkContactPoint;
class hkContactPointMaterial;
struct hkProcessCollisionData;
struct hkProcessCollisionInput;

// Type location src: TDU PDB.
// CLASS hkContactMgr. Name src: TDU PDB
class hkContactMgr : public hkReferencedObject
{
public:
    // Type location src: inferred.
    enum ToiAccept 
    {
        TOI_ACCEPT = 0, TOI_REJECT = 1
    };
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CONTACT)
    virtual unsigned short addContactPoint(const hkCdBody&, const hkCdBody&, const hkProcessCollisionInput&, hkContactPoint&) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008DB120 XB1.2.1 ? PC1.2 F0x00733370 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual hkResult reserveContactPoints(int);
    virtual void removeContactPoint(unsigned short) = 0;
    virtual void processContact(const hkCollidable&, const hkCollidable&, const hkProcessCollisionInput&, hkProcessCollisionData&) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008DB500 XB1.2.1 ? PC1.2 F0x007973A0 PC1.1 F0x007C5100 PC1.0 F0x007C5070 XB1.0 ?.
    virtual void cleanup();
    virtual hkContactMgr::ToiAccept addToi(const hkCdBody&, const hkCdBody&, const hkProcessCollisionInput&, hkContactPoint&, float, float, hkContactPointMaterial&) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkContactMgr() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkContactMgr() {}
};


#endif
