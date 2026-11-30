// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkConstraintInstanceClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkConstraintInstance::hkConstraintInstance(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008D9A90 XB1.2.1 ? PC1.2 0x00731CD0 PC1.1 0x007B5520 PC1.0 0x007B5470 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkConstraintInstance, hkConstraintInstance, hkConstraintInstance)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkConstraintInstance, hkConstraintInstance, hkConstraintInstance)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12B20 XB1.2.1 ? PC1.2 0x00A00CA0 PC1.1 0x009E8FF0 PC1.0 0x009D79A0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkConstraintInstance, finishLoadedObjecthkConstraintInstance, getVtablehkConstraintInstance());

extern const hkClass hkConstraintDataClass;
extern const hkClass hkEntityClass;
extern const hkClass hkReferencedObjectClass;
extern const hkClass hkConstraintInstanceClass;
extern const hkInternalClassEnum hkConstraintInstanceEnums[];

static const hkInternalClassEnumItem hkConstraintInstanceConstraintPriorityEnumItems[] =
{
	{ 0, "PRIORITY_INVALID" },
	{ 1, "PRIORITY_PSI" },
	{ 2, "PRIORITY_TOI" },
	{ 3, "PRIORITY_TOI_HIGHER" },
	{ 4, "PRIORITY_TOI_FORCED" },
};
static const hkInternalClassEnumItem hkConstraintInstanceAddReferencesEnumItems[] =
{
	{ 0, "DO_NOT_ADD_REFERENCES" },
	{ 1, "DO_ADD_REFERENCES" },
};
extern const hkInternalClassEnum hkConstraintInstanceEnums[];
const hkInternalClassEnum hkConstraintInstanceEnums[] =
{
	{ "ConstraintPriority", hkConstraintInstanceConstraintPriorityEnumItems, 5 },
	{ "AddReferences", hkConstraintInstanceAddReferencesEnumItems, 2 },
};
// GLOBAL PC1.2.1 0x00B30070 XB1.2.1 ? PC1.2 0x00B25E80 PC1.1 0x00AE6F68 PC1.0 0x00AD1958 XB1.0 ?. Name src: OR PDB
extern const hkClassEnum* hkConstraintInstanceConstraintPriorityEnum = reinterpret_cast<const hkClassEnum*>(&hkConstraintInstanceEnums[0]);
// GLOBAL PC1.2.1 0x00B30074 XB1.2.1 ? PC1.2 0x00B25E84 PC1.1 0x00AE6F6C PC1.0 0x00AD195C XB1.0 ?. Name src: OR PDB
extern const hkClassEnum* hkConstraintInstanceAddReferencesEnum = reinterpret_cast<const hkClassEnum*>(&hkConstraintInstanceEnums[1]);
const hkInternalClassMember hkConstraintInstance::Members[] =
{
	{ "owner", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_POINTER, 0, 0, 0x8 },
	{ "data", &hkConstraintDataClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0xC },
	{ "entities", &hkEntityClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 2, 0, 0x10 },
	{ "priority", HK_NULL, hkConstraintInstanceConstraintPriorityEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_VOID, 0, 8, 0x18 },
	{ "wantRuntime", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x19 },
	{ "name", HK_NULL, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_CHAR, 0, 0, 0x1C },
	{ "userData", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "internal", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_POINTER, 0, 0, 0x24 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13CE0 XB1.2.1 0x82A124F8 PC1.2 0x00A01E60 PC1.1 0x009EB470 PC1.0 0x009D9E20 XB1.0 ?.
const hkClass hkConstraintInstanceClass("hkConstraintInstance", &hkReferencedObjectClass, 0x28, HK_NULL, 0, reinterpret_cast<const hkClassEnum*>(hkConstraintInstanceEnums), 2, reinterpret_cast<const hkClassMember*>(hkConstraintInstance::Members), 8, HK_NULL);
