// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkRigidBodyClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/entity/hkRigidBody.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkRigidBody::hkRigidBody(hkFinishLoadedObjectFlag flag) : hkEntity(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008AA2D0 XB1.2.1 ? PC1.2 0x007026E0 PC1.1 0x00751B80 PC1.0 0x00751B90 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkRigidBody, hkRigidBody, hkRigidBody)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkRigidBody, hkRigidBody, hkRigidBody)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A123E0 XB1.2.1 ? PC1.2 0x00A00560 PC1.1 0x009DDA80 PC1.0 0x009CC430 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkRigidBody, finishLoadedObjecthkRigidBody, getVtablehkRigidBody());

extern const hkClass hkEntityClass;
extern const hkClass hkRigidBodyClass;

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13210 XB1.2.1 ? PC1.2 0x00A01390 PC1.1 0x009EA9A0 PC1.0 0x009D9350 XB1.0 ?.
const hkClass hkRigidBodyClass("hkRigidBody", &hkEntityClass, 0xC4, HK_NULL, 0, HK_NULL, 0, HK_NULL, 0, HK_NULL);

// Name src: EXE.
// FUNCTION PC1.2.1 0x008AA2F0 XB1.2.1 ? PC1.2 0x00702700 PC1.1 0x00751BA0 PC1.0 0x00751BB0 XB1.0 ?.
