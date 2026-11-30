// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkGroupCollisionFilterClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkutilities/collide/filter/h1group/hkGroupCollisionFilter.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkGroupCollisionFilter::hkGroupCollisionFilter(hkFinishLoadedObjectFlag flag) : hkCollisionFilter(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00927A20 XB1.2.1 ? PC1.2 0x0077FD60 PC1.1 0x00814580 PC1.0 0x00814510 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkGroupCollisionFilter, hkGroupCollisionFilter, hkGroupCollisionFilter)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkGroupCollisionFilter, hkGroupCollisionFilter, hkGroupCollisionFilter)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A153B0 XB1.2.1 ? PC1.2 0x00A03530 PC1.1 0x009ED2D0 PC1.0 0x009DBC80 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkGroupCollisionFilter, finishLoadedObjecthkGroupCollisionFilter, getVtablehkGroupCollisionFilter());

extern const hkClass hkCollisionFilterClass;
extern const hkClass hkGroupCollisionFilterClass;

static const hkInternalClassMember hkGroupCollisionFilterClass_Members[] =
{
	{ "noGroupCollisionEnabled", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x18 },
	{ "collisionGroups", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 32, 0, 0x1C },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A144C0 XB1.2.1 0x82A13460 PC1.2 0x00A02640 PC1.1 0x009EC3E0 PC1.0 0x009DAD90 XB1.0 ?.
const hkClass hkGroupCollisionFilterClass("hkGroupCollisionFilter", &hkCollisionFilterClass, 0x9C, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkGroupCollisionFilterClass_Members), 2, HK_NULL);

// FUNCTION PC1.2.1 0x009279D0 XB1.2.1 ? PC1.2 0x0077FD10 PC1.1 F0x006F52C0 PC1.0 0x006F54A0 XB1.0 ?.
// FUNCTION PC1.2.1 0x009279E0 XB1.2.1 ? PC1.2 0x0077FD20 PC1.1 F0x006F52D0 PC1.0 0x006F54B0 XB1.0 ?.
hkGroupCollisionFilter::hkGroupCollisionFilter()
{
}
