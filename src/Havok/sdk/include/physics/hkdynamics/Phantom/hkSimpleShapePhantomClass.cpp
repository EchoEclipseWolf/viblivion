// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkSimpleShapePhantomClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseHandle.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/Phantom/hkSimpleShapePhantom.h>
#include <hkinternal/collide/agent3/machine/nn/hkLinkedCollidable.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkSimpleShapePhantom::hkSimpleShapePhantom(hkFinishLoadedObjectFlag flag) : hkShapePhantom(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008ED360 XB1.2.1 ? PC1.2 0x00745560 PC1.1 0x007D3C00 PC1.0 0x007D3BC0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkSimpleShapePhantom, hkSimpleShapePhantom, hkSimpleShapePhantom)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkSimpleShapePhantom, hkSimpleShapePhantom, hkSimpleShapePhantom)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13010 XB1.2.1 ? PC1.2 0x00A01190 PC1.1 0x009E96A0 PC1.0 0x009D8050 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkSimpleShapePhantom, finishLoadedObjecthkSimpleShapePhantom, getVtablehkSimpleShapePhantom());

extern const hkClass hkShapePhantomClass;
extern const hkClass hkSimpleShapePhantomClass;

const hkInternalClassMember hkSimpleShapePhantom::Members[] =
{
	{ "collisionDetails", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_ARRAY, 0, 0, 0x120 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A147F0 XB1.2.1 0x82A13B40 PC1.2 0x00A02970 PC1.1 0x009EC710 PC1.0 0x009DB0C0 XB1.0 ?.
const hkClass hkSimpleShapePhantomClass("hkSimpleShapePhantom", &hkShapePhantomClass, 0x130, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkSimpleShapePhantom::Members), 1, HK_NULL);
