// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkBvShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/bv/hkBvShape.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkBvShape::hkBvShape(hkFinishLoadedObjectFlag flag) : hkShape(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0092B250 XB1.2.1 ? PC1.2 0x00783580 PC1.1 0x00817D80 PC1.0 0x00817D20 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkBvShape, hkBvShape, hkBvShape)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkBvShape, hkBvShape, hkBvShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15870 XB1.2.1 ? PC1.2 0x00A039F0 PC1.1 0x009ED790 PC1.0 0x009DC140 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkBvShape, finishLoadedObjecthkBvShape, getVtablehkBvShape());

extern const hkClass hkShapeClass;
extern const hkClass hkBvShapeClass;

static const hkInternalClassMember hkBvShapeClass_Members[] =
{
	{ "boundingVolumeShape", &hkShapeClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0xC },
	{ "childShape", &hkShapeClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x10 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A151B0 XB1.2.1 0x82A15000 PC1.2 0x00A03330 PC1.1 0x009ED0D0 PC1.0 0x009DBA80 XB1.0 ?.
const hkClass hkBvShapeClass("hkBvShape", &hkShapeClass, 0x14, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkBvShapeClass_Members), 2, HK_NULL);
