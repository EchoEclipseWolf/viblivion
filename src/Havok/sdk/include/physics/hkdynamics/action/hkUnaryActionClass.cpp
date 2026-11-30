// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkUnaryActionClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkdynamics/action/hkUnaryAction.h>

extern const hkClass hkActionClass;
extern const hkClass hkEntityClass;
extern const hkClass hkUnaryActionClass;

const hkInternalClassMember hkUnaryAction::Members[] =
{
	{ "entity", &hkEntityClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x18 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15BD0 XB1.2.1 0x82A15D88 PC1.2 0x00A03D50 PC1.1 0x009EDB10 PC1.0 0x009DC4C0 XB1.0 ?.
const hkClass hkUnaryActionClass("hkUnaryAction", &hkActionClass, 0x1C, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkUnaryAction::Members), 1, HK_NULL);
