// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkConvexListShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/ConvexList/hkConvexListShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkConvexListShape::hkConvexListShape(hkFinishLoadedObjectFlag flag) : hkListShape(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008E8780 XB1.2.1 ? PC1.2 0x00740960 PC1.1 0x007B5F00 PC1.0 0x007B5E60 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkConvexListShape, hkConvexListShape, hkConvexListShape)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkConvexListShape, hkConvexListShape, hkConvexListShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12C20 XB1.2.1 ? PC1.2 0x00A00DA0 PC1.1 0x009E9040 PC1.0 0x009D79F0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkConvexListShape, finishLoadedObjecthkConvexListShape, getVtablehkConvexListShape());

extern const hkClass hkListShapeClass;
extern const hkClass hkConvexListShapeClass;

const hkInternalClassMember hkConvexListShape::Members[] =
{
	{ "minDistanceToUseConvexHullForGetClosestPoints", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x1C },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15120 XB1.2.1 0x82A14EC8 PC1.2 0x00A032A0 PC1.1 0x009ED040 PC1.0 0x009DB9F0 XB1.0 ?.
const hkClass hkConvexListShapeClass("hkConvexListShape", &hkListShapeClass, 0x20, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkConvexListShape::Members), 1, HK_NULL);
