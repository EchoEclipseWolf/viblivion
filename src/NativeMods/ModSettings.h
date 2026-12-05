#pragma once
#include "../../sdk/native/include/viblivion_gameplay.h"
#include "AssetOverrides.h"
#include <string>
#include <vector>

namespace NativeMods {
struct MenuOption {
    uint32_t target;
    std::string label, suffix;
    int minimum, maximum, step, value;
    std::string key; // Set for a package-owned setting.
    bool binding = false;
};
struct MenuPackage {
    std::string id, name, version, runtime, status;
    bool enabled = true, live = false;
    std::vector<MenuOption> options;
    std::string author, description, logKey, iconPath;
    bool reloadable = false, reload = false;
};
#if defined(TES4_PTR64) && !defined(__SWITCH__)
std::vector<MenuPackage> MenuPackages();
// Commits the selections and returns a bit mask of changed gameplay targets.
unsigned ApplyMenu(const std::vector<MenuPackage>& edited, bool preferModAssets = PreferModAssets());
float GameplayScale(uint32_t target);
std::vector<std::string> PackageLog(const std::string& key);
#else
inline std::vector<MenuPackage> MenuPackages() { return {}; }
inline unsigned ApplyMenu(const std::vector<MenuPackage>&, bool = true) { return 0; }
inline std::vector<std::string> PackageLog(const std::string&) { return {}; }
inline float GameplayScale(uint32_t) { return 1.f; }
#endif
}
