// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkSerializedDisplayMarkerListClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkutilities/serialize/display/hkSerializedDisplayMarkerList.h>
#include <hkutilities/serialize/display/hkSerializedDisplayRbTransforms.h>
#include <new>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkSerializedDisplayMarkerList::hkSerializedDisplayMarkerList(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_markers(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00926D40 XB1.2.1 ? PC1.2 0x0077F030 PC1.1 0x008138C0 PC1.0 0x00813820 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkSerializedDisplayMarkerList, hkSerializedDisplayMarkerList, hkSerializedDisplayMarkerList)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkSerializedDisplayMarkerList, hkSerializedDisplayMarkerList, hkSerializedDisplayMarkerList)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A152A0 XB1.2.1 ? PC1.2 0x00A03420 PC1.1 0x009ED1C0 PC1.0 0x009DBB70 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkSerializedDisplayMarkerList, finishLoadedObjecthkSerializedDisplayMarkerList, getVtablehkSerializedDisplayMarkerList());

extern const hkClass hkReferencedObjectClass;
extern const hkClass hkSerializedDisplayMarkerClass;
extern const hkClass hkSerializedDisplayMarkerListClass;

static const hkInternalClassMember hkSerializedDisplayMarkerListClass_Members[] =
{
	{ "markers", &hkSerializedDisplayMarkerClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, 0x8 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14370 XB1.2.1 0x82A13198 PC1.2 0x00A024F0 PC1.1 0x009EC290 PC1.0 0x009DAC40 XB1.0 ?.
const hkClass hkSerializedDisplayMarkerListClass("hkSerializedDisplayMarkerList", &hkReferencedObjectClass, 0x14, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkSerializedDisplayMarkerListClass_Members), 1, HK_NULL);

// FUNCTION PC1.2.1 0x00926D60 XB1.2.1 ? PC1.2 0x0077F050 PC1.1 0x008138E0 PC1.0 0x00813840 XB1.0 ?.

// FUNCTION PC1.2.1 0x00926D10 XB1.2.1 ? PC1.2 0x0077F000 PC1.1 0x00813890 PC1.0 0x008137F0 XB1.0 ?.
inline hkSerializedDisplayRbTransforms::hkSerializedDisplayRbTransforms(hkFinishLoadedObjectFlag f) : hkReferencedObject(f)
{
}
