// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkTriSampledHeightFieldBvTreeShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/trisampledheightfield/hkTriSampledHeightFieldBvTreeShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkTriSampledHeightFieldBvTreeShape::hkTriSampledHeightFieldBvTreeShape(hkFinishLoadedObjectFlag flag) : hkBvTreeShape(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008F0570 XB1.2.1 ? PC1.2 0x007487A0 PC1.1 0x007D6FC0 PC1.0 0x007D6F80 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkTriSampledHeightFieldBvTreeShape, hkTriSampledHeightFieldBvTreeShape, hkTriSampledHeightFieldBvTreeShape)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkTriSampledHeightFieldBvTreeShape, hkTriSampledHeightFieldBvTreeShape, hkTriSampledHeightFieldBvTreeShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A130C0 XB1.2.1 ? PC1.2 0x00A01240 PC1.1 0x009E9750 PC1.0 0x009D8100 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkTriSampledHeightFieldBvTreeShape, finishLoadedObjecthkTriSampledHeightFieldBvTreeShape, getVtablehkTriSampledHeightFieldBvTreeShape());

extern const hkClass hkBvTreeShapeClass;
extern const hkClass hkTriSampledHeightFieldBvTreeShapeClass;

const hkInternalClassMember hkTriSampledHeightFieldBvTreeShape::Members[] =
{
	{ "wantAabbRejectionTest", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14D30 XB1.2.1 0x82A14678 PC1.2 0x00A02EB0 PC1.1 0x009ECC50 PC1.0 0x009DB600 XB1.0 ?.
const hkClass hkTriSampledHeightFieldBvTreeShapeClass("hkTriSampledHeightFieldBvTreeShape", &hkBvTreeShapeClass, 0x14, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkTriSampledHeightFieldBvTreeShape::Members), 1, HK_NULL);
