// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkShapeRayCastInputClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>

extern const hkClass hkRayShapeCollectionFilterClass;
extern const hkClass hkShapeRayCastInputClass;

const hkInternalClassMember hkShapeRayCastInput::Members[] =
{
	{ "from", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "to", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "filterInfo", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "rayShapeCollectionFilter", &hkRayShapeCollectionFilterClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x24 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14040 XB1.2.1 0x82A12AE0 PC1.2 0x00A021C0 PC1.1 0x009EBF60 PC1.0 0x009DA910 XB1.0 ?.
const hkClass hkShapeRayCastInputClass("hkShapeRayCastInput", HK_NULL, 0x30, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkShapeRayCastInput::Members), 4, HK_NULL);
