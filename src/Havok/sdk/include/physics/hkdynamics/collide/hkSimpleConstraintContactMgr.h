// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkSimpleConstraintContactMgr.obj).
// The rest is unrecovered. Name src: OR PDB.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_COLLIDE_HKSIMPLECONSTRAINTCONTACTMGR_H
#define HK_SDK_PHYSICS_HKDYNAMICS_COLLIDE_HKSIMPLECONSTRAINTCONTACTMGR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/collide/hkDynamicsContactMgr.h>
#include <hkdynamics/constraint/contact/hkSimpleContactConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkcollide/dispatch/contactmgr/hkContactMgrFactory.h>
class hkStatisticsCollector;
class hkWorld;
class hkEntity;

// Type location src: TDU PDB.
// CLASS hkSimpleConstraintContactMgr. Name src: OR PDB
class hkSimpleConstraintContactMgr : public hkDynamicsContactMgr
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092A380 XB1.2.1 ? PC1.2 F0x00725C70 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual hkDynamicsContactMgr::Type getType();
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CONTACT)
    // FUNCTION PC1.2.1 0x008DBD90 XB1.2.1 0x827F35D8 PC1.2 0x00733FD0 PC1.1 0x007C5080 PC1.0 0x007C4FF0 XB1.0 ?.
    hkSimpleConstraintContactMgr(hkWorld* world, hkEntity* entityA, hkEntity* entityB);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DBC40 XB1.2.1 0x827F33C8 PC1.2 0x00733E80 PC1.1 0x007C4F30 PC1.0 0x007C4EA0 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector* collector) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DB5C0 XB1.2.1 0x827F2CA8 PC1.2 0x00733800 PC1.1 0x007C48E0 PC1.0 0x007C4820 XB1.0 ?.
    virtual hkContactMgr::ToiAccept addToi(const hkCdBody&, const hkCdBody&, const hkProcessCollisionInput&, hkContactPoint&, float, float, hkContactPointMaterial&);
    virtual unsigned short addContactPoint(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkContactPoint& cp);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DB580 XB1.2.1 0x827F2C70 PC1.2 0x007337C0 PC1.1 0x007C48A0 PC1.0 0x007C47E0 XB1.0 ?.
    virtual hkResult reserveContactPoints(int numPoints);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DB910 XB1.2.1 0x827F30C0 PC1.2 0x00733B50 PC1.1 0x007C4C30 PC1.0 0x007C4B70 XB1.0 ?.
    virtual void removeContactPoint(unsigned short contactPointId);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DBA50 XB1.2.1 0x827F31D0 PC1.2 0x00733C90 PC1.1 0x007C4D70 PC1.0 0x007C4CB0 XB1.0 ?.
    virtual void processContact(const hkCollidable& a, const hkCollidable& b, const hkProcessCollisionInput& input, hkProcessCollisionData& collisionData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DBC30 XB1.2.1 ? PC1.2 0x00733E70 PC1.1 0x007C4F20 PC1.0 0x007C4E90 XB1.0 ?.
    virtual void getAllContactPointIds(hkArray<unsigned short>& ids);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DBA30 XB1.2.1 ? PC1.2 0x00733C70 PC1.1 0x007C4D50 PC1.0 0x007C4C90 XB1.0 ?.
    virtual hkContactPointProperties* getContactPointProperties(unsigned short id);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DBA10 XB1.2.1 ? PC1.2 0x00733C50 PC1.1 0x007C4D30 PC1.0 0x007C4C70 XB1.0 ?.
    virtual hkContactPoint* getContactPoint(unsigned short id);
    // FUNCTION PC1.2.1 0x008DBE10 XB1.2.1 0x827F3690 PC1.2 0x00734050 PC1.1 0x007C5110 PC1.0 0x007C5080 XB1.0 ?.
    virtual ~hkSimpleConstraintContactMgr();

    hkUint16 m_reservedContactPoints;  // +0xC. Name src: inferred
    hkUint16 m_skipNextNprocessCallbacks;  // +0xE. Name src: inferred
    hkSimpleContactConstraintData m_contactConstraintData;  // +0x10. Name src: inferred
    hkConstraintInstance m_constraint;  // +0x74. Name src: inferred

    // Type location src: inferred.
    class Factory : public hkContactMgrFactory
    {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CONTACT)
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x008DBB90 XB1.2.1 0x827F3310 PC1.2 0x00733DD0 PC1.1 0x007C4EB0 PC1.0 0x007C4DF0 XB1.0 ?.
        Factory(hkWorld* world);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 F0x008DBBB0 XB1.2.1 ? PC1.2 F0x00733DF0 PC1.1 F0x007C47F0 PC1.0 F0x007C4E10 XB1.0 ?.
        virtual hkContactMgr* createContactMgr(const hkCollidable& a, const hkCollidable& b, const struct hkCollisionInput& input);
        hkWorld* m_world;  // +0x8. Name src: FNV PDB
    };
};

#endif
