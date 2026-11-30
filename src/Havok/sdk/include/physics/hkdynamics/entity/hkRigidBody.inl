// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/entity/hkRigidBody.inl).

/* owner of a root collidable when it is a hkRigidBody (broad-phase type 1), else HK_NULL */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047DE00 XB1.2.1 ? PC1.2 0x0047DC30 PC1.1 0x004764C0 PC1.0 0x004765A0 XB1.0 ?.
inline hkRigidBody* HK_CALL hkGetRigidBody(const hkCollidable* collidable)
{
    if (collidable->getType() == 1)
    {
        return static_cast<hkRigidBody*>(collidable->getOwner());
    }
    return HK_NULL;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkRigidBody::applyForce(float deltaTime, const hkVector4& force, const hkVector4& p)
{ activate(); getRigidMotion()->applyForce(deltaTime, force, p); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkRigidBody::applyForce(float deltaTime, const hkVector4& force)
{ activate(); getRigidMotion()->applyForce(deltaTime, force); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkRigidBody::applyPointImpulse(const hkVector4& imp, const hkVector4& p) { activate(); getRigidMotion()->applyPointImpulse(imp, p); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE const hkVector4& hkRigidBody::getAngularVelocity() const { return getRigidMotion()->getAngularVelocity(); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE const hkVector4& hkRigidBody::getCenterOfMassInWorld() const { return getRigidMotion()->getCenterOfMassInWorld(); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE const hkVector4& hkRigidBody::getCenterOfMassLocal() const { return getRigidMotion()->getCenterOfMassLocal(); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE const hkVector4& hkRigidBody::getLinearVelocity() const { return getRigidMotion()->getLinearVelocity(); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE float hkRigidBody::getMass() const { return getRigidMotion()->getMass(); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkMotion::MotionType hkRigidBody::getMotionType() const { return m_motion->getType(); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE const hkQuaternion& hkRigidBody::getRotation() const { return getRigidMotion()->getRotation(); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE const hkTransform& hkRigidBody::getTransform() const { return getRigidMotion()->getTransform(); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82224D08 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
HK_FORCE_INLINE void hkRigidBody::setAngularVelocity(const hkVector4& newVel)
{ activate(); getRigidMotion()->setAngularVelocity(newVel); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkRigidBody::setLinearVelocity(const hkVector4& newVel) { activate(); getRigidMotion()->setLinearVelocity(newVel); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const hkVector4& hkRigidBody::getPosition() const
{
	return getRigidMotion()->getPosition();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkRigidBody::applyLinearImpulse(const hkVector4& imp)
{
	activate();
	getRigidMotion()->applyLinearImpulse(imp);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float hkRigidBody::getMaxLinearVelocity() const
{
	return getRigidMotion()->getMotionState()->m_maxLinearVelocity;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float hkRigidBody::getMaxAngularVelocity() const
{
	return getRigidMotion()->getMotionState()->m_maxAngularVelocity;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkRigidBody::setMaxLinearVelocity(float maxVel)
{
	getRigidMotion()->getMotionState()->m_maxLinearVelocity = maxVel;
}
