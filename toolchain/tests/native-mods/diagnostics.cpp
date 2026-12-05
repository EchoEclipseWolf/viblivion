#include "NativeMods/Activity.h"
#include "NativeMods/Navigation.h"
#include "NativeMods/ModSettings.h"
#include "NativeMods/NativeMods.h"
#include <chrono>
#include <thread>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace
{
using Clock = std::chrono::steady_clock;
using namespace NativeMods;
unsigned chord, scans, inspections, navScans, meshes, drops;
bool edgePresent = true;
unsigned yellowVertices;
void scanNavigation(NavigationSnapshot& snapshot)
{
    ++navScans;
    PathData sample;
    sample.points = {{0, 0, 10, 20, 30}, {1, VIB_PATH_PREFERRED, 100, 20, 30}};
    if (edgePresent) sample.edges = {{0, 42, 1, 100, 20, 30}, {1, 42, 0, 10, 20, 30}};
    snapshot.update(42, 1000, sample);
}
struct Card {
    std::string title, caption, first;
    uint32_t count;
    float fraction;
};
std::vector<Card> cards;
void require(bool ok, const char* reason)
{
    if (!ok) {
        std::fprintf(stderr, "diagnostics: %s\n", reason);
        std::exit(1);
    }
}
void collect(const char*, const VibPanel& p)
{
    cards.push_back(
        {p.title, p.caption, p.count ? p.lines[0].label : "", p.count, p.count ? p.lines[0].fraction : 0});
    if (p.anchor == VIB_PANEL_TOP_LEFT)
        for (uint32_t i = 1; i < p.count; ++i)
            require(p.lines[i - 1].fraction >= p.lines[i].fraction, "bar order");
}
int inspect(uint32_t id, VibActorDetails* d)
{
    ++inspections;
    require(id == 2, "offscreen actor inspected");
    d->level = 9;
    d->actor.health = 110;
    d->magicka = 70;
    d->fatigue = 200;
    d->attributes[0] = 71;
    std::strcpy(d->actor.name, "Archer");
    std::strcpy(d->package_type, "Travel");
    std::strcpy(d->package_name, "TownPatrol");
    return 1;
}
int anchor(uint32_t id, float* x, float* y, float* z)
{
    *x = id == 2 ? .5f : -1.f;
    *y = .6f;
    *z = 1;
    return 1;
}
int project(float x, float y, float, float* sx, float* sy)
{
    *sx = x;
    *sy = y;
    return x >= 0;
}
void scan(void* ctx, ActorSink emit)
{
    ++scans;
    emit(ctx, {20, 7, 1, 0, 1});
    emit(ctx, {2, 9, 1, 0, 1});
    emit(ctx, {3, 10, 1, 1, 2});
}
void tick(unsigned key = 0)
{
    chord = key;
    PollShortcuts();
    Frame(true);
}
void measureScopes(const char* state)
{
    std::vector<double> times;
    int id = 0;
    for (int frame = 0; frame < 120; ++frame) {
        auto start = Clock::now();
        for (int i = 0; i < 1000; ++i) {
            ActivityScope scope(VIB_ACTIVITY_SCRIPT, &id, 1, "Bench");
        }
        times.push_back(std::chrono::duration<double, std::micro>(Clock::now() - start).count());
    }
    std::sort(times.begin(), times.end());
    std::printf("%s p95 for 1000 empty script scopes: %.2f us\n", state, times[114]);
}
} // namespace

