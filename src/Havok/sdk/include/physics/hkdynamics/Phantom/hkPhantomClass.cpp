// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkPhantomClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkdynamics/Phantom/hkPhantom.h>

extern const hkClass hkWorldObjectClass;
extern const hkClass hkPhantomClass;

const hkInternalClassMember hkPhantom::Members[] =
{
	{ "overlapListeners", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_ARRAY, 0, 0, 0x50 },
	{ "phantomListeners", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_ARRAY, 0, 0, 0x5C },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13CB0 XB1.2.1 0x82A12478 PC1.2 0x00A01E30 PC1.1 0x009EB440 PC1.0 0x009D9DF0 XB1.0 ?.
const hkClass hkPhantomClass("hkPhantom", &hkWorldObjectClass, 0x68, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkPhantom::Members), 2, HK_NULL);
