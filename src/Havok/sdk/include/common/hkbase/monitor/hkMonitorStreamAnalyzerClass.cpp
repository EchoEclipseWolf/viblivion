// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkMonitorStreamAnalyzerClass.obj).
// And hkMonitorStreamFrameInfo: member/enum tables are constant data, the hkClass objects are built by dynamic
// initializers. Tables: the game .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>

extern const hkClass hkMonitorStreamStringMapStringMapClass;
extern const hkClass hkMonitorStreamStringMapClass;
static const hkInternalClassMember hkMonitorStreamStringMapStringMapClass_Members[] =
{
	{ "id", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, 0, 0x0 },
	{ "string", HK_NULL, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_CHAR, 0, 0, 0x8 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15E40 XB1.2.1 0x82A16290 PC1.2 0x00A03FC0 PC1.1 0x009EDD80 PC1.0 0x009DC730 XB1.0 ?.
const hkClass hkMonitorStreamStringMapStringMapClass("StringMap", HK_NULL, 0x10, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkMonitorStreamStringMapStringMapClass_Members), 2, HK_NULL);

static const hkInternalClassMember hkMonitorStreamStringMapClass_Members[] =
{
	{ "map", &hkMonitorStreamStringMapStringMapClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, 0x0 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15E70 XB1.2.1 0x82A162F0 PC1.2 0x00A03FF0 PC1.1 0x009EDDB0 PC1.0 0x009DC760 XB1.0 ?.
const hkClass hkMonitorStreamStringMapClass("hkMonitorStreamStringMap", HK_NULL, 0xC, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkMonitorStreamStringMapClass_Members), 1, HK_NULL);

extern const hkClass hkMonitorStreamFrameInfoClass;
extern const hkInternalClassEnum hkMonitorStreamFrameInfoEnums[];
static const hkInternalClassEnumItem hkMonitorStreamFrameInfoAbsoluteTimeCounterEnumItems[] =
{
	{ 0, "ABSOLUTE_TIME_TIMER_0" },
	{ 1, "ABSOLUTE_TIME_TIMER_1" },
	{ -1, "ABSOLUTE_TIME_NOT_TIMED" },
};
extern const hkInternalClassEnum hkMonitorStreamFrameInfoEnums[];
const hkInternalClassEnum hkMonitorStreamFrameInfoEnums[] =
{
	{ "AbsoluteTimeCounter", hkMonitorStreamFrameInfoAbsoluteTimeCounterEnumItems, 3 },
};
class hkClassEnum;
// Name src: Havok
extern const hkClassEnum* hkMonitorStreamFrameInfoAbsoluteTimeCounterEnum = reinterpret_cast<const hkClassEnum*>(&hkMonitorStreamFrameInfoEnums[0]);

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15EA0 XB1.2.1 ? PC1.2 0x00A04020 PC1.1 0x009EDDE0 PC1.0 0x009DC790 XB1.0 ?.
static hkInternalClassMember hkMonitorStreamFrameInfoClass_Members[] =
{
	{ "heading", HK_NULL, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_CHAR, 0, 0, 0x0 },
	{ "indexOfTimer0", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x4 },
	{ "indexOfTimer1", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x8 },
	{ "absoluteTimeCounter", HK_NULL, reinterpret_cast<const hkClassEnum*>(hkMonitorStreamFrameInfoAbsoluteTimeCounterEnum), hkClassMember::TYPE_ENUM, hkClassMember::TYPE_VOID, 0, 8, 0xC },
	{ "timerFactor0", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "timerFactor1", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x14 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15F40 XB1.2.1 0x82A16368 PC1.2 0x00A040C0 PC1.1 0x009EDE80 PC1.0 0x009DC830 XB1.0 ?.
const hkClass hkMonitorStreamFrameInfoClass("hkMonitorStreamFrameInfo", HK_NULL, 0x18, HK_NULL, 0, reinterpret_cast<const hkClassEnum*>(hkMonitorStreamFrameInfoEnums), 1, reinterpret_cast<const hkClassMember*>(hkMonitorStreamFrameInfoClass_Members), 6, HK_NULL);
