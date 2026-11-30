// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/collide/hkCollisionListener.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_COLLIDE_HKCOLLISIONLISTENER_H
#define HK_SDK_PHYSICS_HKDYNAMICS_COLLIDE_HKCOLLISIONLISTENER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

class hkCdBody;
class hkCollidable;
class hkContactPoint;
class hkContactPointMaterial;
class hkContactPointProperties;
class hkDynamicsContactMgr;
class hkEntity;
struct hkProcessCollisionData;
struct hkToiPointAddedEvent;
struct hkManifoldPointAddedEvent;

// The contact events, hkContactPointAccept included, were seven inferred headers.
// Type location src: inferred.
enum hkContactPointAccept 
{
    HK_CONTACT_POINT_ACCEPT = 0, HK_CONTACT_POINT_REJECT = 1
};

// Type location src: inferred.
struct hkContactPointAddedEvent
{
    // Type location src: inferred.
    enum Type 
    {
        TYPE_TOI = 0, TYPE_MANIFOLD = 1
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkContactPointAddedEvent(hkDynamicsContactMgr& mgr, const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactPoint* cp, hkContactPointMaterial* material, float projectedVelocity, hkContactPointAddedEvent::Type type);  /* m_callbackFiredFrom stays uninitialised (set by the fire helpers) */
    const hkCdBody& m_bodyA;  // +0x0. Name src: OR PDB
    const hkCdBody& m_bodyB;  // +0x4. Name src: OR PDB
    const hkContactPointAddedEvent::Type m_type;  // +0x8. Name src: OR PDB
    hkEntity* m_callbackFiredFrom;  // +0xC. Name src: OR PDB
    const hkContactPoint* m_contactPoint;  // +0x10. Name src: OR PDB
    hkContactPointMaterial* m_contactPointMaterial;  // +0x14. Name src: OR PDB
    const float m_projectedVelocity;  // +0x18. Name src: OR PDB
    hkContactPointAccept m_status;  // +0x1C. Name src: OR PDB
    hkDynamicsContactMgr& m_internalContactMgr;  // +0x20. Name src: OR PDB
};


// Type location src: inferred.
struct hkContactPointConfirmedEvent
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkContactPointConfirmedEvent(hkContactPointAddedEvent::Type type, const hkCollidable& a, const hkCollidable& b,
        hkContactPoint* cp, hkContactPointMaterial* cpm, float projectedVelocity);
    const hkCollidable& m_collidableA;  // +0x0. Name src: OR PDB
    const hkCollidable& m_collidableB;  // +0x4. Name src: OR PDB
    hkEntity* m_callbackFiredFrom;  // +0x8. Name src: OR PDB
    hkContactPoint* m_contactPoint;  // +0xC. Name src: OR PDB
    hkContactPointMaterial* m_contactPointMaterial;  // +0x10. Name src: OR PDB
    const float m_projectedVelocity;  // +0x14. Name src: OR PDB
    const hkContactPointAddedEvent::Type m_type;  // +0x18. Name src: OR PDB
};


// Type location src: inferred.
struct hkContactPointRemovedEvent
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkContactPointRemovedEvent(unsigned short contactPointId, hkDynamicsContactMgr& mgr, hkEntity* entityA, hkEntity* entityB);  /* m_callbackFiredFrom stays uninitialised */
    const unsigned short m_contactPointId;  // +0x0. Name src: OR PDB
    hkContactPointMaterial* m_contactPointMaterial;  // +0x4. Name src: OR PDB
    hkEntity* m_entityA;  // +0x8. Name src: OR PDB
    hkEntity* m_entityB;  // +0xC. Name src: OR PDB
    hkEntity* m_callbackFiredFrom;  // +0x10. Name src: OR PDB
    hkDynamicsContactMgr& m_internalContactMgr;  // +0x14. Name src: OR PDB
};


// Type location src: inferred.
struct hkContactProcessEvent
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkContactProcessEvent(hkDynamicsContactMgr&, const hkCollidable&, const hkCollidable&, hkProcessCollisionData&);
    const hkCollidable& m_collidableA;  // +0x0. Name src: OR PDB
    const hkCollidable& m_collidableB;  // +0x4. Name src: OR PDB
    hkEntity* m_callbackFiredFrom;  // +0x8. Name src: OR PDB
    hkProcessCollisionData& m_collisionData;  // +0xC. Name src: OR PDB
    hkContactPointProperties* m_contactPointProperties[256];  // +0x10. Name src: OR PDB
    hkDynamicsContactMgr& m_internalContactMgr;  // +0x410. Name src: OR PDB
};


// Type location src: inferred.
struct hkManifoldPointAddedEvent : public hkContactPointAddedEvent
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkManifoldPointAddedEvent(unsigned short contactPointId, hkDynamicsContactMgr& mgr, const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactPoint* cp, hkContactPointMaterial* material, float projectedVelocity);
    const unsigned short m_contactPointId;  // +0x24. Name src: OR PDB
    unsigned short m_nextProcessCallbackDelay;  // +0x26. Name src: OR PDB
};


// Type location src: inferred.
struct hkToiPointAddedEvent : public hkContactPointAddedEvent
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkToiPointAddedEvent(hkDynamicsContactMgr& mgr, const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactPoint* cp, hkContactPointMaterial* material, float projectedVelocity, float toi);
    float m_toi;  // +0x24. Name src: OR PDB
};


// Type location src: TDU PDB.
// CLASS hkCollisionListener. Name src: TDU PDB
class hkCollisionListener
{
public:
    virtual void contactPointAddedCallback(hkContactPointAddedEvent&) = 0;
    virtual void contactPointConfirmedCallback(hkContactPointConfirmedEvent&) = 0;
    virtual void contactPointRemovedCallback(hkContactPointRemovedEvent&) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void contactProcessCallback(hkContactProcessEvent&) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkCollisionListener() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCollisionListener() {}
};


// FUNCTION PC1.2.1 0x00404F60 XB1.2.1 ? PC1.2 0x00404F90 PC1.1 0x004047B0 PC1.0 0x00404870 XB1.0 ?.

// FUNCTION PC1.2.1 0x00404F40 XB1.2.1 0x8211B8D8 PC1.2 0x00404F70 PC1.1 0x00404790 PC1.0 0x00404850 XB1.0 ?.

#include <hkdynamics/collide/hkCollisionListener.inl>

#endif
