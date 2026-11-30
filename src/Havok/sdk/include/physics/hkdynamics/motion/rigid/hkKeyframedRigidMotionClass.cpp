// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkKeyframedRigidMotionClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/motion/rigid/hkKeyframedRigidMotion.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008EA200 XB1.2.1 ? PC1.2 0x00742460 PC1.1 0x007D0C90 PC1.0 0x007D0C50 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkKeyframedRigidMotion, hkKeyframedRigidMotion, hkKeyframedRigidMotion)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkKeyframedRigidMotion, hkKeyframedRigidMotion, hkKeyframedRigidMotion)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12EF0 XB1.2.1 ? PC1.2 0x00A01070 PC1.1 0x009E9580 PC1.0 0x009D7F30 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkKeyframedRigidMotion, finishLoadedObjecthkKeyframedRigidMotion, getVtablehkKeyframedRigidMotion());

extern const hkClass hkRigidMotionClass;
extern const hkClass hkKeyframedRigidMotionClass;

static const hkInternalClassMember hkKeyframedRigidMotionClass_Members[] =
{
	{ "savedMotion", &hkRigidMotionClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0xF0 },
	{ "savedQualityTypeIndex", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0xF4 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14A90 XB1.2.1 0x82A140E8 PC1.2 0x00A02C10 PC1.1 0x009EC9B0 PC1.0 0x009DB360 XB1.0 ?.
const hkClass hkKeyframedRigidMotionClass("hkKeyframedRigidMotion", &hkRigidMotionClass, 0x100, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkKeyframedRigidMotionClass_Members), 2, HK_NULL);
