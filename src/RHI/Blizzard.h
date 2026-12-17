#pragma once
#include <stdint.h>

namespace rhi
{
// Snapshot passed from the weather callback to the render thread and then
// copied into the command stream. Layout matches SnowFrame in VkBlizzardShaders.
struct alignas(16) BlizzardFrame
{
    struct Vec
    {
        float x, y, z, w;
    };
    struct Ids
    {
        uint32_t x, y, z, w;
    };
    struct Edge
    {
        float top, sides;
    }; // world Z, flags for support along -/+ tangent
    Vec anchor;           // player XYZ, dt
    Vec wind;             // wind XY in units/s, gust strength, snow intensity
    Vec radius;           // visible, detailed simulation, collision, height
    Vec amount;           // wall clock rate, paths, flakes, powder
    Ids options;          // requested count, quality, milliseconds, generation
    Ids step;             // simulation tick, active count, previous count, terrain levels
    Vec clock;            // accumulated time, wind displacement XY, reserved
    Vec eye, right, up, forward;   // projection scales/offsets in w
    Vec depth;            // projection Z scale and offset, near and far
    Vec viewport;         // actual scene target offset and size
    Vec grid[4];          // XY origin, spacing, reserved
    float terrain[4][24 * 24];
    Vec walls[16 * 16];   // wind-facing hit XY, outward unit normal XY
    Edge edges[16 * 16];  // packed two per std140 vec4, bottom is the corresponding terrain sample
};
static_assert(sizeof(BlizzardFrame) == 16ULL * (17 + 576 + 256 + 128), "SnowFrame layout");
static_assert(sizeof(BlizzardFrame) <= 16384, "Minimum Vulkan uniform range");

// A target time, not a fixed rate. Never cut a small request below itself.
// A new generation or a slider edit discards feedback still in flight.
struct BlizzardBudget
{
    uint32_t requested = 0, limit = 0, budget = 0, feedback = 0, revision = 0;
    float average = 0.f;

    void Configure(uint32_t count, uint32_t ms, bool restart)
    {
        if (!restart && count == requested && ms == budget)
            return;
        requested = limit = count;
        budget = ms;
        feedback = 0;
        average = 0.f;
        ++revision;
    }

    void Sample(float ms, uint32_t version)
    {
        if (version != revision || !(ms >= 0.f))
            return;
        average = feedback ? .92f * average + .08f * ms : ms;
        if (++feedback % 12 != 0)
            return;
        // Hysteresis prevents count changes near the target. Recover more
        // gradually than we reduce so the next spike does not cause oscillation.
        if (average > budget * 1.08f)
        {
            uint32_t floor = requested < 5000 ? requested : 5000;
            limit = limit * 4 / 5 < floor ? floor : limit * 4 / 5;
        }
        else if (average < budget * .80f)
        {
            limit += requested / 20 > 2000 ? requested / 20 : 2000;
            if (limit > requested)
                limit = requested;
        }
    }
};
}  // namespace rhi
