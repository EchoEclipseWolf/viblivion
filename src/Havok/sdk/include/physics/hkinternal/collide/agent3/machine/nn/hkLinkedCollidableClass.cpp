// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkLinkedCollidableClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkinternal/collide/agent3/machine/nn/hkLinkedCollidable.h>

extern const hkClass hkCollidableClass;
extern const hkClass hkLinkedCollidableClass;

const hkInternalClassMember hkLinkedCollidable::Members[] =
{
	{ "collisionEntries", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_ARRAY, 0, 0, 0x24 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13E60 XB1.2.1 0x82A126E8 PC1.2 0x00A01FE0 PC1.1 0x009EBD80 PC1.0 0x009DA730 XB1.0 ?.
const hkClass hkLinkedCollidableClass("hkLinkedCollidable", &hkCollidableClass, 0x30, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkLinkedCollidable::Members), 1, HK_NULL);
