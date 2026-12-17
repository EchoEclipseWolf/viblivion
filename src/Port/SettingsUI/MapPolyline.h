#pragma once
#include "../../../sdk/native/include/viblivion_world_map.h"
#include <algorithm>
#include <cmath>

namespace settingsui
{
// Stream original endpoint indices, so panning has no effect on simplification.
// A new endpoint may extend a line only while every intervening point stays
// within 0.3 screen pixels of it. Never simplify past a reversal or a pen lift.
template <class Emit> void MapSegments(const VibMapPoint* points, unsigned count, float sx, float sy, Emit emit)
{
    constexpr float tolerance = .3f;
    unsigned start = 0, end = 0;
    bool horizontal = false;
    float last = 0, low = 0, high = 0;
    for (unsigned i = 1; i < count; ++i)
    {
        if (points[i].flags & VIB_MAP_MOVE)
        {
            if (end != start)
                emit(start, end);
            start = end = i;
            continue;
        }
        float dx = sx * (points[i].x - points[start].x);
        float dy = sy * (points[i].y - points[start].y);
        if (start != end)
        {
            const float advance = horizontal ? dx : dy;
            const float side = horizontal ? dy : dx;
            if ((last > 0 ? advance >= last : advance <= last) && side >= low * std::abs(advance) &&
                side <= high * std::abs(advance))
            {
                low = std::max(low, (side - tolerance) / std::abs(advance));
                high = std::min(high, (side + tolerance) / std::abs(advance));
                last = advance;
                end = i;
                continue;
            }
            emit(start, end);
            start = end;
            dx = sx * (points[i].x - points[start].x);
            dy = sy * (points[i].y - points[start].y);
        }
        if (dx == 0 && dy == 0)
            continue;
        if (dx * dx + dy * dy < tolerance * tolerance && i + 1 < count && !(points[i + 1].flags & VIB_MAP_MOVE))
            continue;
        horizontal = std::abs(dx) >= std::abs(dy);
        last = horizontal ? dx : dy;
        const float side = horizontal ? dy : dx;
        low = (side - tolerance) / std::abs(last);
        high = (side + tolerance) / std::abs(last);
        end = i;
    }
    if (end != start)
        emit(start, end);
}
} // namespace settingsui
