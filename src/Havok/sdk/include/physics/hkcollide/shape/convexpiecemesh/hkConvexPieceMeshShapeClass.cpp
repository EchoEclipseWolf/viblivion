// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkConvexPieceMeshShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/convexpiecemesh/hkConvexPieceMeshShape.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkConvexPieceMeshShape::hkConvexPieceMeshShape(hkFinishLoadedObjectFlag flag) : hkShapeCollection()
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0092AA70 XB1.2.1 ? PC1.2 0x00782DA0 PC1.1 0x008175A0 PC1.0 0x00817550 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkConvexPieceMeshShape, hkConvexPieceMeshShape, hkConvexPieceMeshShape)

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0092AA90 XB1.2.1 ? PC1.2 0x00782DC0 PC1.1 0x008175C0 PC1.0 0x00817570 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkConvexPieceMeshShape, hkConvexPieceMeshShape, hkConvexPieceMeshShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15800 XB1.2.1 0x82A156E0 PC1.2 0x00A03980 PC1.1 0x009ED720 PC1.0 0x009DC0D0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkConvexPieceMeshShape, finishLoadedObjecthkConvexPieceMeshShape, getVtablehkConvexPieceMeshShape());

extern const hkClass hkConvexPieceStreamDataClass;
extern const hkClass hkShapeCollectionClass;
extern const hkClass hkConvexPieceMeshShapeClass;

const hkInternalClassMember hkConvexPieceMeshShape::Members[] =
{
	{ "convexPieceStream", &hkConvexPieceStreamDataClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x10 },
	{ "displayMesh", &hkShapeCollectionClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x14 },
	{ "radius", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x18 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A150F0 XB1.2.1 0x82A14E60 PC1.2 0x00A03270 PC1.1 0x009ED010 PC1.0 0x009DB9C0 XB1.0 ?.
const hkClass hkConvexPieceMeshShapeClass("hkConvexPieceMeshShape", &hkShapeCollectionClass, 0x1C, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkConvexPieceMeshShape::Members), 3, HK_NULL);
