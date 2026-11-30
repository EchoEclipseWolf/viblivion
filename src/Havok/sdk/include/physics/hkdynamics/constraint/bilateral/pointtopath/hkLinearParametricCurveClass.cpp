// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkLinearParametricCurveClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/constraint/bilateral/pointtopath/hkLinearParametricCurve.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkParametricCurve::hkParametricCurve(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag)
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkLinearParametricCurve::hkLinearParametricCurve(hkFinishLoadedObjectFlag flag) : hkParametricCurve(flag), m_points(flag), m_distance(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00929490 XB1.2.1 ? PC1.2 0x00781800 PC1.1 0x00815FF0 PC1.0 0x00815FC0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkLinearParametricCurve, hkLinearParametricCurve, hkLinearParametricCurve)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkLinearParametricCurve, hkLinearParametricCurve, hkLinearParametricCurve)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15620 XB1.2.1 ? PC1.2 0x00A037A0 PC1.1 0x009ED540 PC1.0 0x009DBEF0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkLinearParametricCurve, finishLoadedObjecthkLinearParametricCurve, getVtablehkLinearParametricCurve());

extern const hkClass hkParametricCurveClass;
extern const hkClass hkLinearParametricCurveClass;

static const hkInternalClassMember hkLinearParametricCurveClass_Members[] =
{
	{ "smoothingFactor", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x8 },
	{ "closedLoop", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0xC },
	{ "dirNotParallelToTangentAlongWholePath", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "points", HK_NULL, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, 0x20 },
	{ "distance", HK_NULL, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, 0x2C },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A149D0 XB1.2.1 0x82A13F58 PC1.2 0x00A02B50 PC1.1 0x009EC8F0 PC1.0 0x009DB2A0 XB1.0 ?.
const hkClass hkLinearParametricCurveClass("hkLinearParametricCurve", &hkParametricCurveClass, 0x40, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkLinearParametricCurveClass_Members), 5, HK_NULL);
