// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/collide/hkDynamicsContactMgr.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_COLLIDE_HKDYNAMICSCONTACTMGR_H
#define HK_SDK_PHYSICS_HKDYNAMICS_COLLIDE_HKDYNAMICSCONTACTMGR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/hkContactMgr.h>
class hkContactPoint;
class hkContactPointProperties;
class hkWorld;

// Type location src: TDU PDB.
// CLASS hkDynamicsContactMgr. Name src: TDU PDB
class hkDynamicsContactMgr : public hkContactMgr
{
public:
    // Type location src: inferred.
    enum Type 
    {
        TYPE_SIMPLE_CONSTRAINT_CONTACT_MGR = 0, TYPE_REPORT_CONTACT_MGR = 1
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008DB120 XB1.2.1 ? PC1.2 F0x00733370 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual hkContactPointProperties* getContactPointProperties(unsigned short) { return 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008DB120 XB1.2.1 ? PC1.2 F0x00733370 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual hkContactPoint* getContactPoint(unsigned short) { return 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void getAllContactPointIds(hkArray<unsigned short>&) {}
    virtual hkDynamicsContactMgr::Type getType() = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkDynamicsContactMgr() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkDynamicsContactMgr() {}
protected:
    hkWorld* m_world;  // +0x8. Name src: OR PDB
};


#endif
