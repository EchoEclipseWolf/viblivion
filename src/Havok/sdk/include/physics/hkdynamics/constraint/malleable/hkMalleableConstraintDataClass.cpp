// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkMalleableConstraintDataClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/constraint/malleable/hkMalleableConstraintData.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkMalleableConstraintData::hkMalleableConstraintData(hkFinishLoadedObjectFlag flag) : hkConstraintData(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00910500 XB1.2.1 ? PC1.2 0x00768790 PC1.1 0x00802450 PC1.0 0x008022E0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkMalleableConstraintData, hkMalleableConstraintData, hkMalleableConstraintData)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkMalleableConstraintData, hkMalleableConstraintData, hkMalleableConstraintData)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13660 XB1.2.1 ? PC1.2 0x00A017E0 PC1.1 0x009EADF0 PC1.0 0x009D97A0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkMalleableConstraintData, finishLoadedObjecthkMalleableConstraintData, getVtablehkMalleableConstraintData());

extern const hkClass hkConstraintDataClass;
extern const hkClass hkMalleableConstraintDataClass;

const hkInternalClassMember hkMalleableConstraintData::Members[] =
{
	{ "constraintData", &hkConstraintDataClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0xC },
	{ "tau", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "damping", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x14 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A149A0 XB1.2.1 0x82A13EF0 PC1.2 0x00A02B20 PC1.1 0x009EC8C0 PC1.0 0x009DB270 XB1.0 ?.
const hkClass hkMalleableConstraintDataClass("hkMalleableConstraintData", &hkConstraintDataClass, 0x18, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkMalleableConstraintData::Members), 3, HK_NULL);
