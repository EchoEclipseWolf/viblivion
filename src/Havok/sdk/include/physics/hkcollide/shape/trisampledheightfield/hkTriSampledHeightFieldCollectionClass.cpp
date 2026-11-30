// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkTriSampledHeightFieldCollectionClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/trisampledheightfield/hkTriSampledHeightFieldCollection.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkTriSampledHeightFieldCollection::hkTriSampledHeightFieldCollection(hkFinishLoadedObjectFlag flag) : hkShapeCollection()
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008F0BA0 XB1.2.1 ? PC1.2 0x00748DD0 PC1.1 0x007D75F0 PC1.0 0x007D75B0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkTriSampledHeightFieldCollection, hkTriSampledHeightFieldCollection, hkTriSampledHeightFieldCollection)

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008F0BC0 XB1.2.1 ? PC1.2 0x00748DF0 PC1.1 0x007D7610 PC1.0 0x007D75D0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkTriSampledHeightFieldCollection, hkTriSampledHeightFieldCollection, hkTriSampledHeightFieldCollection)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13110 XB1.2.1 ? PC1.2 0x00A01290 PC1.1 0x009E97A0 PC1.0 0x009D8150 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkTriSampledHeightFieldCollection, finishLoadedObjecthkTriSampledHeightFieldCollection, getVtablehkTriSampledHeightFieldCollection());

extern const hkClass hkSampledHeightFieldShapeClass;
extern const hkClass hkShapeCollectionClass;
extern const hkClass hkTriSampledHeightFieldCollectionClass;

const hkInternalClassMember hkTriSampledHeightFieldCollection::Members[] =
{
	{ "heightfield", &hkSampledHeightFieldShapeClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x10 },
	{ "radius", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x14 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14D00 XB1.2.1 0x82A14610 PC1.2 0x00A02E80 PC1.1 0x009ECC20 PC1.0 0x009DB5D0 XB1.0 ?.
const hkClass hkTriSampledHeightFieldCollectionClass("hkTriSampledHeightFieldCollection", &hkShapeCollectionClass, 0x18, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkTriSampledHeightFieldCollection::Members), 2, HK_NULL);
