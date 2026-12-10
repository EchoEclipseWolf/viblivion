#pragma once
#include <deque>
#include "NativeMods/ScriptCommands.h"

class TESForm;
class EffectSetting;
class EffectItem;

// A command can select one live record through its declared parameters.
struct ScriptMagicRecord {
    EffectSetting* setting = nullptr;
    EffectItem* item = nullptr;
    std::deque<std::string> keys;
    std::vector<NativeMods::ScriptCommandField> fields;
    bool ReadSetting(uint32_t code);
    bool ReadItem(TESForm* form, uint32_t index);
    bool Apply(const NativeMods::CommandEdit& edits);
};
