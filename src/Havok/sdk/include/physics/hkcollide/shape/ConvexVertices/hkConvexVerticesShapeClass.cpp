// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkConvexVerticesShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/ConvexVertices/hkConvexVerticesShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkConvexVerticesShape::hkConvexVerticesShape(hkFinishLoadedObjectFlag flag) : hkConvexShape(flag), m_rotatedVertices(flag), m_planeEquations(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x009171E0 XB1.2.1 ? PC1.2 0x0076F500 PC1.1 0x00808F90 PC1.0 0x00808E60 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkConvexVerticesShape, hkConvexVerticesShape, hkConvexVerticesShape)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkConvexVerticesShape, hkConvexVerticesShape, hkConvexVerticesShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13AB0 XB1.2.1 ? PC1.2 0x00A01C30 PC1.1 0x009EB240 PC1.0 0x009D9BF0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkConvexVerticesShape, finishLoadedObjecthkConvexVerticesShape, getVtablehkConvexVerticesShape());

extern const hkClass hkConvexShapeClass;
extern const hkClass hkConvexVerticesShapeFourVectorsClass;
extern const hkClass hkConvexVerticesShapeClass;

const hkInternalClassMember hkConvexVerticesShape::FourVectors::Members[] =
{
	{ "x", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "y", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "z", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15030 XB1.2.1 0x82A14CC8 PC1.2 0x00A031B0 PC1.1 0x009ECF50 PC1.0 0x009DB900 XB1.0 ?.
const hkClass hkConvexVerticesShapeFourVectorsClass("FourVectors", HK_NULL, 0x30, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkConvexVerticesShape::FourVectors::Members), 3, HK_NULL);

const hkInternalClassMember hkConvexVerticesShape::Members[] =
{
	{ "aabbHalfExtents", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "aabbCenter", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "rotatedVertices", &hkConvexVerticesShapeFourVectorsClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, 0x30 },
	{ "numVertices", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x3C },
	{ "planeEquations", HK_NULL, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, 0x40 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15060 XB1.2.1 0x82A14D28 PC1.2 0x00A031E0 PC1.1 0x009ECF80 PC1.0 0x009DB930 XB1.0 ?.
const hkClass hkConvexVerticesShapeClass("hkConvexVerticesShape", &hkConvexShapeClass, 0x50, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkConvexVerticesShape::Members), 5, HK_NULL);
