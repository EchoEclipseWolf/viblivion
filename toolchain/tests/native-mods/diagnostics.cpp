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
bool edgePresent = true, attached = true, oneWay = false;
unsigned gridId = 1000;
unsigned yellowVertices;
void scanNavigation(NavigationSnapshot& snapshot)
{
    ++navScans;
    if (!attached) return;
    PathData sample;
    sample.points = {{0, 0, 10, 20, 30}, {1, VIB_PATH_PREFERRED, 100, 20, 30}};
    if (edgePresent) sample.edges = {{0, 42, 1, 100, 20, 30}, {1, 42, 0, 10, 20, 30}};
    if (oneWay && edgePresent) sample.edges.pop_back();
    snapshot.update(42, gridId, sample);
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
void scan(ActorBatch& batch)
{
    ++scans;
    batch.add({20, 7, 1, 0, 1});
    batch.add({2, 9, 1, 0, 1});
    batch.add({3, 10, 1, 1, 2});
}
void tick(unsigned key = 0)
{
    chord = key;
    PollShortcuts();
    Frame(true);
}
void setEnabled(const char* id, bool enabled)
{
    unsigned refresh = 0;
    require(SetLiveEnabled(id, enabled, refresh), "toolbar can change package activation");
    for (const auto& row : MenuPackages())
        if (row.id == id) {
            require(row.live && row.enabled == enabled && row.status == (enabled ? "Active" : "Off"),
                    "toolbar reports the effective state before F11 closes");
            return;
        }
    require(false, "missing package");
}
void showFromMenu(const char* id)
{
    auto pages = MenuPackages();
    auto it = std::find_if(pages.begin(), pages.end(), [id](const MenuPackage& p) { return p.id == id; });
    require(it != pages.end() && !it->options.empty(), "viewer page exists");
    auto row = std::find_if(it->options.begin(), it->options.end(), [](const MenuOption& o) { return o.key == "active"; });
    require(row == it->options.begin() && row->kind == VIB_PAGE_OPTION && row->label == "Show" &&
            row->minimum == 0 && row->maximum == 1 && row->value == 0, "standard Off/On setting");
    require(row->liveValue && SetLiveOption(id, "active", 1), "menu writes to the mod");
    ApplyMenu(pages); // Closing an older snapshot must preserve the live change.
    require(RefreshPage(*it) && row->value == 1, "ordinary page refresh reads the mod");
    tick();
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

void startDiagnosticHost()
{
    static const DisplayHooks hooks{
        {inspect, anchor}, project, [] { cards.clear(); }, collect, [](uint32_t key) { return key == chord; },
        scanNavigation,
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
}

int runDiagnostics()
{
    startDiagnosticHost();
    auto pages = MenuPackages();
    auto reader = std::find_if(pages.begin(), pages.end(), [](const MenuPackage& p) { return p.id == "test.reader"; });
    require(reader != pages.end(), "independent settings provider");
    auto range = std::find_if(reader->options.begin(), reader->options.end(), [](const MenuOption& o) { return o.key == "distance"; });
    require(range != reader->options.end() && range->value == -4, "bound range initial value");
    tick();
    require(RefreshPage(*reader) && range->value == 6, "refresh reads direct mod writes to a numeric range");
    require(!SetLiveOption(reader->id, "distance", 5) && SetLiveOption(reader->id, "distance", -8) &&
            RefreshPage(*reader) && range->value == -8, "menu writes validated stepped values");
    require(!navScans && !meshes, "hidden viewer is dormant");
    constexpr auto probe = "tools.path-edge-probe";
    auto probeRow = std::find_if(pages.begin(), pages.end(), [&](const MenuPackage& p) { return p.id == probe; });
    require(probeRow != pages.end() && probeRow->live && !probeRow->enabled, "persisted disable at startup");
    tick(0x42);
    require(edgePresent && !navScans, "startup-disabled probe never handles F8");
    setEnabled(probe, true);
    showFromMenu("tools.path-grid-viewer");
    require(meshes == 1 && yellowVertices == 2, "viewer uses only generic geometry");
    tick(0x40); // second package reads the same snapshot
    require(navScans == 2 && meshes == 1, "shared read, retained mesh");
    tick(0x42); // independent editing mod cuts the edge
    tick();
    require(!edgePresent && !yellowVertices && meshes == 2 && drops == 1, "live edit invalidates one cell");
    setEnabled(probe, false);
    require(edgePresent, "toolbar restores the cut before another frame or menu close");
    tick(0x42);
    require(edgePresent && yellowVertices == 2 && meshes == 3, "viewer sees restoration and disabled F8 is inert");
    setEnabled(probe, true);
    tick(0x41);
    require(drops == 3, "hiding the viewer releases its geometry");
    tick(0x40);
    tick(0x41);
    Frame(false);
    tick();
    tick(0x41);
    require(meshes == 5 && drops == 5, "world unload drops retained geometry before streaming resumes");
    // Leave the original cell before disabling. Only cleanup can run while off.
    tick(0x42);
    attached = false;
    setEnabled(probe, false);
    require(RefreshPage(*probeRow) && probeRow->cleanupPending, "F11 identifies pending cleanup");
    tick(0x42);
    require(!edgePresent, "unattached endpoints are never edited");
    attached = true;
    std::this_thread::sleep_for(std::chrono::milliseconds(520));
    tick(0x42);
    require(edgePresent, "cleanup restores the edge when its cell streams back");
    require(RefreshPage(*probeRow) && !probeRow->cleanupPending, "F11 clears pending cleanup");
    setEnabled(probe, true);
    tick(0x42);
    ++gridId;
    setEnabled(probe, false);
    require(!edgePresent, "replacement grid with identical coordinates is untouched");
    edgePresent = true;
    setEnabled(probe, true);
    tick(0x42);
    attached = false;
    setEnabled(probe, false);
    Dispatch({sizeof(VibEvent), VIB_EVENT_GAME_LOADED});
    attached = true;
    std::this_thread::sleep_for(std::chrono::milliseconds(520));
    tick();
    require(!edgePresent, "pending cleanup cannot cross saves");
    edgePresent = true;
    setEnabled(probe, true);
    tick(0x42);
    auto reloadProbe = MenuPackages();
    for (auto& row : reloadProbe) row.reload = row.id == probe;
    ApplyMenu(reloadProbe);
    require(edgePresent, "reload restores the retiring instance's cut");
    oneWay = true;
    tick(0x42);
    require(edgePresent, "probe preserves one-way edges that setEdge cannot restore exactly");
    oneWay = false;
    tick(0x41);
    const auto beforeDisable = drops;
    setEnabled("tools.path-grid-viewer", false);
    require(drops == beforeDisable + 1, "disabling a visible viewer immediately releases its mesh");
    tick(0x41);
    require(drops == beforeDisable + 1, "disabled viewer hotkey is inert");
    setEnabled("tools.path-grid-viewer", true);
    tick();
    require(meshes == drops + 1, "geometry resumes from retained Show preference");
    tick(0x41);
    measureScopes("hidden");
    require(!recording && cards.empty() && !scans && !inspections, "hidden should be dormant");
    showFromMenu("tools.script-activity");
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
    require(PressPageButton("tools.script-activity", "change-ranking"), "controller ranking button");
    tick();
    require(cards[0].first == "Slow", "controller ranking resets to the first page");
    require(PressPageButton("tools.script-activity", "advance-page"), "controller paging button");
    tick();
    require(cards[0].caption.find("11-") != std::string::npos, "controller advances the page");
    tick(0x3c);
    require(cards.size() == 2, "Luau reads same completed window");
    showFromMenu("tools.actor-inspector");
    require(cards.size() == 2 && cards[0].title.find("Archer") != std::string::npos &&
                cards[0].caption.find("110") != std::string::npos &&
                cards[0].first.find("TownPatrol") != std::string::npos,
            "visible label stats and package");
    options = MenuPackages();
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
    setEnabled("tools.script-activity", false);
    tick(VIB_CTRL | 0x40);
    require(!recording && cards.empty(), "disabled profiler stops requesting samples and panels");
    setEnabled("tools.script-activity", true);
    tick();
    require(recording && cards.size() == 1, "profiler resumes with its Show preference");
    auto reload = MenuPackages();
    for (auto& mod : reload)
        if (mod.id == "tools.script-activity") mod.reload = true;
    ApplyMenu(reload);
    tick();
    require(recording && cards.size() == 1, "reload restores the Show setting");
    tick(VIB_CTRL | 0x40);
    require(!recording && cards.empty(), "reload keeps the saved binding");
    tick();
    tick(VIB_CTRL | 0x40);
    Frame(false);
    require(!recording && cards.empty(), "world unload");
    return 0;
}
