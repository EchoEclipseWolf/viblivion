// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkNullCollisionFilterClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/filter/null/hkNullCollisionFilter.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkNullCollisionFilter::hkNullCollisionFilter(hkFinishLoadedObjectFlag flag) : hkCollisionFilter(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008DA210 XB1.2.1 ? PC1.2 0x00732450 PC1.1 0x007C3510 PC1.0 0x007C3490 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkNullCollisionFilter, hkNullCollisionFilter, hkNullCollisionFilter)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkNullCollisionFilter, hkNullCollisionFilter, hkNullCollisionFilter)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12BC0 XB1.2.1 ? PC1.2 0x00A00D40 PC1.1 0x009E93A0 PC1.0 0x009D7D50 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkNullCollisionFilter, finishLoadedObjecthkNullCollisionFilter, getVtablehkNullCollisionFilter());

extern const hkClass hkCollisionFilterClass;
extern const hkClass hkNullCollisionFilterClass;

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14E50 XB1.2.1 0x82A148D8 PC1.2 0x00A02FD0 PC1.1 0x009ECD70 PC1.0 0x009DB720 XB1.0 ?.
const hkClass hkNullCollisionFilterClass("hkNullCollisionFilter", &hkCollisionFilterClass, 0x18, HK_NULL, 0, HK_NULL, 0, HK_NULL, 0, HK_NULL);
