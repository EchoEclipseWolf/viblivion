// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkStabilizedSphereMotion.obj).
// Same layout as hkSphereMotion (size 0xF0); the stabilized variant only changes the motion type and the accumulator
// application.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_MOTION_RIGID_HKSTABILIZEDSPHEREMOTION_H
#define HK_SDK_PHYSICS_HKDYNAMICS_MOTION_RIGID_HKSTABILIZEDSPHEREMOTION_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/motion/rigid/hkSphereMotion.h>

// Type location src: TDU PDB.
class hkStabilizedSphereMotion : public hkSphereMotion
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092B530 XB1.2.1 ? PC1.2 F0x00780880 PC1.1 F0x0081E460 PC1.0 F0x00632E30 XB1.0 ?.
    virtual hkMotion::MotionType getType();
    // FUNCTION PC1.2.1 0x008A9610 XB1.2.1 ? PC1.2 0x00701A50 PC1.1 0x00750EF0 PC1.0 0x00750ED0 XB1.0 ?.
    hkStabilizedSphereMotion(const hkVector4& position, const hkQuaternion& rotation);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkStabilizedSphereMotion(hkFinishLoadedObjectFlag f) : hkSphereMotion(f) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E9D00 XB1.2.1 ? PC1.2 0x00741F80 PC1.1 0x007D07A0 PC1.0 0x007D0760 XB1.0 ?.
    virtual const hkVelocityAccumulator* applyAccumulator(const hkStepInfo& stepInfo, float factor, const hkVelocityAccumulator* accumulator);
};


#endif
