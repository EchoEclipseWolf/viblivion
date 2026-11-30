// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkSpatialRigidBodyDeactivatorClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/entity/hkSpatialRigidBodyDeactivator.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkSpatialRigidBodyDeactivator::hkSpatialRigidBodyDeactivator(hkFinishLoadedObjectFlag flag) : hkRigidBodyDeactivator(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008E92C0 XB1.2.1 ? PC1.2 0x007414D0 PC1.1 0x007B6A20 PC1.0 0x007B6970 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkSpatialRigidBodyDeactivator, hkSpatialRigidBodyDeactivator, hkSpatialRigidBodyDeactivator)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkSpatialRigidBodyDeactivator, hkSpatialRigidBodyDeactivator, hkSpatialRigidBodyDeactivator)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12D10 XB1.2.1 ? PC1.2 0x00A00E90 PC1.1 0x009E9130 PC1.0 0x009D7AE0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkSpatialRigidBodyDeactivator, finishLoadedObjecthkSpatialRigidBodyDeactivator, getVtablehkSpatialRigidBodyDeactivator());

extern const hkClass hkRigidBodyDeactivatorClass;
extern const hkClass hkSpatialRigidBodyDeactivatorSampleClass;
extern const hkClass hkSpatialRigidBodyDeactivatorClass;

const hkInternalClassMember hkSpatialRigidBodyDeactivator::Sample::Members[] =
{
	{ "refPosition", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "refRotation", HK_NULL, HK_NULL, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14790 XB1.2.1 0x82A13A78 PC1.2 0x00A02910 PC1.1 0x009EC6B0 PC1.0 0x009DB060 XB1.0 ?.
const hkClass hkSpatialRigidBodyDeactivatorSampleClass("Sample", HK_NULL, 0x20, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkSpatialRigidBodyDeactivator::Sample::Members), 2, HK_NULL);

const hkInternalClassMember hkSpatialRigidBodyDeactivator::Members[] =
{
	{ "highFrequencySample", &hkSpatialRigidBodyDeactivatorSampleClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "lowFrequencySample", &hkSpatialRigidBodyDeactivatorSampleClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x30 },
	{ "radiusSqrd", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x50 },
	{ "minHighFrequencyTranslation", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x54 },
	{ "minHighFrequencyRotation", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x58 },
	{ "minLowFrequencyTranslation", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x5C },
	{ "minLowFrequencyRotation", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x60 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A147C0 XB1.2.1 0x82A13AD8 PC1.2 0x00A02940 PC1.1 0x009EC6E0 PC1.0 0x009DB090 XB1.0 ?.
const hkClass hkSpatialRigidBodyDeactivatorClass("hkSpatialRigidBodyDeactivator", &hkRigidBodyDeactivatorClass, 0x70, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkSpatialRigidBodyDeactivator::Members), 7, HK_NULL);
