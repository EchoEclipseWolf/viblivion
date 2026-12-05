#include "NativeMods/Records.h"
#include "NativeMods/Actions.h"
#include "NativeMods/NativeMods.h"
#include "NativeMods/ModSettings.h"
#include <cstdio>
#include <fstream>
#include <stdexcept>

namespace {
constexpr unsigned weapon = VIB_RECORD('W','E','A','P'), spell = VIB_RECORD('S','P','E','L');
unsigned invalidations;
void list(unsigned type, std::vector<uint32_t>& ids) {
    if (type == weapon) ids.push_back(42);
    if (type == spell) ids.push_back(43);
}
bool read(unsigned id, VibRecord& out) {
    if (id != 42 && id != 43) return false;
    out = {id, id == 42 ? weapon : spell, id == 42 ? 7u : 8u, {4, 8, 12, 16}};
    for (unsigned i = 0; i < VIB_RECORD_FIELD_COUNT; ++i) NativeMods::FindRecordEdit(id, i, out.values[i]);
    return true;
}
double amount(unsigned hook, unsigned origin = VIB_ORIGIN_GAME) {
    VibAction e{}; e.hook = hook; e.origin = origin; e.base_amount = 100;
    VibActionResult result{100};
    NativeMods::RunAction(e, result);
    return result.amount;
}
void check(bool ok, const char* error) { if (!ok) throw std::runtime_error(error); }
}

const NativeMods::RecordHooks& fixtureRecordHooks() {
    static const NativeMods::RecordHooks hooks{list, read, [](unsigned fields) {
        if (fields & (1u << VIB_RECORD_WEIGHT)) ++invalidations;
    }};
    return hooks;
}

int editableSystems() {
    const auto& hooks = fixtureRecordHooks();
    NativeMods::Start([](const char* s){std::puts(s);}, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &hooks);
    auto rows = NativeMods::MenuPackages();
    check(rows.size() == 2 && rows[0].id == "base" && rows[1].id == "second" && rows[1].live, "load order");
    VibRecord rec{};
    read(42, rec);
    check(rec.values[0] == 3 && rec.values[1] == 20 && rec.values[2] == 32 && invalidations == 1, "per-field layers");
    read(43, rec); check(rec.values[3] == 7, "spell record");
    check(amount(VIB_ON_CARRY_CAPACITY) == 225 && amount(VIB_ON_SKILL_USE_GAIN) == 300 &&
          amount(VIB_ON_FATIGUE_RECOVERY) == 104, "actor calculation chain");
    check(amount(VIB_ON_BARTER_PRICE, VIB_ORIGIN_BUY) == 7 && amount(VIB_ON_BARTER_PRICE,VIB_ORIGIN_SELL) == 3, "trade direction");
    NativeMods::Action e(VIB_BEFORE_EFFECT);
    e.result.amount = 6; e.result.duration = 2;
    check(e.begin() && e.result.amount == 10 && e.result.duration == 5, "per-effect edits");
    e.event.outcome = VIB_EFFECT_APPLIED; e.committed();
    check(e.result.amount == 10, "after is observational");
    for (auto hook : {VIB_BEFORE_EQUIP, VIB_BEFORE_UNEQUIP}) {
        NativeMods::Action gear(hook); gear.event.item_id = 99; check(!gear.begin(), "equipment veto");
    }
    rows[1].enabled = false;
    NativeMods::ApplyMenu(rows); read(42, rec);
    check(rec.values[0] == 11 && rec.values[1] == 20 && rec.values[2] == 12 && amount(VIB_ON_CARRY_CAPACITY)==200, "previous layer");
    rows[0].enabled = false;
    NativeMods::ApplyMenu(rows); read(42, rec);
    check(rec.values[0] == 4 && rec.values[1] == 8 && !NativeMods::HasActions(VIB_ON_CARRY_CAPACITY,VIB_ON_CARRY_CAPACITY), "winning game record");
    rows[0].enabled = rows[1].enabled = true;
    NativeMods::ApplyMenu(rows);
    std::ofstream("native-mods/script/res/main.luau") << "assert(require('viblivion.records').set(42,'weight',98)) error('reject')";
    rows[1].reload = true;
    NativeMods::ApplyMenu(rows); NativeMods::Frame(false); read(42, rec);
    check(rec.values[0] == 3 && amount(VIB_ON_CARRY_CAPACITY)==225, "failed reload retained previous layer and callback");
    return 0;
}
