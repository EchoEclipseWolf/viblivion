// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkHingeConstraintDataClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/constraint/bilateral/hinge/hkHingeConstraintData.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkHingeConstraintData::hkHingeConstraintData(hkFinishLoadedObjectFlag flag) : hkConstraintData(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00913850 XB1.2.1 ? PC1.2 0x0076BB30 PC1.1 0x00805740 PC1.0 0x00805610 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkHingeConstraintData, hkHingeConstraintData, hkHingeConstraintData)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkHingeConstraintData, hkHingeConstraintData, hkHingeConstraintData)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A138E0 XB1.2.1 ? PC1.2 0x00A01A60 PC1.1 0x009EB070 PC1.0 0x009D9A20 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkHingeConstraintData, finishLoadedObjecthkHingeConstraintData, getVtablehkHingeConstraintData());

extern const hkClass hkConstraintDataClass;
extern const hkClass hkHingeConstraintDataConstraintBasisAClass;
extern const hkClass hkHingeConstraintDataConstraintBasisBClass;
extern const hkClass hkHingeConstraintDataClass;

const hkInternalClassMember hkHingeConstraintData::ConstraintBasisA::Members[] =
{
	{ "pivot", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "perpToAxle1", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "perpToAxle2", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14AC0 XB1.2.1 0x82A14150 PC1.2 0x00A02C40 PC1.1 0x009EC9E0 PC1.0 0x009DB390 XB1.0 ?.
const hkClass hkHingeConstraintDataConstraintBasisAClass("ConstraintBasisA", HK_NULL, 0x30, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkHingeConstraintData::ConstraintBasisA::Members), 3, HK_NULL);

const hkInternalClassMember hkHingeConstraintData::ConstraintBasisB::Members[] =
{
	{ "pivot", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "axle", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14AF0 XB1.2.1 0x82A141B0 PC1.2 0x00A02C70 PC1.1 0x009ECA10 PC1.0 0x009DB3C0 XB1.0 ?.
const hkClass hkHingeConstraintDataConstraintBasisBClass("ConstraintBasisB", HK_NULL, 0x20, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkHingeConstraintData::ConstraintBasisB::Members), 2, HK_NULL);

const hkInternalClassMember hkHingeConstraintData::Members[] =
{
	{ "basisA", &hkHingeConstraintDataConstraintBasisAClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "basisB", &hkHingeConstraintDataConstraintBasisBClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x40 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14B20 XB1.2.1 0x82A14210 PC1.2 0x00A02CA0 PC1.1 0x009ECA40 PC1.0 0x009DB3F0 XB1.0 ?.
const hkClass hkHingeConstraintDataClass("hkHingeConstraintData", &hkConstraintDataClass, 0x60, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkHingeConstraintData::Members), 2, HK_NULL);
