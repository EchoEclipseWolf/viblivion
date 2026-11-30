// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkWorldObjectClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkdynamics/world/hkWorldObject.h>

extern const hkClass hkLinkedCollidableClass;
extern const hkClass hkPropertyClass;
extern const hkClass hkReferencedObjectClass;
extern const hkClass hkWorldObjectClass;
extern const hkInternalClassEnum hkWorldObjectEnums[];

static const hkInternalClassEnumItem hkWorldObjectBroadPhaseTypeEnumItems[] =
{
	{ 0, "BROAD_PHASE_INVALID" },
	{ 1, "BROAD_PHASE_ENTITY" },
	{ 2, "BROAD_PHASE_PHANTOM" },
	{ 3, "BROAD_PHASE_MAX_ID" },
};
extern const hkInternalClassEnum hkWorldObjectEnums[];
const hkInternalClassEnum hkWorldObjectEnums[] =
{
	{ "BroadPhaseType", hkWorldObjectBroadPhaseTypeEnumItems, 4 },
};
// GLOBAL PC1.2.1 0x00B30604 XB1.2.1 ? PC1.2 0x00B26414 PC1.1 0x00AE74F4 PC1.0 0x00AD1EE4 XB1.0 ?. Name src: OR PDB
extern const hkClassEnum* hkWorldObjectBroadPhaseTypeEnum = reinterpret_cast<const hkClassEnum*>(&hkWorldObjectEnums[0]);
const hkInternalClassMember hkWorldObject::Members[] =
{
	{ "world", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_POINTER, 0, 0, 0x8 },
	{ "userData", HK_NULL, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, 0, 0xC },
	{ "name", HK_NULL, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_CHAR, 0, 0, 0x10 },
	{ "collidable", &hkLinkedCollidableClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x14 },
	{ "properties", &hkPropertyClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, 0x44 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15AB0 XB1.2.1 0x82A15B30 PC1.2 0x00A03C30 PC1.1 0x009ED9F0 PC1.0 0x009DC3A0 XB1.0 ?.
const hkClass hkWorldObjectClass("hkWorldObject", &hkReferencedObjectClass, 0x50, HK_NULL, 0, reinterpret_cast<const hkClassEnum*>(hkWorldObjectEnums), 1, reinterpret_cast<const hkClassMember*>(hkWorldObject::Members), 5, HK_NULL);
