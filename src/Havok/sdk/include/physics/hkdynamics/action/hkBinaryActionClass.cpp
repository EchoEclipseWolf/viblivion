// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkBinaryActionClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkdynamics/action/hkBinaryAction.h>

extern const hkClass hkActionClass;
extern const hkClass hkEntityClass;
extern const hkClass hkBinaryActionClass;

const hkInternalClassMember hkBinaryAction::Members[] =
{
	{ "entityA", &hkEntityClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x18 },
	{ "entityB", &hkEntityClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x1C },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15BA0 XB1.2.1 0x82A15D20 PC1.2 0x00A03D20 PC1.1 0x009EDAE0 PC1.0 0x009DC490 XB1.0 ?.
const hkClass hkBinaryActionClass("hkBinaryAction", &hkActionClass, 0x20, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkBinaryAction::Members), 2, HK_NULL);
