// Included alongside portable command registration in Commands_Quest.cpp.
#include "OBSE/PortableSkills.h"
#include "OBSE/LuauActorValues.h"
#include "OBSE/PluginManager.h"
#include "NativeMods/NativeMods.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/PluginFormID.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectMISC.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace PortableSkills {
namespace {
struct Slot { TESSkill* skill; UInt32 token; };
std::array<Slot, lastCode - firstCode + 1> slots{};

TESSkill* ByToken(UInt32 id)
{
    for (const Slot& slot : slots)
        if (slot.skill && slot.token == id) return slot.skill;
    return nullptr;
}
}

UInt32 Bind(TESSkill* skill, UInt32 tokenId)
{
    for (auto& slot : slots) {
        if (slot.skill == skill) { slot.token = tokenId; return firstCode + UInt32(&slot - slots.data()); }
    }
    for (auto& slot : slots) {
        if (!slot.skill) { slot = {skill, tokenId}; return firstCode + UInt32(&slot - slots.data()); }
    }
    return 0xffffffff;
}

void Forget(TESSkill* skill)
{
    for (auto& slot : slots)
        if (slot.skill == skill) { slot = {}; return; }
}

TESSkill* Find(UInt32 code)
{
    if (code < firstCode || code > lastCode) return nullptr;
    auto* skill = slots[code - firstCode].skill;
    // Opcode collisions can keep an installed Luau package from publishing its adapter.
    return skill && g_pluginManager.GetInfoByName("OBSE_Kyoma_MenuQue") &&
        NativeMods::HasScriptCommands("menuque") ? skill : nullptr;
}

UInt32 Code(TESSkill* skill)
{
    if (!skill) return 0xffffffff;
    UInt32 index = UInt32(skill->GetIndex());
    return Find(index) == skill ? index : 0xffffffff;
}

TESObjectMISC* Token(TESSkill* skill)
{
    const UInt32 code = Code(skill);
    if (code == 0xffffffff) return nullptr;
    auto* token = dynamic_cast<TESObjectMISC*>(LookupFormByID(slots[code - firstCode].token));
    return token && !token->GetDeleted() && (token->GetFormFlags() & 0xc0) == 0xc0 ? token : nullptr;
}

float Level(TESSkill* skill)
{
    double level = 0;
    if (auto* token = Token(skill))
        LuauActorValues::Execute(pPlayer, LuauActorValues::GetModC, token->GetFormID(), "base", 0, level);
    return float(level);
}

bool Advance(TESSkill* skill)
{
    auto* token = Token(skill);
    if (!token || Level(skill) >= 100) return false;
    double value = 0;
    return LuauActorValues::Execute(pPlayer, LuauActorValues::ModC, token->GetFormID(), "base", 1, value);
}

