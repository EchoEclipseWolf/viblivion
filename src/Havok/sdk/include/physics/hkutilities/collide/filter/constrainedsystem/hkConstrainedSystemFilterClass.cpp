// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkConstrainedSystemFilterClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkutilities/collide/filter/constrainedsystem/hkConstrainedSystemFilter.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00928010 XB1.2.1 ? PC1.2 0x00780350 PC1.1 0x00814B60 PC1.0 0x00814AF0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkConstrainedSystemFilter, hkConstrainedSystemFilter, hkConstrainedSystemFilter)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkConstrainedSystemFilter, hkConstrainedSystemFilter, hkConstrainedSystemFilter)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15430 XB1.2.1 ? PC1.2 0x00A035B0 PC1.1 0x009ED350 PC1.0 0x009DBD00 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkConstrainedSystemFilter, finishLoadedObjecthkConstrainedSystemFilter, getVtablehkConstrainedSystemFilter());

extern const hkClass hkCollisionFilterClass;
extern const hkClass hkConstrainedSystemFilterClass;

const hkInternalClassMember hkConstrainedSystemFilter::Members[] =
{
	{ "otherFilter", &hkCollisionFilterClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x18 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14550 XB1.2.1 0x82A13590 PC1.2 0x00A026D0 PC1.1 0x009EC470 PC1.0 0x009DAE20 XB1.0 ?.
const hkClass hkConstrainedSystemFilterClass("hkConstrainedSystemFilter", &hkCollisionFilterClass, 0x1C, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkConstrainedSystemFilter::Members), 1, HK_NULL);
