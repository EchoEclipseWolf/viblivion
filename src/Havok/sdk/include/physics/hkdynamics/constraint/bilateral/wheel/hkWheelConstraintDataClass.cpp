// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkWheelConstraintDataClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/constraint/bilateral/wheel/hkWheelConstraintData.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkWheelConstraintData::hkWheelConstraintData(hkFinishLoadedObjectFlag flag) : hkConstraintData(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00910730 XB1.2.1 ? PC1.2 0x007689C0 PC1.1 0x00802670 PC1.0 0x00802500 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkWheelConstraintData, hkWheelConstraintData, hkWheelConstraintData)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkWheelConstraintData, hkWheelConstraintData, hkWheelConstraintData)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13700 XB1.2.1 ? PC1.2 0x00A01880 PC1.1 0x009EAE90 PC1.0 0x009D9840 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkWheelConstraintData, finishLoadedObjecthkWheelConstraintData, getVtablehkWheelConstraintData());

extern const hkClass hkConstraintDataClass;
extern const hkClass hkWheelConstraintDataConstraintBasisAClass;
extern const hkClass hkWheelConstraintDataConstraintBasisBClass;
extern const hkClass hkWheelConstraintDataClass;

const hkInternalClassMember hkWheelConstraintData::ConstraintBasisA::Members[] =
{
	{ "pivot", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "axle", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A145E0 XB1.2.1 0x82A136F8 PC1.2 0x00A02760 PC1.1 0x009EC500 PC1.0 0x009DAEB0 XB1.0 ?.
const hkClass hkWheelConstraintDataConstraintBasisAClass("ConstraintBasisA", HK_NULL, 0x20, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkWheelConstraintData::ConstraintBasisA::Members), 2, HK_NULL);

const hkInternalClassMember hkWheelConstraintData::ConstraintBasisB::Members[] =
{
	{ "pivot", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "steeringAxis", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "perpToSteeringAxis", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "suspensionAxis", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x30 },
	{ "perpToSuspensionAxis", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x40 },
	{ "referenceAxle", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x50 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14610 XB1.2.1 0x82A13758 PC1.2 0x00A02790 PC1.1 0x009EC530 PC1.0 0x009DAEE0 XB1.0 ?.
const hkClass hkWheelConstraintDataConstraintBasisBClass("ConstraintBasisB", HK_NULL, 0x60, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkWheelConstraintData::ConstraintBasisB::Members), 6, HK_NULL);

const hkInternalClassMember hkWheelConstraintData::Members[] =
{
	{ "basisA", &hkWheelConstraintDataConstraintBasisAClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "basisB", &hkWheelConstraintDataConstraintBasisBClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x30 },
	{ "suspensionMinLimit", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x90 },
	{ "suspensionMaxLimit", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x94 },
	{ "suspensionStrength", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x98 },
	{ "suspensionDamping", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x9C },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14640 XB1.2.1 0x82A137B8 PC1.2 0x00A027C0 PC1.1 0x009EC560 PC1.0 0x009DAF10 XB1.0 ?.
const hkClass hkWheelConstraintDataClass("hkWheelConstraintData", &hkConstraintDataClass, 0xA0, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkWheelConstraintData::Members), 6, HK_NULL);
