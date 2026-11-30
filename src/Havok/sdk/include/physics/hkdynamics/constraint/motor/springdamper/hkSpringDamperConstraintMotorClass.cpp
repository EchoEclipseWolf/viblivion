// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkSpringDamperConstraintMotorClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/constraint/motor/springdamper/hkSpringDamperConstraintMotor.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00928130 XB1.2.1 ? PC1.2 0x00780470 PC1.1 0x00814CB0 PC1.0 0x00814C10 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkSpringDamperConstraintMotor, hkSpringDamperConstraintMotor, hkSpringDamperConstraintMotor)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkSpringDamperConstraintMotor, hkSpringDamperConstraintMotor, hkSpringDamperConstraintMotor)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A154D0 XB1.2.1 ? PC1.2 0x00A03650 PC1.1 0x009ED3F0 PC1.0 0x009DBDA0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkSpringDamperConstraintMotor, finishLoadedObjecthkSpringDamperConstraintMotor, getVtablehkSpringDamperConstraintMotor());

extern const hkClass hkConstraintMotorClass;
extern const hkClass hkSpringDamperConstraintMotorClass;

static const hkInternalClassMember hkSpringDamperConstraintMotorClass_Members[] =
{
	{ "springConstant", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x8 },
	{ "springDamping", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0xC },
	{ "maxPosForce", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "maxNegForce", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x14 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14730 XB1.2.1 0x82A139B0 PC1.2 0x00A028B0 PC1.1 0x009EC650 PC1.0 0x009DB000 XB1.0 ?.
const hkClass hkSpringDamperConstraintMotorClass("hkSpringDamperConstraintMotor", &hkConstraintMotorClass, 0x18, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkSpringDamperConstraintMotorClass_Members), 4, HK_NULL);
