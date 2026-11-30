// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkPrismaticConstraintDataClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/constraint/bilateral/prismatic/hkPrismaticConstraintData.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkPrismaticConstraintData::hkPrismaticConstraintData(hkFinishLoadedObjectFlag flag) : hkConstraintData(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00911980 XB1.2.1 ? PC1.2 0x00769BE0 PC1.1 0x00803840 PC1.0 0x00803700 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkPrismaticConstraintData, hkPrismaticConstraintData, hkPrismaticConstraintData)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkPrismaticConstraintData, hkPrismaticConstraintData, hkPrismaticConstraintData)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13810 XB1.2.1 ? PC1.2 0x00A01990 PC1.1 0x009EAFA0 PC1.0 0x009D9950 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkPrismaticConstraintData, finishLoadedObjecthkPrismaticConstraintData, getVtablehkPrismaticConstraintData());

extern const hkClass hkConstraintDataClass;
extern const hkClass hkConstraintMotorClass;
extern const hkClass hkPrismaticConstraintDataConstraintBasisAClass;
extern const hkClass hkPrismaticConstraintDataConstraintBasisBClass;
extern const hkClass hkPrismaticConstraintDataClass;

const hkInternalClassMember hkPrismaticConstraintData::ConstraintBasisA::Members[] =
{
	{ "pivot", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "shaft", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "BtoAoffsetRotation", HK_NULL, HK_NULL, hkClassMember::TYPE_ROTATION, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14820 XB1.2.1 0x82A13BA8 PC1.2 0x00A029A0 PC1.1 0x009EC740 PC1.0 0x009DB0F0 XB1.0 ?.
const hkClass hkPrismaticConstraintDataConstraintBasisAClass("ConstraintBasisA", HK_NULL, 0x50, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkPrismaticConstraintData::ConstraintBasisA::Members), 3, HK_NULL);

const hkInternalClassMember hkPrismaticConstraintData::ConstraintBasisB::Members[] =
{
	{ "pivot", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "shaft", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "perpToShaft", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14850 XB1.2.1 0x82A13C08 PC1.2 0x00A029D0 PC1.1 0x009EC770 PC1.0 0x009DB120 XB1.0 ?.
const hkClass hkPrismaticConstraintDataConstraintBasisBClass("ConstraintBasisB", HK_NULL, 0x30, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkPrismaticConstraintData::ConstraintBasisB::Members), 3, HK_NULL);

const hkInternalClassMember hkPrismaticConstraintData::Members[] =
{
	{ "motor", &hkConstraintMotorClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0xC },
	{ "basisA", &hkPrismaticConstraintDataConstraintBasisAClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "basisB", &hkPrismaticConstraintDataConstraintBasisBClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x60 },
	{ "minLimit", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x90 },
	{ "maxLimit", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x94 },
	{ "maxFrictionForce", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x98 },
	{ "motorTargetPosition", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x9C },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14880 XB1.2.1 0x82A13C68 PC1.2 0x00A02A00 PC1.1 0x009EC7A0 PC1.0 0x009DB150 XB1.0 ?.
const hkClass hkPrismaticConstraintDataClass("hkPrismaticConstraintData", &hkConstraintDataClass, 0xA0, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkPrismaticConstraintData::Members), 7, HK_NULL);
