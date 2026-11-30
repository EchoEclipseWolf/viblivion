// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkMotionClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkdynamics/motion/hkMotion.h>

extern const hkClass hkReferencedObjectClass;
extern const hkClass hkMotionClass;
extern const hkInternalClassEnum hkMotionEnums[];

static const hkInternalClassEnumItem hkMotionMotionTypeEnumItems[] =
{
	{ 0, "MOTION_INVALID" },
	{ 1, "MOTION_DYNAMIC" },
	{ 2, "MOTION_SPHERE_INERTIA" },
	{ 3, "MOTION_STABILIZED_SPHERE_INERTIA" },
	{ 4, "MOTION_BOX_INERTIA" },
	{ 5, "MOTION_STABILIZED_BOX_INERTIA" },
	{ 6, "MOTION_KEYFRAMED" },
	{ 7, "MOTION_FIXED" },
	{ 8, "MOTION_MAX_ID" },
};
extern const hkInternalClassEnum hkMotionEnums[];
const hkInternalClassEnum hkMotionEnums[] =
{
	{ "MotionType", hkMotionMotionTypeEnumItems, 9 },
};
// GLOBAL PC1.2.1 0x00B30600 XB1.2.1 ? PC1.2 0x00B26410 PC1.1 0x00AE74F0 PC1.0 0x00AD1EE0 XB1.0 ?. Name src: OR PDB
extern const hkClassEnum* hkMotionMotionTypeEnum = reinterpret_cast<const hkClassEnum*>(&hkMotionEnums[0]);
const hkInternalClassMember hkMotion::Members[] =
{
	{ "solverData", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x8 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15A80 XB1.2.1 0x82A15AC8 PC1.2 0x00A03C00 PC1.1 0x009ED9C0 PC1.0 0x009DC370 XB1.0 ?.
const hkClass hkMotionClass("hkMotion", &hkReferencedObjectClass, 0xC, HK_NULL, 0, reinterpret_cast<const hkClassEnum*>(hkMotionEnums), 1, reinterpret_cast<const hkClassMember*>(hkMotion::Members), 1, HK_NULL);
