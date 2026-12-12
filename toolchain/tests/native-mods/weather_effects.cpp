#include "NativeMods/ModSettings.h"
#include "NativeMods/NativeMods.h"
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
unsigned liveMeshes = 0, hits = 0;
unsigned casts = 0, trailSamples = 0;
bool roofs = false;
std::vector<std::string> order;
std::vector<VibSceneSprite> flakes, drops, splashes;

void check(bool value, const char* message) { if (!value) throw std::runtime_error(message); }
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
    } else if (path == "textures/sky/snowflake.dds") {
        order.emplace_back("snow");
        flakes = batch;
    } else order.emplace_back("fire");
    if (!previous) ++liveMeshes;
    return previous ? previous : new int;
}
void drop(void* mesh) { delete static_cast<int*>(mesh); --liveMeshes; }
bool cast(VibEffectPoint a, VibEffectPoint b, VibEffectPoint& hit)
{
    ++casts;
    float z = 0;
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
    Start([](const char* line) { std::puts(line); }, nullptr, nullptr, nullptr, nullptr, nullptr, &hooks);
    VibEffectFrame context{{0,0,0}, 7, 1.f/60, 0, 0};
    EffectInput weather[] = {{"weather.snow", .7f}, {"weather.snow", .3f}};
    auto tick = [&]() {
        order.clear();
        return RunEffectPass(weather, 2, context);
    };
    Frame(true);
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
