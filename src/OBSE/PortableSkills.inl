// Included alongside portable command registration in Commands_Quest.cpp.
#include "OBSE/PortableSkills.h"
#include "OBSE/PortableCommands.h"
#include "OBSE/PluginManager.h"
#include "NativeMods/NativeMods.h"
#include "NativeMods/EspRecords.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/PluginFormID.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESNPC.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace PortableSkills {
namespace {
struct Slot {
    TESSkill* skill = nullptr;
    NativeMods::EspEdits::Skill binding;
    bool validated = false;
};
std::array<Slot, 256> slots{};
}

void Invalidate()
{
    for (auto& slot : slots) slot.validated = false;
}

UInt32 Bind(TESSkill* skill, const NativeMods::EspEdits& edits)
{
    const auto& b = edits.skill;
    if (!skill || b.first < kActorVal_OblivionMax || b.first > b.last || b.last >= UINT8_MAX) return UINT32_MAX;
    for (UInt32 i = b.first; i <= b.last; ++i) {
        if (slots[i].skill == skill) { slots[i] = {skill, b}; return i; }
    }
    Forget(skill);
    for (UInt32 i = b.first; i <= b.last; ++i) {
        if (!slots[i].skill) { slots[i] = {skill, b}; return i; }
    }
    return UINT32_MAX;
}

void Forget(TESSkill* skill)
{
    for (auto& slot : slots)
        if (slot.skill == skill) { slot = {}; return; }
}

TESSkill* Find(UInt32 code)
{
    if (code >= slots.size()) return nullptr;
    auto& slot = slots[code];
    if (!slot.skill || !ProviderHookActive("skill.value", slot.binding.provider.c_str())) return nullptr;
    // Validate only after world forms and the provider are available. A failed
    // lookup during loading must not permanently hide a skill.
    if (!slot.validated) {
        // Validation is optional. A provider can supply a key with no form dependency.
        if (ProviderHookActive("skill.validate", slot.binding.provider.c_str())) {
            double accepted = 0;
            if (!CallProviderHook("skill.validate", {{"key", double(slot.binding.key)}, {"code", double(code)}}, accepted) ||
                accepted != 1) return nullptr;
        }
        slot.validated = true;
    }
    return slot.skill;
}

UInt32 Code(TESSkill* skill)
{
    if (!skill) return 0xffffffff;
    UInt32 index = UInt32(skill->GetIndex());
    return Find(index) == skill ? index : 0xffffffff;
}

const char* Name(TESSkill* skill)
{
    const UInt32 code = Code(skill);
    if (code >= slots.size()) return nullptr;
    const auto& binding = slots[code].binding;
    if (binding.nameForm) {
        auto* form = LookupFormByID(binding.nameForm);
        if (form && !form->GetDeleted()) return TESFullName::GetFullName(form);
    }
    return binding.name.c_str();
}

static bool Value(TESSkill* skill, bool advance, double& result)
{
    const UInt32 code = Code(skill);
    return pPlayer && code < slots.size() && CallProviderHook("skill.value", {
        {"refId", double(pPlayer->GetFormID())}, {"key", double(slots[code].binding.key)},
        {"code", double(code)}, {"advance", double(advance)}}, result);
}

float Level(TESSkill* skill)
{
    double level = 0;
    return Value(skill, false, level) ? float(level) : 0;
}

bool Advance(TESSkill* skill)
{
    double result = 0;
    return Value(skill, true, result);
}

namespace {
TESSkill* FromForm(TESForm* form)
{
    if (auto* skill = dynamic_cast<TESSkill*>(form)) return skill;
    if (form && !form->GetDeleted()) {
        for (const auto& slot : slots)
            if (slot.skill && slot.binding.aliasForm && slot.binding.aliasForm == form->GetFormID()) return slot.skill;
    }
    return nullptr;
}

float Required(TESSkill* skill, int level)
{
    auto* cls = pPlayer->GetClass();
    const bool specialized = cls && cls->GetSpecialization() == skill->GetSpecialization();
    float value = GamePlayFormulas::GetSkillAdvancementUses(level, specialized, false);
    return value > 0 && std::isfinite(value) ? value : 1.0f;
}

}

float Progression(TESSkill* skill)
{
    double xp = 0;
    const UInt32 code = Code(skill);
    if (code >= slots.size() || !ProviderHookActive("skill.progress", slots[code].binding.provider.c_str()) ||
        !CallProviderHook("skill.progress", {{"key", double(slots[code].binding.key)}, {"code", double(code)}}, xp)) return 0;
    return float(xp / Required(skill, int(Level(skill))));
}

void Invoke(NativeMods::GameCall& call)
{
    if (!pPlayer) return;
    if (call.name == "skill.form") {
        const UInt32 code = call.id(0);
        TESSkill* skill = nullptr;
        if (code >= ActorValue::SKILL_START && code < ActorValue::SKILL_END) {
            if (pDataHandler) skill = pDataHandler->GetSkill(char(code - ActorValue::SKILL_START));
        } else {
            skill = Find(code);
        }
        if (skill) call.add(skill->GetFormID());
        return;
    }
    if (call.name == "skill.key") {
        const UInt32 code = call.id(0);
        if (Find(code)) call.add(slots[code].binding.key);
        return;
    }
    if (call.name == "skill.trainer") {
        const UInt32 code = call.id(0);
        auto* form = LookupFormByID(call.id(1));
        if (auto* ref = dynamic_cast<TESObjectREFR*>(form)) form = ref->GetObjectReference();
        auto* npc = dynamic_cast<TESNPC*>(form);
        if (npc && (ActorValue::IsSkill(ActorValue::Index(code)) || Find(code))) {
            npc->SetTrainingSkill(ActorValue::Index(code));
            call.add(1);
        }
        return;
    }
    auto* skill = FromForm(LookupFormByID(call.id(0)));
    if (!skill) return;
    const auto index = skill->GetIndex();
    const bool builtin = ActorValue::IsSkill(index);
    if (!builtin && Find(UInt32(index)) != skill) return;
    if (call.name == "skill.info") {
        call.add(UInt32(index));
        call.add(builtin);
        call.add(builtin ? 0 : slots[UInt32(index)].binding.key);
    } else if (call.name == "skill.increment" && call.id(1) < 2) {
        call.add(skill->GetActionValue(SKILL_ACTION(call.id(1))));
    } else if (call.name == "skill.required") {
        if (builtin) call.add(pPlayer->GetSkillAdvancementUses(index));
        else if (call.id(1) <= 100) call.add(Required(skill, int(call.id(1))));
    } else if (call.name == "skill.level" && !builtin) call.add(Level(skill));
    else if (call.name == "skill.usage" && builtin) call.add(pPlayer->GetSkillUsage(index));
    else if (call.name == "skill.use" && builtin && call.id(1) < 2 && call.number(2) > 0)
        pPlayer->UseSkill(index, SKILL_ACTION(call.id(1)), float(call.number(2)));
    else if (call.name == "skill.advance" && !builtin && Level(skill) < 100)
        pPlayer->AdvanceSkill(skill, false, false);
}
}
