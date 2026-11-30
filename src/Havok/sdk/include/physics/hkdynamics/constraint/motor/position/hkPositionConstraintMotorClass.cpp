// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkPositionConstraintMotorClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/constraint/motor/position/hkPositionConstraintMotor.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x009282A0 XB1.2.1 ? PC1.2 0x007805B0 PC1.1 0x00814DF0 PC1.0 0x00814D50 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkPositionConstraintMotor, hkPositionConstraintMotor, hkPositionConstraintMotor)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkPositionConstraintMotor, hkPositionConstraintMotor, hkPositionConstraintMotor)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15520 XB1.2.1 ? PC1.2 0x00A036A0 PC1.1 0x009ED440 PC1.0 0x009DBDF0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkPositionConstraintMotor, finishLoadedObjecthkPositionConstraintMotor, getVtablehkPositionConstraintMotor());

extern const hkClass hkConstraintMotorClass;
extern const hkClass hkPositionConstraintMotorClass;

static const hkInternalClassMember hkPositionConstraintMotorClass_Members[] =
{
	{ "maxForce", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x8 },
	{ "tau", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0xC },
	{ "damping", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "proportionalRecoveryVelocity", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x14 },
	{ "constantRecoveryVelocity", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x18 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A148E0 XB1.2.1 0x82A13D38 PC1.2 0x00A02A60 PC1.1 0x009EC800 PC1.0 0x009DB1B0 XB1.0 ?.
const hkClass hkPositionConstraintMotorClass("hkPositionConstraintMotor", &hkConstraintMotorClass, 0x1C, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkPositionConstraintMotorClass_Members), 5, HK_NULL);
