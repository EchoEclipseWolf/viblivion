// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkPropertyClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkdynamics/common/hkProperty.h>

extern const hkClass hkPropertyValueClass;
const hkInternalClassMember hkPropertyValue::Members[] =
{
	{ "data", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13EF0 XB1.2.1 0x82A12810 PC1.2 0x00A02070 PC1.1 0x009EBE10 PC1.0 0x009DA7C0 XB1.0 ?.
const hkClass hkPropertyValueClass("hkPropertyValue", HK_NULL, 0x8, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkPropertyValue::Members), 1, HK_NULL);


extern const hkClass hkPropertyClass;

const hkInternalClassMember hkProperty::Members[] =
{
	{ "key", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "alignmentPadding", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, 0x4 },
	{ "value", &hkPropertyValueClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x8 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13F20 XB1.2.1 0x82A12870 PC1.2 0x00A020A0 PC1.1 0x009EBE40 PC1.0 0x009DA7F0 XB1.0 ?.
const hkClass hkPropertyClass("hkProperty", HK_NULL, 0x10, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkProperty::Members), 3, HK_NULL);
