// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkPhysicsSystemClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/world/hkPhysicsSystem.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkPhysicsSystem::hkPhysicsSystem(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_rigidBodies(flag), m_constraints(flag), m_actions(flag), m_phantoms(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008D9EA0 XB1.2.1 ? PC1.2 0x007320E0 PC1.1 0x007C31A0 PC1.0 0x007C3120 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkPhysicsSystem, hkPhysicsSystem, hkPhysicsSystem)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkPhysicsSystem, hkPhysicsSystem, hkPhysicsSystem)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12B70 XB1.2.1 ? PC1.2 0x00A00CF0 PC1.1 0x009E9350 PC1.0 0x009D7D00 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkPhysicsSystem, finishLoadedObjecthkPhysicsSystem, getVtablehkPhysicsSystem());

extern const hkClass hkActionClass;
extern const hkClass hkConstraintInstanceClass;
extern const hkClass hkPhantomClass;
extern const hkClass hkReferencedObjectClass;
extern const hkClass hkRigidBodyClass;
extern const hkClass hkPhysicsSystemClass;

const hkInternalClassMember hkPhysicsSystem::Members[] =
{
	{ "rigidBodies", &hkRigidBodyClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, 0x8 },
	{ "constraints", &hkConstraintInstanceClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, 0x14 },
	{ "actions", &hkActionClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, 0x20 },
	{ "phantoms", &hkPhantomClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, 0x2C },
	{ "name", HK_NULL, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_CHAR, 0, 0, 0x38 },
	{ "userData", HK_NULL, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, 0, 0x3C },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14970 XB1.2.1 0x82A13E88 PC1.2 0x00A02AF0 PC1.1 0x009EC890 PC1.0 0x009DB240 XB1.0 ?.
const hkClass hkPhysicsSystemClass("hkPhysicsSystem", &hkReferencedObjectClass, 0x40, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkPhysicsSystem::Members), 6, HK_NULL);
