// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkMultiSphereShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/MultiSphere/hkMultiSphereShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkMultiSphereShape::hkMultiSphereShape(hkFinishLoadedObjectFlag flag) : hkSphereRepShape(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008F52E0 XB1.2.1 ? PC1.2 0x0074D500 PC1.1 0x007DC130 PC1.0 0x007DC0E0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkMultiSphereShape, hkMultiSphereShape, hkMultiSphereShape)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkMultiSphereShape, hkMultiSphereShape, hkMultiSphereShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A131A0 XB1.2.1 ? PC1.2 0x00A01320 PC1.1 0x009E9B40 PC1.0 0x009D84F0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkMultiSphereShape, finishLoadedObjecthkMultiSphereShape, getVtablehkMultiSphereShape());

extern const hkClass hkSphereRepShapeClass;
extern const hkClass hkMultiSphereShapeClass;
extern const hkInternalClassEnum hkMultiSphereShapeEnums[];

static const hkInternalClassEnumItem hkMultiSphereShapetestEnumItems[] =
{
	{ 8, "MAX_SPHERES" },
};
extern const hkInternalClassEnum hkMultiSphereShapeEnums[];
const hkInternalClassEnum hkMultiSphereShapeEnums[] =
{
	{ "test", hkMultiSphereShapetestEnumItems, 1 },
};
// GLOBAL PC1.2.1 0x00B304A0 XB1.2.1 ? PC1.2 0x00B262B0 PC1.1 0x00AE7370 PC1.0 0x00AD1D60 XB1.0 ?. Name src: OR PDB
extern const hkClassEnum* hkMultiSphereShapetestEnum = reinterpret_cast<const hkClassEnum*>(&hkMultiSphereShapeEnums[0]);
const hkInternalClassMember hkMultiSphereShape::Members[] =
{
	{ "numSpheres", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0xC },
	{ "spheres", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 8, 0, 0x10 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14E80 XB1.2.1 0x82A14938 PC1.2 0x00A03000 PC1.1 0x009ECDA0 PC1.0 0x009DB750 XB1.0 ?.
const hkClass hkMultiSphereShapeClass("hkMultiSphereShape", &hkSphereRepShapeClass, 0x90, HK_NULL, 0, reinterpret_cast<const hkClassEnum*>(hkMultiSphereShapeEnums), 1, reinterpret_cast<const hkClassMember*>(hkMultiSphereShape::Members), 2, HK_NULL);