int runDiagnostics()
{
    static std::vector<bool> gridChanges;
    static const DisplayHooks hooks{
        {inspect, anchor}, project, [] { cards.clear(); }, collect, [](uint32_t key) { return key == chord; },
        [](bool visible) { gridChanges.push_back(visible); }, scanNavigation,
        [](const std::vector<VibDrawVertex>& lines, const std::vector<VibDrawVertex>& triangles) -> void* {
            ++meshes;
            require(triangles.size() == 48 && triangles[0].rgb == 0xff0000 && triangles[24].rgb == 0xff,
                    "Luau generated two eight-face markers");
            require(triangles[0].z > 77 && triangles[0].z < 78, "Luau sets marker dimensions and offset");
            yellowVertices = unsigned(lines.size());
            for (const auto& v : lines) require(v.rgb == 0xffff00 && v.z == 35, "Luau edge style");
            return new int;
        }, [](void* handle) { ++drops; delete static_cast<int*>(handle); },
        [](uint32_t a, uint32_t from, uint32_t b, uint32_t to, bool enabled) -> int {
            require(a == 42 && b == 42 && from == 0 && to == 1, "independent mod selected live endpoints");
            edgePresent = enabled;
            return 1;
        }};
    Start([](const char* s) { std::puts(s); }, nullptr,
          [](uint32_t id, VibActorSnapshot* out) { out->cell_id = 42; return int(id == 0x14); },
          nullptr, scan, nullptr, &hooks);
    tick();
    require(gridChanges.empty() && !navScans && !meshes, "hidden viewer is dormant");
    tick(0x41);
    require(meshes == 1 && yellowVertices == 2 && gridChanges.empty(), "viewer uses only generic geometry");
    tick(0x40); // second package reads the same snapshot and requests the legacy console-style view
    require(navScans == 2 && meshes == 1 && gridChanges == std::vector<bool>{true}, "shared read, retained mesh");
    tick(0x42); // independent editing mod cuts the edge
    tick();
    require(!edgePresent && !yellowVertices && meshes == 2 && drops == 1, "live edit invalidates one cell");
    tick(0x42);
    tick();
    require(edgePresent && yellowVertices == 2 && meshes == 3, "independent mod restores edge");
    tick(0x41);
    require(drops == 3 && gridChanges.size() == 1, "hiding package-owned geometry preserves legacy view");
    tick(0x40);
    require(gridChanges == std::vector<bool>{true, false}, "legacy view released");
    tick(0x41);
    Frame(false);
    tick();
    tick(0x41);
    require(meshes == 5 && drops == 5, "world unload drops retained geometry before streaming resumes");
    measureScopes("hidden");
    require(!recording && cards.empty() && !scans && !inspections, "hidden should be dormant");
    tick(VIB_F10);
    require(recording && cards.size() == 1 && !cards[0].count, "first-window warmup");
    tick();
    int slow, fast, outer, native, other[12];
    for (int i = 0; i < 150; ++i) {
        ActivityScope scope(VIB_ACTIVITY_NATIVE, &native, 0, "Native");
    }
    RememberFormName(&fast, "Fast");
    for (int i = 0; i < 120; ++i) {
        ActivityScope scope(VIB_ACTIVITY_SCRIPT, &fast, 1, nullptr);
    }
    for (int i = 0; i < 12; ++i) {
        ActivityScope scope(VIB_ACTIVITY_SCRIPT, other + i, 10 + i, nullptr);
    }
    {
        ActivityScope parent(VIB_ACTIVITY_SCRIPT, &outer, 2, "Outer");
        ActivityScope child(VIB_ACTIVITY_SCRIPT, &slow, 3, "Slow");
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(1010));
    tick();
    require(cards.size() == 1 && cards[0].first == "Slow" && cards[0].fraction == 1 && cards[0].count == 10,
            "self time ranking");
    tick(VIB_CTRL | VIB_F10);
    require(cards.size() == 1 && cards[0].first == "Fast", "frequency ranking");
    auto options = MenuPackages();
    for (auto& mod : options)
        for (auto& option : mod.options)
            if (option.key == "native") option.value = 1;
    ApplyMenu(options);
    tick();
    require(cards.size() == 1 && cards[0].first == "Native", "native callback inclusion");
    tick(VIB_SHIFT | VIB_F10);
    require(cards.size() == 1 && cards[0].count > 0 && cards[0].count <= 10 && cards[0].caption.find("11-") != std::string::npos,
            "pagination");
    tick(0x3c);
    require(cards.size() == 2, "Luau reads same completed window");
    tick(VIB_ALT | VIB_F10);
    require(cards.size() == 2 && cards[0].title.find("Archer") != std::string::npos &&
                cards[0].caption.find("110") != std::string::npos &&
                cards[0].first.find("TownPatrol") != std::string::npos,
            "visible label stats and package");
    for (auto& mod : options)
        for (auto& option : mod.options)
            if (option.key == "stats") option.value = 1;
    ApplyMenu(options);
    tick();
    require(cards.size() == 2 && cards[0].count == 3 && cards[0].first.find("STR 71") != std::string::npos,
            "live attribute option");
    tick(VIB_ALT | VIB_F10);
    measureScopes("sampling");
    tick(VIB_F10);
    require(!recording && cards.empty(), "stop on hide");
    auto mods = MenuPackages();
    for (auto& mod : mods)
        if (mod.id == "tools.script-activity")
            for (auto& op : mod.options)
                if (op.key == "display") op.value = VIB_CTRL | 0x40;
    ApplyMenu(mods);
    tick(VIB_F10);
    require(!recording, "old chord detached");
    tick(VIB_CTRL | 0x40);
    require(recording && cards.size() == 1 && !cards[0].count, "new chord starts fresh window");
    auto reload = MenuPackages();
    for (auto& mod : reload)
        if (mod.id == "tools.script-activity") mod.reload = true;
    ApplyMenu(reload);
    tick();
    require(!recording && cards.empty(), "reload discards the old display");
    tick(VIB_CTRL | 0x40);
    require(recording && cards.size() == 1, "reload keeps the saved binding");
    Frame(false);
    require(!recording && cards.empty(), "world unload");
    return 0;
}
