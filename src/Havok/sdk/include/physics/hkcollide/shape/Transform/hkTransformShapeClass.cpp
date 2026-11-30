// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkTransformShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/Transform/hkTransformShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkTransformShape::hkTransformShape(hkFinishLoadedObjectFlag flag) : hkShape(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008E8B30 XB1.2.1 ? PC1.2 0x00740D10 PC1.1 0x007B6290 PC1.0 0x007B61E0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkTransformShape, hkTransformShape, hkTransformShape)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkTransformShape, hkTransformShape, hkTransformShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12CC0 XB1.2.1 ? PC1.2 0x00A00E40 PC1.1 0x009E90E0 PC1.0 0x009D7A90 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkTransformShape, finishLoadedObjecthkTransformShape, getVtablehkTransformShape());

extern const hkClass hkShapeClass;
extern const hkClass hkTransformShapeClass;

const hkInternalClassMember hkTransformShape::Members[] =
{
	{ "childShape", &hkShapeClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0xC },
	{ "rotation", HK_NULL, HK_NULL, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "transform", HK_NULL, HK_NULL, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14D60 XB1.2.1 0x82A146E0 PC1.2 0x00A02EE0 PC1.1 0x009ECC80 PC1.0 0x009DB630 XB1.0 ?.
const hkClass hkTransformShapeClass("hkTransformShape", &hkShapeClass, 0x60, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkTransformShape::Members), 3, HK_NULL);
