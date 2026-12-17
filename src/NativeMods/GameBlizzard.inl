// Included from GameDisplay.inl, after the scene query helpers.
#include "GameBlizzard.h"
#include "BlizzardWalls.h"
#include <cmath>

namespace
{
struct SnowGrid
{
    struct Sample
    {
        int x, y;
        uint32_t generation;
        float z, refresh;
        rhi::BlizzardFrame::Vec wall;
        rhi::BlizzardFrame::Edge edge;
    };
    // Toroidal world-space cache. Moving a cell reuses the overlap. Advancing
    // each layer independently keeps the distant rings filling while walking.
    Sample cells[4][576]{};
    unsigned cursor[4]{};
    unsigned nextLayer = 0;
    float credit = 0.f;
    unsigned cold = 0;
    uint32_t world = 0;
    rhi::BlizzardFrame data{};
    bool active = false;

    static Sample& lookup(Sample* grid, int x, int y) { return grid[((y % 24 + 24) % 24) * 24 + (x % 24 + 24) % 24]; }

    void update(const VibEffectFrame& f, const VibEffectPoint& wind, const VibBlizzardSettings& s, float magnitude)
    {
        auto& a = f.anchor;
        auto& b = data;
        float dt = (std::min)(0.1f, (std::max)(0.f, f.seconds));
        bool reset = !active || world != f.world_id || f.restarted || fabsf(a.x - b.anchor.x) > 1024 ||
                     fabsf(a.y - b.anchor.y) > 1024 || fabsf(a.z - b.anchor.z) > 768;
        float moved = fabsf(a.x - b.anchor.x) + fabsf(a.y - b.anchor.y);
        if (reset)
        {
            ++b.options.w;
            world = f.world_id;
            b.clock = {};
            nextLayer = 0;
            for (auto& c : cursor)
                c = 0;
        }
        active = true;
        float dx = wind.x / magnitude, dy = wind.y / magnitude;
        float speed = 950.f * magnitude / (magnitude + .024f) * (.01f * s.wind) * (.45f + .55f * f.intensity);
        b.anchor = {a.x, a.y, a.z, dt};
        b.wind = {dx * speed, dy * speed, .01f * s.gusts, f.intensity};
        b.radius = {768.f * s.visible, 768.f * s.simulation, 768.f * s.collision, float(s.height)};
        b.amount = {.5f / s.wall_time, float(s.paths), .01f * s.flakes, .01f * s.powder};
        b.options = {s.particles, s.quality, s.budget_ms, b.options.w};
        b.clock.x += dt;
        b.clock.y += b.wind.x * dt;
        b.clock.z += b.wind.y * dt;
        ++b.step.x;
        unsigned reach = (std::max)(s.simulation, s.visible);
        unsigned levels = reach > 4 ? 4 : reach > 2 ? 3 : reach > 1 ? 2 : 1;
        if (reset || levels > b.step.w)
            cold = 576 * levels;
        b.step.w = levels;
        int left[4], bottom[4];
        for (unsigned l = 0; l < b.step.w; ++l)
        {
            float pitch = float(80u << l);
            left[l] = int(floorf(a.x / pitch)) - 11;
            bottom[l] = int(floorf(a.y / pitch)) - 11;
            b.grid[l] = {left[l] * pitch, bottom[l] * pitch, pitch, 0.f};
        }
        // At most 24 Havok rays per update, independent of particle count.
        // A coprime stride visits the whole map without a visible scan line.
        // After the initial fill, schedule by elapsed time and distance moved
        // rather than spending the full allowance on every high-FPS frame.
        credit = cold ? 24.f : (std::min)(24.f, credit + dt * (235.f + 94.f * levels) + moved * .72f);
        int budget = int(credit);
        int scanned = 0;
        constexpr int reserve = 1 + NativeMods::kBlizzardWallRays;
        while (budget >= reserve && ++scanned <= 128)
        {
            unsigned l = nextLayer++ % b.step.w;
            unsigned i = (cursor[l]++ * 223u + 275u) % 576u;
            if (cursor[l] == 576)
                cursor[l] = 0;
            int x = left[l] + int(i % 24), y = bottom[l] + int(i / 24);
            float px = x * b.grid[l].z, py = y * b.grid[l].z;
            auto& c = lookup(cells[l], x, y);
            if (cold)
                --cold;
            bool cached = c.generation == b.options.w && c.x == x && c.y == y;
            if (cached && c.refresh > b.clock.x)
                continue;
            VibEffectPoint hit;
            --budget;
            if (!CastSceneSegment({px, py, a.z + 4096.f}, {px, py, a.z - 4096.f}, hit))
            {
                // A transient miss can be the game's shared ray allowance.
                // Retry soon, keeping the last good sample for this cell.
                if (!cached)
                    c = {x, y, b.options.w, -1.e20f, 0.f, {}, {}};
                c.refresh = b.clock.x + .63f;
                continue;
            }
            float refresh = b.clock.x + 2.8f + 1.6f * l + (i % 31) * .023f;
            c = {x, y, b.options.w, hit.z, refresh, {}, {}};
            if (l == 0 && i % 24 >= 4 && i % 24 < 20 && i / 24 >= 4 && i / 24 < 20)
                NativeMods::MeasureBlizzardWall(hit, dx, dy, CastSceneSurface, budget, c.wall, c.edge);
        }
        credit = credit - int(credit) + (budget < reserve ? budget : 0);
        for (unsigned l = 0; l < b.step.w; ++l)
            for (int j = 0; j < 24; ++j)
                for (int i = 0; i < 24; ++i)
                {
                    int x = left[l] + i, y = bottom[l] + j;
                    auto& c = lookup(cells[l], x, y);
                    bool ok = c.generation == b.options.w && c.x == x && c.y == y;
                    b.terrain[l][j * 24 + i] = ok ? c.z : -1.e20f;
                    if (!l && i >= 4 && i < 20 && j >= 4 && j < 20)
                    {
                        int k = (j - 4) * 16 + i - 4;
                        b.walls[k] = ok ? c.wall : rhi::BlizzardFrame::Vec{};
                        b.edges[k] = ok ? c.edge : rhi::BlizzardFrame::Edge{};
                    }
                }
    }
};
SnowGrid snowGrid;
}  // namespace

const rhi::BlizzardFrame* NativeMods::CurrentBlizzard() { return snowGrid.active ? &snowGrid.data : nullptr; }

static bool UpdateBlizzard(const VibEffectFrame* frame, const VibEffectPoint* wind, const VibBlizzardSettings* settings)
{
    if (!frame || !wind || !settings || !rhi::g_pActiveDevice || !rhi::g_pActiveDevice->SupportsBlizzard())
    {
        snowGrid.active = false;
        return false;
    }
    float m = sqrtf(wind->x * wind->x + wind->y * wind->y);
    if (!(m > 1.e-7f))
        return false;
    snowGrid.update(*frame, *wind, *settings, m);
    return true;
}
