// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkPointToPathConstraintDataClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/constraint/bilateral/pointtopath/hkPointToPathConstraintData.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkPointToPathConstraintData::hkPointToPathConstraintData(hkFinishLoadedObjectFlag flag) : hkConstraintData(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x009285C0 XB1.2.1 ? PC1.2 0x00780930 PC1.1 0x00815130 PC1.0 0x008150F0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkPointToPathConstraintData, hkPointToPathConstraintData, hkPointToPathConstraintData)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkPointToPathConstraintData, hkPointToPathConstraintData, hkPointToPathConstraintData)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A155C0 XB1.2.1 ? PC1.2 0x00A03740 PC1.1 0x009ED4E0 PC1.0 0x009DBE90 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkPointToPathConstraintData, finishLoadedObjecthkPointToPathConstraintData, getVtablehkPointToPathConstraintData());

extern const hkClass hkConstraintDataClass;
extern const hkClass hkParametricCurveClass;
extern const hkClass hkPointToPathConstraintDataClass;
extern const hkInternalClassEnum hkPointToPathConstraintDataEnums[];

static const hkInternalClassEnumItem hkPointToPathConstraintDataOrientationConstraintTypeEnumItems[] =
{
	{ 0, "CONSTRAIN_ORIENTATION_INVALID" },
	{ 1, "CONSTRAIN_ORIENTATION_NONE" },
	{ 2, "CONSTRAIN_ORIENTATION_ALLOW_SPIN" },
	{ 3, "CONSTRAIN_ORIENTATION_TO_PATH" },
	{ 4, "CONSTRAIN_ORIENTATION_MAX_ID" },
};
extern const hkInternalClassEnum hkPointToPathConstraintDataEnums[];
const hkInternalClassEnum hkPointToPathConstraintDataEnums[] =
{
	{ "OrientationConstraintType", hkPointToPathConstraintDataOrientationConstraintTypeEnumItems, 5 },
};
// GLOBAL PC1.2.1 0x00B30448 XB1.2.1 ? PC1.2 0x00B26258 PC1.1 0x00AE7318 PC1.0 0x00AD1D08 XB1.0 ?. Name src: OR PDB
extern const hkClassEnum* hkPointToPathConstraintDataOrientationConstraintTypeEnum = reinterpret_cast<const hkClassEnum*>(&hkPointToPathConstraintDataEnums[0]);
const hkInternalClassMember hkPointToPathConstraintData::Members[] =
{
	{ "path", &hkParametricCurveClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0xC },
	{ "maxFrictionForce", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "angularConstrainedDOF", HK_NULL, hkPointToPathConstraintDataOrientationConstraintTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_VOID, 0, 8, 0x14 },
	{ "transform_OS_KS", HK_NULL, HK_NULL, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 2, 0, 0x20 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14940 XB1.2.1 0x82A13E20 PC1.2 0x00A02AC0 PC1.1 0x009EC860 PC1.0 0x009DB210 XB1.0 ?.
const hkClass hkPointToPathConstraintDataClass("hkPointToPathConstraintData", &hkConstraintDataClass, 0xA0, HK_NULL, 0, reinterpret_cast<const hkClassEnum*>(hkPointToPathConstraintDataEnums), 1, reinterpret_cast<const hkClassMember*>(hkPointToPathConstraintData::Members), 4, HK_NULL);
