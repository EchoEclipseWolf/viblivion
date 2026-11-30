// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkClassVersion1Class.obj).
// 1 of hkClass: same members as hkClassClass, kept so version-1 packfiles can be read.

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>

extern const hkClass hkClassEnumClass;
extern const hkClass hkClassMemberClass;
extern const hkClass hkClassClass;
extern const hkClass hkClassVersion1Class;

// Name src: TDU PDB
// Type location src: inferred.
struct hkClassVersion1
{
	static const hkInternalClassMember Members[];
};

const hkInternalClassMember hkClassVersion1::Members[] =
{
	{ "name", HK_NULL, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_CHAR, 0, 0, 0x0 },
	{ "parent", &hkClassClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x4 },
	{ "objectSize", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x8 },
	{ "numImplementedInterfaces", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0xC },
	{ "declaredEnums", &hkClassEnumClass, HK_NULL, hkClassMember::TYPE_SIMPLEARRAY, hkClassMember::TYPE_STRUCT, 0, 0, 0x10 },
	{ "declaredMembers", &hkClassMemberClass, HK_NULL, hkClassMember::TYPE_SIMPLEARRAY, hkClassMember::TYPE_STRUCT, 0, 0, 0x18 },
	{ "hasVtable", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
};

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00A15DE0 XB1.2.1 0x82A161D8 PC1.2 0x00A03F60 PC1.1 0x009EDD20 PC1.0 0x009DC6D0 XB1.0 ?.
const hkClass hkClassVersion1Class("hkClass", HK_NULL, 0x24, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkClassVersion1::Members), 7, HK_NULL);
