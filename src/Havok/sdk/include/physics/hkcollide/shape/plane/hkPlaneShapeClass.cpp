// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkPlaneShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/plane/hkPlaneShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkPlaneShape::hkPlaneShape(hkFinishLoadedObjectFlag flag) : hkHeightFieldShape(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00914FB0 XB1.2.1 ? PC1.2 0x0076D2D0 PC1.1 0x00806DD0 PC1.0 0x00806C90 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkPlaneShape, hkPlaneShape, hkPlaneShape)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkPlaneShape, hkPlaneShape, hkPlaneShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13A60 XB1.2.1 ? PC1.2 0x00A01BE0 PC1.1 0x009EB1F0 PC1.0 0x009D9BA0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkPlaneShape, finishLoadedObjecthkPlaneShape, getVtablehkPlaneShape());

extern const hkClass hkHeightFieldShapeClass;
extern const hkClass hkPlaneShapeClass;

const hkInternalClassMember hkPlaneShape::Members[] =
{
	{ "plane", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "aabbCenter", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "aabbHalfExtents", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x30 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14E20 XB1.2.1 0x82A14870 PC1.2 0x00A02FA0 PC1.1 0x009ECD40 PC1.0 0x009DB6F0 XB1.0 ?.
const hkClass hkPlaneShapeClass("hkPlaneShape", &hkHeightFieldShapeClass, 0x40, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkPlaneShape::Members), 3, HK_NULL);
