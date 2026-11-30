// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkClassMemberClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>

extern const hkClass hkClassClass;
extern const hkClass hkClassEnumClass;
extern const hkClass hkClassMemberClass;
extern const hkInternalClassEnum hkClassMemberEnums[];

static const hkInternalClassEnumItem hkClassMemberTypeEnumItems[] =
{
	{ 0, "TYPE_VOID" },
	{ 1, "TYPE_BOOL" },
	{ 2, "TYPE_CHAR" },
	{ 3, "TYPE_INT8" },
	{ 4, "TYPE_UINT8" },
	{ 5, "TYPE_INT16" },
	{ 6, "TYPE_UINT16" },
	{ 7, "TYPE_INT32" },
	{ 8, "TYPE_UINT32" },
	{ 9, "TYPE_INT64" },
	{ 10, "TYPE_UINT64" },
	{ 11, "TYPE_REAL" },
	{ 12, "TYPE_VECTOR4" },
	{ 13, "TYPE_QUATERNION" },
	{ 14, "TYPE_MATRIX3" },
	{ 15, "TYPE_ROTATION" },
	{ 16, "TYPE_QSTRANSFORM" },
	{ 17, "TYPE_MATRIX4" },
	{ 18, "TYPE_TRANSFORM" },
	{ 19, "TYPE_ZERO" },
	{ 20, "TYPE_POINTER" },
	{ 21, "TYPE_FUNCTIONPOINTER" },
	{ 22, "TYPE_ARRAY" },
	{ 23, "TYPE_INPLACEARRAY" },
	{ 24, "TYPE_ENUM" },
	{ 25, "TYPE_STRUCT" },
	{ 26, "TYPE_SIMPLEARRAY" },
	{ 27, "TYPE_HOMOGENEOUSARRAY" },
	{ 28, "TYPE_VARIANT" },
	{ 29, "TYPE_MAX" },
};
static const hkInternalClassEnumItem hkClassMemberFlagsEnumItems[] =
{
	{ 1, "POINTER_OPTIONAL" },
	{ 2, "POINTER_VOIDSTAR" },
	{ 8, "ENUM_8" },
	{ 16, "ENUM_16" },
	{ 32, "ENUM_32" },
	{ 64, "ARRAY_RAWDATA" },
};
static const hkInternalClassEnumItem hkClassMemberRangeEnumItems[] =
{
	{ 0, "INVALID" },
	{ 1, "DEFAULT" },
	{ 2, "ABS_MIN" },
	{ 4, "ABS_MAX" },
	{ 8, "SOFT_MIN" },
	{ 16, "SOFT_MAX" },
	{ 32, "RANGE_MAX" },
};
extern const hkInternalClassEnum hkClassMemberEnums[];
const hkInternalClassEnum hkClassMemberEnums[] =
{
	{ "Type", hkClassMemberTypeEnumItems, 30 },
	{ "Flags", hkClassMemberFlagsEnumItems, 6 },
	{ "Range", hkClassMemberRangeEnumItems, 7 },
};
// GLOBAL PC1.2.1 0x00B30190 XB1.2.1 ? PC1.2 0x00B25FA0 PC1.1 0x00AE7060 PC1.0 0x00AD1A50 XB1.0 ?. Name src: OR PDB
extern const hkClassEnum* hkClassMemberTypeEnum = reinterpret_cast<const hkClassEnum*>(&hkClassMemberEnums[0]);
// GLOBAL PC1.2.1 0x00B30194 XB1.2.1 ? PC1.2 0x00B25FA4 PC1.1 0x00AE7064 PC1.0 0x00AD1A54 XB1.0 ?. Name src: OR PDB
extern const hkClassEnum* hkClassMemberFlagsEnum = reinterpret_cast<const hkClassEnum*>(&hkClassMemberEnums[1]);
// GLOBAL PC1.2.1 0x00B30198 XB1.2.1 ? PC1.2 0x00B25FA8 PC1.1 0x00AE7068 PC1.0 0x00AD1A58 XB1.0 ?. Name src: OR PDB
extern const hkClassEnum* hkClassMemberRangeEnum = reinterpret_cast<const hkClassEnum*>(&hkClassMemberEnums[2]);
const hkInternalClassMember hkClassMember::Members[] =
{
	{ "name", HK_NULL, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_CHAR, 0, 0, 0x0 },
	{ "class", &hkClassClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x4 },
	{ "enum", &hkClassEnumClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x8 },
	{ "type", HK_NULL, hkClassMemberTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_VOID, 0, 8, 0xC },
	{ "subtype", HK_NULL, hkClassMemberTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_VOID, 0, 8, 0xD },
	{ "cArraySize", HK_NULL, HK_NULL, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, 0xE },
	{ "flags", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "offset", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, 0x12 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14100 XB1.2.1 0x82A12C88 PC1.2 0x00A02280 PC1.1 0x009EC020 PC1.0 0x009DA9D0 XB1.0 ?.
const hkClass hkClassMemberClass("hkClassMember", HK_NULL, 0x14, HK_NULL, 0, reinterpret_cast<const hkClassEnum*>(hkClassMemberEnums), 3, reinterpret_cast<const hkClassMember*>(hkClassMember::Members), 8, HK_NULL);
