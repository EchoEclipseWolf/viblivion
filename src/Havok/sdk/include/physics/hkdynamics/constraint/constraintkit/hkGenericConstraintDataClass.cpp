// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkGenericConstraintDataClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/constraint/constraintkit/hkGenericConstraintData.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkGenericConstraintDataScheme::hkGenericConstraintDataScheme(hkFinishLoadedObjectFlag flag) : m_data(flag), m_commands(flag), m_modifiers(flag), m_motors(flag)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkGenericConstraintData::hkGenericConstraintData(hkFinishLoadedObjectFlag flag) : hkConstraintData(flag), m_scheme(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00913280 XB1.2.1 ? PC1.2 0x0076B560 PC1.1 0x00805170 PC1.0 0x00805040 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkGenericConstraintData, hkGenericConstraintData, hkGenericConstraintData)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkGenericConstraintData, hkGenericConstraintData, hkGenericConstraintData)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13890 XB1.2.1 ? PC1.2 0x00A01A10 PC1.1 0x009EB020 PC1.0 0x009D99D0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkGenericConstraintData, finishLoadedObjecthkGenericConstraintData, getVtablehkGenericConstraintData());

extern const hkClass hkConstraintDataClass;
extern const hkClass hkGenericConstraintDataSchemeClass;
extern const hkClass hkGenericConstraintDataClass;

const hkInternalClassMember hkGenericConstraintData::Members[] =
{
	{ "scheme", &hkGenericConstraintDataSchemeClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0xC },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14B50 XB1.2.1 0x82A14278 PC1.2 0x00A02CD0 PC1.1 0x009ECA70 PC1.0 0x009DB420 XB1.0 ?.
const hkClass hkGenericConstraintDataClass("hkGenericConstraintData", &hkConstraintDataClass, 0x4C, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkGenericConstraintData::Members), 1, HK_NULL);
