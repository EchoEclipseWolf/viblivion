// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkDashpotActionClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkutilities/actions/dashpot/hkDashpotAction.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00910270 XB1.2.1 ? PC1.2 0x007684F0 PC1.1 0x008021A0 PC1.0 0x00802020 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkDashpotAction, hkDashpotAction, hkDashpotAction)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkDashpotAction, hkDashpotAction, hkDashpotAction)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A135C0 XB1.2.1 ? PC1.2 0x00A01740 PC1.1 0x009EAD50 PC1.0 0x009D9700 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkDashpotAction, finishLoadedObjecthkDashpotAction, getVtablehkDashpotAction());

extern const hkClass hkBinaryActionClass;
extern const hkClass hkDashpotActionClass;

const hkInternalClassMember hkDashpotAction::Members[] =
{
	{ "point", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 2, 0, 0x20 },
	{ "strength", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x40 },
	{ "damping", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x44 },
	{ "impulse", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x50 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14520 XB1.2.1 0x82A13528 PC1.2 0x00A026A0 PC1.1 0x009EC440 PC1.0 0x009DADF0 XB1.0 ?.
const hkClass hkDashpotActionClass("hkDashpotAction", &hkBinaryActionClass, 0x60, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkDashpotAction::Members), 4, HK_NULL);
