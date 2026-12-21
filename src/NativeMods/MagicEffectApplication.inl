#include <tuple>
#include <map>
#include <cstring>
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/Settings/XGameSetting.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#ifdef VIBLIVION_OBSE
#include "TESShared/Magic/MagicExtensions.h"
#endif

#ifdef VIBLIVION_OBSE
static void describeMetadata(VibMagicMetadata& out, const MagicExtensions::Setting& setting)
{
    for (const auto& entry : setting.metadata) {
        if (out.count == 8) break;
        if (entry.first.size() > 31) continue;
        auto& field = out.entries[out.count++];
        std::memcpy(field.name, entry.first.c_str(), entry.first.size() + 1);
        field.value = entry.second;
    }
}
#endif
namespace NativeMods {
// Memoize repeated stock queries within one frame. Runtime edits and world
// transitions invalidate the cache. Context-sensitive properties bypass it.
using QueryKey = std::tuple<unsigned, uint32_t, uint32_t, uint32_t, uint32_t, int64_t>;
static thread_local std::map<QueryKey, int64_t> answers;
void ClearMagicQueries() { answers.clear(); }

static int VIB_MOD_CALL readGlobalValue(uint32_t id, float* value)
{
    auto* global = dynamic_cast<TESGlobal*>(TESForm::GetFormByNumericID(id));
    if (!global) return 0;
    *value = global->GetValue();
    return 1;
}

int64_t MagicEffectValue(VibMagicProperty property, int64_t fallback, EffectSetting* setting,
                         EffectItem* item, MagicItem* spell, Actor* actor, bool* resolved)
{
    if (resolved) *resolved = true;
    if (!setting || !HasActions(VIB_ON_RESOLVE_MAGIC_EFFECT, VIB_ON_RESOLVE_MAGIC_EFFECT)) return fallback;
    VibAction event{};
    event.hook = VIB_ON_RESOLVE_MAGIC_EFFECT;
    event.effect_id = setting->GetEffectID();
    event.target_id = actor ? actor->GetFormID() : 0;
    event.self_id = event.target_id;
    event.self_is_player = actor && actor->IsPc();
    event.spell_id = spell ? spell->GetMagicItemFormID() : 0;
    event.spell_type = spell ? uint32_t(spell->GetSpellType()) : UINT32_MAX;
    VibMagicQuery query{};
    query.property = property;
    query.setting_flags = setting->GetFlags();
    query.associated_item = setting->GetAssociatedItemID();
    query.item_actor_value = item ? uint32_t(item->GetActorValueIndex()) : UINT32_MAX;
    query.global_value = readGlobalValue;
#ifdef VIBLIVION_OBSE
    if (auto ext = MagicExtensions::Find(setting)) {
        query.extended = 1;
        describeMetadata(query.metadata, *ext);
    }
    if (auto overrides = item ? MagicExtensions::Find(item) : nullptr) {
        query.has_script = (overrides->mask & MagicExtensions::ScriptID) != 0;
        query.script_id = overrides->script;
    }
    if (query.extended && property == VIB_MAGIC_SCRIPT_ID && !query.has_script && fallback)
    {
        query.has_script = 1;
        query.script_id = UInt32(fallback);
    }
#endif
    const bool cache = !actor && !spell && !query.extended && !query.has_script &&
        (property == VIB_MAGIC_BENEFICIAL || property == VIB_MAGIC_SCRIPT_ID);
    const QueryKey key{unsigned(property), event.effect_id, query.setting_flags, query.associated_item, query.item_actor_value, fallback};
    if (cache) {
        auto it = answers.find(key);
        if (it != answers.end()) return it->second;
    }
    event.magic_query = &query;
    VibActionResult result{};
    result.effect_value = fallback;
    const bool ok = RunAction(event, result);
    if (resolved) *resolved = ok;
    if (ok && cache && answers.size() < 4096) answers.emplace(key, result.effect_value);
    return result.effect_value;
}
}

