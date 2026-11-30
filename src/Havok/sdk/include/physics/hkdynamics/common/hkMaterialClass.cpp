// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkMaterialClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkdynamics/common/hkMaterial.h>

extern const hkClass hkMaterialClass;
extern const hkInternalClassEnum hkMaterialEnums[];
static const hkInternalClassEnumItem hkMaterialResponseTypeEnumItems[] =
{
	{ 0, "RESPONSE_INVALID" },
	{ 1, "RESPONSE_SIMPLE_CONTACT" },
	{ 2, "RESPONSE_REPORTING" },
	{ 3, "RESPONSE_NONE" },
	{ 4, "RESPONSE_MAX_ID" },
};
extern const hkInternalClassEnum hkMaterialEnums[];
const hkInternalClassEnum hkMaterialEnums[] =
{
	{ "ResponseType", hkMaterialResponseTypeEnumItems, 5 },
};
// GLOBAL PC1.2.1 0x00B3014C XB1.2.1 ? PC1.2 0x00B25F5C PC1.1 0x00AE701C PC1.0 0x00AD1A0C XB1.0 ?. Name src: inferred (Havok class-file pattern)
extern const hkClassEnum* hkMaterialResponseTypeEnum = reinterpret_cast<const hkClassEnum*>(&hkMaterialEnums[0]);
const hkInternalClassMember hkMaterial::Members[] =
{
	{ "responseType", HK_NULL, hkMaterialResponseTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_VOID, 0, 8, 0x0 },
	{ "friction", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x4 },
	{ "restitution", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x8 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13F50 XB1.2.1 0x82A128E8 PC1.2 0x00A020D0 PC1.1 0x009EBE70 PC1.0 0x009DA820 XB1.0 ?.
const hkClass hkMaterialClass("hkMaterial", HK_NULL, 0xC, HK_NULL, 0, reinterpret_cast<const hkClassEnum*>(hkMaterialEnums), 1, reinterpret_cast<const hkClassMember*>(hkMaterial::Members), 3, HK_NULL);
