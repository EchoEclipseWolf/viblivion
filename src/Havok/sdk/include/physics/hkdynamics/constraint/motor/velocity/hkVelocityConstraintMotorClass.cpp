// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkVelocityConstraintMotorClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/constraint/motor/velocity/hkVelocityConstraintMotor.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x009280A0 XB1.2.1 ? PC1.2 0x007803E0 PC1.1 0x00814BF0 PC1.0 0x00814B80 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkVelocityConstraintMotor, hkVelocityConstraintMotor, hkVelocityConstraintMotor)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkVelocityConstraintMotor, hkVelocityConstraintMotor, hkVelocityConstraintMotor)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15480 XB1.2.1 ? PC1.2 0x00A03600 PC1.1 0x009ED3A0 PC1.0 0x009DBD50 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkVelocityConstraintMotor, finishLoadedObjecthkVelocityConstraintMotor, getVtablehkVelocityConstraintMotor());

extern const hkClass hkConstraintMotorClass;
extern const hkClass hkVelocityConstraintMotorClass;

static const hkInternalClassMember hkVelocityConstraintMotorClass_Members[] =
{
	{ "tau", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x8 },
	{ "velocityTarget", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0xC },
	{ "maxPosForce", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "maxNegForce", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x14 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14670 XB1.2.1 0x82A13820 PC1.2 0x00A027F0 PC1.1 0x009EC590 PC1.0 0x009DAF40 XB1.0 ?.
const hkClass hkVelocityConstraintMotorClass("hkVelocityConstraintMotor", &hkConstraintMotorClass, 0x18, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkVelocityConstraintMotorClass_Members), 4, HK_NULL);
