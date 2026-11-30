// File src: inferred.
#ifndef HK_SDK_COMMON_HKBASE_STOPWATCH_IMPL_HKWINDOWSSYSTEMCLOCK_H
#define HK_SDK_COMMON_HKBASE_STOPWATCH_IMPL_HKWINDOWSSYSTEMCLOCK_H
#include <hkbase/hkBase.h>
#include <hkbase/stopwatch/hkSystemClock.h>

// Type location src: FNV PDB.
class hkWindowsSystemClock : public hkSystemClock
{
public:
	// Name src: Havok.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SINGLETON)
	HK_FORCE_INLINE hkWindowsSystemClock() {}
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00945A30 XB1.2.1 ? PC1.2 0x0079DDB0 PC1.1 0x008389C0 PC1.0 0x008388C0 XB1.0 ?.
	virtual hkUint64 getTickCounter();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00945A50 XB1.2.1 0x82871038 PC1.2 0x0079DDD0 PC1.1 0x008389E0 PC1.0 0x008388E0 XB1.0 ?.
	virtual hkUint64 getTicksPerSecond();
};

#endif
