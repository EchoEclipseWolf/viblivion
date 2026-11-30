// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkSpringActionClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkutilities/actions/spring/hkSpringAction.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0090FA50 XB1.2.1 ? PC1.2 0x00767CD0 PC1.1 0x00801980 PC1.0 0x00801800 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkSpringAction, hkSpringAction, hkSpringAction)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkSpringAction, hkSpringAction, hkSpringAction)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13520 XB1.2.1 ? PC1.2 0x00A016A0 PC1.1 0x009EACB0 PC1.0 0x009D9660 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkSpringAction, finishLoadedObjecthkSpringAction, getVtablehkSpringAction());

extern const hkClass hkBinaryActionClass;
extern const hkClass hkSpringActionClass;

const hkInternalClassMember hkSpringAction::Members[] =
{
	{ "lastForce", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "positionAinA", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x30 },
	{ "positionBinB", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x40 },
	{ "restLength", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x50 },
	{ "strength", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x54 },
	{ "damping", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x58 },
	{ "onCompression", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x5C },
	{ "onExtension", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x5D },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A142E0 XB1.2.1 0x82A13068 PC1.2 0x00A02460 PC1.1 0x009EC200 PC1.0 0x009DABB0 XB1.0 ?.
const hkClass hkSpringActionClass("hkSpringAction", &hkBinaryActionClass, 0x60, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkSpringAction::Members), 8, HK_NULL);
