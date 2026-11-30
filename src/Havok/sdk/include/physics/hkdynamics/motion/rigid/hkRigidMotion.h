// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/motion/rigid/hkRigidMotion.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_MOTION_RIGID_HKRIGIDMOTION_H
#define HK_SDK_PHYSICS_HKDYNAMICS_MOTION_RIGID_HKRIGIDMOTION_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/motion/hkMotion.h>
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkStepInfo;

// Type location src: TDU PDB.
// CLASS hkRigidMotion. Name src: TDU PDB
class hkRigidMotion : public hkMotion
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    hkRigidMotion(const hkRigidMotion&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkRigidMotion(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089DC10 XB1.2.1 0x827A8DF8 PC1.2 0x006F6030 PC1.1 0x0072AFC0 PC1.0 0x0072B270 XB1.0 ?.
    hkRigidMotion(const hkVector4&, const hkQuaternion&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089DA90 XB1.2.1 0x82457068 PC1.2 0x006F5EB0 PC1.1 0x0072AE40 PC1.0 0x0072B0F0 XB1.0 ?.
    float getMass() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getMassInv() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089DA50 XB1.2.1 ? PC1.2 0x006F5E70 PC1.1 0x0072AE00 PC1.0 0x0072B0B0 XB1.0 ?.
    virtual void setMass(float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089DAC0 XB1.2.1 ? PC1.2 0x006F5EE0 PC1.1 0x0072AE70 PC1.0 0x0072B120 XB1.0 ?.
    virtual void setMassInv(float);
    virtual void getInertiaLocal(hkMatrix3&) const = 0;
    virtual void getInertiaWorld(hkMatrix3&) const = 0;
    virtual void setInertiaLocal(const hkMatrix3&) = 0;
    virtual void setInertiaInvLocal(const hkMatrix3&) = 0;
    virtual void getInertiaInvLocal(hkMatrix3&) const = 0;
    virtual void getInertiaInvWorld(hkMatrix3&) const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089DAD0 XB1.2.1 ? PC1.2 0x006F5EF0 PC1.1 0x0072AE80 PC1.0 0x0072B130 XB1.0 ?.
    virtual void setCenterOfMassInLocal(const hkVector4&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getCenterOfMassLocal() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getCenterOfMassInWorld() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkMotionState* getMotionState() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkMotionState* getMotionState();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getPosition() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089DAF0 XB1.2.1 ? PC1.2 0x006F5F10 PC1.1 0x0072AEA0 PC1.0 0x0072B150 XB1.0 ?.
    virtual void setPosition(const hkVector4&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkQuaternion& getRotation() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089DB10 XB1.2.1 ? PC1.2 0x006F5F30 PC1.1 0x0072AEC0 PC1.0 0x0072B170 XB1.0 ?.
    virtual void setRotation(const hkQuaternion&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089DB30 XB1.2.1 ? PC1.2 0x006F5F50 PC1.1 0x0072AEE0 PC1.0 0x0072B190 XB1.0 ?.
    virtual void setPositionAndRotation(const hkVector4&, const hkQuaternion&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkTransform& getTransform() const;
    void approxTransformAt(float, hkTransform&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089DB50 XB1.2.1 ? PC1.2 0x006F5F70 PC1.1 0x0072AF00 PC1.0 0x0072B1B0 XB1.0 ?.
    virtual void setTransform(const hkTransform&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getLinearVelocity() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089DB90 XB1.2.1 ? PC1.2 0x006F5FB0 PC1.1 0x0072AF40 PC1.0 0x0072B1F0 XB1.0 ?.
    virtual void setLinearVelocity(const hkVector4&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getAngularVelocity() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089DBB0 XB1.2.1 ? PC1.2 0x006F5FD0 PC1.1 0x0072AF60 PC1.0 0x0072B210 XB1.0 ?.
    virtual void setAngularVelocity(const hkVector4&);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void getPointVelocity(const hkVector4& p, hkVector4& vecOut) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089DBD0 XB1.2.1 ? PC1.2 0x006F5FF0 PC1.1 0x0072AF80 PC1.0 0x0072B230 XB1.0 ?.
    virtual void applyLinearImpulse(const hkVector4&);
    virtual void applyPointImpulse(const hkVector4&, const hkVector4&) = 0;
    virtual void applyAngularImpulse(const hkVector4&) = 0;
    virtual void applyForce(float, const hkVector4&) = 0;
    virtual void applyForce(float, const hkVector4&, const hkVector4&) = 0;
    virtual void applyTorque(float, const hkVector4&) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getLinearDamping();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setLinearDamping(float v);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getAngularDamping();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setAngularDamping(float v);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089DB80 XB1.2.1 0x827A8DA0 PC1.2 0x006F5FA0 PC1.1 0x0072AF30 PC1.0 0x0072B1E0 XB1.0 ?.
    void setDeactivationClass(int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089DFB0 XB1.2.1 0x827A9260 PC1.2 0x006F63D0 PC1.1 0x0072B360 PC1.0 0x0072B610 XB1.0 ?.
    virtual void getMotionStateAndVelocities(hkRigidMotion*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089DC70 XB1.2.1 ? PC1.2 0x006F6090 PC1.1 0x0072B020 PC1.0 0x0072B2D0 XB1.0 ?.
    virtual void step(const hkStepInfo&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkRigidMotion();
    hkMotionState m_motionState;  // +0x10. Name src: OR PDB
    float m_massInv;  // +0xC0. Name src: OR PDB
    float m_particleMinInertiaDiagInv;  // +0xC4. Name src: OR PDB
    float m_linearDamping;  // +0xC8. Name src: OR PDB
    float m_angularDamping;  // +0xCC. Name src: OR PDB
    hkVector4 m_linearVelocity;  // +0xD0. Name src: OR PDB
    hkVector4 m_angularVelocity;  // +0xE0. Name src: OR PDB
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkRigidMotion::hkRigidMotion(hkFinishLoadedObjectFlag flag) : hkMotion(flag)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkRigidMotion::~hkRigidMotion() {}

#include <hkdynamics/motion/rigid/hkRigidMotion.inl>

#endif
