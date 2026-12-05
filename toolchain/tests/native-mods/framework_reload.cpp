#include "NativeMods/NativeMods.h"
#include "NativeMods/ModSettings.h"
#include "NativeMods/Records.h"
#include <filesystem>
#include <fstream>
#include <string>
namespace fs=std::filesystem;
int frameworkReload(bool legacy)
{
    double weight = 0;
    if (!NativeMods::FindRecordEdit(42, VIB_RECORD_WEIGHT, weight) || weight != 1) return 2;
    auto mods=NativeMods::MenuPackages();
    for (auto& row:mods) if (row.id=="provider") {
        if (row.reloadable == legacy) return 1;
        row.reload=true;
    }
    NativeMods::Frame(true);
    fs::path source="new-image", installed;
    for (auto& entry:fs::directory_iterator("native-mods/provider"))
        if (entry.path().filename().string()[0]!='.' && entry.path().extension()!=".ini") installed=entry.path();
    fs::copy_file(source,installed,fs::copy_options::overwrite_existing);
    if (!legacy) std::ofstream("native-mods/consumer/config.ini")<<"[test]\nfail=1\n";
    NativeMods::ApplyMenu(mods,true);
    NativeMods::Frame(true);
    if (!NativeMods::FindRecordEdit(42, VIB_RECORD_WEIGHT, weight) || weight != 1) return 3;
    if (!legacy) {
        fs::remove("native-mods/consumer/config.ini");
        NativeMods::ApplyMenu(mods,true);
        NativeMods::Frame(true);
        if (!NativeMods::FindRecordEdit(42, VIB_RECORD_WEIGHT, weight) || weight != 2) return 4;
    }
    return 0;
}
