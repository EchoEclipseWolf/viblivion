// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkReportContactMgr.obj).
// Contact manager that only reports contacts (no constraint). Name src: Godfather map.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_COLLIDE_HKREPORTCONTACTMGR_H
#define HK_SDK_PHYSICS_HKDYNAMICS_COLLIDE_HKREPORTCONTACTMGR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/collide/hkDynamicsContactMgr.h>
#include <hkcollide/dispatch/contactmgr/hkContactMgrFactory.h>

class hkRigidBody;
class hkWorld;
// Type location src: TDU PDB.
class hkReportContactMgr : public hkDynamicsContactMgr
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008ECC50 XB1.2.1 ? PC1.2 F0x007455B0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
    virtual hkDynamicsContactMgr::Type getType();
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CONTACT)
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkReportContactMgr(hkWorld* world, hkRigidBody* bodyA, hkRigidBody* bodyB);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DB130 XB1.2.1 0x827F27E8 PC1.2 0x00733380 PC1.1 0x007C4420 PC1.0 0x007C43A0 XB1.0 ?.
    virtual unsigned short addContactPoint(const hkCdBody&, const hkCdBody&, const hkProcessCollisionInput&, hkContactPoint&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DB350 XB1.2.1 0x827F29E8 PC1.2 0x007335A0 PC1.1 0x007C4640 PC1.0 0x007C45C0 XB1.0 ?.
    virtual void removeContactPoint(unsigned short contactPointId);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DB3F0 XB1.2.1 0x827F2A58 PC1.2 0x00733640 PC1.1 0x007C46E0 PC1.0 0x007C4660 XB1.0 ?.
    virtual void processContact(const hkCollidable& a, const hkCollidable& b, const hkProcessCollisionInput& input, hkProcessCollisionData& collisionData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DB2A0 XB1.2.1 0x827F2940 PC1.2 0x007334F0 PC1.1 0x007C4590 PC1.0 0x007C4510 XB1.0 ?.
    virtual hkContactMgr::ToiAccept addToi(const hkCdBody& a, const hkCdBody& b, const hkProcessCollisionInput& input, hkContactPoint& cp, float toi, float projectedVel, hkContactPointMaterial& material);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008DBBB0 XB1.2.1 ? PC1.2 F0x00733DF0 PC1.1 F0x007C47F0 PC1.0 F0x007C4E10 XB1.0 ?.
    virtual void cleanup();
    hkRigidBody* m_bodyA;  // +0xC. Name src: inferred
    hkRigidBody* m_bodyB;  // +0x10. Name src: inferred
    hkUint16 m_nextProcessCallbackDelay;  // +0x14. Name src: inferred

    // Factory registered with the collision dispatcher ( ). Implicit destructor: the scalar deleting destructor
    // stores only hkBaseObject's vtable and frees with memory class 0x1F. Name src: Godfather map.
    // Type location src: inferred.
    class Factory : public hkContactMgrFactory
    {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CONTACT)
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 F0x008DBBB0 XB1.2.1 ? PC1.2 F0x00733DF0 PC1.1 F0x007C47F0 PC1.0 F0x007C4E10 XB1.0 ?.
        Factory(hkWorld* world);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x008DB510 XB1.2.1 0x827F2BD8 PC1.2 0x00733750 PC1.1 0x007C4830 PC1.0 0x007C4770 XB1.0 ?.
        virtual hkContactMgr* createContactMgr(const hkCollidable& a, const hkCollidable& b, const struct hkCollisionInput& input);
        hkWorld* m_world;  // +0x8. Name src: FNV PDB
    };
};

#endif
