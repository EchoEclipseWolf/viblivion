// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkCachingShapePhantomClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseHandle.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/Phantom/hkCachingShapePhantom.h>
#include <hkinternal/collide/agent3/machine/nn/hkLinkedCollidable.h>
#include <new>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkCachingShapePhantom::hkCachingShapePhantom(hkFinishLoadedObjectFlag flag) : hkShapePhantom(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0090FA00 XB1.2.1 ? PC1.2 0x00767C80 PC1.1 0x00801930 PC1.0 0x008017B0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkCachingShapePhantom, hkCachingShapePhantom, hkCachingShapePhantom)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkCachingShapePhantom, hkCachingShapePhantom, hkCachingShapePhantom)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A134C0 XB1.2.1 ? PC1.2 0x00A01640 PC1.1 0x009EAC50 PC1.0 0x009D9600 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkCachingShapePhantom, finishLoadedObjecthkCachingShapePhantom, getVtablehkCachingShapePhantom());

extern const hkClass hkShapePhantomClass;
extern const hkClass hkCachingShapePhantomClass;

const hkInternalClassMember hkCachingShapePhantom::Members[] =
{
	{ "collisionDetails", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_ARRAY, 0, 0, 0x120 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14BE0 XB1.2.1 0x82A143A0 PC1.2 0x00A02D60 PC1.1 0x009ECB00 PC1.0 0x009DB4B0 XB1.0 ?.
const hkClass hkCachingShapePhantomClass("hkCachingShapePhantom", &hkShapePhantomClass, 0x130, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkCachingShapePhantom::Members), 1, HK_NULL);

// FUNCTION PC1.2.1 0x0090F9D0 XB1.2.1 0x82832F80 PC1.2 0x00767C50 PC1.1 0x00801900 PC1.0 0x00801780 XB1.0 ?.
