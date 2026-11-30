// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkStiffSpringConstraintDataClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/constraint/bilateral/stiffspring/hkStiffSpringConstraintData.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkStiffSpringConstraintData::hkStiffSpringConstraintData(hkFinishLoadedObjectFlag flag) : hkConstraintData(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00910DE0 XB1.2.1 ? PC1.2 0x00769050 PC1.1 0x00802CE0 PC1.0 0x00802B90 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkStiffSpringConstraintData, hkStiffSpringConstraintData, hkStiffSpringConstraintData)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkStiffSpringConstraintData, hkStiffSpringConstraintData, hkStiffSpringConstraintData)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13760 XB1.2.1 ? PC1.2 0x00A018E0 PC1.1 0x009EAEF0 PC1.0 0x009D98A0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkStiffSpringConstraintData, finishLoadedObjecthkStiffSpringConstraintData, getVtablehkStiffSpringConstraintData());

extern const hkClass hkConstraintDataClass;
extern const hkClass hkStiffSpringConstraintDataClass;

const hkInternalClassMember hkStiffSpringConstraintData::Members[] =
{
	{ "springLength", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0xC },
	{ "pivotInA", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "pivotInB", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A146A0 XB1.2.1 0x82A13888 PC1.2 0x00A02820 PC1.1 0x009EC5C0 PC1.0 0x009DAF70 XB1.0 ?.
const hkClass hkStiffSpringConstraintDataClass("hkStiffSpringConstraintData", &hkConstraintDataClass, 0x30, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkStiffSpringConstraintData::Members), 3, HK_NULL);
