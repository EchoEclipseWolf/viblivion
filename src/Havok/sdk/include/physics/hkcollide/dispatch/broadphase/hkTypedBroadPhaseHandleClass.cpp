// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkTypedBroadPhaseHandleClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseHandle.h>

extern const hkClass hkBroadPhaseHandleClass;
extern const hkClass hkTypedBroadPhaseHandleClass;

const hkInternalClassMember hkTypedBroadPhaseHandle::Members[] =
{
	{ "type", HK_NULL, HK_NULL, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, 0x4 },
	{ "ownerOffset", HK_NULL, HK_NULL, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, 0x5 },
	{ "objectQualityType", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, 0x6 },
	{ "collisionFilterInfo", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, 0x8 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14010 XB1.2.1 0x82A12A78 PC1.2 0x00A02190 PC1.1 0x009EBF30 PC1.0 0x009DA8E0 XB1.0 ?.
const hkClass hkTypedBroadPhaseHandleClass("hkTypedBroadPhaseHandle", &hkBroadPhaseHandleClass, 0xC, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkTypedBroadPhaseHandle::Members), 4, HK_NULL);
