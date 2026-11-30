// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkListShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/List/hkListShape.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008E89B0 XB1.2.1 ? PC1.2 0x00740B90 PC1.1 0x007B6120 PC1.0 0x007B6070 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkListShape, hkListShape, hkListShape)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkListShape, hkListShape, hkListShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12C70 XB1.2.1 ? PC1.2 0x00A00DF0 PC1.1 0x009E9090 PC1.0 0x009D7A40 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkListShape, finishLoadedObjecthkListShape, getVtablehkListShape());

extern const hkClass hkShapeClass;
extern const hkClass hkShapeCollectionClass;
extern const hkClass hkListShapeChildInfoClass;
extern const hkClass hkListShapeClass;

const hkInternalClassMember hkListShape::ChildInfo::Members[] =
{
	{ "shape", &hkShapeClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x0 },
	{ "collisionFilterInfo", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, 0x4 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14F40 XB1.2.1 0x82A14AD0 PC1.2 0x00A030C0 PC1.1 0x009ECE60 PC1.0 0x009DB810 XB1.0 ?.
const hkClass hkListShapeChildInfoClass("ChildInfo", HK_NULL, 0x8, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkListShape::ChildInfo::Members), 2, HK_NULL);

const hkInternalClassMember hkListShape::Members[] =
{
	{ "childInfo", &hkListShapeChildInfoClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, 0x10 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14F70 XB1.2.1 0x82A14B30 PC1.2 0x00A030F0 PC1.1 0x009ECE90 PC1.0 0x009DB840 XB1.0 ?.
const hkClass hkListShapeClass("hkListShape", &hkShapeCollectionClass, 0x1C, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkListShape::Members), 1, HK_NULL);
