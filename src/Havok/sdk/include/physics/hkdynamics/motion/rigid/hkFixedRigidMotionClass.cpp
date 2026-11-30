// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkFixedRigidMotionClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/motion/rigid/hkFixedRigidMotion.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkFixedRigidMotion::hkFixedRigidMotion(hkFinishLoadedObjectFlag flag) : hkKeyframedRigidMotion(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008EA0E0 XB1.2.1 ? PC1.2 0x00742320 PC1.1 0x007D0B70 PC1.0 0x007D0B30 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkFixedRigidMotion, hkFixedRigidMotion, hkFixedRigidMotion)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkFixedRigidMotion, hkFixedRigidMotion, hkFixedRigidMotion)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12E90 XB1.2.1 ? PC1.2 0x00A01010 PC1.1 0x009E9520 PC1.0 0x009D7ED0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkFixedRigidMotion, finishLoadedObjecthkFixedRigidMotion, getVtablehkFixedRigidMotion());

extern const hkClass hkKeyframedRigidMotionClass;
extern const hkClass hkFixedRigidMotionClass;

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14B80 XB1.2.1 0x82A142E0 PC1.2 0x00A02D00 PC1.1 0x009ECAA0 PC1.0 0x009DB450 XB1.0 ?.
const hkClass hkFixedRigidMotionClass("hkFixedRigidMotion", &hkKeyframedRigidMotionClass, 0x100, HK_NULL, 0, HK_NULL, 0, HK_NULL, 0, HK_NULL);
