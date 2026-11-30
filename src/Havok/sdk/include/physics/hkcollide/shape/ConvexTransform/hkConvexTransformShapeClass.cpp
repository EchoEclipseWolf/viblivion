// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkConvexTransformShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/ConvexTransform/hkConvexTransformShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkConvexTransformShape::hkConvexTransformShape(hkFinishLoadedObjectFlag flag) : hkConvexShape(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00917990 XB1.2.1 ? PC1.2 0x0076FCD0 PC1.1 0x00809730 PC1.0 0x00809600 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkConvexTransformShape, hkConvexTransformShape, hkConvexTransformShape)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkConvexTransformShape, hkConvexTransformShape, hkConvexTransformShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13B00 XB1.2.1 ? PC1.2 0x00A01C80 PC1.1 0x009EB290 PC1.0 0x009D9C40 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkConvexTransformShape, finishLoadedObjecthkConvexTransformShape, getVtablehkConvexTransformShape());

extern const hkClass hkConvexShapeClass;
extern const hkClass hkConvexTransformShapeClass;

const hkInternalClassMember hkConvexTransformShape::Members[] =
{
	{ "childShape", &hkConvexShapeClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x10 },
	{ "transform", HK_NULL, HK_NULL, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A150C0 XB1.2.1 0x82A14DF8 PC1.2 0x00A03240 PC1.1 0x009ECFE0 PC1.0 0x009DB990 XB1.0 ?.
const hkClass hkConvexTransformShapeClass("hkConvexTransformShape", &hkConvexShapeClass, 0x60, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkConvexTransformShape::Members), 2, HK_NULL);
