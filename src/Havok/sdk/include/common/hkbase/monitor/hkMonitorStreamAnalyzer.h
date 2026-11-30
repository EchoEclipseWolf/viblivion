// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkMonitorStreamAnalyzer.obj).
#ifndef HK_SDK_COMMON_HKBASE_MONITOR_MONITORSTREAMANALYZER_HKMONITORSTREAMANALYZER_H
#define HK_SDK_COMMON_HKBASE_MONITOR_MONITORSTREAMANALYZER_HKMONITORSTREAMANALYZER_H
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/hkBase.h>
#include <hkbase/htl/hkArray.h>
#include <hkbase/htl/hkPointerMap.h>

// Name src: TDU PDB record.
// Type location src: FNV PDB.
struct hkMonitorStreamFrameInfo
{
    // Type location src: inferred.
    enum AbsoluteTimeCounter
    {
        ABSOLUTE_TIME_TIMER_0 = 0,
        ABSOLUTE_TIME_TIMER_1 = 1,
        ABSOLUTE_TIME_NOT_TIMED = 2
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009584C0 XB1.2.1 ? PC1.2 0x007B0820 PC1.1 0x0084B480 PC1.0 0x0084B370 XB1.0 ?.
    hkMonitorStreamFrameInfo();
    const char* m_heading;  // +0x00. Name src: FNV PDB
    int m_indexOfTimer0;  // +0x04. Name src: FNV PDB
    int m_indexOfTimer1;  // +0x08. Name src: FNV PDB
    AbsoluteTimeCounter m_absoluteTimeCounter;  // +0x0C. Name src: FNV PDB
    hkReal m_timerFactor0;  // +0x10. Name src: FNV PDB
    hkReal m_timerFactor1;  // +0x14. Name src: FNV PDB
};

// Type location src: FNV PDB.
class hkMonitorStreamAnalyzer
{
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_MONITOR, hkMonitorStreamAnalyzer)
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009584F0 XB1.2.1 0x82886988 PC1.2 0x007B0850 PC1.1 0x0084B4B0 PC1.0 0x0084B3A0 XB1.0 ?.
    static void HK_CALL extractStringMap(const char* frameStart, const char* frameEnd, hkPointerMap<void*, char*>& map);
    hkArray<hkMonitorStreamFrameInfo> m_frameInfos;  // +0x00. Name src: FNV PDB
    hkArray<char*> m_frameStartLocations;  // +0x0C. Name src: inferred
    hkArray<char> m_data;  // +0x18. Name src: FNV PDB
    const char* m_nodeIdForFrameOverview;  // +0x24. Name src: FNV PDB
};

#endif
