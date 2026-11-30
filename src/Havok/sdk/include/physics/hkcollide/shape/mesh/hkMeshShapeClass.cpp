// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkMeshShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/mesh/hkMeshShape.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0092A240 XB1.2.1 ? PC1.2 0x007825B0 PC1.1 0x00816D80 PC1.0 0x00816D40 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkMeshShape, hkMeshShape, hkMeshShape)

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0092A260 XB1.2.1 ? PC1.2 0x007825D0 PC1.1 0x00816DA0 PC1.0 0x00816D60 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkMeshShape, hkMeshShape, hkMeshShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15710 XB1.2.1 0x82A15570 PC1.2 0x00A03890 PC1.1 0x009ED630 PC1.0 0x009DBFE0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkMeshShape, finishLoadedObjecthkMeshShape, getVtablehkMeshShape());

extern const hkClass hkMeshMaterialClass;
extern const hkClass hkShapeCollectionClass;
extern const hkClass hkMeshShapeSubpartClass;
extern const hkClass hkMeshShapeClass;
extern const hkInternalClassEnum hkMeshShapeEnums[];
extern const hkClassEnum* hkMeshShapeIndexStridingTypeEnum;

static hkInternalClassMember hkMeshShapeSubpartClass_Members[] =
{
	{ "vertexBase", HK_NULL, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_REAL, 0, 0, 0x0 },
	{ "vertexStriding", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x4 },
	{ "numVertices", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x8 },
	{ "indexBase", HK_NULL, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, 0, 0xC },
	{ "stridingType", HK_NULL, hkMeshShapeIndexStridingTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_VOID, 0, 8, 0x10 },
	{ "materialIndexStridingType", HK_NULL, hkMeshShapeIndexStridingTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_VOID, 0, 8, 0x11 },
	{ "indexStriding", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x14 },
	{ "numTriangles", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x18 },
	{ "materialIndexBase", HK_NULL, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, 0, 0x1C },
	{ "materialIndexStriding", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "materialBase", &hkMeshMaterialClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x24 },
	{ "materialStriding", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x28 },
	{ "numMaterials", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x2C },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13380 XB1.2.1 0x82A11A30 PC1.2 0x00A01500 PC1.1 0x009EAB10 PC1.0 0x009D94C0 XB1.0 ?.
const hkClass hkMeshShapeSubpartClass("Subpart", HK_NULL, 0x30, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkMeshShapeSubpartClass_Members), 13, HK_NULL);

static const hkInternalClassEnumItem hkMeshShapeIndexStridingTypeEnumItems[] =
{
	{ 0, "INDICES_INVALID" },
	{ 1, "INDICES_INT16" },
	{ 2, "INDICES_INT32" },
	{ 3, "INDICES_MAX_ID" },
};
static const hkInternalClassEnumItem hkMeshShapeMaterialIndexStridingTypeEnumItems[] =
{
	{ 0, "MATERIAL_INDICES_INVALID" },
	{ 1, "MATERIAL_INDICES_INT8" },
	{ 2, "MATERIAL_INDICES_INT16" },
	{ 3, "MATERIAL_INDICES_MAX_ID" },
};
extern const hkInternalClassEnum hkMeshShapeEnums[];
const hkInternalClassEnum hkMeshShapeEnums[] =
{
	{ "IndexStridingType", hkMeshShapeIndexStridingTypeEnumItems, 4 },
	{ "MaterialIndexStridingType", hkMeshShapeMaterialIndexStridingTypeEnumItems, 4 },
};
// GLOBAL PC1.2.1 0x00B2FDF8 XB1.2.1 ? PC1.2 0x00B25C08 PC1.1 0x00AE6D28 PC1.0 0x00AD1718 XB1.0 ?. Name src: OR PDB
extern const hkClassEnum* hkMeshShapeIndexStridingTypeEnum = reinterpret_cast<const hkClassEnum*>(&hkMeshShapeEnums[0]);
// GLOBAL PC1.2.1 0x00B2FDFC XB1.2.1 ? PC1.2 0x00B25C0C PC1.1 0x00AE6D2C PC1.0 0x00AD171C XB1.0 ?. Name src: OR PDB
extern const hkClassEnum* hkMeshShapeMaterialIndexStridingTypeEnum = reinterpret_cast<const hkClassEnum*>(&hkMeshShapeEnums[1]);
const hkInternalClassMember hkMeshShape::Members[] =
{
	{ "scaling", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "numBitsForSubpartIndex", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "subparts", &hkMeshShapeSubpartClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, 0x24 },
	{ "radius", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x30 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A133B0 XB1.2.1 0x82A11A90 PC1.2 0x00A01530 PC1.1 0x009EAB40 PC1.0 0x009D94F0 XB1.0 ?.
const hkClass hkMeshShapeClass("hkMeshShape", &hkShapeCollectionClass, 0x40, HK_NULL, 0, reinterpret_cast<const hkClassEnum*>(hkMeshShapeEnums), 2, reinterpret_cast<const hkClassMember*>(hkMeshShape::Members), 4, HK_NULL);
