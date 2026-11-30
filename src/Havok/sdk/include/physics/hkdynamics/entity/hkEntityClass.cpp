// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkEntityClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/entity/hkEntity.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008A67D0 XB1.2.1 ? PC1.2 0x006FEB60 PC1.1 0x0073FF20 PC1.0 0x007400B0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkEntity, hkEntity, hkEntity)

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008A67F0 XB1.2.1 ? PC1.2 0x006FEB80 PC1.1 0x0073FF40 PC1.0 0x007400D0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkEntity, hkEntity, hkEntity)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12320 XB1.2.1 ? PC1.2 0x00A004A0 PC1.1 0x009DD6A0 PC1.0 0x009CC050 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkEntity, finishLoadedObjecthkEntity, getVtablehkEntity());

extern const hkClass hkEntityDeactivatorClass;
extern const hkClass hkMaterialClass;
extern const hkClass hkMotionClass;
extern const hkClass hkWorldObjectClass;
extern const hkClass hkEntityClass;

const hkInternalClassMember hkEntity::Members[] =
{
	{ "motion", &hkMotionClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x50 },
	{ "simulationIsland", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_POINTER, 0, 0, 0x54 },
	{ "material", &hkMaterialClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x58 },
	{ "deactivator", &hkEntityDeactivatorClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x64 },
	{ "constraintsMaster", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_ARRAY, 0, 0, 0x68 },
	{ "constraintsSlave", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_ARRAY, 0, 0, 0x74 },
	{ "constraintRuntime", HK_NULL, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, 0x80 },
	{ "storageIndex", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, 0x8C },
	{ "processContactCallbackDelay", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, 0x8E },
	{ "autoRemoveLevel", HK_NULL, HK_NULL, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, 0x90 },
	{ "fixed", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x91 },
	{ "isFixedOrKeyframed", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x92 },
	{ "internalCollideFlag", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x93 },
	{ "collisionListeners", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_ARRAY, 0, 0, 0x94 },
	{ "activationListeners", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_ARRAY, 0, 0, 0xA0 },
	{ "entityListeners", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_ARRAY, 0, 0, 0xAC },
	{ "actions", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_ARRAY, 0, 0, 0xB8 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13C80 XB1.2.1 0x82A12410 PC1.2 0x00A01E00 PC1.1 0x009EB410 PC1.0 0x009D9DC0 XB1.0 ?.
const hkClass hkEntityClass("hkEntity", &hkWorldObjectClass, 0xC4, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkEntity::Members), 17, HK_NULL);
