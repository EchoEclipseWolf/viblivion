#include "NativeMods/Records.h"
#if defined(TES4_PTR64) && !defined(__SWITCH__)
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Oblivion/Interface/SettingsMenu.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESWeightForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/InventoryChanges.h"

static bool InspectRecord(uint32_t id, VibRecord& out)
{
    auto* form = LookupFormByID(id);
    if (!form || form->GetDeleted() || id >> 24 == 0xff) return false;
    out = {id, formEnumString[form->GetFormType()].iFormString};
    auto put = [&](unsigned field, double value) { out.fields |= 1u << field; out.values[field] = value; };
    if (auto* weight = dynamic_cast<TESWeightForm*>(form)) put(VIB_RECORD_WEIGHT, weight->GetFormWeight());
    if (auto* gold = dynamic_cast<TESValueForm*>(form)) put(VIB_RECORD_VALUE, gold->GetFormValue());
    else if (form->GetFormType() == ALCH_ID || form->GetFormType() == INGR_ID)
        put(VIB_RECORD_VALUE, static_cast<MagicItemObject*>(form)->GetCost(nullptr));
    if (auto* weapon = dynamic_cast<TESObjectWEAP*>(form)) put(VIB_RECORD_WEAPON_DAMAGE, weapon->GetAttackDamage());
    if (auto* spell = dynamic_cast<SpellItem*>(form)) put(VIB_RECORD_SPELL_COST, spell->GetCost(nullptr));
    return out.fields != 0;
}

static void ListRecords(uint32_t type, std::vector<uint32_t>& ids)
{
    for (auto pos = TESForm::allForms.GetFirstPos(); pos;) {
        UInt32 id;
        TESForm* form;
        TESForm::allForms.GetNext(pos, id, form);
        if (form && id >> 24 != 0xff && !form->GetDeleted() && formEnumString[form->GetFormType()].iFormString == type &&
            (dynamic_cast<TESWeightForm*>(form) || dynamic_cast<TESValueForm*>(form) || dynamic_cast<SpellItem*>(form)))
            ids.push_back(id);
    }
}

static void RecordsChanged(unsigned fields)
{
    SettingsMenu::QueueRecordRefresh(fields);
    if (!(fields & (1u << VIB_RECORD_WEIGHT))) return;
    // Weight layers publish in batches. Invalidate even inventories cached before the first override.
    for (auto pos = TESForm::allForms.GetFirstPos(); pos;) {
        UInt32 id;
        TESForm* form;
        TESForm::allForms.GetNext(pos, id, form);
        auto* ref = dynamic_cast<TESObjectREFR*>(form);
        if (!ref) continue;
        if (auto* inventory = ref->GetExtra()->GetContainerChanges()) inventory->ResetCachedWeights();
        if (auto* actor = ref->IsActor() ? static_cast<Actor*>(ref) : nullptr)
            if (auto* process = actor->GetCurrentAIProcess()) process->ResetEncumbrance();
    }
}
static const NativeMods::RecordHooks gameRecords{ListRecords, InspectRecord, RecordsChanged};
static auto* recordHooks = &gameRecords;
#else
static const NativeMods::RecordHooks* recordHooks = nullptr;
#endif
