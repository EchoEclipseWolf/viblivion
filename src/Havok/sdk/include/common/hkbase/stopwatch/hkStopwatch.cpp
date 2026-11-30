// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/stopwatch/hkstopwatch.h).

#include <hkbase/stopwatch/hkStopwatch.h>
#include <hkbase/stopwatch/hkSystemClock.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00917FB0 XB1.2.1 ? PC1.2 0x007702F0 PC1.1 0x00809D50 PC1.0 0x00809C20 XB1.0 ?.
float HK_CALL hkStopwatch::divide64(hkUint64 a, hkUint64 b)
{
	return float(hkInt64(a)) / float(hkInt64(b));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00917FC0 XB1.2.1 0x8283CA58 PC1.2 0x00770300 PC1.1 0x00809D60 PC1.0 0x00809C30 XB1.0 ?.
hkUint64 HK_CALL hkStopwatch::getTickCounter()
{
	return hkSystemClock::getInstance().getTickCounter();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00917FD0 XB1.2.1 ? PC1.2 0x00770310 PC1.1 0x00809D70 PC1.0 0x00809C40 XB1.0 ?.
hkUint64 HK_CALL hkStopwatch::getTicksPerSecond()
{
	return hkSystemClock::getInstance().getTicksPerSecond();
}
