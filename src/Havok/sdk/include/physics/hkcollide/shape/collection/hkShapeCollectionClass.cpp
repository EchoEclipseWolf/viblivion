// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkShapeCollectionClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>

extern const hkClass hkShapeClass;
extern const hkClass hkShapeCollectionClass;

const hkInternalClassMember hkShapeCollection::Members[] =
{
	{ "disableWelding", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0xC },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A158F0 XB1.2.1 0x82A15838 PC1.2 0x00A03A70 PC1.1 0x009ED830 PC1.0 0x009DC1E0 XB1.0 ?.
const hkClass hkShapeCollectionClass("hkShapeCollection", &hkShapeClass, 0x10, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkShapeCollection::Members), 1, HK_NULL);
