// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkCdBodyClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkcollide/agent/hkCdBody.h>

extern const hkClass hkShapeClass;
extern const hkClass hkCdBodyClass;

const hkInternalClassMember hkCdBody::Members[] =
{
	{ "shape", &hkShapeClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x0 },
	{ "shapeKey", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, 0x4 },
	{ "motion", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_POINTER, 0, 0, 0x8 },
	{ "parent", &hkCdBodyClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0xC },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A140D0 XB1.2.1 0x82A12C08 PC1.2 0x00A02250 PC1.1 0x009EBFF0 PC1.0 0x009DA9A0 XB1.0 ?.
const hkClass hkCdBodyClass("hkCdBody", HK_NULL, 0x10, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkCdBody::Members), 4, HK_NULL);
