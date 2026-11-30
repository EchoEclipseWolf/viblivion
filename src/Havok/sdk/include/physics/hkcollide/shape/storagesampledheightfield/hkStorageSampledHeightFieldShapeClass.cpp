// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkStorageSampledHeightFieldShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/storagesampledheightfield/hkStorageSampledHeightFieldShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkSampledHeightFieldShape::hkSampledHeightFieldShape(hkFinishLoadedObjectFlag flag) : hkHeightFieldShape(flag)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkStorageSampledHeightFieldShape::hkStorageSampledHeightFieldShape(hkFinishLoadedObjectFlag flag) : hkSampledHeightFieldShape(flag), m_storage(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0090C440 XB1.2.1 ? PC1.2 0x007646F0 PC1.1 0x007FE3E0 PC1.0 0x007FE260 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkStorageSampledHeightFieldShape, hkStorageSampledHeightFieldShape, hkStorageSampledHeightFieldShape)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkStorageSampledHeightFieldShape, hkStorageSampledHeightFieldShape, hkStorageSampledHeightFieldShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13240 XB1.2.1 ? PC1.2 0x00A013C0 PC1.1 0x009EA9D0 PC1.0 0x009D9380 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkStorageSampledHeightFieldShape, finishLoadedObjecthkStorageSampledHeightFieldShape, getVtablehkStorageSampledHeightFieldShape());

extern const hkClass hkSampledHeightFieldShapeClass;
extern const hkClass hkStorageSampledHeightFieldShapeClass;

static const hkInternalClassMember hkStorageSampledHeightFieldShapeClass_Members[] =
{
	{ "storage", HK_NULL, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, 0x60 },
	{ "triangleFlip", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x6C },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A132A0 XB1.2.1 0x82A11808 PC1.2 0x00A01420 PC1.1 0x009EAA30 PC1.0 0x009D93E0 XB1.0 ?.
const hkClass hkStorageSampledHeightFieldShapeClass("hkStorageSampledHeightFieldShape", &hkSampledHeightFieldShapeClass, 0x70, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkStorageSampledHeightFieldShapeClass_Members), 2, HK_NULL);

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkSampledHeightFieldShape::hkSampledHeightFieldShape()
{
}

/* grow to max(2 * capacity, n) with the select spelled n < cap2 ? cap2 : n (the shared setSize selects the other way round) */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090C460 XB1.2.1 0x8282E568 PC1.2 0x00764710 PC1.1 0x007FE400 PC1.0 0x007FE280 XB1.0 ?.
hkStorageSampledHeightFieldShape::hkStorageSampledHeightFieldShape(const hkSampledHeightFieldShape* shape)
{
	m_xRes = shape->m_xRes;
	m_zRes = shape->m_zRes;
	m_triangleFlip.m_bool = shape->getTriangleFlip().m_bool;
	m_heightCenter = shape->m_heightCenter;
	m_intToFloatScale = shape->m_intToFloatScale;
	m_floatToIntScale = shape->m_floatToIntScale;
	m_floatToIntOffsetFloorCorrected = shape->m_floatToIntOffsetFloorCorrected;
	m_extents = shape->m_extents;
	m_storage.setSize(m_zRes * m_xRes);
	for (int z = 0; z < m_zRes; z++)
	{
		for (int x = 0; x < m_xRes; x++)
		{
			hkReal* dst = &m_storage.m_data[m_xRes * z + x];
			*dst = shape->getHeightAt(x, z);
		}
	}
}

// FUNCTION PC1.2.1 0x0090C800 XB1.2.1 0x8282E6E0 PC1.2 0x00764AB0 PC1.1 0x007FE7A0 PC1.0 0x007FE620 XB1.0 ?.
