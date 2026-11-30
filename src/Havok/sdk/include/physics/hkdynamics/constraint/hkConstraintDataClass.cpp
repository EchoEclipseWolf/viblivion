// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkConstraintDataClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>

extern const hkClass hkReferencedObjectClass;
extern const hkClass hkConstraintDataClass;

const hkInternalClassMember hkConstraintData::Members[] =
{
	{ "userData", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, 0x8 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13FB0 XB1.2.1 0x82A129B0 PC1.2 0x00A02130 PC1.1 0x009EBED0 PC1.0 0x009DA880 XB1.0 ?.
const hkClass hkConstraintDataClass("hkConstraintData", &hkReferencedObjectClass, 0xC, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkConstraintData::Members), 1, HK_NULL);

extern const hkClass hkConstraintInfoClass;
const hkInternalClassMember hkConstraintInfo::Members[] =
{
	{ "maxSizeOfJacobians", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "sizeOfJacobians", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x4 },
	{ "sizeOfSchemas", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x8 },
	{ "numSolverResults", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0xC },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13FE0 XB1.2.1 0x82A12A18 PC1.2 0x00A02160 PC1.1 0x009EBF00 PC1.0 0x009DA8B0 XB1.0 ?.
const hkClass hkConstraintInfoClass("hkConstraintInfo", HK_NULL, 0x10, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkConstraintInfo::Members), 4, HK_NULL);
