#include "NativeMods/GameActions.h"
#include "TESShared/Magic/MagicExtensions.h"
#include "TESShared/TESFile.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include <unordered_map>
#include <atomic>
#include <shared_mutex>
#include <mutex>

namespace MagicExtensions {
// Destructors also run during shutdown. Immutable snapshots keep readers
// valid across a concurrent replacement, without holding locks across hooks.
template<class K, class V> struct Registry {
    std::atomic<bool> populated{false};
    std::shared_mutex lock;
    std::unordered_map<const K*, std::shared_ptr<const V>> data;
    std::shared_ptr<const V> find(const K* key) {
        if (!populated.load(std::memory_order_acquire)) return {};
        std::shared_lock guard(lock);
        auto it = data.find(key);
        return it == data.end() ? nullptr : it->second;
    }
    void store(const K* key, std::shared_ptr<const V> value) {
        if (!value && !populated.load(std::memory_order_acquire)) return;
        std::unique_lock guard(lock);
        if (value) data[key] = std::move(value);
        else data.erase(key);
        populated.store(!data.empty(), std::memory_order_release);
    }
};
static auto& Settings() { static auto* r = new Registry<EffectSetting, Setting>; return *r; }
static auto& Items() { static auto* r = new Registry<EffectItem, Item>; return *r; }
std::shared_ptr<const Setting> Find(const EffectSetting* s) { return Settings().find(s); }
std::shared_ptr<const Item> Find(const EffectItem* e) { return Items().find(e); }
void Store(EffectSetting* s, Setting v) { Settings().store(s, std::make_shared<const Setting>(std::move(v))); }
void Store(EffectItem* e, Item v) { Items().store(e, std::make_shared<const Item>(std::move(v))); }
void Forget(EffectSetting* s) { Settings().store(s, {}); }
void Forget(EffectItem* e) { Items().store(e, {}); }
void Copy(EffectItem* dest, const EffectItem* source) { Items().store(dest, Find(source)); }

float BaseCost(EffectItem* item)
{
    auto ext = Find(item);
    return ext && (ext->mask & Cost) ? ext->cost : item->GetEffectSetting()->GetBaseCost();
}

static bool Beneficial(EffectSetting* setting)
{
    if (auto ext = Find(setting); ext && ext->hasBeneficial) return ext->beneficial;
    return NativeMods::MagicEffectValue(VIB_MAGIC_BENEFICIAL, !setting->IsFlagSet(EffectSetting::HOSTILE), setting) != 0;
}

UInt32 Hostility(EffectItem* item)
{
    if (item->IsHostile()) return VIB_HOSTILE;
    if (auto data = Find(item); data && (data->mask & NativeMods::Beneficial))
        return data->beneficial ? VIB_BENEFICIAL : VIB_NEUTRAL;
    return Beneficial(item->GetEffectSetting()) ? VIB_BENEFICIAL : VIB_NEUTRAL;
}

}
