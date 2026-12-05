#include "NativeMods/ModSettings.h"
#include "NativeMods/NativeMods.h"
#include <algorithm>
#include <cmath>
#include <fstream>

using namespace NativeMods;

int checkModPage(bool restored)
{
    auto mods = MenuPackages();
    auto it = std::find_if(mods.begin(), mods.end(), [](const MenuPackage& p){ return p.id == "example.world-notebook"; });
    if (it == mods.end() || !it->customPage || it->status != "Active" || !it->reloadable) return 1;
    const char* keys[] = {"journal", "visits", "progress", "record", "preferences", "name", "goal"};
    auto& page = *it;
    if (page.options.size() != 7) return 2;
    for (int i = 0; i < 7; ++i) if (page.options[i].key != keys[i]) return 3;
    const std::string name = "  <Mages & Scholars> = \"1\"  ";
    auto& field = page.options[5];
    if (field.text != (restored ? name : "My travels")) return 4;
    Dispatch({sizeof(VibEvent), VIB_EVENT_GAME_LOADED});
    Frame(true);
    if (!RefreshPage(page) || RefreshPage(page) || page.options[1].text.find("1 world entry") == std::string::npos) return 5;
    if (restored) return page.options[6].value == 8 ? 0 : 6;
    field.text = name;
    page.options[6].value = 8;
    if (!PressPageButton(page.id, "record") || !PressPageButton(page.id, "record") ||
        PressPageButton(page.id, "visits") || PressPageButton("missing", "record")) return 7;
    Frame(true);
    if (!RefreshPage(page) || field.text != name || page.options[1].text.find("My travels") == std::string::npos ||
        std::abs(page.options[2].fraction - 0.2) > 0.000001) return 8;
    ApplyMenu(mods);
    Frame(true);
    if (!RefreshPage(page) || page.options[1].text.find(name) != 0 || page.options[2].fraction != 0.25) return 9;
    Frame(true);
    if (RefreshPage(page)) return 10;
    unsigned refresh = 0;
    if (!PressPageButton(page.id, "record") || !SetLiveEnabled(page.id, false, refresh) ||
        PressPageButton(page.id, "record")) return 13;
    Frame(true);
    if (!SetLiveEnabled(page.id, true, refresh)) return 14;
    Frame(true);
    RefreshPage(page);
    if (page.options[2].fraction != 0.25) return 15; // A press queued before Disable cannot replay.
    // A failed reload must restore the old layout, callbacks and pending presses.
    if (!PressPageButton(page.id, "record")) return 11;
    std::ofstream("native-mods/notebook/res/main.luau") << "error('reject candidate')";
    page.reload = true;
    ApplyMenu(mods);
    Frame(true);
    if (!RefreshPage(page) || page.options[2].fraction != 0.375) return 12;
    return 0;
}
