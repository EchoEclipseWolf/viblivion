// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkClassEnumClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkClassEnum.h>

extern const hkClass hkClassEnumItemClass;
extern const hkClass hkClassEnumClass;
const hkInternalClassMember hkClassEnum::Item::Members[] =
{
	{ "value", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "name", HK_NULL, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_CHAR, 0, 0, 0x4 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14130 XB1.2.1 0x82A12CF0 PC1.2 0x00A022B0 PC1.1 0x009EC050 PC1.0 0x009DAA00 XB1.0 ?.
const hkClass hkClassEnumItemClass("Item", HK_NULL, 0x8, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkClassEnum::Item::Members), 2, HK_NULL);

const hkInternalClassMember hkClassEnum::Members[] =
{
	{ "name", HK_NULL, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_CHAR, 0, 0, 0x0 },
	{ "items", &hkClassEnumItemClass, HK_NULL, hkClassMember::TYPE_SIMPLEARRAY, hkClassMember::TYPE_STRUCT, 0, 0, 0x4 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14160 XB1.2.1 0x82A12D50 PC1.2 0x00A022E0 PC1.1 0x009EC080 PC1.0 0x009DAA30 XB1.0 ?.
const hkClass hkClassEnumClass("hkClassEnum", HK_NULL, 0xC, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkClassEnum::Members), 2, HK_NULL);
