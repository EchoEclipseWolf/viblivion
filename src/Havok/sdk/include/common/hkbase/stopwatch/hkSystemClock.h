// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkSystemClock.obj).
// Platform tick source singleton; the two tick queries are vtable slots 2 and 3.
#ifndef HK_SDK_COMMON_HKBASE_STOPWATCH_HKSYSTEMCLOCK_H
#define HK_SDK_COMMON_HKBASE_STOPWATCH_HKSYSTEMCLOCK_H
#include <hkbase/hkBase.h>
#include <hkbase/singleton/hkSingleton.h>

// Type location src: TDU PDB.
class hkSystemClock : public hkSingleton<hkSystemClock>
{
public:
    virtual hkUint64 getTickCounter() = 0;
    virtual hkUint64 getTicksPerSecond() = 0;
};

#endif
