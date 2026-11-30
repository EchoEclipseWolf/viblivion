// File src: inferred.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_DISPATCH_CONTACTMGR_HKNULLCONTACTMGR_H
#define HK_SDK_PHYSICS_HKCOLLIDE_DISPATCH_CONTACTMGR_HKNULLCONTACTMGR_H
#include <hkbase/hkBase.h>
#include <hkcollide/agent/hkContactMgr.h>

// Type location src: TDU PDB.
// CLASS hkNullContactMgr. Name src: TDU PDB
class hkNullContactMgr : public hkContactMgr
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkNullContactMgr() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00898830 XB1.2.1 ? PC1.2 0x006F0C90 PC1.1 0x0074BFE0 PC1.0 0x0074C080 XB1.0 ?.
    virtual unsigned short addContactPoint(const hkCdBody&, const hkCdBody&, const hkProcessCollisionInput&, hkContactPoint&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008DB120 XB1.2.1 ? PC1.2 F0x00733370 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual hkResult reserveContactPoints(int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void removeContactPoint(unsigned short);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008F7CC0 XB1.2.1 ? PC1.2 F0x0074FEC0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    virtual void processContact(const hkCollidable&, const hkCollidable&, const hkProcessCollisionInput&, hkProcessCollisionData&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void cleanup();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00898840 XB1.2.1 ? PC1.2 0x006F0CA0 PC1.1 0x0074BFF0 PC1.0 0x0074C090 XB1.0 ?.
    virtual hkContactMgr::ToiAccept addToi(const hkCdBody&, const hkCdBody&, const hkProcessCollisionInput&, hkContactPoint&, float, float, hkContactPointMaterial&);
};

#endif
