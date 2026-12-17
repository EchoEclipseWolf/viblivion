#pragma once

namespace NativeMods
{
// PositionPlayer is also used by doors, save loads and physics recovery.
// Count only intentional relocations, at their source on the game thread.
#ifdef VIBLIVION
inline unsigned& MapTravelSerial()
{
    static unsigned serial = 0;
    return serial;
}
inline void RecordMapTravel() { ++MapTravelSerial(); }
#else
inline void RecordMapTravel() {}
#endif
}  // namespace NativeMods
