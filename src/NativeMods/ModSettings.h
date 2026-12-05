#pragma once
#include "../../sdk/native/include/viblivion_gameplay.h"
#include <string>
#include <vector>

namespace NativeMods {
struct MenuOption {
    uint32_t target;
    std::string label, suffix;
    int minimum, maximum, step, value;
};
struct MenuPackage {
    std::string id, name, version, runtime, status;
    bool enabled = true, live = false;
    std::vector<MenuOption> options;
};
#if defined(TES4_PTR64) && !defined(__SWITCH__)
std::vector<MenuPackage> MenuPackages();
// Commits the selections and returns a bit mask of changed gameplay targets.
unsigned ApplyMenu(const std::vector<MenuPackage>& edited);
float GameplayScale(uint32_t target);
#else
inline std::vector<MenuPackage> MenuPackages() { return {}; }
inline unsigned ApplyMenu(const std::vector<MenuPackage>&) { return 0; }
inline float GameplayScale(uint32_t) { return 1.f; }
#endif
}
