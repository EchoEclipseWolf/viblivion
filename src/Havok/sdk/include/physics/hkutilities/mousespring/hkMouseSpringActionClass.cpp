// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkMouseSpringActionClass.obj).
/* Havok 3.1 reflection registration for hkMouseSpringAction (finishLoadedObject / getVtable helpers that the
   HK_REFLECTION macros emit next to the class data). */

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008B88F0 XB1.2.1 0x827C8130 PC1.2 0x00710CA0 PC1.1 0x0076DDC0 PC1.0 0x0076E0C0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkMouseSpringAction, hkMouseSpringAction, hkMouseSpringAction)

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008B8910 XB1.2.1 ? PC1.2 0x00710CC0 PC1.1 0x0076DDE0 PC1.0 0x0076E0E0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkMouseSpringAction, hkMouseSpringAction, hkMouseSpringAction)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12660 XB1.2.1 ? PC1.2 0x00A007E0 PC1.1 0x009DF060 PC1.0 0x009CDA30 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkMouseSpringAction, finishLoadedObjecthkMouseSpringAction, getVtablehkMouseSpringAction());

extern const hkClass hkUnaryActionClass;
extern const hkClass hkMouseSpringActionClass;

const hkInternalClassMember hkMouseSpringAction::Members[] =
{
	{ "positionInRbLocal", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "mousePositionInWorld", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x30 },
	{ "springDamping", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x40 },
	{ "springElasticity", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x44 },
	{ "maxRelativeForce", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x48 },
	{ "objectDamping", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x4C },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14460 XB1.2.1 0x82A13390 PC1.2 0x00A025E0 PC1.1 0x009EC380 PC1.0 0x009DAD30 XB1.0 ?.
const hkClass hkMouseSpringActionClass("hkMouseSpringAction", &hkUnaryActionClass, 0x50, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkMouseSpringAction::Members), 6, HK_NULL);
