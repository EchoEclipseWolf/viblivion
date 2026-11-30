// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkSimpleMeshShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/simplemesh/hkSimpleMeshShape.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00929820 XB1.2.1 ? PC1.2 0x00781B80 PC1.1 0x00816370 PC1.0 0x00816340 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkSimpleMeshShape, hkSimpleMeshShape, hkSimpleMeshShape)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkSimpleMeshShape, hkSimpleMeshShape, hkSimpleMeshShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15670 XB1.2.1 ? PC1.2 0x00A037F0 PC1.1 0x009ED590 PC1.0 0x009DBF40 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkSimpleMeshShape, finishLoadedObjecthkSimpleMeshShape, getVtablehkSimpleMeshShape());

extern const hkClass hkShapeCollectionClass;
extern const hkClass hkSimpleMeshShapeTriangleClass;
extern const hkClass hkSimpleMeshShapeClass;

static const hkInternalClassMember hkSimpleMeshShapeTriangleClass_Members[] =
{
	{ "a", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "b", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x4 },
	{ "c", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x8 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14DC0 XB1.2.1 0x82A147A8 PC1.2 0x00A02F40 PC1.1 0x009ECCE0 PC1.0 0x009DB690 XB1.0 ?.
const hkClass hkSimpleMeshShapeTriangleClass("Triangle", HK_NULL, 0xC, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkSimpleMeshShapeTriangleClass_Members), 3, HK_NULL);

static const hkInternalClassMember hkSimpleMeshShapeClass_Members[] =
{
	{ "vertices", HK_NULL, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, 0x10 },
	{ "triangles", &hkSimpleMeshShapeTriangleClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, 0x1C },
	{ "materialIndices", HK_NULL, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, 0x28 },
	{ "radius", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x34 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14DF0 XB1.2.1 0x82A14808 PC1.2 0x00A02F70 PC1.1 0x009ECD10 PC1.0 0x009DB6C0 XB1.0 ?.
const hkClass hkSimpleMeshShapeClass("hkSimpleMeshShape", &hkShapeCollectionClass, 0x38, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkSimpleMeshShapeClass_Members), 4, HK_NULL);
