// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkAabbPhantomClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseHandle.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/Phantom/hkAabbPhantom.h>
#include <hkinternal/collide/agent3/machine/nn/hkLinkedCollidable.h>
#include <new>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkAabbPhantom::hkAabbPhantom(hkFinishLoadedObjectFlag flag) : hkPhantom(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008CDC60 XB1.2.1 ? PC1.2 0x00725F30 PC1.1 0x0079EDE0 PC1.0 0x0079F040 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkAabbPhantom, hkAabbPhantom, hkAabbPhantom)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkAabbPhantom, hkAabbPhantom, hkAabbPhantom)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12A30 XB1.2.1 ? PC1.2 0x00A00BB0 PC1.1 0x009E4880 PC1.0 0x009D3250 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkAabbPhantom, finishLoadedObjecthkAabbPhantom, getVtablehkAabbPhantom());

extern const hkClass hkAabbClass;
extern const hkClass hkCollidableClass;
extern const hkClass hkPhantomClass;
extern const hkClass hkAabbPhantomClass;

const hkInternalClassMember hkAabbPhantom::Members[] =
{
	{ "aabb", &hkAabbClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x70 },
	{ "overlappingCollidables", &hkCollidableClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, 0x90 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14CA0 XB1.2.1 0x82A14540 PC1.2 0x00A02E20 PC1.1 0x009ECBC0 PC1.0 0x009DB570 XB1.0 ?.
const hkClass hkAabbPhantomClass("hkAabbPhantom", &hkPhantomClass, 0xA0, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkAabbPhantom::Members), 2, HK_NULL);

// FUNCTION PC1.2.1 0x008CDC30 XB1.2.1 0x827E3560 PC1.2 0x00725F00 PC1.1 0x0079EDB0 PC1.0 0x0079F010 XB1.0 ?.
