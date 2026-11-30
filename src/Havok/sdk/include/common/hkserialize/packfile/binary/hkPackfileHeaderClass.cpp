// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkserialize/hkPackfileHeaderClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>

extern const hkClass hkPackfileHeaderClass;
static const hkInternalClassMember hkPackfileHeaderClass_Members[] =
{
	{ "magic", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 2, 0, 0x0 },
	{ "userTag", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x8 },
	{ "fileVersion", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0xC },
	{ "layoutRules", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 4, 0, 0x10 },
	{ "numSections", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x14 },
	{ "contentsSectionIndex", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x18 },
	{ "contentsSectionOffest", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x1C },
	{ "contentsClassSectionIndex", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "contentsClassSectionOffest", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x24 },
	{ "pad", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 6, 0, 0x28 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15920 XB1.2.1 0x82A158A0 PC1.2 0x00A03AA0 PC1.1 0x009ED860 PC1.0 0x009DC210 XB1.0 ?.
const hkClass hkPackfileHeaderClass("hkPackfileHeader", HK_NULL, 0x40, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkPackfileHeaderClass_Members), 10, HK_NULL);
