// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkStorageMeshShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/storagemesh/hkStorageMeshShape.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0090CA70 XB1.2.1 ? PC1.2 0x00764D20 PC1.1 0x007FEA10 PC1.0 0x007FE890 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkStorageMeshShape, hkStorageMeshShape, hkStorageMeshShape)

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0090CA90 XB1.2.1 ? PC1.2 0x00764D40 PC1.1 0x007FEA30 PC1.0 0x007FE8B0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkStorageMeshShape, hkStorageMeshShape, hkStorageMeshShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13300 XB1.2.1 0x82A118D8 PC1.2 0x00A01480 PC1.1 0x009EAA90 PC1.0 0x009D9440 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkStorageMeshShape, finishLoadedObjecthkStorageMeshShape, getVtablehkStorageMeshShape());

extern const hkClass hkMeshShapeClass;
extern const hkClass hkStorageMeshShapeSubpartStorageClass;
extern const hkClass hkStorageMeshShapeClass;

static const hkInternalClassMember hkStorageMeshShapeSubpartStorageClass_Members[] =
{
	{ "vertices", HK_NULL, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, 0x0 },
	{ "indices16", HK_NULL, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, 0xC },
	{ "indices32", HK_NULL, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, 0x18 },
	{ "materialIndices", HK_NULL, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, 0x24 },
	{ "materials", HK_NULL, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, 0x30 },
	{ "materialIndices16", HK_NULL, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, 0x3C },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13320 XB1.2.1 0x82A11948 PC1.2 0x00A014A0 PC1.1 0x009EAAB0 PC1.0 0x009D9460 XB1.0 ?.
const hkClass hkStorageMeshShapeSubpartStorageClass("SubpartStorage", HK_NULL, 0x48, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkStorageMeshShapeSubpartStorageClass_Members), 6, HK_NULL);

const hkInternalClassMember hkStorageMeshShape::Members[] =
{
	{ "storage", &hkStorageMeshShapeSubpartStorageClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, 0x40 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13350 XB1.2.1 0x82A119A8 PC1.2 0x00A014D0 PC1.1 0x009EAAE0 PC1.0 0x009D9490 XB1.0 ?.
const hkClass hkStorageMeshShapeClass("hkStorageMeshShape", &hkMeshShapeClass, 0x50, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkStorageMeshShape::Members), 1, HK_NULL);
