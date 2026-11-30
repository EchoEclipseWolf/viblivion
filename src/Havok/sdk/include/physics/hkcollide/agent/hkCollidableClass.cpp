// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkCollidableClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkcollide/agent/hkCollidable.h>

extern const hkClass hkCdBodyClass;
extern const hkClass hkTypedBroadPhaseHandleClass;
extern const hkClass hkCollidableClass;

const hkInternalClassMember hkCollidable::Members[] =
{
	{ "ownerOffset", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "broadPhaseHandle", &hkTypedBroadPhaseHandleClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x14 },
	{ "allowedPenetrationDepth", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A140A0 XB1.2.1 0x82A12BA0 PC1.2 0x00A02220 PC1.1 0x009EBFC0 PC1.0 0x009DA970 XB1.0 ?.
const hkClass hkCollidableClass("hkCollidable", &hkCdBodyClass, 0x24, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkCollidable::Members), 3, HK_NULL);
