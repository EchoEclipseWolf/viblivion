// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkWorldMemoryWatchDogClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>

extern const hkClass hkReferencedObjectClass;
extern const hkClass hkWorldMemoryWatchDogClass;

static const hkInternalClassMember hkWorldMemoryWatchDogClass_Members[] =
{
	{ "memoryLimit", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x8 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15C30 XB1.2.1 0x82A15E50 PC1.2 0x00A03DB0 PC1.1 0x009EDB70 PC1.0 0x009DC520 XB1.0 ?.
const hkClass hkWorldMemoryWatchDogClass("hkWorldMemoryWatchDog", &hkReferencedObjectClass, 0xC, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkWorldMemoryWatchDogClass_Members), 1, HK_NULL);
