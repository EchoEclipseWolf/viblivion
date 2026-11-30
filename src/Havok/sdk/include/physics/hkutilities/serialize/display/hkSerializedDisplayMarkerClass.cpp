// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkSerializedDisplayMarkerClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkutilities/serialize/display/hkSerializedDisplayMarker.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkSerializedDisplayMarker::hkSerializedDisplayMarker(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00926E40 XB1.2.1 ? PC1.2 0x0077F130 PC1.1 0x008139C0 PC1.0 0x00813920 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkSerializedDisplayMarker, hkSerializedDisplayMarker, hkSerializedDisplayMarker)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkSerializedDisplayMarker, hkSerializedDisplayMarker, hkSerializedDisplayMarker)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A152F0 XB1.2.1 ? PC1.2 0x00A03470 PC1.1 0x009ED210 PC1.0 0x009DBBC0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkSerializedDisplayMarker, finishLoadedObjecthkSerializedDisplayMarker, getVtablehkSerializedDisplayMarker());

extern const hkClass hkReferencedObjectClass;
extern const hkClass hkSerializedDisplayMarkerClass;

static const hkInternalClassMember hkSerializedDisplayMarkerClass_Members[] =
{
	{ "transform", HK_NULL, HK_NULL, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A143A0 XB1.2.1 0x82A13200 PC1.2 0x00A02520 PC1.1 0x009EC2C0 PC1.0 0x009DAC70 XB1.0 ?.
const hkClass hkSerializedDisplayMarkerClass("hkSerializedDisplayMarker", &hkReferencedObjectClass, 0x50, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkSerializedDisplayMarkerClass_Members), 1, HK_NULL);

// FUNCTION PC1.2.1 0x00926E10 XB1.2.1 ? PC1.2 0x0077F100 PC1.1 0x00813990 PC1.0 0x008138F0 XB1.0 ?.
