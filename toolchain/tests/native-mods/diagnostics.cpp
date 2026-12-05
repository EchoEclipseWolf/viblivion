#include "NativeMods/Activity.h"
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
unsigned chord, scans, inspections;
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
        [](bool visible) { gridChanges.push_back(visible); }};
    Start([](const char* s) { std::puts(s); }, nullptr, nullptr, nullptr, scan, nullptr, &hooks);
    tick();
    require(gridChanges.empty(), "path grid starts hidden");
    tick(0x41); // F7 in the shipped Luau viewer
    tick(0x40); // another package requests the same view
    tick(0x41);
    tick();
    require(gridChanges == std::vector<bool>{true}, "shared view remains visible without rebuilding");
    tick(0x40);
    require(gridChanges == std::vector<bool>{true, false}, "last reader releases the view");
    tick(0x41);
    Frame(false);
    tick();
    tick(0x41);
    require(gridChanges == std::vector<bool>{true, false, true, false, true, false}, "world transition");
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
