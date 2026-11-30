// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkMotorActionClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkutilities/actions/motor/hkMotorAction.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00910310 XB1.2.1 ? PC1.2 0x00768590 PC1.1 0x00802240 PC1.0 0x008020C0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkMotorAction, hkMotorAction, hkMotorAction)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkMotorAction, hkMotorAction, hkMotorAction)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13610 XB1.2.1 ? PC1.2 0x00A01790 PC1.1 0x009EADA0 PC1.0 0x009D9750 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkMotorAction, finishLoadedObjecthkMotorAction, getVtablehkMotorAction());

extern const hkClass hkUnaryActionClass;
extern const hkClass hkMotorActionClass;

const hkInternalClassMember hkMotorAction::Members[] =
{
	{ "axis", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "spinRate", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x30 },
	{ "gain", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x34 },
	{ "active", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x38 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14490 XB1.2.1 0x82A133F8 PC1.2 0x00A02610 PC1.1 0x009EC3B0 PC1.0 0x009DAD60 XB1.0 ?.
const hkClass hkMotorActionClass("hkMotorAction", &hkUnaryActionClass, 0x40, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkMotorAction::Members), 4, HK_NULL);
