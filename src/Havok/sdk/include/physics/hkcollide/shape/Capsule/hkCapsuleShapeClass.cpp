// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkCapsuleShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/Capsule/hkCapsuleShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkCapsuleShape::hkCapsuleShape(hkFinishLoadedObjectFlag flag) : hkConvexShape(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008F3470 XB1.2.1 ? PC1.2 0x0074B6A0 PC1.1 0x007D9EB0 PC1.0 0x007D9E60 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkCapsuleShape, hkCapsuleShape, hkCapsuleShape)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkCapsuleShape, hkCapsuleShape, hkCapsuleShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13150 XB1.2.1 ? PC1.2 0x00A012D0 PC1.1 0x009E97E0 PC1.0 0x009D8190 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkCapsuleShape, finishLoadedObjecthkCapsuleShape, getVtablehkCapsuleShape());

extern const hkClass hkConvexShapeClass;
extern const hkClass hkCapsuleShapeClass;

const hkInternalClassMember hkCapsuleShape::Members[] =
{
	{ "vertexA", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "vertexB", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15180 XB1.2.1 0x82A14F98 PC1.2 0x00A03300 PC1.1 0x009ED0A0 PC1.0 0x009DBA50 XB1.0 ?.
const hkClass hkCapsuleShapeClass("hkCapsuleShape", &hkConvexShapeClass, 0x30, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkCapsuleShape::Members), 2, HK_NULL);
