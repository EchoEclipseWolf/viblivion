// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkSampledHeightFieldShapeClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkcollide/shape/sampledheightfield/hkSampledHeightFieldShape.h>

extern const hkClass hkHeightFieldShapeClass;
extern const hkClass hkSampledHeightFieldShapeClass;

const hkInternalClassMember hkSampledHeightFieldShape::Members[] =
{
	{ "xRes", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0xC },
	{ "zRes", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "heightCenter", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x14 },
	{ "intToFloatScale", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "floatToIntScale", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x30 },
	{ "floatToIntOffsetFloorCorrected", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x40 },
	{ "extents", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x50 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A132D0 XB1.2.1 0x82A11870 PC1.2 0x00A01450 PC1.1 0x009EAA60 PC1.0 0x009D9410 XB1.0 ?.
const hkClass hkSampledHeightFieldShapeClass("hkSampledHeightFieldShape", &hkHeightFieldShapeClass, 0x60, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkSampledHeightFieldShape::Members), 7, HK_NULL);
