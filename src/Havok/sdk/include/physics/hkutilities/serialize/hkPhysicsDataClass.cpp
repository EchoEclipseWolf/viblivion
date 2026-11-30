// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkPhysicsDataClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkutilities/serialize/hkPhysicsData.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkPhysicsData::hkPhysicsData(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_systems(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0090F060 XB1.2.1 ? PC1.2 0x007672E0 PC1.1 0x00800F90 PC1.0 0x00800E00 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkPhysicsData, hkPhysicsData, hkPhysicsData)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkPhysicsData, hkPhysicsData, hkPhysicsData)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13470 XB1.2.1 ? PC1.2 0x00A015F0 PC1.1 0x009EAC00 PC1.0 0x009D95B0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkPhysicsData, finishLoadedObjecthkPhysicsData, getVtablehkPhysicsData());

extern const hkClass hkPhysicsSystemClass;
extern const hkClass hkReferencedObjectClass;
extern const hkClass hkWorldCinfoClass;
extern const hkClass hkPhysicsDataClass;

const hkInternalClassMember hkPhysicsData::Members[] =
{
	{ "worldCinfo", &hkWorldCinfoClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x8 },
	{ "systems", &hkPhysicsSystemClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, 0xC },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A133E0 XB1.2.1 0x82A11AF8 PC1.2 0x00A01560 PC1.1 0x009EAB70 PC1.0 0x009D9520 XB1.0 ?.
const hkClass hkPhysicsDataClass("hkPhysicsData", &hkReferencedObjectClass, 0x18, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkPhysicsData::Members), 2, HK_NULL);
