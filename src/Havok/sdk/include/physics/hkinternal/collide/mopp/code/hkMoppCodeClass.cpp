// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppCodeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkinternal/collide/mopp/code/hkMoppCode.h>
#include <new>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkMoppCode::hkMoppCode(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_data(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00926C60 XB1.2.1 ? PC1.2 0x0077EF50 PC1.1 0x008137E0 PC1.0 0x00813740 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkMoppCode, hkMoppCode, hkMoppCode)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkMoppCode, hkMoppCode, hkMoppCode)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15210 XB1.2.1 ? PC1.2 0x00A03390 PC1.1 0x009ED130 PC1.0 0x009DBAE0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkMoppCode, finishLoadedObjecthkMoppCode, getVtablehkMoppCode());

extern const hkClass hkReferencedObjectClass;
extern const hkClass hkMoppCodeCodeInfoClass;
extern const hkClass hkMoppCodeClass;

const hkInternalClassMember hkMoppCode::CodeInfo::Members[] =
{
	{ "offset", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14280 XB1.2.1 0x82A12FA0 PC1.2 0x00A02400 PC1.1 0x009EC1A0 PC1.0 0x009DAB50 XB1.0 ?.
const hkClass hkMoppCodeCodeInfoClass("CodeInfo", HK_NULL, 0x10, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkMoppCode::CodeInfo::Members), 1, HK_NULL);

const hkInternalClassMember hkMoppCode::Members[] =
{
	{ "info", &hkMoppCodeCodeInfoClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "data", HK_NULL, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, 0x20 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A142B0 XB1.2.1 0x82A13000 PC1.2 0x00A02430 PC1.1 0x009EC1D0 PC1.0 0x009DAB80 XB1.0 ?.
const hkClass hkMoppCodeClass("hkMoppCode", &hkReferencedObjectClass, 0x30, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkMoppCode::Members), 2, HK_NULL);
