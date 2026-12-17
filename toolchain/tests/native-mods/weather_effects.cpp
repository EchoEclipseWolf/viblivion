#include "NativeMods/ModSettings.h"
#include "NativeMods/NativeMods.h"
#include "NativeMods/BlizzardWalls.h"
#include "RHI/Blizzard.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>

namespace {
using namespace NativeMods;
const char* meteorId = "weather.fire-meteors";
const char* rainId = "weather.world-rain";
const char* blizzardId = "weather.world-snow-blizzard";
unsigned liveMeshes = 0, hits = 0;
unsigned casts = 0, trailSamples = 0;
bool roofs = false, wall = false, elevated = false;
bool hasDevice = false, gpuActive = false;
unsigned gpuSubmissions = 0, gpuRetired = 0;
VibBlizzardSettings gpuControls{};
float wallHalfWidth = 150.f, wallTop = 0.f;
std::vector<std::string> order;
std::vector<VibSceneSprite> flakes, drops, splashes, drift;

void check(bool value, const char* message)
{
    if (!value)
    {
        std::fprintf(stderr, "Weather check failed: %s\n", message);
        throw std::runtime_error(message);
    }
}
void* sprites(void* previous, const char* texture, const std::vector<VibSceneSprite>& batch)
{
    const std::string path(texture);
    if (path == "textures/world-rain/drops.dds") {
        trailSamples = 0;
        for (const auto& s : batch) {
            if (s.u0 == .5f) {
                splashes.push_back(s);
                continue;
            }
            check(s.u0 > .5f && s.u1 < 1.f, "rain used a camera-facing streak");
            if (drops.empty() || drops.back().position.x != s.position.x || drops.back().position.y != s.position.y) {
                drops.push_back(s);
            } else {
                const auto& head = drops.back();
                check(s.position.z > head.position.z && s.opacity <= head.opacity, "rain trail must taper upward in world Z");
                ++trailSamples;
            }
        }
    }
    else if (path == "textures/world-snow-blizzard/drift.dds")
    {
        order.emplace_back("blizzard");
        drift = batch;
    }
    else if (path == "textures/sky/snowflake.dds")
    {
        order.emplace_back("snow");
        flakes = batch;
    }
    else
        order.emplace_back("fire");
    if (!previous) ++liveMeshes;
    return previous ? previous : new int;
}
void drop(void* mesh) { delete static_cast<int*>(mesh); --liveMeshes; }
bool gpuBlizzard(const VibEffectFrame* f, const VibEffectPoint* wind, const VibBlizzardSettings* settings)
{
    if (!settings)
    {
        check(!f && !wind && gpuActive, "unbalanced GPU field retirement");
        gpuActive = false;
        ++gpuRetired;
        return true;
    }
    if (!hasDevice)
        return false;
    check(f && f->intensity > .99f && wind && wind->x == .03f && f->world_id, "GPU weather context");
    gpuControls = *settings;
    gpuActive = true;
    ++gpuSubmissions;
    order.emplace_back("GPU");
    return true;
}
bool cast(VibEffectPoint a, VibEffectPoint b, VibEffectPoint& hit)
{
    ++casts;
    if (a.z == b.z)
    {
        // The raised face is invisible to ground-level probes.
        if (!wall || (elevated && a.z < 84) || (wallTop > 0 && a.z > wallTop))
            return false;
        const float slope = elevated ? .5f : 0.f;
        float start = a.x - slope * a.y, end = b.x - slope * b.y;
        if (start == end || start * end > 0)
            return false;
        float y = a.y + (b.y - a.y) * start / (start - end);
        if (std::abs(y) > wallHalfWidth)
            return false;
        hit = {slope * y, y, a.z};
        return true;
    }
    float z = 0;
    if (wall && wallTop > 0 && a.x >= 0 && a.x < 30 && std::abs(a.y) < wallHalfWidth)
        z = wallTop;
    if (roofs) {
        if (a.x > 450) return false; // No collision beyond the ledge.
        if (a.x < 0) z = a.x < -400 ? 1800.f : 300.f;
    }
    if (a.z < z || b.z > z) return false;
    float fraction = (a.z-z) / (a.z-b.z);
    hit = {a.x + (b.x-a.x)*fraction, a.y + (b.y-a.y)*fraction, z};
    ++hits;
    return true;
}
void mode(int value)
{
    auto rows = MenuPackages();
    for (auto& row : rows) if (row.id == meteorId)
        for (auto& option : row.options) if (option.key == "composition") option.value = value;
    ApplyMenu(rows);
    Frame(true);
}
void reloadMeteor()
{
    auto rows = MenuPackages();
    for (auto& row : rows) if (row.id == meteorId) row.reload = true;
    ApplyMenu(rows);
}

void checkBlizzardWalls()
{
    // Ground at a nonzero altitude, blowing east into a face at X=0.
    // A second body can obscure the downward probe without extending it.
    constexpr float floor = 25774.f;
    int solid = 0, roof = 0;
    auto sample = [&](float height, float width, bool covered, bool gap, float nz = 0.f) {
        int queries = 0, budget = kBlizzardWallRays;
        auto ray = [&](VibEffectPoint a, VibEffectPoint b, VibEffectPoint& point, VibEffectPoint* normal,
                       const void** body) {
            ++queries;
            *body = &solid;
            if (a.z != b.z)
            {
                if (covered)
                    *body = &roof;
                point = {a.x, a.y, floor + (covered ? 700.f : height)};
                *normal = {0, 0, 1};
                return point.z <= a.z && point.z >= b.z;
            }
            if (a.x > 0 || b.x < 0 || std::abs(a.y) > width || a.z > floor + height ||
                (gap && a.z > floor + 33.f && a.z < floor + 500.f))
                return false;
            point = {0, a.y, a.z};
            *normal = {-std::sqrt(1.f - nz * nz), 0, nz};
            return true;
        };
        rhi::BlizzardFrame::Vec w{};
        rhi::BlizzardFrame::Edge edge{};
        MeasureBlizzardWall({-63, 0, floor}, 1, 0, ray, budget, w, edge);
        check(budget >= 0 && queries + budget == kBlizzardWallRays, "wall ray budget");
        if (edge.top > 0)
            check(w.x == 0 && w.z == -1, "invalid windward face");
        return edge;
    };
    auto post = sample(43, 12, false, false);
    check(post.top == floor + 43 && post.sides == 0, "low post became a wall");
    auto ledge = sample(91, 150, false, false);
    check(ledge.top == floor + 91 && ledge.sides == 3, "ledge lip or width");
    check(sample(43, 20, true, false).top <= floor + 43, "borrowed height from canopy");
    check(sample(710, 80, false, true).top <= floor + 33, "bridged disconnected arch");
    check(sample(1200, 150, false, false).top == floor + 1200, "cropped tall wall");
    check(sample(1200, 150, true, false).top >= floor + 480, "lost wall below canopy");
    check(sample(1200, 150, false, false, .72f).top == 0, "slope became a wall");
    check(sample(16, 150, false, false).top == 0, "invented support above kerb");
}

void checkBlizzard()
{
    checkBlizzardWalls();
    rhi::BlizzardBudget control;
    control.Configure(200000, 1, true);
    for (unsigned i = 0; i < 36; ++i)
        control.Sample(1.02f, control.revision);
    check(control.limit == 200000, "budget oscillated near target");
    for (unsigned i = 0; i < 24; ++i)
        control.Sample(2.5f, control.revision);
    check(control.limit < 200000 && control.limit >= 5000, "GPU budget did not reduce active work");
    for (unsigned i = 0; i < 480; ++i)
        control.Sample(20.f, control.revision);
    check(control.limit == 5000, "GPU budget floor");
    for (unsigned i = 0; i < 480; ++i)
        control.Sample(.12f, control.revision);
    check(control.limit == 200000, "GPU budget recovery");
    auto old = control.revision;
    control.Configure(70000, 3, false);
    for (unsigned i = 0; i < 24; ++i)
        control.Sample(20.f, old);
    check(control.limit == 70000 && control.feedback == 0, "stale GPU timing after slider edit");
    unsigned refresh = 0;
    check(SetLiveEnabled(meteorId, false, refresh), "isolate snow pair");
    VibEffectFrame context{{0, 0, 0}, 7, 1.f / 60, 0, 0};
    EffectInput snow[] = {{"weather.snow", .7f}, {"weather.snow", .3f}};
    VibEffectPoint east{.03f, 0, 0}, west{-.03f, 0, 0}, calm{};
    auto tick = [&](const VibEffectPoint* wind = nullptr) {
        casts = 0;
        drift.clear();
        order.clear();
        check(RunEffectPass(snow, 2, context, wind) == 3, "blizzard replaced the snow mask");
        check(casts <= 28 && drift.size() <= 4000, "blizzard budget");
        check(!order.empty() && order[0] == "snow", "blizzard suppressed world snow");
    };
    for (int i = 0; i < 45; ++i)
        tick();
    check(order == std::vector<std::string>{"snow", "blizzard"} && drift.size() > 300,
          "default Same Time or fallback wind missing");
    check(std::any_of(drift.begin(), drift.end(), [](const auto& s) { return s.u0 == .5f; }), "no ground powder");
    const auto start = drift;
    context.seconds = 0;
    context.anchor.y = 15;
    tick();
    unsigned common = 0;
    for (const auto& a : start)
        if (std::any_of(drift.begin(), drift.end(), [&](const auto& b) {
                return a.position.x == b.position.x && a.position.y == b.position.y && a.position.z == b.position.z;
            }))
            ++common;
    check(common > start.size() * .85, "wind followed the camera");
    tick(&calm);
    check(drift.empty() && !casts && liveMeshes == 1, "calm weather used fallback wind");

    check(SetLiveOption(blizzardId, "gusts", 0) && SetLiveOption(blizzardId, "powder", 0), "isolate airborne snow");
    context.seconds = 1.f / 60;
    auto checkDirection = [&](const VibEffectPoint& wind) {
        for (int i = 0; i < 70; ++i)
            tick(&wind);
        auto from = drift;
        tick(&wind);
        unsigned moving = 0;
        for (const auto& a : from)
        {
            check(a.u0 == 0 && a.position.z >= 0, "powder slider or terrain collision");
            if (std::any_of(drift.begin(), drift.end(), [&](const auto& b) {
                    return a.radius == b.radius && (b.position.x - a.position.x) * wind.x > .06f &&
                           b.position.z < a.position.z;
                }))
                ++moving;
        }
        check(moving > from.size() * .85 && moving > 200, "flakes did not follow live wind");
    };
    checkDirection(east);
    checkDirection(west);

    auto above = [](float z) {
        return std::count_if(drift.begin(), drift.end(), [=](const auto& s) { return s.position.z > z; });
    };
    check(above(170) > 15 && !above(257), "default blizzard height");
    check(SetLiveOption(blizzardId, "height", 96), "lower blowing snow");
    for (int i = 0; i < 8; ++i)
        tick(&east);
    check(!above(97) && !drift.empty() &&
              std::any_of(flakes.begin(), flakes.end(), [](const auto& s) { return s.position.z > 200; }),
          "blizzard height clipped the wrong snow layer");
    check(SetLiveOption(blizzardId, "height", 640), "raise blowing snow");
    for (int i = 0; i < 8; ++i)
        tick(&east);
    check(above(400) > 50 && !above(641), "height increase did not fill upper layers");
    check(SetLiveOption(blizzardId, "height", 256), "restore blizzard height");

    wall = true;
    elevated = true;
    context.world_id++;
    unsigned floating = 0, rising = 0, crossings = 0;
    for (int i = 0; i < 200; ++i)
    {
        const auto before = drift;
        tick(&east);
        if (i < 80)
            continue;
        for (const auto& a : before)
        {
            const auto& p = a.position;
            float side = p.x - .5f * p.y;
            if (side < -32 || side >= 0 || p.z < 120 || std::abs(p.y) > 90)
                continue;
            for (const auto& b : drift)
            {
                if (a.radius != b.radius)
                    continue;
                const auto& q = b.position;
                float dx = q.x - p.x, dy = q.y - p.y, dz = q.z - p.z;
                const float step2 = dx * dx + dy * dy + dz * dz;
                if (q.x - .5f * q.y > 0 && step2 < 144)
                    ++crossings;
                if (q.x - .5f * q.y < -4 && step2 < 4 && std::abs(dy) > .1f)
                {
                    ++floating;
                    if (dz > .1f)
                        ++rising;
                }
            }
        }
    }
    std::fprintf(stderr, "Blizzard wall: %u slow lateral samples, %u rising, %u crossings\n", floating, rising,
                 crossings);
    check(floating > 30 && rising > 5 && !crossings, "airborne flakes did not curl against wall");
    elevated = false;
    // Wind paths draws one white head per flake. Follow the same cohort by
    // radius so replacement flakes cannot masquerade as longer wall contact.
    bool floatSlider = false, distanceSlider = false;
    for (const auto& row : MenuPackages())
        if (row.id == blizzardId)
            for (const auto& opt : row.options)
            {
                if (!opt.slider || opt.minimum != 1 || opt.step != 1 || opt.value != 1 || opt.suffix != "x")
                    continue;
                if (opt.key == "walltime")
                    floatSlider = opt.maximum == 4;
                if (opt.key == "distance")
                    distanceSlider = opt.maximum == 8;
            }
    check(floatSlider, "missing 1x-4x wall float slider");
    check(distanceSlider, "missing 1x-8x visible distance slider");
    check(SetLiveOption(blizzardId, "view", 1) && SetLiveOption(blizzardId, "height", 640), "track wall float time");
    wallHalfWidth = 640;
    context.seconds = 1.f / 15;
    auto wallSurvivors = [&](bool extend) {
        context.world_id++;
        for (int i = 0; i < 40; ++i)
            tick(&east);
        std::vector<float> cohort;
        auto atWall = [](const auto& s) {
            return s.rgb == 0xe7f2ff && s.position.x >= -30 && s.position.x <= -4 &&
                   std::abs(s.position.y) < wallHalfWidth;
        };
        for (const auto& s : drift)
            if (atWall(s) && s.position.z > 55)
                cohort.push_back(s.radius);
        const auto startCount = cohort.size();
        if (extend)
            check(SetLiveOption(blizzardId, "walltime", 4), "extend live wall contact");
        size_t afterSix = 0;
        for (int i = 1; i <= 180; ++i)
        {
            tick(&east);
            cohort.erase(std::remove_if(cohort.begin(), cohort.end(),
                                        [&](float r) {
                                            return std::none_of(drift.begin(), drift.end(), [&](const auto& s) {
                                                return s.radius == r && atWall(s);
                                            });
                                        }),
                         cohort.end());
            if (i == 90)
                afterSix = cohort.size();
        }
        std::fprintf(stderr, "Wall float %dx: %zu at start, %zu at 6s, %zu at 12s\n", extend ? 4 : 1, startCount,
                     afterSix, cohort.size());
        // Airborne lifetime was at most 5.6s in 1.1, now at most 11.2s at 1x.
        check(afterSix > 0, "wall lifetime did not exceed the old maximum");
        return cohort.size();
    };
    check(wallSurvivors(false) == 0, "default wall lifetime did not expire");
    check(wallSurvivors(true) > 0, "4x did not prolong flakes already at the wall");
    // The same flakes that slowed at a knee-high lip should be accelerated
    // back over it, even with maximum wall time. Ignore replacement sprites.
    wallTop = 60.f;
    context.seconds = 1.f / 60;
    context.world_id++;
    check(SetLiveOption(blizzardId, "height", 256), "short ledge setup");
    struct Tracked
    {
        float radius, lastX;
        bool cleared;
    };
    std::vector<Tracked> low;
    unsigned pickedUp = 0;
    for (int frame = 0; frame < 330; ++frame)
    {
        tick(&east);
        if (frame < 90)
            continue;
        for (const auto& s : drift)
        {
            const auto& p = s.position;
            if (s.rgb != 0xe7f2ff || std::abs(p.y) > 500 || p.x < -30 || p.x > 75)
                continue;
            auto it = std::find_if(low.begin(), low.end(), [&](const auto& t) { return t.radius == s.radius; });
            if (it == low.end())
            {
                if (p.x < -4 && p.z < wallTop - 7)
                    low.push_back({s.radius, p.x, false});
                continue;
            }
            if (!it->cleared && p.x >= 15 && p.z > wallTop && p.x - it->lastX > 2 && p.x - it->lastX < 14)
            {
                it->cleared = true;
                ++pickedUp;
            }
            it->lastX = p.x;
        }
    }
    std::fprintf(stderr, "Low ledge: %u wind pickups from %zu approaching flakes\n", pickedUp, low.size());
    check(pickedUp >= 5, "flakes failed to rejoin wind past a short obstacle");
    wallTop = 0.f;
    check(SetLiveOption(blizzardId, "walltime", 1) && SetLiveOption(blizzardId, "view", 0) &&
              SetLiveOption(blizzardId, "height", 256),
          "restore wall float defaults");
    wallHalfWidth = 150;
    context.seconds = 1.f / 60;
    context.world_id++;
    check(SetLiveOption(blizzardId, "powder", 200) && SetLiveOption(blizzardId, "density", 0),
          "isolate blowing powder");
    unsigned clear = 0, sheltered = 0, diverted = 0, refreshCasts = 0;
    for (int i = 0; i < 300; ++i)
    {
        tick(&east);
        if (i < 60)
            continue;
        refreshCasts += casts;
        for (const auto& s : drift)
        {
            const auto& p = s.position;
            if (p.x > 55 && p.x < 140)
            {
                if (std::abs(p.y) < 100)
                    ++sheltered;
                if (std::abs(p.y - 350) < 100)
                    ++clear;
            }
        }
        // Three samples in a diffuse plume trace its actual 3D velocity.
        for (size_t j = 0; j + 2 < drift.size(); ++j)
        {
            if (drift[j].u0 != .5f)
                continue;
            const auto& a = drift[j].position;
            const auto& b = drift[j + 1].position;
            if (a.x < 0 && a.x > -160 && (a.y - b.y) * a.y > 100)
                ++diverted;
            j += 2;
        }
    }
    std::printf("Blizzard: %u casts in 240 warmed frames, %u open vs %u sheltered samples, %u diverted plumes\n",
                refreshCasts, clear, sheltered, diverted);
    check(refreshCasts > 0 && refreshCasts < 2500 && clear > 100 && sheltered * 3 < clear && diverted > 10,
          "wind cache, deflection or leeward shelter");
    wall = false;
    check(SetLiveOption(blizzardId, "density", 200) && SetLiveOption(blizzardId, "wind", 200) &&
              SetLiveOption(blizzardId, "gusts", 200),
          "maximum blizzard controls");
    context.anchor = {-5000, 8000, 0};
    context.seconds = 1.f / 30;
    for (int i = 0; i < 105; ++i)
    {
        context.anchor.x += i < 60 ? 35 : -35;
        tick(&east);
        if (i > 20)
            check(drift.size() > 300, "blizzard missing after teleport or reversal");
        for (const auto& s : drift)
            check(std::abs(s.position.x - context.anchor.x) < 900 && std::abs(s.position.y - context.anchor.y) < 900,
                  "blizzard retained old world positions");
    }
    check(SetLiveOption(blizzardId, "wind", 0), "turn off wind");
    tick(&east);
    check(!casts && drift.empty() && liveMeshes == 1, "zero wind affected base snow or retained geometry");
    check(SetLiveOption(blizzardId, "wind", 100), "restore wind");
    for (int i = 0; i < 24; ++i)
        tick(&east);
    check(liveMeshes == 2, "resuming blizzard");
    check(SetLiveOption(blizzardId, "view", 1), "wind paths view");
    Frame(true);
    for (int i = 0; i < 25; ++i)
        tick(&east);
    unsigned airPaths = 0, groundPaths = 0, white = 0;
    for (const auto& s : drift)
    {
        if (s.rgb == 0xe7f2ff)
            ++white;
        if (s.rgb == 0xffce75 || s.rgb == 0x5cdef5 || s.rgb == 0x489fdc)
        {
            if (s.position.z > 120)
                ++airPaths;
            if (s.position.z < 55)
                ++groundPaths;
        }
    }
    check(airPaths > 50 && groundPaths > 50 && white > 100, "wind paths missing airborne, ground or white flakes");
    auto distance = [&](const auto& s) {
        return std::hypot(s.position.x - context.anchor.x, s.position.y - context.anchor.y);
    };
    check(SetLiveOption(blizzardId, "distance", 8), "extend visible distance");
    unsigned farPaths = 0;
    for (int i = 0; i < 115; ++i)
    {
        context.anchor.x += i < 75 ? 8 : -8;
        tick(&east);
        if (i >= 90)
            for (const auto& s : drift)
                if ((s.rgb == 0xffce75 || s.rgb == 0x5cdef5 || s.rgb == 0x489fdc) && distance(s) > 3000)
                    ++farPaths;
    }
    unsigned nearSnow = 0, farSnow = 0, farPowder = 0;
    for (const auto& s : drift)
    {
        float r = distance(s);
        if (r < 700 && s.rgb == 0xe7f2ff)
            ++nearSnow;
        if (r > 5300 && s.rgb == 0xe7f2ff)
            ++farSnow;
        if (r > 3800 && s.u0 == .5f)
            ++farPowder;
    }
    std::fprintf(stderr, "8x distance: %u near, %u outer flakes, %u outer powder, %u path samples\n", nearSnow, farSnow,
                 farPowder, farPaths);
    check(nearSnow > 300 && farSnow > 10 && farPowder > 3 && farPaths > 0,
          "extended range diluted near snow or lost distant powder, paths or flakes");
    const auto extended = drift;
    context.seconds = 0;
    context.anchor.y += 15;
    tick(&east);
    unsigned fixed = 0;
    for (const auto& a : extended)
        if (distance(a) > 5300 && a.rgb == 0xe7f2ff)
            if (std::any_of(drift.begin(), drift.end(), [&](const auto& b) {
                    return a.position.x == b.position.x && a.position.y == b.position.y && a.position.z == b.position.z;
                }))
                ++fixed;
    check(fixed > farSnow * .8, "distant snow followed the camera");
    check(SetLiveOption(blizzardId, "view", 0), "snow view");
    context.seconds = 1.f / 30;
    tick(&east);
    check(std::any_of(drift.begin(), drift.end(), [&](const auto& s) { return distance(s) > 5300; }),
          "distant snow missing without paths");
    check(SetLiveOption(blizzardId, "distance", 3), "partial distance band");
    for (int i = 0; i < 30; ++i)
        tick(&east);
    check(std::none_of(drift.begin(), drift.end(), [&](const auto& s) { return distance(s) > 2304; }) &&
              std::any_of(drift.begin(), drift.end(), [&](const auto& s) { return distance(s) > 2050; }),
          "3x distance cutoff");
    check(SetLiveOption(blizzardId, "distance", 1), "restore normal distance");
    tick(&east);
    check(std::none_of(drift.begin(), drift.end(), [&](const auto& s) { return distance(s) > 900; }),
          "reduced range kept old distant snow");
    roofs = true;
    context.anchor = {};
    context.world_id++;
    for (int i = 0; i < 40; ++i)
    {
        tick(&east);
        for (const auto& s : drift)
        {
            // One probe spacing of margin at the roof edges for the end of a trail.
            check(s.position.x > -540 && (s.position.x > -175 || s.position.z >= 280), "blowing snow below high cover");
        }
    }
    roofs = false;
    hasDevice = true;
    tick(&east);
    check(gpuActive && gpuSubmissions == 1 && order == std::vector<std::string>{"snow", "GPU"} && !casts &&
              liveMeshes == 1 && drift.empty(),
          "GPU retained or duplicated the Classic mesh");
    check(gpuControls.particles == 100000 && gpuControls.simulation == 8 && gpuControls.visible == 1 &&
              gpuControls.collision == 8 && gpuControls.quality == 3 && gpuControls.budget_ms == 3,
          "GPU slider defaults");
    check(SetLiveOption(blizzardId, "particles", 200) && SetLiveOption(blizzardId, "distance", 8) &&
              SetLiveOption(blizzardId, "collision", 2) && SetLiveOption(blizzardId, "simulation", 4) &&
              SetLiveOption(blizzardId, "quality", 4) && SetLiveOption(blizzardId, "budget", 8) &&
              SetLiveOption(blizzardId, "height", 1472) && SetLiveOption(blizzardId, "walltime", 4) &&
              SetLiveOption(blizzardId, "view", 1),
          "live GPU controls");
    tick(&east);
    check(gpuControls.particles == 200000 && gpuControls.visible == 8 && gpuControls.simulation == 4 &&
              gpuControls.collision == 2 && gpuControls.quality == 4 && gpuControls.budget_ms == 8 &&
              gpuControls.height == 1472 && gpuControls.wall_time == 4 && gpuControls.paths == 1 &&
              gpuControls.flakes == 200 && gpuControls.gusts == 200 && gpuControls.powder == 200 &&
              gpuControls.wind == 100 && gpuSubmissions == 2,
          "GPU controls did not reach the renderer");
    tick(&calm);
    check(!gpuActive && gpuRetired == 1 && liveMeshes == 1, "calm weather retained GPU field");
    tick(&east);
    check(SetLiveOption(blizzardId, "renderer", 0), "select Classic");
    for (int i = 0; i < 12; ++i)
        tick(&east);
    check(!gpuActive && gpuRetired == 2 && !drift.empty() && liveMeshes == 2, "GPU to Classic switch");
    check(SetLiveOption(blizzardId, "renderer", 1), "reselect GPU");
    tick(&east);
    check(gpuActive && liveMeshes == 1 && drift.empty(), "Classic to GPU switch");
    hasDevice = false;
    for (int i = 0; i < 12; ++i)
        tick(&east);
    check(!gpuActive && gpuRetired == 3 && !drift.empty() && liveMeshes == 2, "device failure fallback");
    hasDevice = true;
    tick(&east);
    RunEffectPass(nullptr, 0, context);
    check(!gpuActive && gpuRetired == 4 && !liveMeshes, "weather transition retained GPU field");
    tick(&east);
    check(SetLiveEnabled(blizzardId, false, refresh) && liveMeshes == 1 && !gpuActive && gpuRetired == 5,
          "unload just blizzard");
    hasDevice = false;
    RunEffectPass(nullptr, 0, context);
    check(liveMeshes == 0 && SetLiveEnabled(meteorId, true, refresh), "restore weather fixtures");
}

void checkRain()
{
    roofs = true;
    VibEffectFrame context{{0,0,0}, 7, 1.f/60, 0, 0};
    EffectInput rain{"weather.rain", 1.f};
    auto tick = [&](unsigned mask = 1) {
        drops.clear();
        splashes.clear();
        casts = 0;
        check(RunEffectPass(&rain, 1, context) == mask, "rain composition");
        check(casts <= 64, "rain cast budget");
        for (const auto& d : drops) {
            const auto& p = d.position;
            check(p.x >= -400 && (p.x >= 0 || p.z - d.radius >= 300), "rain under a roof");
            check(p.x > 450 || p.z - d.radius >= 0, "rain under terrain");
        }
        for (const auto& s : splashes) {
            const auto& p = s.position;
            check((p.x >= -7 && p.x <= 457 && p.z > 0 && p.z < 7) ||
                  (p.x >= -407 && p.x <= 7 && p.z > 300 && p.z < 307), "splash without a surface");
        }
    };
    unsigned ground = 0, roof = 0, total = 0;
    for (int i = 0; i < 360; ++i) {
        tick();
        if (i >= 60) total += casts;
        for (const auto& s : splashes) (s.position.z > 300 ? roof : ground)++;
    }
    std::printf("Rain over 300 stationary frames: %u casts after warmup\n", total);
    check(total > 0 && total < 3000, "rain path cache refresh rate");
    check(ground && roof && drops.size() > 100, "missing rain or surface impacts");
    check(trailSamples >= drops.size()*3, "missing world-space rain trails");
    const auto start = drops;
    context.seconds = 0;
    context.anchor.x += 15;
    tick();
    unsigned fixed = 0;
    for (const auto& a : start)
        if (std::any_of(drops.begin(), drops.end(), [&](const auto& b) {
            return a.position.x == b.position.x && a.position.y == b.position.y && a.position.z == b.position.z;
        })) ++fixed;
    check(fixed > start.size()*.85, "rain followed the player");
    context.seconds = .02f;
    tick();
    const auto normal = drops;
    check(SetLiveOption(rainId, "speed", 300), "triple rain speed");
    tick();
    unsigned faster = 0;
    for (const auto& a : start) {
        auto samePath = [&](const auto& b) { return a.position.x == b.position.x && a.position.y == b.position.y; };
        auto b = std::find_if(normal.begin(), normal.end(), samePath);
        auto c = std::find_if(drops.begin(), drops.end(), samePath);
        if (b != normal.end() && c != drops.end() &&
            std::abs(b->position.z - c->position.z - 3*(a.position.z - b->position.z)) < .01f) ++faster;
    }
    check(faster > 100, "changing rain speed reset the drops");
    check(SetLiveOption(rainId, "height", 210), "lower rain ceiling");
    tick();
    check(!drops.empty() && std::all_of(drops.begin(), drops.end(), [](const auto& d) {
        return d.position.x >= 0 && d.position.z < 210;
    }), "rain spawned inside a building or above the ceiling");
    check(SetLiveOption(rainId, "height", 1470) && SetLiveOption(rainId, "density", 200), "increase rain");
    context.seconds = 1.f/30;
    for (int i = 0; i < 60; ++i) tick();
    check(drops.size() > 900 && !splashes.empty(), "high density rain");
    for (int i = 0; i < 60; ++i) {
        context.anchor.y += (i < 30 ? 1 : -1) * 1000.f/30;
        tick();
        check(drops.size() > 300, "empty rain field on fast reversal");
    }
    check(SetLiveOption(rainId, "density", 0), "clear rain");
    tick();
    check(!casts && !liveMeshes, "zero rain retained splashes or casts");
    check(SetLiveOption(rainId, "density", 100), "resume rain");
    for (int mode : {0, 2, 1}) {
        check(SetLiveOption(rainId, "composition", mode), "change rain mode");
        Frame(true);
        tick(mode == 2 ? 0 : 1);
    }
    unsigned refresh = 0;
    check(SetLiveEnabled(rainId, false, refresh) && !liveMeshes, "unload rain");
    tick(0);
    check(drops.empty() && splashes.empty(), "restore vanilla rain");
    roofs = false;
}
}

