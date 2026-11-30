// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkserialize/hkRootLevelContainerClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>

extern const hkClass hkRootLevelContainerNamedVariantClass;
extern const hkClass hkRootLevelContainerClass;
static const hkInternalClassMember hkRootLevelContainerNamedVariantClass_Members[] =
{
	{ "name", HK_NULL, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_CHAR, 0, 0, 0x0 },
	{ "variant", HK_NULL, HK_NULL, hkClassMember::TYPE_VARIANT, hkClassMember::TYPE_VOID, 0, 0, 0x4 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13410 XB1.2.1 0x82A11B60 PC1.2 0x00A01590 PC1.1 0x009EABA0 PC1.0 0x009D9550 XB1.0 ?.
const hkClass hkRootLevelContainerNamedVariantClass("NamedVariant", HK_NULL, 0xC, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkRootLevelContainerNamedVariantClass_Members), 2, HK_NULL);

static const hkInternalClassMember hkRootLevelContainerClass_Members[] =
{
	{ "namedVariants", &hkRootLevelContainerNamedVariantClass, HK_NULL, hkClassMember::TYPE_SIMPLEARRAY, hkClassMember::TYPE_STRUCT, 0, 0, 0x0 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13440 XB1.2.1 0x82A11BC0 PC1.2 0x00A015C0 PC1.1 0x009EABD0 PC1.0 0x009D9580 XB1.0 ?.
const hkClass hkRootLevelContainerClass("hkRootLevelContainer", HK_NULL, 0x8, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkRootLevelContainerClass_Members), 1, HK_NULL);
