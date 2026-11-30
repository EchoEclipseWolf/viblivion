// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkStabilizedBoxMotion.obj).
// Same layout as hkBoxMotion (size 0x100); only the motion type and the accumulator application differ.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_MOTION_RIGID_HKSTABILIZEDBOXMOTION_H
#define HK_SDK_PHYSICS_HKDYNAMICS_MOTION_RIGID_HKSTABILIZEDBOXMOTION_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/motion/rigid/hkBoxMotion.h>

// Type location src: TDU PDB.
class hkStabilizedBoxMotion : public hkBoxMotion
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x008EA740 XB1.2.1 ? PC1.2 F0x0074A4C0 PC1.1 F0x00686C40 PC1.0 F0x007A3C10 XB1.0 ?.
    virtual hkMotion::MotionType getType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008A9940 XB1.2.1 ? PC1.2 F0x007429C0 PC1.1 F0x007D11F0 PC1.0 F0x00751200 XB1.0 ?.
    hkStabilizedBoxMotion(const hkVector4& position, const hkQuaternion& rotation);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkStabilizedBoxMotion(hkFinishLoadedObjectFlag f) : hkBoxMotion(f) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008EA790 XB1.2.1 ? PC1.2 0x00742A10 PC1.1 0x007D1240 PC1.0 0x007D11D0 XB1.0 ?.
    virtual const hkVelocityAccumulator* applyAccumulator(const hkStepInfo& stepInfo, float factor, const hkVelocityAccumulator* accumulator);
};


#endif
