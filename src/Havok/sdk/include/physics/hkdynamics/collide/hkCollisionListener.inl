// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/collide/hkCollisionListener.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkContactPointAddedEvent::hkContactPointAddedEvent(hkDynamicsContactMgr& mgr, const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactPoint* cp, hkContactPointMaterial* material, float projectedVelocity, hkContactPointAddedEvent::Type type)
        : m_bodyA(bodyA), m_bodyB(bodyB), m_type(type), m_contactPoint(cp), m_contactPointMaterial(material),
          m_projectedVelocity(projectedVelocity), m_internalContactMgr(mgr) { m_status = HK_CONTACT_POINT_ACCEPT; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkContactPointConfirmedEvent::hkContactPointConfirmedEvent(hkContactPointAddedEvent::Type type, const hkCollidable& a, const hkCollidable& b,
        hkContactPoint* cp, hkContactPointMaterial* cpm, float projectedVelocity)
        : m_collidableA(a), m_collidableB(b), m_contactPoint(cp),
          m_contactPointMaterial(cpm), m_projectedVelocity(projectedVelocity), m_type(type)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkContactPointRemovedEvent::hkContactPointRemovedEvent(unsigned short contactPointId, hkDynamicsContactMgr& mgr, hkEntity* entityA, hkEntity* entityB)
        : m_contactPointId(contactPointId), m_contactPointMaterial(0), m_entityA(entityA), m_entityB(entityB), m_internalContactMgr(mgr) {}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkManifoldPointAddedEvent::hkManifoldPointAddedEvent(unsigned short contactPointId, hkDynamicsContactMgr& mgr, const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactPoint* cp, hkContactPointMaterial* material, float projectedVelocity)
        : hkContactPointAddedEvent(mgr, bodyA, bodyB, cp, material, projectedVelocity, TYPE_MANIFOLD), m_contactPointId(contactPointId), m_nextProcessCallbackDelay(0) {}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkToiPointAddedEvent::hkToiPointAddedEvent(hkDynamicsContactMgr& mgr, const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactPoint* cp, hkContactPointMaterial* material, float projectedVelocity, float toi)
        : hkContactPointAddedEvent(mgr, bodyA, bodyB, cp, material, projectedVelocity, TYPE_TOI), m_toi(toi) {}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkContactProcessEvent::hkContactProcessEvent(hkDynamicsContactMgr& mgr, const hkCollidable& a, const hkCollidable& b, hkProcessCollisionData& data)
	: m_collidableA(a), m_collidableB(b), m_collisionData(data), m_internalContactMgr(mgr)
{
}
