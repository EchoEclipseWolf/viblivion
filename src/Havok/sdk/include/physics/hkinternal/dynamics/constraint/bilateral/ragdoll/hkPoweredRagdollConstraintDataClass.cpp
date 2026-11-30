// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkPoweredRagdollConstraintDataClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkinternal/dynamics/constraint/bilateral/ragdoll/hkPoweredRagdollConstraintData.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkPoweredRagdollConstraintData::hkPoweredRagdollConstraintData(hkFinishLoadedObjectFlag flag) : hkRagdollConstraintData(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00924F20 XB1.2.1 0x8284C528 PC1.2 0x0077D210 PC1.1 0x00812C80 PC1.0 0x00812BD0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkPoweredRagdollConstraintData, hkPoweredRagdollConstraintData, hkPoweredRagdollConstraintData)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkPoweredRagdollConstraintData, hkPoweredRagdollConstraintData, hkPoweredRagdollConstraintData)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13DC0 XB1.2.1 0x82A12628 PC1.2 0x00A01F40 PC1.1 0x009EBCE0 PC1.0 0x009DA690 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkPoweredRagdollConstraintData, finishLoadedObjecthkPoweredRagdollConstraintData, getVtablehkPoweredRagdollConstraintData());

extern const hkClass hkConstraintMotorClass;
extern const hkClass hkRagdollConstraintDataClass;
extern const hkClass hkPoweredRagdollConstraintDataClass;

const hkInternalClassMember hkPoweredRagdollConstraintData::Members[] =
{
	{ "motorsActive", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x90 },
	{ "targetFrameAinB", HK_NULL, HK_NULL, hkClassMember::TYPE_MATRIX3, hkClassMember::TYPE_VOID, 0, 0, 0xA0 },
	{ "twistMotor", &hkConstraintMotorClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0xD0 },
	{ "coneMotor", &hkConstraintMotorClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0xD4 },
	{ "planeMotor", &hkConstraintMotorClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0xD8 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14250 XB1.2.1 0x82A12F38 PC1.2 0x00A023D0 PC1.1 0x009EC170 PC1.0 0x009DAB20 XB1.0 ?.
const hkClass hkPoweredRagdollConstraintDataClass("hkPoweredRagdollConstraintData", &hkRagdollConstraintDataClass, 0xE0, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkPoweredRagdollConstraintData::Members), 5, HK_NULL);
