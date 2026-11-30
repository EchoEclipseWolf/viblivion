// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkPointToPlaneConstraintDataClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/constraint/bilateral/pointtoplane/hkPointToPlaneConstraintData.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkPointToPlaneConstraintData::hkPointToPlaneConstraintData(hkFinishLoadedObjectFlag flag) : hkConstraintData(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00928460 XB1.2.1 ? PC1.2 0x007807A0 PC1.1 0x00814FD0 PC1.0 0x00814F40 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkPointToPlaneConstraintData, hkPointToPlaneConstraintData, hkPointToPlaneConstraintData)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkPointToPlaneConstraintData, hkPointToPlaneConstraintData, hkPointToPlaneConstraintData)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15570 XB1.2.1 ? PC1.2 0x00A036F0 PC1.1 0x009ED490 PC1.0 0x009DBE40 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkPointToPlaneConstraintData, finishLoadedObjecthkPointToPlaneConstraintData, getVtablehkPointToPlaneConstraintData());

extern const hkClass hkConstraintDataClass;
extern const hkClass hkPointToPlaneConstraintDataClass;

static const hkInternalClassMember hkPointToPlaneConstraintDataClass_Members[] =
{
	{ "pivotInA", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "pivotInB", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "planeNormalA", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x30 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14910 XB1.2.1 0x82A13DA0 PC1.2 0x00A02A90 PC1.1 0x009EC830 PC1.0 0x009DB1E0 XB1.0 ?.
const hkClass hkPointToPlaneConstraintDataClass("hkPointToPlaneConstraintData", &hkConstraintDataClass, 0x40, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkPointToPlaneConstraintDataClass_Members), 3, HK_NULL);
