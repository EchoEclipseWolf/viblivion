// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkRigidBodyDeactivatorClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>

extern const hkClass hkEntityDeactivatorClass;
extern const hkClass hkRigidBodyDeactivatorClass;
extern const hkInternalClassEnum hkRigidBodyDeactivatorEnums[];

static const hkInternalClassEnumItem hkRigidBodyDeactivatorDeactivatorTypeEnumItems[] =
{
	{ 0, "DEACTIVATOR_INVALID" },
	{ 1, "DEACTIVATOR_NEVER" },
	{ 2, "DEACTIVATOR_SPATIAL" },
	{ 3, "DEACTIVATOR_MAX_ID" },
};
extern const hkInternalClassEnum hkRigidBodyDeactivatorEnums[];
const hkInternalClassEnum hkRigidBodyDeactivatorEnums[] =
{
	{ "DeactivatorType", hkRigidBodyDeactivatorDeactivatorTypeEnumItems, 4 },
};
// GLOBAL PC1.2.1 0x00B30608 XB1.2.1 ? PC1.2 0x00B26418 PC1.1 0x00AE74F8 PC1.0 0x00AD1EE8 XB1.0 ?. Name src: OR PDB
extern const hkClassEnum* hkRigidBodyDeactivatorDeactivatorTypeEnum = reinterpret_cast<const hkClassEnum*>(&hkRigidBodyDeactivatorEnums[0]);

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15CC0 XB1.2.1 0x82A15F80 PC1.2 0x00A03E40 PC1.1 0x009EDC00 PC1.0 0x009DC5B0 XB1.0 ?.
const hkClass hkRigidBodyDeactivatorClass("hkRigidBodyDeactivator", &hkEntityDeactivatorClass, 0x8, HK_NULL, 0, reinterpret_cast<const hkClassEnum*>(hkRigidBodyDeactivatorEnums), 1, HK_NULL, 0, HK_NULL);
