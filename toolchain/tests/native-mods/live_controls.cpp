#include "NativeMods/NativeMods.h"
#include "NativeMods/ModSettings.h"
#include <algorithm>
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
    check(NativeMods::GameplayScale(VIB_PLAYER_SPELL_COST) == cost, "incorrect casting cost factor");
    check(NativeMods::GameplayScale(VIB_PLAYER_STRENGTH_CAPACITY) == capacity, "incorrect Strength factor");
}

int liveControls(const std::string& stage)
{
    auto rows = NativeMods::MenuPackages();
    auto& spell = package(rows, "example.spell-discount");
    auto& carry = package(rows, "example.strength-capacity");
    auto& framework = package(rows, "example.world-framework");
    auto& journal = package(rows, "example.journal");
    auto& rejected = package(rows, "example.invalid-modifier");
    try {
        check(spell.live && carry.live && !framework.live, "incorrect activation mode");
        check(!rejected.live && rejected.options.empty(), "failed initializer retained controls");
        auto& discount = spell.options.at(0);
        auto& multiplier = carry.options.at(0);
        if (stage == "controls-edit") {
            factors(0.5f, 10);
            check(discount.value == 50 && multiplier.value == 10, "default controls");
            discount.value = 75;
            multiplier.value = 12;
            spell.enabled = carry.enabled = false;
            factors(0.5f, 10); // The overlay owns a draft until close.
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
