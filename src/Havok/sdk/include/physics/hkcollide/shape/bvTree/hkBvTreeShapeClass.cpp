// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkBvTreeShapeClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkcollide/shape/bvTree/hkBvTreeShape.h>

extern const hkClass hkShapeClass;
extern const hkClass hkShapeCollectionClass;
extern const hkClass hkBvTreeShapeClass;

const hkInternalClassMember hkBvTreeShape::Members[] =
{
	{ "shapeCollection", &hkShapeCollectionClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0xC },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15D50 XB1.2.1 0x82A160A8 PC1.2 0x00A03ED0 PC1.1 0x009EDC90 PC1.0 0x009DC640 XB1.0 ?.
const hkClass hkBvTreeShapeClass("hkBvTreeShape", &hkShapeClass, 0x10, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkBvTreeShape::Members), 1, HK_NULL);
