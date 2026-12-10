#include "OBSE/sdk/ScriptMagicRecord.h"

namespace NativeMods { void ClearMagicQueries(); }

bool ScriptMagicRecord::ReadSetting(uint32_t code)
{
    setting = EffectSettingCollection::GetEffectSetting(static_cast<MagicSystem::EffectID>(code));
    if (!setting) return false;
    const auto ext = MagicExtensions::Find(setting);
    fields = {{"extended", double(ext != nullptr)}, {"effectId", double(code)}, {"settingFlags", double(setting->GetFlags())},
              {"beneficial", double(MagicExtensions::Beneficial(setting))}, {"hostile", double(setting->IsFlagSet(EffectSetting::HOSTILE))},
              {"recover", double(setting->IsFlagSet(EffectSetting::RECOVER))}, {"associatedItem", double(setting->GetAssociatedItemID())},
              };
    if (ext) for (const auto& [key, value] : ext->metadata) {
        keys.emplace_back("data." + key);
        fields.emplace_back(keys.back().c_str(), double(value));
    }
    return true;
}

bool ScriptMagicRecord::ReadItem(TESForm* form, uint32_t index)
{
    item = NthEffect(EffectListOf(form), index);
    if (!item || !item->GetEffectSetting()) return false;
    const auto ext = MagicExtensions::Find(item);
    const auto* script = EIScript(item);
    UInt32 visual = ext && (ext->mask & MagicExtensions::Visual) ? ext->visual :
        script ? UInt32(script->iVisualsEffectID) : UInt32(item->GetEffectID());
    fields = {{"cost", MagicExtensions::BaseCost(item)},
              {"icon", item->GetIconPath()}, {"visual", double(visual)}};
    return true;
}

bool ScriptMagicRecord::Apply(const NativeMods::CommandEdit& edits)
{
    // Reject the complete edit before touching a live record if a field or type is invalid.
    for (const auto& [key, value] : edits) {
        if (key == "icon" && item && std::holds_alternative<std::string>(value)) continue;
        const auto* n = std::get_if<uint32_t>(&value);
        if (!n) return false;
        if (setting && ((key.size() > 5 && key.size() <= 36 && key.compare(0,5,"data.") == 0) ||
                        key == "associatedItem" || ((key == "hostile" || key == "beneficial") && *n <= 1))) continue;
        if (item && (key == "visual" || (key == "overrideVisual" && *n <= 1))) continue;
        return false;
    }
    if (edits.empty()) return true;
    NativeMods::ClearMagicQueries();
    if (setting) {
        auto previous = MagicExtensions::Find(setting);
        MagicExtensions::Setting ext = previous ? *previous : MagicExtensions::Setting{};
        bool publish = false;
        for (auto& [key, value] : edits)
            if (key.compare(0,5,"data.") == 0) ext.metadata[key.substr(5)] = std::get<uint32_t>(value);
        if (ext.metadata.size() > 8) return false;
        for (const auto& [key, value] : edits) {
            const auto n = std::get<uint32_t>(value);
            if (key == "associatedItem") setting->SetAssociatedItemID(n);
            else if (key == "hostile") setting->SetFlag(EffectSetting::HOSTILE, n != 0);
            else {
                publish = true;
                if (key == "beneficial") { ext.hasBeneficial = true; ext.beneficial = n != 0; }
            }
        }
        if (publish) MagicExtensions::Store(setting, ext);
    } else if (item) {
        auto previous = MagicExtensions::Find(item);
        MagicExtensions::Item ext = previous ? *previous : MagicExtensions::Item{};
        for (const auto& [key, value] : edits) {
            if (key == "icon") { ext.icon = std::get<std::string>(value); ext.mask |= MagicExtensions::Icon; }
            else if (key == "overrideVisual") {
                if (std::get<uint32_t>(value)) ext.mask |= MagicExtensions::Visual;
                else ext.mask &= ~MagicExtensions::Visual;
            } else {
                ext.visual = std::get<uint32_t>(value);
            }
        }
        MagicExtensions::Store(item, std::move(ext));
    }
    return true;
}
