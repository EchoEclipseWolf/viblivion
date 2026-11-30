// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkBreakableConstraintDataClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/constraint/breakable/hkBreakableConstraintData.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkBreakableConstraintData::hkBreakableConstraintData(hkFinishLoadedObjectFlag flag) : hkConstraintData(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x009105A0 XB1.2.1 ? PC1.2 0x00768830 PC1.1 0x008024E0 PC1.0 0x00802370 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkBreakableConstraintData, hkBreakableConstraintData, hkBreakableConstraintData)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkBreakableConstraintData, hkBreakableConstraintData, hkBreakableConstraintData)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A136B0 XB1.2.1 ? PC1.2 0x00A01830 PC1.1 0x009EAE40 PC1.0 0x009D97F0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkBreakableConstraintData, finishLoadedObjecthkBreakableConstraintData, getVtablehkBreakableConstraintData());

extern const hkClass hkConstraintDataClass;
extern const hkClass hkBreakableConstraintDataClass;

const hkInternalClassMember hkBreakableConstraintData::Members[] =
{
	{ "constraintData", &hkConstraintDataClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0xC },
	{ "world", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_POINTER, 0, 0, 0x10 },
	{ "solverResultLimit", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x14 },
	{ "isBroken", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x18 },
	{ "removeWhenBroken", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x19 },
	{ "breakNonRemovedInstances", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x1A },
	{ "listener", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_POINTER, 0, 0, 0x1C },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14C10 XB1.2.1 0x82A14408 PC1.2 0x00A02D90 PC1.1 0x009ECB30 PC1.0 0x009DB4E0 XB1.0 ?.
const hkClass hkBreakableConstraintDataClass("hkBreakableConstraintData", &hkConstraintDataClass, 0x20, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkBreakableConstraintData::Members), 7, HK_NULL);
