// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkGroupFilterClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/filter/group/hkGroupFilter.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkGroupFilter::hkGroupFilter(hkFinishLoadedObjectFlag flag) : hkCollisionFilter(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0092A540 XB1.2.1 ? PC1.2 0x00782870 PC1.1 0x00817070 PC1.0 0x00817030 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkGroupFilter, hkGroupFilter, hkGroupFilter)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkGroupFilter, hkGroupFilter, hkGroupFilter)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15730 XB1.2.1 ? PC1.2 0x00A038B0 PC1.1 0x009ED650 PC1.0 0x009DC000 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkGroupFilter, finishLoadedObjecthkGroupFilter, getVtablehkGroupFilter());

extern const hkClass hkCollisionFilterClass;
extern const hkClass hkGroupFilterClass;

const hkInternalClassMember hkGroupFilter::Members[] =
{
	{ "nextFreeSystemGroup", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x18 },
	{ "collisionLookupTable", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 32, 0, 0x1C },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14FA0 XB1.2.1 0x82A14B98 PC1.2 0x00A03120 PC1.1 0x009ECEC0 PC1.0 0x009DB870 XB1.0 ?.
const hkClass hkGroupFilterClass("hkGroupFilter", &hkCollisionFilterClass, 0x9C, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkGroupFilter::Members), 2, HK_NULL);
