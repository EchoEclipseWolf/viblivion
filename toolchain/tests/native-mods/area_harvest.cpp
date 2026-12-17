#include "NativeMods/Actions.h"
#include "NativeMods/ModSettings.h"
#include "NativeMods/NativeMods.h"
#include <cstdio>
#include <cstring>
#include <map>
#include <set>
#include <stdexcept>

namespace
{
using namespace NativeMods;
constexpr auto mod = "gameplay.area-harvest";
constexpr uint32_t flora = VIB_RECORD('F', 'L', 'O', 'R');
constexpr uint32_t tomato = 101, other = 102;
constexpr uint32_t green = 0xFEABC123, red = 0xFEABC124;
struct Plant
{
    float x, y = 0, z = 0;
    unsigned ingredient = tomato, type = flora;
    bool empty = false;
};
std::map<unsigned, Plant> field;
std::set<unsigned> attempts, lights;
std::vector<std::string> notices;

void check(bool ok, const char* why)
{
    if (!ok)
        throw std::runtime_error(why);
}
int VIB_MOD_CALL lookup(const char* file, uint32_t id, VibForm* out)
{
    if (std::strcmp(file, "Oblivion.esm") || (id != 0x0C793E && id != 0x08B95F))
        return 0;
    *out = {id == 0x0C793E ? green : red, 0};
    return 1;
}
void scan(ActorBatch& batch)
{
    for (const auto& [id, p] : field)
        batch.add({id, id + 1000, id / 10, VIB_PROCESS_ANY, 0, p.x, p.y, p.z, p.type});
}
bool notify(const char* text, float duration)
{
    std::string edit;
    if (!FilterMessage(text, edit, true, duration))
        return false;
    notices.emplace_back(text);
    return true;
}
bool glow(unsigned id, unsigned shader, float seconds)
{
    check(shader == (field.at(id).ingredient ? green : red), "wrong color for harvest result");
    check(seconds == 3 && lights.insert(id).second, "incorrect duration or duplicate shader");
    return true;
}
void activated(unsigned id, bool player, const char* type)
{
    VibAction e{};
    e.hook = VIB_AFTER_ACTIVATE;
    e.self_is_player = player;
    e.target_id = id;
    e.item_id = id + 1000;
    e.record_type = type;
    VibActionResult result{};
    check(RunAction(e, result), "activation hook failed");
}
bool activate(unsigned id, unsigned base)
{
    auto& p = field.at(id);
    check(base == id + 1000 && p.type == flora && attempts.insert(id).second, "invalid or duplicate activation");
    if (p.empty)
        return false;
    p.empty = true;
    const char* name = p.ingredient == tomato ? "Tomato" : "Herb (A+)";
    const char* text = !p.ingredient            ? "Nothing."
                       : p.ingredient == tomato ? "You successfully harvest Tomato."
                                                : "Recoges Herb (A+).";
    std::string edit;
    if (FilterMessage(text, edit, true, 5, p.ingredient ? "sFloraSuccessMessage" : "sFloraFailureMessage", id,
                      p.ingredient, p.ingredient ? name : nullptr))
        notices.emplace_back(text);
    activated(id, true, "FLOR");
    return true;
}
void reset()
{
    field.clear();
    attempts.clear();
    lights.clear();
    notices.clear();
}
}  // namespace

