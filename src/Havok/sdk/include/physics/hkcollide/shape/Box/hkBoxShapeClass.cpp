// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkBoxShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/Box/hkBoxShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkBoxShape::hkBoxShape(hkFinishLoadedObjectFlag flag) : hkConvexShape(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008CDFC0 XB1.2.1 ? PC1.2 0x00726290 PC1.1 0x0079F130 PC1.0 0x0079F3A0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkBoxShape, hkBoxShape, hkBoxShape)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkBoxShape, hkBoxShape, hkBoxShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12A90 XB1.2.1 ? PC1.2 0x00A00C10 PC1.1 0x009E48E0 PC1.0 0x009D32B0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkBoxShape, finishLoadedObjecthkBoxShape, getVtablehkBoxShape());

extern const hkClass hkConvexShapeClass;
extern const hkClass hkBoxShapeClass;

const hkInternalClassMember hkBoxShape::Members[] =
{
	{ "halfExtents", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A151E0 XB1.2.1 0x82A15068 PC1.2 0x00A03360 PC1.1 0x009ED100 PC1.0 0x009DBAB0 XB1.0 ?.
const hkClass hkBoxShapeClass("hkBoxShape", &hkConvexShapeClass, 0x20, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkBoxShape::Members), 1, HK_NULL);
