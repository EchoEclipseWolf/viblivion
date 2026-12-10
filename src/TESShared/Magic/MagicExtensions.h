#pragma once
#include "Types.h"
#include <memory>
#include "NativeMods/EspRecords.h"

class Actor;
class EffectItem;
class EffectItemList;
class EffectSetting;
class MagicItem;
class TESFile;

namespace MagicExtensions {
using Setting = NativeMods::MagicSettingProperties;
using NativeMods::ScriptID;
using NativeMods::School;
using NativeMods::Name;
using NativeMods::Visual;
using NativeMods::Cost;
using NativeMods::Resist;
using NativeMods::Icon;
using NativeMods::Hostile;
using Item = NativeMods::MagicItemProperties;
std::shared_ptr<const Setting> Find(const EffectSetting* setting);
std::shared_ptr<const Item> Find(const EffectItem* item);
void Store(EffectSetting* setting, Setting value);
void Store(EffectItem* item, Item value);
void Forget(EffectSetting* setting);
void Forget(EffectItem* item);
void Copy(EffectItem* dest, const EffectItem* source);
UInt32 EffectCode(TESFile* file, UInt32 value);
bool ApplyEffectEntry(EffectItemList* list, TESFile* file, bool& more);
float BaseCost(EffectItem* item);
UInt32 Hostility(EffectItem* item);
}