namespace {
TESSkill* FromForm(TESForm* form)
{
    if (auto* skill = dynamic_cast<TESSkill*>(form)) return skill;
    auto* token = dynamic_cast<TESObjectMISC*>(form);
    return token && (token->GetFormFlags() & 0xc0) == 0xc0 ? ByToken(token->GetFormID()) : nullptr;
}

float Required(TESSkill* skill, int level)
{
    auto* cls = pPlayer->GetClass();
    const bool specialized = cls && cls->GetSpecialization() == skill->GetSpecialization();
    float value = GamePlayFormulas::GetSkillAdvancementUses(level, specialized, false);
    return value > 0 && std::isfinite(value) ? value : 1.0f;
}

bool Progress(TESSkill* skill, bool write, double& usage)
{
    auto* token = Token(skill);
    if (!token) return false;
    auto id = PluginFormID::Decode(token->GetFormID());
    std::string key = GetNthModName(id.slot);
    if (key.empty()) return false;
    for (char& ch : key) if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
    key += ":" + std::to_string(id.local);
    NativeMods::ScriptCommandField fields[] = {{"key", key.c_str()}, {"usage", usage}};
    return NativeMods::InvokeScriptCommand("menuque", write ? 0x27b2 : 0x27b4, fields, std::size(fields), usage);
}

template <UInt32 opcode>
bool SkillCommand(COMMAND_ARGS)
{
    result = opcode == 0x27b0 ? -1 : 0;
    TESForm* form = nullptr;
    UInt32 index = 0;
    float uses = 1;
    if (!pPlayer || !ExtractArgs(PASS_EXTRACT_ARGS, &form, &index, &uses)) return true;
    auto* skill = FromForm(form);
    if (!skill) return true;
    if constexpr (opcode == 0x27b0) result = UInt32(skill->GetIndex());
    else if constexpr (opcode == 0x27b8) {
        if (index < 2) result = skill->GetActionValue(SKILL_ACTION(index));
    } else if (ActorValue::IsSkill(skill->GetIndex())) {
        if constexpr (opcode == 0x27b7) result = pPlayer->GetSkillAdvancementUses(skill->GetIndex());
        else {
            if constexpr (opcode == 0x27b2) {
                if (index > 1 || !std::isfinite(uses) || uses <= 0) return true;
                pPlayer->UseSkill(skill->GetIndex(), SKILL_ACTION(index), uses);
            }
            result = pPlayer->GetSkillUsage(skill->GetIndex());
        }
    } else if constexpr (opcode == 0x27b7) result = Required(skill, int(Level(skill)));
    else {
        double xp = 0;
        if (!Progress(skill, false, xp)) return true;
        result = xp;
        if constexpr (opcode == 0x27b2) {
            if (index > 1 || Level(skill) >= 100 || !std::isfinite(uses) || uses <= 0) return true;
            const double gain = skill->GetActionValue(SKILL_ACTION(index)) * uses;
            if (!std::isfinite(gain) || gain <= 0) return true;
            xp += gain;
            const int level = std::clamp(int(Level(skill)), 0, 100);
            int next = level;
            while (next < 100) {
                const float threshold = Required(skill, next);
                if (xp < threshold) break;
                xp -= threshold;
                ++next;
            }
            if (Progress(skill, true, xp)) {
                result = xp;
                for (int i = level; i < next; ++i) pPlayer->AdvanceSkill(skill, false, false);
            }
        }
    }
    return true;
}

bool SetTrainer(COMMAND_ARGS)
{
    result = 0;
    TESNPC* npc = nullptr;
    UInt32 code = 0xffffffff;
    if (ExtractArgs(PASS_EXTRACT_ARGS, &code, &npc)) {
        if (!npc && thisObj) npc = dynamic_cast<TESNPC*>(thisObj->GetObjectReference());
        if (npc && (ActorValue::IsSkill(ActorValue::Index(code)) || Find(code)))
            npc->SetTrainingSkill(static_cast<ActorValue::Index>(code));
    }
    return true;
}
}

float Progression(TESSkill* skill)
{
    double xp = 0;
    return Progress(skill, false, xp) ? float(xp / Required(skill, int(Level(skill)))) : 0;
}

void Describe(PortableCommands& out)
{
    static ParamInfo uses[] = {{"avToken", kParamType_InventoryObject, 0}, {"index", kParamType_Integer, 1}, {"howManyTimes", kParamType_Float, 1}};
    static ParamInfo trainer[] = {{"skill", kParamType_Integer, 0}, {"npc", kParamType_NPC, 1}};
    static CommandInfo commands[] = {
        {"GetSkillCode", "", 0x27b0, "", 0, 1, uses, SkillCommand<0x27b0>},
        {"TriggerPlayerSkillUseF", "", 0x27b2, "", 0, 3, uses, SkillCommand<0x27b2>},
        {"GetPlayerSkillUseF", "", 0x27b4, "", 0, 1, uses, SkillCommand<0x27b4>},
        {"GetRequiredSkillExpF", "", 0x27b7, "", 0, 1, uses, SkillCommand<0x27b7>},
        {"GetSkillUseIncrementF", "", 0x27b8, "", 0, 2, uses, SkillCommand<0x27b8>},
        {"SetTrainerSkillC", "", 0x27c0, "", 0, 2, trainer, SetTrainer}
    };
    for (auto& command : commands) out.push_back({&command});
}
}
