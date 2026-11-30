// File src: inferred.
// The object previously filed under this name is hkDefaultToiResourceMgr. Name src: OR PDB.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_DISPATCH_CONTACTMGR_HKNULLCONTACTMGRFACTORY_H
#define HK_SDK_PHYSICS_HKCOLLIDE_DISPATCH_CONTACTMGR_HKNULLCONTACTMGRFACTORY_H
#include <hkbase/hkBase.h>
#include <hkcollide/dispatch/contactmgr/hkContactMgrFactory.h>
#include <hkcollide/dispatch/contactmgr/hkNullContactMgr.h>

// Type location src: TDU PDB.
// CLASS hkNullContactMgrFactory. Name src: OR PDB
class hkNullContactMgrFactory : public hkContactMgrFactory
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_DYNAMICS)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008992F0 XB1.2.1 ? PC1.2 0x006F1750 PC1.1 0x0074CAE0 PC1.0 0x0074CAF0 XB1.0 ?.
    virtual hkContactMgr* createContactMgr(const hkCollidable& a, const hkCollidable& b, const struct hkCollisionInput& input);

    hkNullContactMgr m_nullContactMgr;  // +0x8. Name src: inferred
};

#endif