int weatherEffects()
{
    using namespace NativeMods;
    DisplayHooks hooks{};
    hooks.clear = [] {};
    hooks.dropGeometry = drop;
    hooks.updateSprites = sprites;
    hooks.castSegment = cast;
    hooks.blizzard = gpuBlizzard;
    Start([](const char* line) { std::puts(line); }, nullptr, nullptr, nullptr, nullptr, nullptr, &hooks);
    VibEffectFrame context{{0,0,0}, 7, 1.f/60, 0, 0};
    EffectInput weather[] = {{"weather.snow", .7f}, {"weather.snow", .3f}};
    auto tick = [&]() {
        order.clear();
        return RunEffectPass(weather, 2, context);
    };
    Frame(true);
    checkBlizzard();
    check(tick() == 3 && order == std::vector<std::string>{"fire"}, "priority or transition deduplication");
    const char* snowId = "weather.world-snow";
    unsigned refresh = 0;
    // Rows are snow's mode, columns are the meteor mode: Yield, Override, Same Time.
    const std::vector<std::string> expected[3][3] = {
        {{"fire"}, {"fire"}, {"snow", "fire"}},
        {{"snow"}, {"fire"}, {"snow", "fire"}},
        {{"fire", "snow"}, {"fire", "snow"}, {"fire", "snow"}},
    };
    for (const bool snowFirst : {true, false}) {
        check(SetLiveEnabled(snowId, false, refresh) && SetLiveEnabled(meteorId, false, refresh), "unload both VMs");
        check(SetLiveOption(snowId, "composition", 2) && SetLiveOption(meteorId, "composition", 1), "configure unloaded mods");
        check(SetLiveEnabled(snowFirst ? snowId : meteorId, true, refresh), "register first effect");
        check(SetLiveEnabled(snowFirst ? meteorId : snowId, true, refresh), "register second effect");
        check(tick() == 3 && order == expected[2][1], "register using the saved modes");
        for (int snow = 0; snow < 3; ++snow) {
            for (int meteor = 0; meteor < 3; ++meteor) {
                check(SetLiveOption(snowId, "composition", snow) && SetLiveOption(meteorId, "composition", meteor), "change live modes");
                Frame(true);
                const unsigned mask = snow == 2 && meteor == 2 ? 0 : 3;
                check(tick() == mask && order == expected[snow][meteor], "weather composition depends on registration order or mode");
            }
        }
    }
    check(SetLiveOption(snowId, "composition", 1) && SetLiveOption(meteorId, "composition", 1), "restore Override");
    Frame(true);
    for (unsigned i = 0; i < 125; ++i) tick();
    check(hits > 0, "meteors failed to reach ground");
    check(SetLiveEnabled(meteorId, false, refresh), "disable meteor");
    check(liveMeshes == 0 && tick() == 3 && order == std::vector<std::string>{"snow"}, "restore snow");
    for (const auto& p : MenuPackages()) {
        if (p.id == meteorId || p.id == snowId || p.id == rainId)
            check(p.options.at(0).key == "composition" && p.options.at(0).liveValue &&
                p.options.at(0).segments == std::vector<std::string>{"Yield", "Override", "Same Time"}, "weather mode selector");
        if (p.id == snowId || p.id == rainId)
            check(p.options.size() == 4 && std::all_of(p.options.begin() + 1, p.options.end(),
                [](const auto& o) { return o.slider && o.liveValue; }), "three live precipitation sliders");
    }
    check(SetLiveOption(meteorId, "composition", 2), "edit unloaded meteor");
    context.seconds = 0;
    check(SetLiveOption(snowId, "height", 210), "lower ceiling");
    tick();
    check(!flakes.empty() && std::all_of(flakes.begin(), flakes.end(), [](const auto& f) { return f.position.z < 210; }), "low spawn ceiling");
    const auto shallow = flakes.size();
    check(SetLiveOption(snowId, "height", 1470), "raise ceiling");
    tick();
    check(flakes.size() > 2*shallow && std::any_of(flakes.begin(), flakes.end(),
        [](const auto& f) { return f.position.z > 1300; }), "high spawn ceiling");
    const auto normal = flakes.size();
    check(SetLiveOption(snowId, "density", 200), "denser snow");
    tick();
    check(flakes.size() > normal*1.8, "density did not add flakes");
    check(SetLiveOption(snowId, "density", 0), "clear snow");
    check(tick() == 3 && order.empty(), "zero density should retain the replacement and draw no snow");
    check(SetLiveOption(snowId, "height", 630) && SetLiveOption(snowId, "density", 100), "restore defaults");
    tick();
    const auto starting = flakes;
    context.seconds = .02f;
    tick();
    const auto slow = flakes;
    check(SetLiveOption(snowId, "speed", 300), "raise fall speed");
    tick();
    unsigned faster = 0;
    for (const auto& a : starting) {
        auto nearby = [&](const auto& b) { return std::abs(a.position.x-b.position.x) < 1 && std::abs(a.position.y-b.position.y) < 1 && a.radius == b.radius; };
        auto b = std::find_if(slow.begin(), slow.end(), nearby);
        auto c = std::find_if(flakes.begin(), flakes.end(), nearby);
        if (b != slow.end() && c != flakes.end()) {
            const float dz = a.position.z - b->position.z;
            if (dz > 0 && std::abs(b->position.z - c->position.z - 3*dz) < .01f) ++faster;
        }
    }
    check(faster > 100, "fall speed should triple without repositioning existing flakes");
    check(SetLiveOption(snowId, "speed", 100), "restore fall speed");
    const auto old = flakes;
    context.seconds = 0;
    context.anchor.x += 15;
    tick();
    unsigned common = 0;
    for (const auto& a : old)
        if (std::any_of(flakes.begin(), flakes.end(), [&](const auto& b) {
            return a.position.x == b.position.x && a.position.y == b.position.y && a.position.z == b.position.z;
        })) ++common;
    check(common > old.size()*.85 && common > 100, "flakes followed the player");
    context.seconds = 1.f/30;
    for (unsigned i = 0; i < 60; ++i) {
        context.anchor.x += (i < 30 ? 1 : -1) * 1000.f/30;
        tick();
        check(flakes.size() > 100, "empty field on fast reversal");
    }
    check(SetLiveEnabled(meteorId, true, refresh), "enable meteor");
    Frame(true);
    check(tick() == 3 && order == std::vector<std::string>{"snow", "fire"}, "restore mode chosen while unloaded");
    mode(2);
    check(tick() == 3 && order == std::vector<std::string>{"snow", "fire"}, "sequential composition order");
    mode(0);
    check(tick() == 3 && order == std::vector<std::string>{"snow"} && liveMeshes == 1, "yield to existing provider");
    check(SetLiveEnabled("weather.world-snow", false, refresh), "disable snow");
    check(tick() == 3 && order == std::vector<std::string>{"fire"}, "fallback was not promoted");
    mode(2);
    check(tick() == 0 && order == std::vector<std::string>{"fire"}, "append must retain vanilla");
    mode(1);
    reloadMeteor();
    check(tick() == 3 && order.size() == 1, "live reload callback");
    const char* source = "native-mods/fire-meteors/res/main.luau";
    std::ifstream file(source);
    std::string original{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
    file.close();
    std::ofstream(source) << "error('invalid update')";
    reloadMeteor();
    check(tick() == 3 && order.size() == 1, "failed reload lost previous callback");
    RunEffectPass(nullptr, 0, context);
    check(liveMeshes == 0, "weather end leaked visuals");
    check(SetLiveEnabled(meteorId, false, refresh) && tick() == 0 && order.empty(), "restore vanilla");
    check(!SetLiveEnabled(meteorId, true, refresh) && tick() == 0, "enable used the unloaded VM");
    std::ofstream(source) << original;
    check(SetLiveEnabled(meteorId, true, refresh) && tick() == 3 && order.size() == 1, "enable after repairing source");
    check(SetLiveEnabled("test.emitter", true, refresh), "enable custom producer");
    Frame(true);
    check(liveMeshes == 2, "script-defined effect was not drawn");
    RunEffectPass(nullptr, 0, context);
    check(liveMeshes == 1, "weather pass retired an unrelated producer");
    check(SetLiveEnabled("test.emitter", false, refresh) && liveMeshes == 0, "producer unload leaked consumer geometry");
    checkRain();
    return 0;
}
