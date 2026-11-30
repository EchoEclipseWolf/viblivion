// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkMonitorStreamAnalyzer.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/htl/hkPointerMap.h>
#include <hkbase/monitor/hkMonitorStreamAnalyzer.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009584C0 XB1.2.1 ? PC1.2 0x007B0820 PC1.1 0x0084B480 PC1.0 0x0084B370 XB1.0 ?.
hkMonitorStreamFrameInfo::hkMonitorStreamFrameInfo()
    : m_heading("Unknown Heading"), m_indexOfTimer0(0), m_indexOfTimer1(1), m_absoluteTimeCounter(ABSOLUTE_TIME_TIMER_0), m_timerFactor0(1.0f), m_timerFactor1(1.0f)
{
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009584F0 XB1.2.1 0x82886988 PC1.2 0x007B0850 PC1.1 0x0084B4B0 PC1.0 0x0084B3A0 XB1.0 ?.
void HK_CALL hkMonitorStreamAnalyzer::extractStringMap(const char* frameStart, const char* frameEnd,
    hkPointerMap<void*, char*>& map)
{
    const char* current = frameStart;
    const char* end = frameEnd;
    while (current < end)
    {
        const hkMonitorStream::Command* command =
            reinterpret_cast<const hkMonitorStream::Command*>(current);
        map.insert(const_cast<char*>(command->m_commandAndMonitor), const_cast<char*>(command->m_commandAndMonitor));
        switch (command->m_commandAndMonitor[0])
        {
        case 'S':
        case 'E':
        case 'l':
        case 'T':
            current = reinterpret_cast<const char*>(
                reinterpret_cast<const hkMonitorStream::TimerCommand*>(current) + 1);
            break;
        case 'L':
        {
            const hkMonitorStream::TimerBeginListCommand* com =
                reinterpret_cast<const hkMonitorStream::TimerBeginListCommand*>(current);
            map.insert(const_cast<char*>(com->m_nameOfFirstSplit), const_cast<char*>(com->m_nameOfFirstSplit));
            current = reinterpret_cast<const char*>(com + 1);
            break;
        }
        case 'M':
            current = reinterpret_cast<const char*>(
                reinterpret_cast<const hkMonitorStream::AddValueCommand*>(current) + 1);
            break;
        case 'P':
        case 'p':
            current = reinterpret_cast<const char*>(command + 1);
            break;
        default:
            return;
        }
    }
}
