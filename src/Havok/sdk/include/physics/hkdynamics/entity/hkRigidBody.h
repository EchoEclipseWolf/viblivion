// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/entity/hkRigidBody.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_ENTITY_HKRIGIDBODY_H
#define HK_SDK_PHYSICS_HKDYNAMICS_ENTITY_HKRIGIDBODY_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/world/hkWorld.h>
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
#include <hkdynamics/motion/hkMotion.h>
class hkRigidBodyCinfo;
#include <hkdynamics/entity/hkRigidBodyDeactivator.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
class hkShape;
#include <hkdynamics/world/hkWorldObject.h>

// Type location src: TDU PDB.
// CLASS hkRigidBody. Name src: TDU PDB
class hkRigidBody : public hkEntity
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    hkRigidBody(const hkRigidBody&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkRigidBody(hkFinishLoadedObjectFlag);
    hkRigidBody(const hkRigidBodyCinfo&);
    // FUNCTION PC1.2.1 0x008A9830 XB1.2.1 0x827B5E48 PC1.2 0x00701C70 PC1.1 0x00751110 PC1.0 0x007510F0 XB1.0 ?.
    virtual ~hkRigidBody();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AA1A0 XB1.2.1 0x827B60D0 PC1.2 0x007025B0 PC1.1 0x00751A50 PC1.0 0x00751A60 XB1.0 ?.
    void getCinfo(hkRigidBodyCinfo&) const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkRigidBodyDeactivator::DeactivatorType getDeactivatorType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void HK_CALL updateBroadphaseAndResetCollisionInformationOfWarpedBody(hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getMass() const;
    // Name src: TDU PDB; body from 5.1 hkpRigidBody.inl.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getMassInv() const { return getRigidMotion()->getMassInv(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A9900 XB1.2.1 ? PC1.2 0x00701D40 PC1.1 0x007511E0 PC1.0 0x007511C0 XB1.0 ?.
    void setMass(float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void getInertiaLocal(hkMatrix3& inertia) const { getRigidMotion()->getInertiaLocal(inertia); }
    // Name src: TDU PDB; body from 5.1 hkpRigidBody.inl.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void getInertiaInvWorld(hkMatrix3& inertiaInv) const { getRigidMotion()->getInertiaInvWorld(inertiaInv); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A9C60 XB1.2.1 0x827B5F90 PC1.2 0x00702070 PC1.1 0x00751510 PC1.0 0x00751520 XB1.0 ?.
    void setCenterOfMassLocal(const hkVector4&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getCenterOfMassLocal() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getCenterOfMassInWorld() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkVector4& getPosition() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A9DE0 XB1.2.1 0x827B6718 PC1.2 0x007021F0 PC1.1 0x00751690 PC1.0 0x007516A0 XB1.0 ?.
    void setPosition(const hkVector4&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkQuaternion& getRotation() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A9E00 XB1.2.1 0x827B6760 PC1.2 0x00702210 PC1.1 0x007516B0 PC1.0 0x007516C0 XB1.0 ?.
    void setRotation(const hkQuaternion&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A9E20 XB1.2.1 0x827B67A8 PC1.2 0x00702230 PC1.1 0x007516D0 PC1.0 0x007516E0 XB1.0 ?.
    void setPositionAndRotation(const hkVector4&, const hkQuaternion&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkTransform& getTransform() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getLinearVelocity() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setLinearVelocity(const hkVector4& newVel);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getAngularVelocity() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82224D08 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    HK_FORCE_INLINE void setAngularVelocity(const hkVector4& newVel);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ABCE0 XB1.2.1 ? PC1.2 0x007040A0 PC1.1 0x00753740 PC1.0 0x00753700 XB1.0 ?.
    void getPointVelocity(const hkVector4&, hkVector4&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void applyLinearImpulse(const hkVector4&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void applyPointImpulse(const hkVector4& imp, const hkVector4& p);
    // Name src: TDU PDB; body: 5.1 hkpRigidBody.inl, no out-of-line exe copy.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void applyAngularImpulse(const hkVector4& imp) { activate(); getRigidMotion()->applyAngularImpulse(imp); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void applyForce(float deltaTime, const hkVector4& force, const hkVector4& p);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void applyForce(float deltaTime, const hkVector4& force);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void applyTorque(float deltaTime, const hkVector4& torque) { activate(); getRigidMotion()->applyTorque(deltaTime, torque); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float getMaxLinearVelocity() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void setMaxLinearVelocity(float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float getMaxAngularVelocity() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A9C90 XB1.2.1 0x827B64C8 PC1.2 0x007020A0 PC1.1 0x00751540 PC1.0 0x00751550 XB1.0 ?.
    void setDeactivator(hkRigidBodyDeactivator::DeactivatorType);
    void setDeactivator(hkRigidBodyDeactivator*);
    const hkRigidBodyDeactivator* getDeactivator() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkRigidBodyDeactivator* getDeactivator() { return static_cast<hkRigidBodyDeactivator*>(hkEntity::getDeactivator()); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A9AB0 XB1.2.1 0x827B6258 PC1.2 0x00701EC0 PC1.1 0x00751360 PC1.0 0x00751370 XB1.0 ?.
    void setMotionType(hkMotion::MotionType, hkEntityActivation, hkUpdateCollisionFilterOnEntityMode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkMotion::MotionType getMotionType() const;
    const hkRigidMotion* getStoredDynamicMotion() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A98D0 XB1.2.1 0x827B5FE0 PC1.2 0x00701D10 PC1.1 0x007511B0 PC1.0 0x00751190 XB1.0 ?.
    hkRigidMotion* getStoredDynamicMotion();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A9B20 XB1.2.1 0x827B62C8 PC1.2 0x00701F30 PC1.1 0x007513D0 PC1.0 0x007513E0 XB1.0 ?.
    virtual hkWorldOperation::Result setShape(hkShape* shape);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkRigidMotion* getRigidMotion() const { return reinterpret_cast<hkRigidMotion*>(m_motion); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A9630 XB1.2.1 0x827B5BE8 PC1.2 0x00701A70 PC1.1 0x00750F10 PC1.0 0x00750EF0 XB1.0 ?.
    static hkRigidMotion* HK_CALL createDynamicRigidMotion(hkMotion::MotionType, const hkVector4&, const hkQuaternion&, float, const hkMatrix3&, const hkVector4&, float, float);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A98C0 XB1.2.1 0x827B5F80 PC1.2 0x00701D00 PC1.1 0x007511A0 PC1.0 0x00751180 XB1.0 ?.
    virtual hkMotionState* getMotionState();
public:
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047DE00 XB1.2.1 ? PC1.2 0x0047DC30 PC1.1 0x004764C0 PC1.0 0x004765A0 XB1.0 ?.
inline hkRigidBody* HK_CALL hkGetRigidBody(const hkCollidable* collidable);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ABCE0 XB1.2.1 ? PC1.2 0x007040A0 PC1.1 0x00753740 PC1.0 0x00753700 XB1.0 ?.
inline void hkRigidBody::getPointVelocity(
    const hkVector4& p, hkVector4& vecOut) const
{
    const hkRigidMotion* motion = reinterpret_cast<const hkRigidMotion*>(m_motion);
    hkVector4 relativePosition;
    relativePosition.setSub4(
        p, motion->m_motionState.getSweptTransform().m_centerOfMass1);
    vecOut.setCross(motion->m_angularVelocity, relativePosition);
    vecOut.add4(motion->m_linearVelocity);
}

#include <hkdynamics/entity/hkRigidBody.inl>

#endif
