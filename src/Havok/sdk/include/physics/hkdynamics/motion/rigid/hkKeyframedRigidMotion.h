// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkKeyframedRigidMotion.obj).
#ifndef HK_DYNAMICS_KEYFRAMED_RIGID_MOTION_H
#define HK_DYNAMICS_KEYFRAMED_RIGID_MOTION_H
#include <hkdynamics/motion/rigid/hkRigidMotion.h>

// Type location src: TDU PDB.
class hkKeyframedRigidMotion : public hkRigidMotion
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkKeyframedRigidMotion(hkFinishLoadedObjectFlag);  // Reflection finish ctor.
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008EA140 XB1.2.1 0x82803D10 PC1.2 0x007423A0 PC1.1 0x007D0BD0 PC1.0 0x007D0B90 XB1.0 ?.
	hkKeyframedRigidMotion(const hkVector4& position, const hkQuaternion& rotation);
	virtual void applyForcesAndStep(const hkStepInfo& stepInfo, const hkVector4& deltaVelocity);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008EA1A0 XB1.2.1 ? PC1.2 0x00742400 PC1.1 0x007D0C30 PC1.0 0x007D0BF0 XB1.0 ?.
	virtual hkVelocityAccumulator* applyForcesAndBuildAccumulator(const hkStepInfo& stepInfo, hkVelocityAccumulator* accumulator);
	virtual const hkVelocityAccumulator* applyAccumulator(const hkStepInfo& stepInfo, float, const hkVelocityAccumulator* accumulator);
	virtual void getInertiaLocal(hkMatrix3& inertiaOut) const;
	// Name src: EXE.
	// FUNCTION PC1.2.1 F0x008EA180 XB1.2.1 ? PC1.2 F0x007423E0 PC1.1 F0x007D0C10 PC1.0 F0x007D0BD0 XB1.0 ?.
	virtual void getInertiaWorld(hkMatrix3& inertiaOut) const;
	// Name src: EXE.
	// FUNCTION PC1.2.1 F0x008EA180 XB1.2.1 ? PC1.2 F0x007423E0 PC1.1 F0x007D0C10 PC1.0 F0x007D0BD0 XB1.0 ?.
	virtual void getInertiaInvLocal(hkMatrix3& inertiaInvOut) const;
	// Name src: EXE.
	// FUNCTION PC1.2.1 F0x008EA180 XB1.2.1 ? PC1.2 F0x007423E0 PC1.1 F0x007D0C10 PC1.0 F0x007D0BD0 XB1.0 ?.
	virtual void getInertiaInvWorld(hkMatrix3& inertiaInvOut) const;
	// Slot 30.
	// Name src: EXE.
	// FUNCTION PC1.2.1 F0x008EA060 XB1.2.1 ? PC1.2 F0x00742390 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
	virtual void setStepPosition(float position, float timestep);
	/* keyframed bodies have infinite mass: the mass, inertia and impulse/force entry points are empty */
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x00911780 XB1.2.1 ? PC1.2 F0x0076CB90 PC1.1 F0x00417FB0 PC1.0 F0x00803500 XB1.0 ?.
	virtual hkMotion::MotionType getType();
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 F0x008EAAB0 XB1.2.1 ? PC1.2 F0x00742D30 PC1.1 F0x007CFD50 PC1.0 F0x007D14F0 XB1.0 ?.
	virtual int getAccumulatorSize();
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
	virtual void setMass(float);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
	virtual void setMassInv(float);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
	virtual void setInertiaLocal(const hkMatrix3&);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
	virtual void setInertiaInvLocal(const hkMatrix3&);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
	virtual void applyLinearImpulse(const hkVector4&);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 F0x008EA060 XB1.2.1 ? PC1.2 F0x00742390 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
	virtual void applyPointImpulse(const hkVector4&, const hkVector4&);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
	virtual void applyAngularImpulse(const hkVector4&);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 F0x008EA060 XB1.2.1 ? PC1.2 F0x00742390 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
	virtual void applyForce(float, const hkVector4&);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 F0x00948CA0 XB1.2.1 ? PC1.2 F0x00781C80 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
	virtual void applyForce(float, const hkVector4&, const hkVector4&);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 F0x008EA060 XB1.2.1 ? PC1.2 F0x00742390 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
	virtual void applyTorque(float, const hkVector4&);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual ~hkKeyframedRigidMotion();
	hkRigidMotion* m_savedMotion;  // +0xF0. Name src: inferred
	hkUint32 m_savedQualityTypeIndex;  // +0xF4. Name src: inferred
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkKeyframedRigidMotion::hkKeyframedRigidMotion(hkFinishLoadedObjectFlag flag) : hkRigidMotion(flag)
{
}

#endif
