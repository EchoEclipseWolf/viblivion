// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkFixedRigidMotion.obj).

#include <hkconstraintsolver/accumulator/hkRigidAccumulator.h>
#include <hkdynamics/motion/rigid/hkFixedRigidMotion.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EA060 XB1.2.1 ? PC1.2 0x00742390 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void hkFixedRigidMotion::applyForcesAndStep(const hkStepInfo&, const hkVector4&)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EA070 XB1.2.1 ? PC1.2 0x007422B0 PC1.1 0x007D0B00 PC1.0 0x007D0AF0 XB1.0 ?.
hkVelocityAccumulator* hkFixedRigidMotion::applyForcesAndBuildAccumulator(const hkStepInfo&, hkVelocityAccumulator* accumulator)
{
	hkRigidAccumulator* acc = static_cast<hkRigidAccumulator*>(accumulator);
	acc->setFixed();
	return acc + 1;
}

// Godfather strict match ?applyAccumulator@hkFixedRigidMotion; returns the next accumulator slot
// (sizeof(hkRigidAccumulator) == 0x80).
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EA050 XB1.2.1 ? PC1.2 0x007422A0 PC1.1 0x007D0AF0 PC1.0 0x007D0AB0 XB1.0 ?.
const hkVelocityAccumulator* hkFixedRigidMotion::applyAccumulator(const hkStepInfo&, float, const hkVelocityAccumulator* accumulators)
{
    return static_cast<const hkRigidAccumulator*>(accumulators) + 1;
}

// Name src: TDU PDB. Fixed bodies report zero velocities.
// FUNCTION PC1.2.1 0x008EA100 XB1.2.1 ? PC1.2 0x00742340 PC1.1 0x007D0B90 PC1.0 0x007D0B50 XB1.0 ?.
// Fixed bodies report zero velocities.
void hkFixedRigidMotion::getPositionAndVelocities(hkRigidMotion* motionOut)
{
	motionOut->m_motionState = m_motionState;
	motionOut->m_linearVelocity.setZero4();
	motionOut->m_angularVelocity.setZero4();
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x008CDF00 XB1.2.1 ? PC1.2 F0x007261D0 PC1.1 F0x00412350 PC1.0 F0x0079F2E0 XB1.0 ?.
hkMotion::MotionType hkFixedRigidMotion::getType()
{
	return MOTION_FIXED;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkFixedRigidMotion::step(const hkStepInfo&)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008EAAB0 XB1.2.1 ? PC1.2 F0x00742D30 PC1.1 F0x007CFD50 PC1.0 F0x007D14F0 XB1.0 ?.
int hkFixedRigidMotion::getAccumulatorSize()
{
	return 0x80;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008EA060 XB1.2.1 ? PC1.2 F0x00742390 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void hkFixedRigidMotion::setStepPosition(float, float)
{
}

// FUNCTION PC1.2.1 F0x008B3540 XB1.2.1 ? PC1.2 F0x007ACB00 PC1.1 F0x00758160 PC1.0 F0x007A4020 XB1.0 ?.
hkFixedRigidMotion::~hkFixedRigidMotion()
{
}
