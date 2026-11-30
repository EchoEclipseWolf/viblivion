// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkBoxMotion.obj).
// Derived from hkRigidMotion.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_MOTION_RIGID_HKBOXMOTION_H
#define HK_SDK_PHYSICS_HKDYNAMICS_MOTION_RIGID_HKBOXMOTION_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>

// Type location src: TDU PDB.
class hkBoxMotion : public hkRigidMotion
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x008EAAC0 XB1.2.1 ? PC1.2 F0x0077CCC0 PC1.1 F0x00418600 PC1.0 F0x008A6780 XB1.0 ?.
    virtual hkMotion::MotionType getType();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x008EAAB0 XB1.2.1 ? PC1.2 0x00742D30 PC1.1 F0x007CFD50 PC1.0 0x007D14F0 XB1.0 ?.
    virtual int getAccumulatorSize();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EAC80 XB1.2.1 ? PC1.2 0x00741720 PC1.1 F0x007CFF80 PC1.0 0x007D16B0 XB1.0 ?.
    virtual void applyForce(float deltaTime, const hkVector4& force);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EACE0 XB1.2.1 ? PC1.2 0x00741780 PC1.1 0x007D1710 PC1.0 F0x007CFF60 XB1.0 ?.
    virtual void applyForce(float deltaTime, const hkVector4& force, const hkVector4& point);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008E9500 XB1.2.1 ? PC1.2 F0x00742EF0 PC1.1 F0x007D1750 PC1.0 F0x007D1710 XB1.0 ?.
    virtual void applyTorque(float deltaTime, const hkVector4& torque);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008A9940 XB1.2.1 ? PC1.2 F0x007429C0 PC1.1 F0x007D11F0 PC1.0 F0x00751200 XB1.0 ?.
    hkBoxMotion(const hkVector4& position, const hkQuaternion& rotation);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBoxMotion(hkFinishLoadedObjectFlag f) : hkRigidMotion(f) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EAA90 XB1.2.1 ? PC1.2 0x00742D10 PC1.1 0x007D1540 PC1.0 0x007D14D0 XB1.0 ?.
    virtual void setMass(float m);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EAC60 XB1.2.1 ? PC1.2 0x00742ED0 PC1.1 0x007D16F0 PC1.0 0x007D1690 XB1.0 ?.
    virtual void setMassInv(float m);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EAAD0 XB1.2.1 ? PC1.2 0x00742D40 PC1.1 0x007D1560 PC1.0 0x007D1500 XB1.0 ?.
    virtual void getInertiaLocal(hkMatrix3& inertia) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EABF0 XB1.2.1 ? PC1.2 0x00742E60 PC1.1 0x007D1680 PC1.0 0x007D1620 XB1.0 ?.
    virtual void getInertiaWorld(hkMatrix3& inertia) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EAD90 XB1.2.1 ? PC1.2 0x00742FA0 PC1.1 0x007D1800 PC1.0 0x007D17C0 XB1.0 ?.
    virtual void setInertiaLocal(const hkMatrix3& inertia);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EADE0 XB1.2.1 ? PC1.2 0x00742FF0 PC1.1 0x007D1850 PC1.0 0x007D1810 XB1.0 ?.
    virtual void setInertiaInvLocal(const hkMatrix3& inertiaInv);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EAB30 XB1.2.1 ? PC1.2 0x00742DA0 PC1.1 0x007D15C0 PC1.0 0x007D1560 XB1.0 ?.
    virtual void getInertiaInvLocal(hkMatrix3& inertiaInv) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EAB80 XB1.2.1 ? PC1.2 0x00742DF0 PC1.1 0x007D1610 PC1.0 0x007D15B0 XB1.0 ?.
    virtual void getInertiaInvWorld(hkMatrix3& inertiaInv) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EAE10 XB1.2.1 ? PC1.2 0x00743020 PC1.1 0x007D1880 PC1.0 0x007D1840 XB1.0 ?.
    virtual void applyPointImpulse(const hkVector4& imp, const hkVector4& p);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EAF30 XB1.2.1 ? PC1.2 0x00743140 PC1.1 0x007D19A0 PC1.0 0x007D1960 XB1.0 ?.
    virtual void applyAngularImpulse(const hkVector4& imp);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EB320 XB1.2.1 ? PC1.2 0x00743530 PC1.1 0x007D1D90 PC1.0 0x007D1D50 XB1.0 ?.
    virtual hkVelocityAccumulator* applyForcesAndBuildAccumulator(const hkStepInfo& stepInfo, hkVelocityAccumulator* accumulator);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EAFF0 XB1.2.1 ? PC1.2 0x00743200 PC1.1 0x007D1A60 PC1.0 0x007D1A20 XB1.0 ?.
    virtual void applyForcesAndStep(const hkStepInfo& stepInfo, const hkVector4& deltaVelocity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EB490 XB1.2.1 ? PC1.2 F0x00742A10 PC1.1 0x007D1F00 PC1.0 0x007D1EC0 XB1.0 ?.
    virtual const hkVelocityAccumulator* applyAccumulator(const hkStepInfo& stepInfo, float factor, const hkVelocityAccumulator* accumulator);
    hkVector4 m_inertiaAndMassInv;  // +0xF0 (x, y, z = inverse box inertia diagonal; w = inverse mass). Name src: inferred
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
