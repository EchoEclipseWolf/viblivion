// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkCollisionFilterListClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/filter/list/hkCollisionFilterList.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0092B0C0 XB1.2.1 ? PC1.2 0x007833F0 PC1.1 0x00817BF0 PC1.0 0x00817BA0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkCollisionFilterList, hkCollisionFilterList, hkCollisionFilterList)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkCollisionFilterList, hkCollisionFilterList, hkCollisionFilterList)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15820 XB1.2.1 ? PC1.2 0x00A039A0 PC1.1 0x009ED740 PC1.0 0x009DC0F0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkCollisionFilterList, finishLoadedObjecthkCollisionFilterList, getVtablehkCollisionFilterList());

extern const hkClass hkCollisionFilterClass;
extern const hkClass hkCollisionFilterListClass;

const hkInternalClassMember hkCollisionFilterList::Members[] =
{
	{ "collisionFilters", &hkCollisionFilterClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, 0x18 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15150 XB1.2.1 0x82A14F30 PC1.2 0x00A032D0 PC1.1 0x009ED070 PC1.0 0x009DBA20 XB1.0 ?.
const hkClass hkCollisionFilterListClass("hkCollisionFilterList", &hkCollisionFilterClass, 0x24, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkCollisionFilterList::Members), 1, HK_NULL);
