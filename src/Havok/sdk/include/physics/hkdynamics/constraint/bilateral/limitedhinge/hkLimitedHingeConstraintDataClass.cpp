// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkLimitedHingeConstraintDataClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/constraint/bilateral/limitedhinge/hkLimitedHingeConstraintData.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008B2370 XB1.2.1 ? PC1.2 0x0070A790 PC1.1 0x00759B70 PC1.0 0x00759B50 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkLimitedHingeConstraintData, hkLimitedHingeConstraintData, hkLimitedHingeConstraintData)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkLimitedHingeConstraintData, hkLimitedHingeConstraintData, hkLimitedHingeConstraintData)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12540 XB1.2.1 ? PC1.2 0x00A006C0 PC1.1 0x009DDC00 PC1.0 0x009CC5B0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkLimitedHingeConstraintData, finishLoadedObjecthkLimitedHingeConstraintData, getVtablehkLimitedHingeConstraintData());

extern const hkClass hkConstraintDataClass;
extern const hkClass hkLimitedHingeConstraintDataConstraintBasisAClass;
extern const hkClass hkLimitedHingeConstraintDataConstraintBasisBClass;
extern const hkClass hkLimitedHingeConstraintDataClass;

const hkInternalClassMember hkLimitedHingeConstraintData::ConstraintBasisA::Members[] =
{
	{ "pivot", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "axle", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "perpToAxle1", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "perpToAxle2", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x30 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14A00 XB1.2.1 0x82A13FC0 PC1.2 0x00A02B80 PC1.1 0x009EC920 PC1.0 0x009DB2D0 XB1.0 ?.
const hkClass hkLimitedHingeConstraintDataConstraintBasisAClass("ConstraintBasisA", HK_NULL, 0x40, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkLimitedHingeConstraintData::ConstraintBasisA::Members), 4, HK_NULL);

const hkInternalClassMember hkLimitedHingeConstraintData::ConstraintBasisB::Members[] =
{
	{ "pivot", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "axle", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "perp2FreeAxis", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14A30 XB1.2.1 0x82A14020 PC1.2 0x00A02BB0 PC1.1 0x009EC950 PC1.0 0x009DB300 XB1.0 ?.
const hkClass hkLimitedHingeConstraintDataConstraintBasisBClass("ConstraintBasisB", HK_NULL, 0x30, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkLimitedHingeConstraintData::ConstraintBasisB::Members), 3, HK_NULL);

const hkInternalClassMember hkLimitedHingeConstraintData::Members[] =
{
	{ "minAngle", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0xC },
	{ "maxAngle", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "maxFrictionTorque", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x14 },
	{ "basisA", &hkLimitedHingeConstraintDataConstraintBasisAClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "basisB", &hkLimitedHingeConstraintDataConstraintBasisBClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x60 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14A60 XB1.2.1 0x82A14080 PC1.2 0x00A02BE0 PC1.1 0x009EC980 PC1.0 0x009DB330 XB1.0 ?.
const hkClass hkLimitedHingeConstraintDataClass("hkLimitedHingeConstraintData", &hkConstraintDataClass, 0x90, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkLimitedHingeConstraintData::Members), 5, HK_NULL);
