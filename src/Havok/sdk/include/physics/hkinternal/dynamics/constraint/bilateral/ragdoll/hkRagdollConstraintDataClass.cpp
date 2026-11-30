// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkRagdollConstraintDataClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkinternal/dynamics/constraint/bilateral/ragdoll/hkRagdollConstraintData.h>
#include <new>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00911430 XB1.2.1 ? PC1.2 0x007696A0 PC1.1 0x00803330 PC1.0 0x008031E0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkRagdollConstraintData, hkRagdollConstraintData, hkRagdollConstraintData)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkRagdollConstraintData, hkRagdollConstraintData, hkRagdollConstraintData)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A137B0 XB1.2.1 0x82A11F38 PC1.2 0x00A01930 PC1.1 0x009EAF40 PC1.0 0x009D98F0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkRagdollConstraintData, finishLoadedObjecthkRagdollConstraintData, getVtablehkRagdollConstraintData());

extern const hkClass hkConstraintDataClass;
extern const hkClass hkRagdollConstraintDataConstraintBasisAClass;
extern const hkClass hkRagdollConstraintDataConstraintBasisBClass;
extern const hkClass hkRagdollConstraintDataClass;

const hkInternalClassMember hkRagdollConstraintData::ConstraintBasisA::Members[] =
{
	{ "pivot", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "planeAxis", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "twistAxis", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A141C0 XB1.2.1 0x82A12E10 PC1.2 0x00A02340 PC1.1 0x009EC0E0 PC1.0 0x009DAA90 XB1.0 ?.
const hkClass hkRagdollConstraintDataConstraintBasisAClass("ConstraintBasisA", HK_NULL, 0x30, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkRagdollConstraintData::ConstraintBasisA::Members), 3, HK_NULL);

const hkInternalClassMember hkRagdollConstraintData::ConstraintBasisB::Members[] =
{
	{ "pivot", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "planeAxis", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "twistAxis", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A141F0 XB1.2.1 0x82A12E70 PC1.2 0x00A02370 PC1.1 0x009EC110 PC1.0 0x009DAAC0 XB1.0 ?.
const hkClass hkRagdollConstraintDataConstraintBasisBClass("ConstraintBasisB", HK_NULL, 0x30, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkRagdollConstraintData::ConstraintBasisB::Members), 3, HK_NULL);

const hkInternalClassMember hkRagdollConstraintData::Members[] =
{
	{ "anglesAreNotStoredInHavok30Format", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0xC },
	{ "basisA", &hkRagdollConstraintDataConstraintBasisAClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "basisB", &hkRagdollConstraintDataConstraintBasisBClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x40 },
	{ "coneMinAngle", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x70 },
	{ "planeMinAngle", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x74 },
	{ "planeMaxAngle", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x78 },
	{ "twistMinAngle", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x7C },
	{ "twistMaxAngle", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x80 },
	{ "maxFrictionTorque", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x84 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14220 XB1.2.1 0x82A12ED0 PC1.2 0x00A023A0 PC1.1 0x009EC140 PC1.0 0x009DAAF0 XB1.0 ?.
const hkClass hkRagdollConstraintDataClass("hkRagdollConstraintData", &hkConstraintDataClass, 0x90, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkRagdollConstraintData::Members), 9, HK_NULL);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009113D0 XB1.2.1 0x82835688 PC1.2 0x00769640 PC1.1 0x008032D0 PC1.0 0x00803180 XB1.0 ?.
/* Havok 3.0 packfiles stored the cosine/sine of the limits: convert them to angles once */
hkRagdollConstraintData::hkRagdollConstraintData(hkFinishLoadedObjectFlag f) : hkConstraintData(f)
{
	if (f.m_finishing && !m_anglesAreNotStoredInHavok30Format)
	{
		m_anglesAreNotStoredInHavok30Format = true;
		m_coneMinAngle = hkMath::acos(m_coneMinAngle);
		m_planeMaxAngle = hkMath::asin(m_planeMaxAngle);
		m_planeMinAngle = hkMath::asin(m_planeMinAngle);
	}
}

// FUNCTION PC1.2.1 0x00911450 XB1.2.1 0x82835730 PC1.2 0x007696C0 PC1.1 F0x00814C10 PC1.0 F0x00814FD0 XB1.0 ?.
