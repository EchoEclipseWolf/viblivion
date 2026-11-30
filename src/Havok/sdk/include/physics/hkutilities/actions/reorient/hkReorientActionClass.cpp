// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkReorientActionClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkutilities/actions/reorient/hkReorientAction.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00926E60 XB1.2.1 ? PC1.2 0x0077F150 PC1.1 0x008139E0 PC1.0 0x00813940 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkReorientAction, hkReorientAction, hkReorientAction)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkReorientAction, hkReorientAction, hkReorientAction)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15340 XB1.2.1 ? PC1.2 0x00A034C0 PC1.1 0x009ED260 PC1.0 0x009DBC10 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkReorientAction, finishLoadedObjecthkReorientAction, getVtablehkReorientAction());

extern const hkClass hkUnaryActionClass;
extern const hkClass hkReorientActionClass;

static const hkInternalClassMember hkReorientActionClass_Members[] =
{
	{ "rotationAxis", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "upAxis", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x30 },
	{ "strength", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x40 },
	{ "damping", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x44 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A143D0 XB1.2.1 0x82A13268 PC1.2 0x00A02550 PC1.1 0x009EC2F0 PC1.0 0x009DACA0 XB1.0 ?.
const hkClass hkReorientActionClass("hkReorientAction", &hkUnaryActionClass, 0x50, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkReorientActionClass_Members), 4, HK_NULL);
