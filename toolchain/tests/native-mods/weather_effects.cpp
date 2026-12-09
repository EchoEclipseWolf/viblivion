#include "NativeMods/ModSettings.h"
#include "NativeMods/NativeMods.h"
#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>

namespace {
using namespace NativeMods;
const char* meteorId = "weather.fire-meteors";
unsigned liveMeshes = 0, hits = 0;
std::vector<std::string> order;
std::vector<VibSceneSprite> flakes;

void check(bool value, const char* message) { if (!value) throw std::runtime_error(message); }
void* sprites(void* previous, const char* texture, const std::vector<VibSceneSprite>& batch)
{
    bool snow = std::string(texture) == "textures/sky/snowflake.dds";
    order.emplace_back(snow ? "snow" : "fire");
    if (snow) flakes = batch;
    if (!previous) ++liveMeshes;
    return previous ? previous : new int;
}
void drop(void* mesh) { delete static_cast<int*>(mesh); --liveMeshes; }
bool cast(VibEffectPoint a, VibEffectPoint b, VibEffectPoint& hit)
{
    if (a.z < 0 || b.z > 0) return false;
    float fraction = a.z / (a.z-b.z);
    hit = {a.x + (b.x-a.x)*fraction, a.y + (b.y-a.y)*fraction, 0};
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
    for (unsigned i = 0; i < 125; ++i) tick();
    check(hits > 0, "meteors failed to reach ground");
    unsigned refresh = 0;
    check(SetLiveEnabled(meteorId, false, refresh), "disable meteor");
    check(liveMeshes == 0 && tick() == 3 && order == std::vector<std::string>{"snow"}, "restore snow");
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
    return 0;
}
