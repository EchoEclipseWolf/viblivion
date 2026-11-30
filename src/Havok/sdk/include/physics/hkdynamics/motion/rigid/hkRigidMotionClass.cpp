// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkRigidMotionClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>

extern const hkClass hkMotionClass;
extern const hkClass hkMotionStateClass;
extern const hkClass hkRigidMotionClass;

const hkInternalClassMember hkRigidMotion::Members[] =
{
	{ "motionState", &hkMotionStateClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "massInv", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0xC0 },
	{ "particleMinInertiaDiagInv", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0xC4 },
	{ "linearDamping", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0xC8 },
	{ "angularDamping", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0xCC },
	{ "linearVelocity", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0xD0 },
	{ "angularVelocity", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0xE0 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15C90 XB1.2.1 0x82A15F18 PC1.2 0x00A03E10 PC1.1 0x009EDBD0 PC1.0 0x009DC580 XB1.0 ?.
const hkClass hkRigidMotionClass("hkRigidMotion", &hkMotionClass, 0xF0, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkRigidMotion::Members), 7, HK_NULL);
