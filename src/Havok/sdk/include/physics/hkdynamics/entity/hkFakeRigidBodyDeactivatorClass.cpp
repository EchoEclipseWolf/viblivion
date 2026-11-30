// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkFakeRigidBodyDeactivatorClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/entity/hkFakeRigidBodyDeactivator.h>
#include <hkdynamics/motion/rigid/hkFixedRigidMotion.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkFakeRigidBodyDeactivator::hkFakeRigidBodyDeactivator(hkFinishLoadedObjectFlag flag) : hkRigidBodyDeactivator(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008EA010 XB1.2.1 ? PC1.2 0x00742260 PC1.1 0x007D0AB0 PC1.0 0x007D0A70 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkFakeRigidBodyDeactivator, hkFakeRigidBodyDeactivator, hkFakeRigidBodyDeactivator)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkFakeRigidBodyDeactivator, hkFakeRigidBodyDeactivator, hkFakeRigidBodyDeactivator)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12E30 XB1.2.1 ? PC1.2 0x00A00FB0 PC1.1 0x009E94C0 PC1.0 0x009D7E70 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkFakeRigidBodyDeactivator, finishLoadedObjecthkFakeRigidBodyDeactivator, getVtablehkFakeRigidBodyDeactivator());

extern const hkClass hkRigidBodyDeactivatorClass;
extern const hkClass hkFakeRigidBodyDeactivatorClass;

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14BB0 XB1.2.1 0x82A14340 PC1.2 0x00A02D30 PC1.1 0x009ECAD0 PC1.0 0x009DB480 XB1.0 ?.
const hkClass hkFakeRigidBodyDeactivatorClass("hkFakeRigidBodyDeactivator", &hkRigidBodyDeactivatorClass, 0x8, HK_NULL, 0, HK_NULL, 0, HK_NULL, 0, HK_NULL);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008EA030 XB1.2.1 0x828044D0 PC1.2 0x00742280 PC1.1 0x007D0AD0 PC1.0 0x007D0A90 XB1.0 ?.
hkFixedRigidMotion::hkFixedRigidMotion(const hkVector4& position, const hkQuaternion& rotation)
	: hkKeyframedRigidMotion(position, rotation)
{
}

// FUNCTION PC1.2.1 0x008EA0B0 XB1.2.1 ? PC1.2 0x007422F0 PC1.1 0x007D0B40 PC1.0 0x007D0AC0 XB1.0 ?.
