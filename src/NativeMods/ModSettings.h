#pragma once
#include "../../sdk/native/include/viblivion_gameplay.h"
#include "AssetOverrides.h"
#include "../../sdk/native/include/viblivion_mod_page.h"
#include <string>
#include <vector>

namespace NativeMods {
constexpr unsigned RefreshBarter = 1u << VIB_SCALE_COUNT;
constexpr unsigned RefreshModList = RefreshBarter << 1;
struct MenuOption {
    uint32_t target;
    std::string label, suffix;
    int minimum, maximum, step, value;
    std::string key; // Set for a package-owned setting.
    bool binding = false;
    uint32_t kind = VIB_PAGE_OPTION;
    std::string text;
    double fraction = 0;
    bool liveValue = false;
    std::string originalText;
    int originalValue = 0; // Value at the last refresh, before staged edits.
    bool slider = false;
    std::vector<std::string> segments;
};
struct MenuPackage {
    std::string id, name, version, runtime, status;
    bool enabled = true, live = false;
    std::vector<MenuOption> options;
    std::string author, description, logKey, iconPath;
    bool reloadable = false, reload = false;
    bool customPage = false;
    uint64_t pageRevision = 0;
    bool cleanupPending = false;
    bool originalEnabled = true;
};
#if defined(TES4_PTR64)
std::vector<MenuPackage> MenuPackages(const std::vector<MenuPackage>& edits = {});
unsigned PollCatalog();
bool RefreshPage(MenuPackage& snapshot);
bool SetLiveEnabled(const std::string& id, bool enabled, unsigned& refresh);
bool SetLiveOption(const std::string& id, const std::string& key, int value);
bool PressPageButton(const std::string& id, const std::string& key);
// Commits the selections and returns a bit mask of changed gameplay targets.
unsigned ApplyMenu(const std::vector<MenuPackage>& edited, bool preferModAssets = PreferModAssets());
float GameplayScale(uint32_t target);
std::vector<std::string> PackageLog(const std::string& key);
#else
inline bool RefreshPage(MenuPackage&) { return false; }
inline bool SetLiveEnabled(const std::string&, bool, unsigned&) { return false; }
inline bool SetLiveOption(const std::string&, const std::string&, int) { return false; }
inline bool PressPageButton(const std::string&, const std::string&) { return false; }
inline std::vector<MenuPackage> MenuPackages(const std::vector<MenuPackage>& = {}) { return {}; }
inline unsigned PollCatalog() { return 0; }
inline unsigned ApplyMenu(const std::vector<MenuPackage>&, bool = true) { return 0; }
inline std::vector<std::string> PackageLog(const std::string&) { return {}; }
inline float GameplayScale(uint32_t) { return 1.f; }
#endif
}
