#include "NativeMods/Actions.h"
#include "NativeMods/Catalog/Catalog.h"
#include "NativeMods/ModSettings.h"
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <thread>

void startDiagnosticHost();

namespace {
using namespace ModCatalog;
void check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(std::string(reason) + ": " + State().status);
}
Bytes archive(const std::string& file, size_t) {
    std::ifstream stream(file, std::ios::binary);
    check(bool(stream), "Missing test archive");
    return {std::istreambuf_iterator<char>(stream), {}};
}
void download(std::string id, std::string version, std::string file = {}) {
    Listing e;
    e.id = id;
    e.name = id;
    e.version = version;
    e.source = "example/catalog#main";
    const auto slug = id.substr(id.find_last_of('.') + 1);
    e.url = file.empty() ? slug + "-" + version + ".zip" : file;
    auto bytes = archive(e.url, 0);
    e.digest = Hash(bytes);
    e.bytes = bytes.size();
    Install(e);
    auto until = std::chrono::steady_clock::now() + std::chrono::seconds(10);
    while (State().busy && std::chrono::steady_clock::now() < until) {
        NativeMods::PollCatalog(false);
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    check(!State().busy && State().installed.at(id).digest == e.digest, "Download was not committed");
}
void checkEffects() {
    VibAction action{};
    action.self_is_player = 1;
    action.hook = VIB_ON_CARRY_CAPACITY;
    VibActionResult result{1};
    NativeMods::RunAction(action, result);
    check(result.amount == 10, "Carry multiplier missing or applied twice");
    action.hook = VIB_ON_SPELL_COST_CALCULATION;
    result.amount = 100;
    NativeMods::RunAction(action, result);
    check(result.amount == 50, "Spell discount missing or applied twice");
}
}

int liveCatalog() try {
    startDiagnosticHost();
    Initialize(std::filesystem::absolute("mod-catalog"), archive);
    const std::string strength = "example.strength-capacity";
    download(strength, "1.0");
    download("example.spell-discount", "1.0");
    download("tools.actor-inspector", "1.0");
    download("tools.script-activity", "1.0");
    download("tools.path-grid-viewer", "1.1");
    download("tools.path-edge-probe", "1.0");
    check(NativeMods::MenuPackages().empty(), "Package activated while F11 was open");
    const auto refresh = NativeMods::PollCatalog(true);
    check((refresh & (1u << VIB_PLAYER_SPELL_COST)) && (refresh & (1u << VIB_PLAYER_STRENGTH_CAPACITY)), "Missing menu refresh");
    const auto rows = NativeMods::MenuPackages();
    check(rows.size() == 6 && std::all_of(rows.begin(), rows.end(), [](const auto& p) { return p.status == "Active"; }),
          "Expected all six packages to be active");
    check(State().installed.at(strength).folder == "strength-capacity", "Fresh install folder");
    checkEffects();
    download("tools.actor-inspector", "1.1");
    NativeMods::PollCatalog(true);
    const auto nativeUpdate = NativeMods::MenuPackages();
    check(std::any_of(nativeUpdate.begin(), nativeUpdate.end(), [](const auto& p) {
        return p.id == "tools.actor-inspector" && p.version == "1.1" && p.status == "Active";
    }), "Reloadable native package did not switch builds");
    download(strength, "0.9");
    NativeMods::PollCatalog(true);
    check(State().installed.at(strength).folder == "strength-capacity-2", "Parallel version folder");
    const auto updated = NativeMods::MenuPackages();
    check(std::any_of(updated.begin(), updated.end(), [&](const auto& p) {
        return p.id == strength && p.version == "0.9" && p.options.at(0).label.find("preview") != std::string::npos;
    }), "Source switch did not replace the running mod");
    checkEffects();
    download(strength, "0.9", "broken.zip");
    NativeMods::PollCatalog(true);
    check(State().installed.at(strength).folder == "strength-capacity-2", "Failed update replaced saved selection");
    checkEffects();
    download("first.dep", "1.0", "first.dep.zip");
    NativeMods::PollCatalog(true);
    download("second.dep", "1.0", "second.dep.zip");
    NativeMods::PollCatalog(true);
    const auto deps = NativeMods::MenuPackages();
    check(State().installed.at("first.dep").folder != State().installed.at("second.dep").folder &&
          std::count_if(deps.begin(), deps.end(), [](const auto& p) { return p.status == "Active"; }) == 8,
          "Late provider or same-name folders");
    return 0;
} catch (const std::exception& ex) {
    std::cerr << ex.what() << '\n';
    return 1;
}
