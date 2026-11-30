// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkMultiRayShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/multiray/hkMultiRayShape.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00929940 XB1.2.1 ? PC1.2 0x00781CB0 PC1.1 0x00816490 PC1.0 0x00816450 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkMultiRayShape, hkMultiRayShape, hkMultiRayShape)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkMultiRayShape, hkMultiRayShape, hkMultiRayShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A156C0 XB1.2.1 ? PC1.2 0x00A03840 PC1.1 0x009ED5E0 PC1.0 0x009DBF90 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkMultiRayShape, finishLoadedObjecthkMultiRayShape, getVtablehkMultiRayShape());

extern const hkClass hkShapeClass;
extern const hkClass hkMultiRayShapeRayClass;
extern const hkClass hkMultiRayShapeClass;

static const hkInternalClassMember hkMultiRayShapeRayClass_Members[] =
{
	{ "start", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "end", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14EB0 XB1.2.1 0x82A149A0 PC1.2 0x00A03030 PC1.1 0x009ECDD0 PC1.0 0x009DB780 XB1.0 ?.
const hkClass hkMultiRayShapeRayClass("Ray", HK_NULL, 0x20, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkMultiRayShapeRayClass_Members), 2, HK_NULL);

const hkInternalClassMember hkMultiRayShape::Members[] =
{
	{ "rays", &hkMultiRayShapeRayClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, 0xC },
	{ "rayPenetrationDistance", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x18 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14EE0 XB1.2.1 0x82A14A00 PC1.2 0x00A03060 PC1.1 0x009ECE00 PC1.0 0x009DB7B0 XB1.0 ?.
const hkClass hkMultiRayShapeClass("hkMultiRayShape", &hkShapeClass, 0x1C, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkMultiRayShape::Members), 2, HK_NULL);
