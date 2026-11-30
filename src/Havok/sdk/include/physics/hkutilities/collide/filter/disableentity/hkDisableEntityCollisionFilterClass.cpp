// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkDisableEntityCollisionFilterClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkutilities/collide/filter/disableentity/hkDisableEntityCollisionFilter.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00927C00 XB1.2.1 ? PC1.2 0x0077FF40 PC1.1 0x00814750 PC1.0 0x008146E0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkDisableEntityCollisionFilter, hkDisableEntityCollisionFilter, hkDisableEntityCollisionFilter)

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00927C20 XB1.2.1 ? PC1.2 0x0077FF60 PC1.1 0x00814770 PC1.0 0x00814700 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkDisableEntityCollisionFilter, hkDisableEntityCollisionFilter, hkDisableEntityCollisionFilter)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15410 XB1.2.1 0x82A152C0 PC1.2 0x00A03590 PC1.1 0x009ED330 PC1.0 0x009DBCE0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkDisableEntityCollisionFilter, finishLoadedObjecthkDisableEntityCollisionFilter, getVtablehkDisableEntityCollisionFilter());

extern const hkClass hkCollisionFilterClass;
extern const hkClass hkEntityClass;
extern const hkClass hkDisableEntityCollisionFilterClass;

static const hkInternalClassMember hkDisableEntityCollisionFilterClass_Members[] =
{
	{ "disabledEntities", &hkEntityClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, 0x1C },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A144F0 XB1.2.1 0x82A134C8 PC1.2 0x00A02670 PC1.1 0x009EC410 PC1.0 0x009DADC0 XB1.0 ?.
const hkClass hkDisableEntityCollisionFilterClass("hkDisableEntityCollisionFilter", &hkCollisionFilterClass, 0x28, HK_NULL, 1, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkDisableEntityCollisionFilterClass_Members), 1, HK_NULL);
