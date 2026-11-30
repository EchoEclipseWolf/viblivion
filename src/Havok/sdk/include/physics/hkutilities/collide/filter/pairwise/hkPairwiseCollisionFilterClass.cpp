// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkPairwiseCollisionFilterClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkutilities/collide/filter/pairwise/hkPairwiseCollisionFilter.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x009274D0 XB1.2.1 ? PC1.2 0x0077F810 PC1.1 0x00814080 PC1.0 0x00813FE0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkPairwiseCollisionFilter, hkPairwiseCollisionFilter, hkPairwiseCollisionFilter)

// Name src: TDU map.
// FUNCTION PC1.2.1 0x009274F0 XB1.2.1 ? PC1.2 0x0077F830 PC1.1 0x008140A0 PC1.0 0x00814000 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkPairwiseCollisionFilter, hkPairwiseCollisionFilter, hkPairwiseCollisionFilter)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15390 XB1.2.1 0x82A15210 PC1.2 0x00A03510 PC1.1 0x009ED2B0 PC1.0 0x009DBC60 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkPairwiseCollisionFilter, finishLoadedObjecthkPairwiseCollisionFilter, getVtablehkPairwiseCollisionFilter());

extern const hkClass hkCollisionFilterClass;
extern const hkClass hkEntityClass;
extern const hkClass hkPairwiseCollisionFilterCollisionPairClass;
extern const hkClass hkPairwiseCollisionFilterClass;

static const hkInternalClassMember hkPairwiseCollisionFilterCollisionPairClass_Members[] =
{
	{ "a", &hkEntityClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x0 },
	{ "b", &hkEntityClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x4 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14400 XB1.2.1 0x82A132D0 PC1.2 0x00A02580 PC1.1 0x009EC320 PC1.0 0x009DACD0 XB1.0 ?.
const hkClass hkPairwiseCollisionFilterCollisionPairClass("CollisionPair", HK_NULL, 0x8, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkPairwiseCollisionFilterCollisionPairClass_Members), 2, HK_NULL);

static const hkInternalClassMember hkPairwiseCollisionFilterClass_Members[] =
{
	{ "disabledPairs", &hkPairwiseCollisionFilterCollisionPairClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, 0x1C },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14430 XB1.2.1 0x82A13330 PC1.2 0x00A025B0 PC1.1 0x009EC350 PC1.0 0x009DAD00 XB1.0 ?.
const hkClass hkPairwiseCollisionFilterClass("hkPairwiseCollisionFilter", &hkCollisionFilterClass, 0x28, HK_NULL, 1, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkPairwiseCollisionFilterClass_Members), 1, HK_NULL);
