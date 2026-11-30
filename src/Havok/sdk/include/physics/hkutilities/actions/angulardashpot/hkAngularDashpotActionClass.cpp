// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkAngularDashpotActionClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkutilities/actions/angulardashpot/hkAngularDashpotAction.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0090FDD0 XB1.2.1 ? PC1.2 0x00768050 PC1.1 0x00801D00 PC1.0 0x00801B80 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkAngularDashpotAction, hkAngularDashpotAction, hkAngularDashpotAction)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkAngularDashpotAction, hkAngularDashpotAction, hkAngularDashpotAction)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13570 XB1.2.1 ? PC1.2 0x00A016F0 PC1.1 0x009EAD00 PC1.0 0x009D96B0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkAngularDashpotAction, finishLoadedObjecthkAngularDashpotAction, getVtablehkAngularDashpotAction());

extern const hkClass hkBinaryActionClass;
extern const hkClass hkAngularDashpotActionClass;

const hkInternalClassMember hkAngularDashpotAction::Members[] =
{
	{ "rotation", HK_NULL, HK_NULL, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "strength", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x30 },
	{ "damping", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x34 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14580 XB1.2.1 0x82A135F8 PC1.2 0x00A02700 PC1.1 0x009EC4A0 PC1.0 0x009DAE50 XB1.0 ?.
const hkClass hkAngularDashpotActionClass("hkAngularDashpotAction", &hkBinaryActionClass, 0x40, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkAngularDashpotAction::Members), 3, HK_NULL);
