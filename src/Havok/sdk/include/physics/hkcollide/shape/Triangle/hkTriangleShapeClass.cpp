// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkTriangleShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/Triangle/hkTriangleShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkTriangleShape::hkTriangleShape(hkFinishLoadedObjectFlag flag) : hkConvexShape(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x009148C0 XB1.2.1 ? PC1.2 0x0076CBE0 PC1.1 0x008066A0 PC1.0 0x00806580 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkTriangleShape, hkTriangleShape, hkTriangleShape)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkTriangleShape, hkTriangleShape, hkTriangleShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A139F0 XB1.2.1 ? PC1.2 0x00A01B70 PC1.1 0x009EB180 PC1.0 0x009D9B30 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkTriangleShape, finishLoadedObjecthkTriangleShape, getVtablehkTriangleShape());

extern const hkClass hkConvexShapeClass;
extern const hkClass hkTriangleShapeClass;

const hkInternalClassMember hkTriangleShape::Members[] =
{
	{ "vertexA", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "vertexB", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "vertexC", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x30 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14CD0 XB1.2.1 0x82A145A8 PC1.2 0x00A02E50 PC1.1 0x009ECBF0 PC1.0 0x009DB5A0 XB1.0 ?.
const hkClass hkTriangleShapeClass("hkTriangleShape", &hkConvexShapeClass, 0x40, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkTriangleShape::Members), 3, HK_NULL);