int areaHarvest()
{
    DisplayHooks display{};
    display.clear = [] {};
    display.activate = activate;
    display.notify = notify;
    display.playShader = glow;
    Start([](const char* line) { std::puts(line); }, lookup, nullptr, nullptr, scan, nullptr, &display);
    bool slider = false;
    for (const auto& row : MenuPackages())
        if (row.id == mod)
            for (const auto& opt : row.options)
                if (opt.key == "distance")
                    slider =
                        opt.slider && opt.value == 150 && opt.minimum == 50 && opt.maximum == 1000 && opt.step == 25;
    check(slider, "missing distance slider");
    check(notify("rewrite", 1) && notices.back() == "edited twice" && !notify("hide", 1), "message composition");
    const char* subtitle = "subtitle";
    std::string replacement;
    check(FilterMessage(subtitle, replacement, false, -1) && !std::strcmp(subtitle, "caption"), "subtitle filter");
    check(notify("invalid", 1) && notices.back() == "invalid", "failed message edit leaked");
    reset();
    for (unsigned i = 1; i <= 20; ++i)
        field[i] = {float(i * 150)};
    field[21] = {3000, 0, 150.01f};
    field[22] = {220, 0, 0, tomato, VIB_RECORD('T', 'R', 'E', 'E')};
    activated(1, false, "FLOR");
    activated(22, true, "TREE");
    Frame(true);
    check(attempts.empty(), "NPC or non-flora trigger");
    activate(1, 1001);
    Frame(true);
    check(attempts.size() == 20 && lights == attempts && notices.size() == 1 &&
              notices[0] == "You successfully harvest 20 Tomato.",
          "connected field or summary");
    reset();
    field = {{1, {0, 0, 0, 0}},
             {2, {120, 0, 0, other}},
             {3, {120, 30, 0, other}},
             {4, {260, 0, 0, 0}},
             {5, {400}},
             {6, {550, 0, 0, tomato, flora, true}},
             {7, {700}}};
    activate(1, 1001);
    notify("Unrelated", 1);
    Frame(true);
    check(lights == std::set<unsigned>{1, 2, 3, 4, 5} && !attempts.count(7), "failed roll or depleted link");
    check(notices == std::vector<std::string>{"Unrelated", "Recoges 2 Herb (A+).", "You successfully harvest Tomato."},
          "localized mixed results");
    reset();
    for (int distance = 50; distance <= 1000; distance += 25)
        check(SetLiveOption(mod, "distance", distance), "valid distance step");
    check(!SetLiveOption(mod, "distance", 1025) && !SetLiveOption(mod, "distance", 999), "upper bound or step");
    field = {{1, {0, 0, 0, 0}}, {2, {1000, 0, 0, other}}};
    activate(1, 1001);
    Frame(true);
    check(lights == std::set<unsigned>{1, 2} && notices == std::vector<std::string>{"Recoges Herb (A+)."},
          "a failed first pick must reach the next plant");
    reset();
    for (unsigned i = 1; i <= 100; ++i)
        field[i] = {0, 0, float(i * 1000), 0};
    activate(1, 1001);
    for (int i = 0; i < 5; ++i)
        Frame(true);
    check(attempts.size() == 100 && lights == attempts && notices == std::vector<std::string>{"Nothing."},
          "multi-frame traversal or failed summary");
    reset();
    check(SetLiveOption(mod, "distance", 50) && !SetLiveOption(mod, "distance", 25) &&
              !SetLiveOption(mod, "distance", 51),
          "lower bound or step");
    field = {{1, {0}}, {2, {50}}, {3, {101}}};
    activate(1, 1001);
    Frame(true);
    check(attempts == std::set<unsigned>{1, 2} && lights == attempts, "minimum distance");
    reset();
    check(SetLiveOption(mod, "distance", 150), "restore distance");
    field = {{1, {0}}, {2, {1}}};
    activate(1, 1001);
    Dispatch({sizeof(VibEvent), VIB_EVENT_GAME_LOADED});
    Frame(true);
    check(attempts.size() == 1 && lights.empty() && notices.empty(), "cross-save work");
    unsigned refresh = 0;
    check(SetLiveOption(mod, "distance", 75), "change persisted option");
    check(SetLiveEnabled(mod, false, refresh), "disable");
    activate(2, 1002);
    Frame(true);
    check(notices.size() == 1 && lights.empty(), "normal behavior when disabled");
    reset();
    check(SetLiveEnabled(mod, true, refresh), "enable");
    field = {{1, {0}}, {2, {75}}, {3, {151}}};
    activate(1, 1001);
    Frame(true);
    check(lights == std::set<unsigned>{1, 2} && notices.size() == 1, "distance lost on re-enable");
    return 0;
}
