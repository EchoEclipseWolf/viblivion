// File src: inferred.
#ifndef HK_COLLIDE_CONTACT_MGR_FACTORY_H
#define HK_COLLIDE_CONTACT_MGR_FACTORY_H
#include <hkbase/hkBase.h>
class hkContactMgr;
class hkCollidable;

// Type location src: TDU PDB.
class hkContactMgrFactory : public hkReferencedObject
{
public:
    virtual hkContactMgr* createContactMgr(const hkCollidable& a, const hkCollidable& b, const struct hkCollisionInput& input) = 0;
};

#endif
