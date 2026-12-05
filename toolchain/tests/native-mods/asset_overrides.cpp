#include "NativeMods/ModSettings.h"
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;
using namespace NativeMods;

static bool matches(const char* logical, AssetMatch expected, const char* content = "")
{
    char path[260]{};
    if (FindAsset(logical, path) != expected) return false;
    if (expected == AssetMatch::None) return true;
    std::string actual;
    std::ifstream file(path);
    std::getline(file, actual);
    return actual == content;
}

int assetOverrides(bool restored)
{
    const char* name = ".\\DaTa\\TEXTURES\\Item.DDS";
    const auto rows = MenuPackages();
    if (rows.size() != 2 || !rows[0].live || !rows[0].reloadable || rows[0].runtime != "Assets") return 1;
    if (restored) {
        return !PreferModAssets() && matches(name, AssetMatch::GameFirst, "z") && !rows[0].enabled ? 0 : 2;
    }
    if (!PreferModAssets() || !matches(name, AssetMatch::PackageFirst, "a") ||
        !matches("meshes/test.nif", AssetMatch::PackageFirst, "z") ||
        !matches("textures/missing.dds", AssetMatch::None)) return 3;
    for (const char* invalid : {"textures/../textures/item.dds", "c:/textures/item.dds", "//textures/item.dds",
                                "test.esp", "saves/world.ess", "OBSE/Plugins/example.dll"})
        if (!matches(invalid, AssetMatch::None)) return 4;
    const std::set<std::string> original{"menus/prefabs/test.xml", "meshes/test.nif", "sound/fx/test.wav", "textures/item.dds"};
    if (TakeChangedAssets() != original) return 5;
    auto edited = rows;
    edited.front().enabled = false;
    unsigned refresh = 0;
    if (!SetLiveEnabled(edited.front().id, false, refresh) ||
        !PreferModAssets() || !matches(name, AssetMatch::PackageFirst, "z")) return 6;
    ApplyMenu(edited, false);
    if (PreferModAssets() || !matches(name, AssetMatch::GameFirst, "z") || !HasChangedAssets()) return 7;
    if (TakeChangedAssets() != original) return 13;
    ApplyMenu(edited, false);
    if (HasChangedAssets()) return 8;
    edited.back().reload = true;
    fs::path added = fs::path("native-mods") / "first-folder" / "assets" / "textures" / "new.dds";
    std::ofstream(added) << "new";
    ApplyMenu(edited, false);
    auto rescanned = original;
    rescanned.insert("textures/new.dds");
    if (!matches("textures/new.dds", AssetMatch::GameFirst, "new") || TakeChangedAssets() != rescanned) return 9;
    fs::remove(added);
    ApplyMenu(edited, false);
    if (!matches("textures/new.dds", AssetMatch::None) || TakeChangedAssets() != rescanned) return 10;
    edited.back().reload = false;
    edited.back().enabled = false;
    ApplyMenu(edited, false);
    if (!matches(name, AssetMatch::None) || TakeChangedAssets() != original) return 11;
    edited.back().enabled = true;
    ApplyMenu(edited, false);
    return matches(name, AssetMatch::GameFirst, "z") ? 0 : 12;
}

int codePackageAssets(bool restarted)
{
    auto rows = MenuPackages();
    for (auto& row : rows) {
        if (row.id == "example.world-framework" || row.id == "test.script") row.enabled = false;
    }
    ApplyMenu(rows, false);
    // Code packages remain active until restart, even if the user requested disable on close.
    auto expected = restarted ? AssetMatch::None : AssetMatch::GameFirst;
    if (!matches("textures/native.dds", expected, "native") ||
        !matches("textures/script.dds", expected, "script") ||
        !matches("textures/failed.dds", AssetMatch::None)) return 1;
    return 0;
}
