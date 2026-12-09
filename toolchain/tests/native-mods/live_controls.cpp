#include "NativeMods/NativeMods.h"
#include "NativeMods/ModSettings.h"
#include "NativeMods/Actions.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>

using NativeMods::MenuPackage;

static MenuPackage& package(std::vector<MenuPackage>& rows, const char* id)
{
    auto it = std::find_if(rows.begin(), rows.end(), [id](const MenuPackage& row) { return row.id == id; });
    if (it == rows.end()) throw std::runtime_error(id);
    return *it;
}

static void check(bool condition, const char* message)
{
    if (!condition) throw std::runtime_error(message);
}

static void factors(float cost, float capacity)
{
    VibAction spell{};
    spell.hook = VIB_ON_SPELL_COST_CALCULATION;
    spell.self_is_player = 1;
    VibActionResult result{100};
    NativeMods::RunAction(spell, result);
    check(result.amount == 100 * cost, "incorrect effective casting cost");
    spell.hook = VIB_ON_CARRY_CAPACITY;
    result.amount = NativeMods::GameplayScale(VIB_PLAYER_STRENGTH_CAPACITY);
    NativeMods::RunAction(spell, result);
    check(result.amount == capacity, "incorrect Strength factor");
}

// The Python fixture runs this phase inside its disposable package install.
static void checkBrowser(std::vector<MenuPackage>& rows)
{
    namespace fs = std::filesystem;
    auto& spell = package(rows, "example.spell-discount");
    auto& carry = package(rows, "example.strength-capacity");
    auto& journal = package(rows, "example.journal");
    auto& script = package(rows, "test.options");
    check(spell.reloadable && carry.reloadable && script.reloadable && !journal.reloadable, "reload availability");
    check(!carry.author.empty() && !carry.description.empty(), "card metadata");
    auto& custom = script.options.at(0);
    check(custom.key == "depth" && custom.value == 2, "script-owned numeric setting");
    auto& toggle = journal.options.at(0);
    check(toggle.key == "log-damage" && toggle.value == 1, "native-owned switch");
    const auto path = fs::path("native-mods/strength-capacity/res/main.luau");
    std::ifstream input(path);
    std::string original{std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
    input.close();
    auto changed = original;
    changed.replace(changed.find("event.amount * settings"), 14, "event.amount * 1.9 * ");
    std::ofstream(path) << changed;
    carry.reload = spell.reload = script.reload = true;
    custom.value = 8;
    toggle.value = 0;
    check(NativeMods::ApplyMenu(rows) == 3, "refresh reloaded spell callback and changed capacity");
    factors(0.5f, 19);
    std::ofstream(path) << "error('bad edit')";
    spell.reload = script.reload = false;
    check(!NativeMods::ApplyMenu(rows), "failed reload changed a factor");
    factors(0.5f, 19);
    auto log = NativeMods::PackageLog(carry.id);
    check(std::find(log.begin(), log.end(), "reload failed; kept previous version") != log.end(), "failed reload missing from log");
    log = NativeMods::PackageLog(spell.id);
    check(std::count(log.begin(), log.end(), "reloaded") == 1, "spell reload or log isolation");
    std::ofstream(path) << original;
    check(NativeMods::ApplyMenu(rows) == 2, "retry after fixing the script");
    factors(0.5f, 10);
    NativeMods::Dispatch({sizeof(VibEvent), VIB_EVENT_HEALTH_DAMAGE, 0x14, 0, -2});
    log = NativeMods::PackageLog(script.id);
    check(std::count(log.begin(), log.end(), "depth 8") == 1, "script option or duplicate listener after reload");
    log = NativeMods::PackageLog(journal.id);
    check(std::none_of(log.begin(), log.end(), [](const std::string& line) { return line.find("health damage") == 0; }),
          "journal ignored its own F11 switch");
}

static void checkActionChains()
{
    VibAction spell{};
    spell.hook = VIB_ON_SPELL_COST_CALCULATION;
    spell.self_is_player = 1;
    spell.spell_id = 42;
    VibActionResult price{100};
    NativeMods::RunAction(spell, price);
    check(price.amount == 57, "+10, spell discount, +2 in activation order");
    price.amount = 100;
    spell.self_is_player = 0;
    NativeMods::RunAction(spell, price);
    check(price.amount == 112, "NPC costs and previous listener error isolation");
    spell.self_is_player = 1;
    spell.spell_type = 2; // power
    price.amount = 100;
    NativeMods::RunAction(spell, price);
    check(price.amount == 112, "player powers retain their cost");
    NativeMods::Action cast(VIB_BEFORE_CAST);
    cast.result.amount = 57;
    check(cast.begin() && cast.result.amount == 7, "per-cast price is independently adjustable");
    cast.committed();
    check(cast.result.amount == 7, "after observer changed final price");

    NativeMods::Action damage(VIB_BEFORE_DAMAGE);
    damage.result.amount = damage.event.base_amount = 10;
    check(damage.begin() && damage.result.amount == 23, "damage arithmetic");
    damage.committed();
    NativeMods::Action death(VIB_BEFORE_DEATH);
    death.event.target_id = 42;
    check(!death.begin() && death.result.health == 100 && death.result.cancel, "death veto and recovery");
    NativeMods::Action pickup(VIB_BEFORE_PICKUP);
    pickup.event.origin = VIB_ORIGIN_BUY;
    pickup.result.count = pickup.event.count = 4;
    check(pickup.begin() && pickup.result.count == 2, "vendor quantity");
    pickup.committed();
    NativeMods::Action consume(VIB_BEFORE_CONSUME);
    check(!consume.begin(), "consumption veto");
    const auto logs = NativeMods::PackageLog("z.last");
    check(std::count(logs.begin(), logs.end(), "observed committed damage") == 1, "after callback missing");
    const auto broken = NativeMods::PackageLog("b.broken");
    check(std::count(broken.begin(), broken.end(), "disabled a failed gameplay callback") == 1, "faulting hook was retained");
}

int liveControls(const std::string& stage)
{
    if (stage == "controls-chain") { checkActionChains(); return 0; }
    auto rows = NativeMods::MenuPackages();
    auto& spell = package(rows, "example.spell-discount");
    auto& carry = package(rows, "example.strength-capacity");
    auto& framework = package(rows, "example.world-framework");
    auto& journal = package(rows, "example.journal");
    auto& rejected = package(rows, "example.invalid-modifier");
    try {
        if (stage == "controls-browser") { checkBrowser(rows); return 0; }
        check(spell.live && carry.live && !framework.live, "incorrect activation mode");
        check(!rejected.live && rejected.options.empty(), "failed initializer retained controls");
        auto& discount = spell.options.at(0);
        auto& multiplier = carry.options.at(0);
        if (stage == "controls-edit") {
            factors(0.5f, 10);
            check(discount.value == 50 && multiplier.value == 10, "default controls");
            discount.value = 75;
            multiplier.value = 12;
            unsigned refresh = 0;
            check(!NativeMods::SetLiveEnabled(framework.id, false, refresh), "framework stays restart-bound");
            check(NativeMods::SetLiveEnabled(spell.id, false, refresh) && refresh == 1, "instant spell toggle");
            factors(1, 10);
            check(NativeMods::SetLiveEnabled(spell.id, true, refresh) && refresh == 1, "instant spell resume");
            factors(0.5f, 10); // Neither toolbar action committed the draft numeric edits.
            spell.enabled = carry.enabled = false;
            check(NativeMods::ApplyMenu(rows) == 3, "both targets should refresh");
            factors(1, 1);
            spell.enabled = carry.enabled = true;
            check(NativeMods::ApplyMenu(rows) == 3, "restore both edited values");
            factors(0.25f, 12);
            discount.value = 76;
            multiplier.value = 21;
            check(NativeMods::ApplyMenu(rows) == 0, "off-step or out-of-range edit");
            factors(0.25f, 12);
            framework.enabled = spell.enabled = false;
            check(NativeMods::ApplyMenu(rows) == 1, "only casting should refresh");
            factors(1, 12);
        } else {
            check(!spell.enabled && carry.enabled && discount.value == 75 && multiplier.value == 12, "saved settings");
            factors(1, 12);
            if (stage == "controls-reload") {
                check(!framework.enabled && framework.status == "Disabled at startup", "framework startup");
                check(journal.status.find("requires service") != std::string::npos, "missing framework dependency");
                framework.enabled = true;
                check(NativeMods::ApplyMenu(rows) == 0, "framework toggle changed gameplay");
            } else {
                check(framework.status == "Active" && journal.status == "Active", "framework restored");
                spell.enabled = true;
                discount.value = 100;
                multiplier.value = 1;
                check(NativeMods::ApplyMenu(rows) == 3, "edit endpoints");
                factors(0, 1);
            }
        }
        NativeMods::Dispatch({sizeof(VibEvent), VIB_EVENT_GAME_LOADED, 0, 0, 0});
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
