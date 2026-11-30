// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkBroadPhaseHandleClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkinternal/collide/broadphase/hkBroadPhaseHandle.h>

extern const hkClass hkBroadPhaseHandleClass;
const hkInternalClassMember hkBroadPhaseHandle::Members[] =
{
	{ "id", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13E90 XB1.2.1 0x82A12750 PC1.2 0x00A02010 PC1.1 0x009EBDB0 PC1.0 0x009DA760 XB1.0 ?.
const hkClass hkBroadPhaseHandleClass("hkBroadPhaseHandle", HK_NULL, 0x4, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkBroadPhaseHandle::Members), 1, HK_NULL);