namespace {
VibMagicEffectInfo describeMagicEffect(ActiveEffect* active)
{
    VibMagicEffectInfo row{};
    auto* item = active->GetEffectItem();
    auto* setting = active->GetEffectSetting();
    auto* spell = active->GetSpell();
    row.spell_id = spell->GetMagicItemFormID();
    row.spell_type = spell->GetSpellType();
    row.enchantment_type = UINT32_MAX;
    if (auto* enchantment = dynamic_cast<EnchantmentItem*>(spell))
        row.enchantment_type = enchantment->GetEnchantmentType();
    row.effect_id = item->GetEffectID();
    row.setting_flags = setting->GetFlags();
    row.associated_item = setting->GetAssociatedItemID();
    row.hostility = item->IsHostile() ? VIB_HOSTILE : VIB_NEUTRAL;
#ifdef VIBLIVION_OBSE
    row.hostility = MagicExtensions::Hostility(item);
    if (auto extension = MagicExtensions::Find(setting)) {
        row.extended = 1;
        describeMetadata(row.metadata, *extension);
    }
#endif
    row.worn = active->FromWornEnchantment();
    row.has_duration = !setting->IsFlagSet(EffectSetting::NO_DURATION);
    row.has_magnitude = !setting->IsFlagSet(EffectSetting::NO_MAGNITUDE);
    row.magnitude = active->GetMagnitude();
    row.duration = active->GetDuration();
    row.elapsed = active->GetElapsedTime();
    row.base_cost = setting->GetBaseCost();
    return row;
}

struct MagicEffectApplication {
    MagicTarget* target;
    bool sampled = false;
    std::vector<ActiveEffect*> instances;
    std::vector<VibMagicEffectInfo> rows;
    std::vector<VibEffectEdit> edits;
    VibMagicEffectContext view{};

    explicit MagicEffectApplication(MagicTarget* recipient) : target(recipient) {}
    void describe(ActiveEffect* active) {
        view = {describeMagicEffect(active), this, snapshot, cost, floatSetting};
        sampled = false;
    }
    static const VibMagicEffectInfo* VIB_MOD_CALL snapshot(void* context, uint32_t* count) {
        auto& app = *static_cast<MagicEffectApplication*>(context);
        if (!app.sampled) {
            app.instances.clear();
            app.rows.clear();
            for (auto* node = app.target->GetActiveEffectList(); node; node = node->m_pkNext) {
                auto* active = node->m_item;
                if (active && !active->IsFinished() && active->GetSpell() && active->GetEffectSetting()) {
                    app.instances.push_back(active);
                    app.rows.push_back(describeMagicEffect(active));
                }
            }
            app.sampled = true;
        }
        *count = static_cast<uint32_t>(app.rows.size());
        return app.rows.data();
    }
    static float VIB_MOD_CALL cost(float base, int area, int seconds, int magnitude, int ranged) {
        return MagicFormulas::GetMagicEffectCost(base, area, seconds, magnitude, ranged != 0);
    }
    static int VIB_MOD_CALL floatSetting(const char* key, float* value) {
        Setting* setting = nullptr;
        if (!SettingT<GameSettingCollection>::stCollection.Get(key, setting) ||
            !setting || setting->DataType() != Setting::ST_FLOAT) return 0;
        *value = setting->uValue.f;
        return 1;
    }
    void commit() {
        for (const auto& edit : edits) {
            auto* active = instances[edit.handle - 1];
            // A previous change or a nested game callback can retire a live instance.
            if (!target->GetActiveEffectList()->IsInList(active) || active->IsFinished()) continue;
            float value = static_cast<float>(edit.value);
            switch (edit.kind) {
            case VIB_REMOVE_EFFECT: active->Dispel(false); break;
            case VIB_SET_EFFECT_DURATION: active->SetDuration(value); break;
            case VIB_SET_EFFECT_MAGNITUDE: {
                float previous = active->GetMagnitude();
                if (previous < 0) value = -value;
                if (auto* modifier = dynamic_cast<ValueModifierEffect*>(active))
                    modifier->SetAppliedMagnitude(value);
                else active->SetMagnitude(value);
                break;
            }
            }
        }
    }
};
}
