// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/stopwatch/hkStopwatch.h).
#ifndef HK_SDK_COMMON_HKBASE_STOPWATCH_HKSTOPWATCH_H
#define HK_SDK_COMMON_HKBASE_STOPWATCH_HKSTOPWATCH_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: FNV PDB.
// CLASS hkStopwatch. Name src: TDU PDB
class hkStopwatch
{
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_ARRAY, hkStopwatch)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00917FC0 XB1.2.1 0x8283CA58 PC1.2 0x00770300 PC1.1 0x00809D60 PC1.0 0x00809C30 XB1.0 ?.
    static hkUint64 HK_CALL getTickCounter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00917FD0 XB1.2.1 ? PC1.2 0x00770310 PC1.1 0x00809D70 PC1.0 0x00809C40 XB1.0 ?.
    static hkUint64 HK_CALL getTicksPerSecond();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkStopwatch(const char*);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void start();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void stop();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void reset();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBool isRunning() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const char* getName() const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float getElapsedSeconds() const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned __int64 getElapsedTicks() const;
protected:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00917FB0 XB1.2.1 ? PC1.2 0x007702F0 PC1.1 0x00809D50 PC1.0 0x00809C20 XB1.0 ?.
    static float HK_CALL divide64(hkUint64 a, hkUint64 b);
public:
protected:
    unsigned __int64 m_ticks_at_start;  // +0x0. Name src: OR PDB
    unsigned __int64 m_ticks_total;  // +0x8. Name src: OR PDB
    unsigned __int64 m_ticks_at_split;  // +0x10. Name src: OR PDB
    unsigned __int64 m_split_total;  // +0x18. Name src: OR PDB
    hkBool m_running_flag;  // +0x20. Name src: OR PDB
    int m_num_timings;  // +0x24. Name src: OR PDB
    const char* m_name;  // +0x28. Name src: OR PDB
};


#include <hkbase/stopwatch/hkStopwatch.inl>

#endif
