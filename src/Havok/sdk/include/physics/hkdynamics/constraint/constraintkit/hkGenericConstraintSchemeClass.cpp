// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkGenericConstraintSchemeClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkdynamics/constraint/constraintkit/hkGenericConstraintScheme.h>

extern const hkClass hkConstraintInfoClass;
extern const hkClass hkConstraintMotorClass;
extern const hkClass hkGenericConstraintDataSchemeClass;

const hkInternalClassMember hkGenericConstraintDataScheme::Members[] =
{
	{ "info", &hkConstraintInfoClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "data", HK_NULL, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VECTOR4, 0, 0, 0x10 },
	{ "commands", HK_NULL, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT32, 0, 0, 0x1C },
	{ "modifiers", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_ARRAY, 0, 0, 0x28 },
	{ "motors", &hkConstraintMotorClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, 0x34 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13F80 XB1.2.1 0x82A12950 PC1.2 0x00A02100 PC1.1 0x009EBEA0 PC1.0 0x009DA850 XB1.0 ?.
const hkClass hkGenericConstraintDataSchemeClass("hkGenericConstraintDataScheme", HK_NULL, 0x40, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkGenericConstraintDataScheme::Members), 5, HK_NULL);
