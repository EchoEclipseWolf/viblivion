// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkConvexShapeClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>

extern const hkClass hkSphereRepShapeClass;
extern const hkClass hkConvexShapeClass;

const hkInternalClassMember hkConvexShape::Members[] =
{
	{ "radius", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0xC },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15D20 XB1.2.1 0x82A16040 PC1.2 0x00A03EA0 PC1.1 0x009EDC60 PC1.0 0x009DC610 XB1.0 ?.
const hkClass hkConvexShapeClass("hkConvexShape", &hkSphereRepShapeClass, 0x10, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkConvexShape::Members), 1, HK_NULL);
