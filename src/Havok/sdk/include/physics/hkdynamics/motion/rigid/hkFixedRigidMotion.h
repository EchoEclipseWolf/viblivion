// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkFixedRigidMotion.obj).
#ifndef HK_DYNAMICS_FIXED_RIGID_MOTION_H
#define HK_DYNAMICS_FIXED_RIGID_MOTION_H
#include <hkdynamics/motion/rigid/hkKeyframedRigidMotion.h>

// Type location src: TDU PDB.
class hkFixedRigidMotion : public hkKeyframedRigidMotion
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkFixedRigidMotion(hkFinishLoadedObjectFlag);  // Reflection finish ctor.
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_MOTION)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EA030 XB1.2.1 0x828044D0 PC1.2 0x00742280 PC1.1 0x007D0AD0 PC1.0 0x007D0A90 XB1.0 ?.
    hkFixedRigidMotion(const hkVector4& position, const hkQuaternion& rotation);
    // FUNCTION PC1.2.1 F0x008B3540 XB1.2.1 ? PC1.2 F0x007ACB00 PC1.1 F0x00758160 PC1.0 F0x007A4020 XB1.0 ?.
    virtual ~hkFixedRigidMotion();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EA070 XB1.2.1 ? PC1.2 0x007422B0 PC1.1 0x007D0B00 PC1.0 0x007D0AF0 XB1.0 ?.
    virtual hkVelocityAccumulator* applyForcesAndBuildAccumulator(const hkStepInfo& stepInfo, hkVelocityAccumulator* accumulator);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EA060 XB1.2.1 ? PC1.2 0x00742390 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void applyForcesAndStep(const hkStepInfo& stepInfo, const hkVector4& gravity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EA050 XB1.2.1 ? PC1.2 0x007422A0 PC1.1 0x007D0AF0 PC1.0 0x007D0AB0 XB1.0 ?.
    virtual const hkVelocityAccumulator* applyAccumulator(const hkStepInfo& stepInfo, float deltaTime, const hkVelocityAccumulator* accumulators);
    // Slot 31.
    virtual void getPositionAndVelocities(hkRigidMotion* motionOut);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x008CDF00 XB1.2.1 ? PC1.2 F0x007261D0 PC1.1 F0x00412350 PC1.0 F0x0079F2E0 XB1.0 ?.
    virtual hkMotion::MotionType getType();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void step(const hkStepInfo&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008EAAB0 XB1.2.1 ? PC1.2 F0x00742D30 PC1.1 F0x007CFD50 PC1.0 F0x007D14F0 XB1.0 ?.
    virtual int getAccumulatorSize();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008EA060 XB1.2.1 ? PC1.2 F0x00742390 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void setStepPosition(float position, float timestep);
};

#endif
