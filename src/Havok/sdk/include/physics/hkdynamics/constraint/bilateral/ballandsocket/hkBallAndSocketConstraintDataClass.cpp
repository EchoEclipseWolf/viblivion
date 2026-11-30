// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkBallAndSocketConstraintDataClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/constraint/bilateral/ballandsocket/hkBallAndSocketConstraintData.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkBallAndSocketConstraintData::hkBallAndSocketConstraintData(hkFinishLoadedObjectFlag flag) : hkConstraintData(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00913C10 XB1.2.1 ? PC1.2 0x0076BEF0 PC1.1 0x00805B00 PC1.0 0x008059E0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkBallAndSocketConstraintData, hkBallAndSocketConstraintData, hkBallAndSocketConstraintData)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkBallAndSocketConstraintData, hkBallAndSocketConstraintData, hkBallAndSocketConstraintData)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13930 XB1.2.1 ? PC1.2 0x00A01AB0 PC1.1 0x009EB0C0 PC1.0 0x009D9A70 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkBallAndSocketConstraintData, finishLoadedObjecthkBallAndSocketConstraintData, getVtablehkBallAndSocketConstraintData());

extern const hkClass hkConstraintDataClass;
extern const hkClass hkBallAndSocketConstraintDataClass;

const hkInternalClassMember hkBallAndSocketConstraintData::Members[] =
{
	{ "pivotInA", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "pivotInB", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14C70 XB1.2.1 0x82A144D8 PC1.2 0x00A02DF0 PC1.1 0x009ECB90 PC1.0 0x009DB540 XB1.0 ?.
const hkClass hkBallAndSocketConstraintDataClass("hkBallAndSocketConstraintData", &hkConstraintDataClass, 0x30, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkBallAndSocketConstraintData::Members), 2, HK_NULL);
