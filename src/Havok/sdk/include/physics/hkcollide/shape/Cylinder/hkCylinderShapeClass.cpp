// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkCylinderShapeClass.obj).
// Registration for hkCylinderShape.

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/Cylinder/hkCylinderShape.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4Util.h>

// Name src: Havok 5.1.
// FUNCTION PC1.2.1 0x008F22B0 XB1.2.1 ? PC1.2 0x0074A4F0 PC1.1 0x007D8D00 PC1.0 0x007D8CB0 XB1.0 ?.
float hkCylinderShape::initRoundUpThreshold()
{
    float x = 0.0f;
    do
    {
        if (hkMath::hkToIntFast(x) != 0) return x;
        x += 0.01f;
    } while (x < 1.1f);
    return 1.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F2300 XB1.2.1 ? PC1.2 0x0074A540 PC1.1 0x007D8D50 PC1.0 0x007D8D00 XB1.0 ?.
void hkCylinderShape::presetPerpendicularVector()
{
	hkVector4 axis;
	axis.setSub4(m_vertexB, m_vertexA);
	axis.normalize3();
	hkVector4Util::calculatePerpendicularVector(axis, m_perpendicular1);
	m_perpendicular1.normalize3();
	m_perpendicular2.setCross(axis, m_perpendicular1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F3230 XB1.2.1 0x82810070 PC1.2 0x0074B470 PC1.1 0x007D9C80 PC1.0 0x007D9C30 XB1.0 ?.
hkCylinderShape::hkCylinderShape(const hkVector4& vertexA, const hkVector4& vertexB, float cylinderRadius, float convexRadius)
	: hkConvexShape(convexRadius)
{
	if (s_intRoundUpThreshold < 0.0f)
	{
		s_intRoundUpThreshold = 1.0f - initRoundUpThreshold();
	}
	m_radius = convexRadius;
	m_vertexA = vertexA;
	m_vertexB = vertexB;
	setCylinderRadius(cylinderRadius);
	presetPerpendicularVector();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkCylinderShape::hkCylinderShape(hkFinishLoadedObjectFlag flag) : hkConvexShape(flag)
{
    if (s_intRoundUpThreshold < 0.0f)
    {
        s_intRoundUpThreshold = 1.0f - initRoundUpThreshold();
    }
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008F3180 XB1.2.1 ? PC1.2 0x0074B3C0 PC1.1 0x007D9BD0 PC1.0 0x007D9B80 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkCylinderShape, hkCylinderShape, hkCylinderShape)

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008F31C0 XB1.2.1 ? PC1.2 0x0074B400 PC1.1 0x007D9C10 PC1.0 0x007D9BC0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkCylinderShape, hkCylinderShape, hkCylinderShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13130 XB1.2.1 ? PC1.2 0x00A012B0 PC1.1 0x009E97C0 PC1.0 0x009D8170 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkCylinderShape, finishLoadedObjecthkCylinderShape, getVtablehkCylinderShape());

extern const hkClass hkConvexShapeClass;
extern const hkClass hkCylinderShapeClass;
extern const hkInternalClassEnum hkCylinderShapeEnums[];

static const hkInternalClassEnumItem hkCylinderShapeVertexIdEncodingEnumItems[] =
{
	{ 7, "VERTEX_ID_ENCODING_IS_BASE_A_SHIFT" },
	{ 6, "VERTEX_ID_ENCODING_SIN_SIGN_SHIFT" },
	{ 5, "VERTEX_ID_ENCODING_COS_SIGN_SHIFT" },
	{ 4, "VERTEX_ID_ENCODING_IS_SIN_LESSER_SHIFT" },
	{ 15, "VERTEX_ID_ENCODING_VALUE_MASK" },
};
extern const hkInternalClassEnum hkCylinderShapeEnums[];
const hkInternalClassEnum hkCylinderShapeEnums[] =
{
	{ "VertexIdEncoding", hkCylinderShapeVertexIdEncodingEnumItems, 5 },
};
// GLOBAL PC1.2.1 0x00B304A4 XB1.2.1 ? PC1.2 0x00B262B4 PC1.1 0x00AE7374 PC1.0 0x00AD1D64 XB1.0 ?. Name src: OR PDB
extern const hkClassEnum* hkCylinderShapeVertexIdEncodingEnum = reinterpret_cast<const hkClassEnum*>(&hkCylinderShapeEnums[0]);
const hkInternalClassMember hkCylinderShape::Members[] =
{
	{ "cylRadius", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "vertexA", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "vertexB", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x30 },
	{ "perpendicular1", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x40 },
	{ "perpendicular2", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x50 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15000 XB1.2.1 0x82A14C60 PC1.2 0x00A03180 PC1.1 0x009ECF20 PC1.0 0x009DB8D0 XB1.0 ?.
const hkClass hkCylinderShapeClass("hkCylinderShape", &hkConvexShapeClass, 0x60, HK_NULL, 0, reinterpret_cast<const hkClassEnum*>(hkCylinderShapeEnums), 1, reinterpret_cast<const hkClassMember*>(hkCylinderShape::Members), 5, HK_NULL);
