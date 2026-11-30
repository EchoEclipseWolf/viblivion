// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkBoxMotionClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/motion/rigid/hkBoxMotion.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008EAD20 XB1.2.1 ? PC1.2 0x00742F30 PC1.1 0x007D1790 PC1.0 0x007D1750 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkBoxMotion, hkBoxMotion, hkBoxMotion)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkBoxMotion, hkBoxMotion, hkBoxMotion)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12FB0 XB1.2.1 ? PC1.2 0x00A01130 PC1.1 0x009E9640 PC1.0 0x009D7FF0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkBoxMotion, finishLoadedObjecthkBoxMotion, getVtablehkBoxMotion());

extern const hkClass hkRigidMotionClass;
extern const hkClass hkBoxMotionClass;

static const hkInternalClassMember hkBoxMotionClass_Members[] =
{
	{ "inertiaAndMassInv", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0xF0 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14C40 XB1.2.1 0x82A14470 PC1.2 0x00A02DC0 PC1.1 0x009ECB60 PC1.0 0x009DB510 XB1.0 ?.
const hkClass hkBoxMotionClass("hkBoxMotion", &hkRigidMotionClass, 0x100, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkBoxMotionClass_Members), 1, HK_NULL);
