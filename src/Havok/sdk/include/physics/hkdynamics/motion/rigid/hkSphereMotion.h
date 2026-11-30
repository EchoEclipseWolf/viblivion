// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkSphereMotion.obj).
// Derived from hkRigidMotion with no extra data members (size 0xF0); the inertia is the single scalar
// m_particleMinInertiaDiagInv.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_MOTION_RIGID_HKSPHEREMOTION_H
#define HK_SDK_PHYSICS_HKDYNAMICS_MOTION_RIGID_HKSPHEREMOTION_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>

// Type location src: TDU PDB.
class hkSphereMotion : public hkRigidMotion
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x008E92E0 XB1.2.1 ? PC1.2 F0x00741500 PC1.1 F0x007CFD60 PC1.0 F0x007CFD40 XB1.0 ?.
    virtual void getInertiaWorld(hkMatrix3& inertiaOut) const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x0092AA60 XB1.2.1 ? PC1.2 F0x007414F0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
    virtual hkMotion::MotionType getType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008EAC80 XB1.2.1 ? PC1.2 F0x00741720 PC1.1 0x007CFF80 PC1.0 F0x007D16B0 XB1.0 ?.
    virtual void applyForce(float deltaTime, const hkVector4& force);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008EACE0 XB1.2.1 ? PC1.2 F0x00741780 PC1.1 F0x007D1710 PC1.0 0x007CFF60 XB1.0 ?.
    virtual void applyForce(float deltaTime, const hkVector4& force, const hkVector4& point);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E9500 XB1.2.1 ? PC1.2 0x00742EF0 PC1.1 0x007D1750 PC1.0 0x007D1710 XB1.0 ?.
    virtual void applyTorque(float deltaTime, const hkVector4& torque);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSphereMotion(const hkVector4& position, const hkQuaternion& rotation);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkSphereMotion(hkFinishLoadedObjectFlag f) : hkRigidMotion(f) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E92E0 XB1.2.1 ? PC1.2 0x00741500 PC1.1 0x007CFD60 PC1.0 0x007CFD40 XB1.0 ?.
    virtual void getInertiaLocal(hkMatrix3& inertia) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E9320 XB1.2.1 ? PC1.2 0x00741540 PC1.1 0x007CFDA0 PC1.0 0x007CFD80 XB1.0 ?.
    virtual void setInertiaLocal(const hkMatrix3& inertia);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E9390 XB1.2.1 ? PC1.2 0x007415B0 PC1.1 0x007CFE10 PC1.0 0x007CFDF0 XB1.0 ?.
    virtual void setInertiaInvLocal(const hkMatrix3& inertiaInv);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x008E93E0 XB1.2.1 ? PC1.2 F0x00741600 PC1.1 F0x007CFE60 PC1.0 F0x007CFE40 XB1.0 ?.
    virtual void getInertiaInvLocal(hkMatrix3& inertiaInv) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E93E0 XB1.2.1 ? PC1.2 0x00741600 PC1.1 0x007CFE60 PC1.0 0x007CFE40 XB1.0 ?.
    virtual void getInertiaInvWorld(hkMatrix3& inertiaInv) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E9420 XB1.2.1 ? PC1.2 0x00741640 PC1.1 0x007CFEA0 PC1.0 0x007CFE80 XB1.0 ?.
    virtual void applyPointImpulse(const hkVector4& imp, const hkVector4& p);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E94C0 XB1.2.1 ? PC1.2 0x007416E0 PC1.1 0x007CFF40 PC1.0 0x007CFF20 XB1.0 ?.
    virtual void applyAngularImpulse(const hkVector4& imp);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E9540 XB1.2.1 ? PC1.2 0x007417C0 PC1.1 0x007CFFE0 PC1.0 0x007CFFA0 XB1.0 ?.
    virtual hkVelocityAccumulator* applyForcesAndBuildAccumulator(const hkStepInfo& stepInfo, hkVelocityAccumulator* accumulator);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E96C0 XB1.2.1 ? PC1.2 0x00741940 PC1.1 0x007D0160 PC1.0 0x007D0120 XB1.0 ?.
    virtual void applyForcesAndStep(const hkStepInfo& stepInfo, const hkVector4& deltaVelocity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E99F0 XB1.2.1 ? PC1.2 0x00741C70 PC1.1 0x007D0490 PC1.0 0x007D0450 XB1.0 ?.
    virtual const hkVelocityAccumulator* applyAccumulator(const hkStepInfo& stepInfo, float factor, const hkVelocityAccumulator* accumulator);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EAAB0 XB1.2.1 ? PC1.2 F0x00742D30 PC1.1 0x007CFD50 PC1.0 F0x007D14F0 XB1.0 ?.
    virtual int getAccumulatorSize();
private:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void _applyForces(const hkReal deltaTime)
    {
        const hkReal linearDamping = hkMath::max2(0.0f, 1.0f - deltaTime * m_linearDamping);
        m_linearVelocity.mul4(linearDamping);
        const hkReal angularDamping = hkMath::max2(0.0f, 1.0f - deltaTime * m_angularDamping);
        m_angularVelocity.mul4(angularDamping);
    }
};


#endif
