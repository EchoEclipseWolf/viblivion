// Native primitives shared by declared script commands and engine callbacks.
#include "OBSE/PortableSkills.h"
namespace ActorValueOperations {
namespace {
using Call = NativeMods::GameCall;
std::map<UInt32, std::vector<UInt32>> byValue;
bool indexed = false;

TESObjectMISC* Misc(UInt32 id)
{
    auto* item = dynamic_cast<TESObjectMISC*>(LookupFormByID(id));
    return item && item->GetInitialized() && !item->GetDeleted() ? item : nullptr;
}

void IndexValues()
{
    if (indexed) return;
#ifdef TES4_PTR64
    TESForm::ScopedAllFormsLock lock;
#endif
    for (NiTMapIterator pos = TESForm::allForms.GetFirstPos(); pos;) {
        TESForm* form = nullptr;
        unsigned int id;
        TESForm::allForms.GetNext(pos, id, form);
        if (id && form && form->GetFormType() == MISC_ID)
            byValue[UInt32(static_cast<TESObjectMISC*>(form)->GetFormValue())].push_back(id);
    }
    for (auto& pair : byValue) std::sort(pair.second.begin(), pair.second.end());
    indexed = true;
}

std::string FormKey(UInt32 formID)
{
    if (!formID) return {};
    auto key = PluginFormID::Decode(formID);
    if (PluginFormID::IsCreated(formID)) return "@created:" + std::to_string(key.local);
    std::string file = GetNthModName(key.slot);
    if (file.empty()) return {};
    for (char& ch : file)
        if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
    return file + ":" + std::to_string(key.local);
}

// Each argument is marshalled according to the caller's declared numeric
// signature. Validate the actual function before handing it to OBSE.
void CallNumeric(Call& call, Actor* actor)
{
    auto* script = dynamic_cast<Script*>(LookupFormByID(call.id(1)));
    if (!script || !PluginAPI::IsUserFunction(script)) return;
    UInt8 types[256];
    const std::string signature(call.text(2));
    const size_t count = signature.size();
    if (count > 8 || call.input.size() != count + 3 || UserFunctionManager::GetFunctionParamTypes(script, types) != count) return;
    void* args[8]{};
    for (size_t i = 0; i < count; ++i) {
        if (!std::holds_alternative<double>(call.input[i+3])) return;
        UInt32 bits = 0;
        if (signature[i] == 'i' && types[i] == Script::eVarType_Integer) {
            const double n = call.number(i+3);
            if (n < INT32_MIN || n > UINT32_MAX || std::trunc(n) != n) return;
            bits = UInt32(int64_t(n));
        } else if (signature[i] == 'f' && types[i] == Script::eVarType_Float) {
            float value = float(call.number(i+3));
            std::memcpy(&bits, &value, sizeof(bits));
        } else return;
        args[i] = reinterpret_cast<void*>(uintptr_t(bits));
    }
    OBSEArrayVarInterface::Element value;
    if (PluginAPI::CallFunctionScript(script, actor, nullptr, &value, UInt8(count),
        args[0], args[1], args[2], args[3], args[4], args[5], args[6], args[7]) &&
        value.GetType() == OBSEArrayVarInterface::Element::kType_Numeric && std::isfinite(value.Number()))
        call.add(value.Number());
}
}

void ResetIndex() { byValue.clear(); indexed = false; }

void Invoke(Call& c)
{
    if (c.name == "console.print") { Console_Print("%s", c.text(0)); return; }
    if (c.name == "form.key") { c.string(FormKey(c.id(0)).c_str()); return; }
    if (c.name == "form.misc") {
        if (auto* item = Misc(c.id(0))) {
            c.add(item->GetFormFlags());
            c.add(UInt32(item->GetFormValue()));
            auto* script = item->GetFormScript();
            c.add(script ? script->GetFormID() : 0);
        }
        return;
    }
    if (c.name == "form.miscByValue") {
        IndexValues();
        auto it = byValue.find(c.id(0));
        if (it == byValue.end()) return;
        auto& values = it->second;
        auto pos = c.input.size() > 1 ? std::upper_bound(values.begin(), values.end(), c.id(1)) : values.begin();
        if (pos != values.end()) c.add(*pos);
        return;
    }
    auto* actor = dynamic_cast<Actor*>(LookupFormByID(c.id(0)));
    if (!actor) return;
    auto* base = actor->GetActorBase(false);
    if (c.name == "actor.info") {
        c.add(base ? base->GetFormID() : 0);
        c.add(kActorVal_OblivionMax);
        c.add(UInt32(kActorVal_NoActorValue_Proper));
        return;
    }
    if (c.name == "script.numeric") { CallNumeric(c, actor); return; }
    const UInt32 code = c.id(1);
    if (c.name == "actor.custom") {
        double result = 0;
        if (Execute(actor, c.text(2), code, c.text(3), float(c.number(4)), result)) c.add(result);
        return;
    }
    if (code >= kActorVal_OblivionMax) return;
    const auto av = ActorValue::Index(code);
    if (c.name == "actor.current") c.add(actor->GetActorFloatValue(av));
    else if (c.name == "actor.base") c.add(actor->GetBaseActorFloatValue(av));
    else if (c.name == "actor.derived") {
        float add = 0, mult = 1;
        if (actor == pPlayer) actor->GetDerivedAttributeValues(av, add, mult);
        c.add(add);
        c.add(mult);
    } else if (c.name == "actor.component" || c.name == "actor.adjust") {
        const bool write = c.name == "actor.adjust";
        const float delta = float(c.number(3));
        const std::string source = c.text(2);
        if (source == "template" && base) {
            if (write) actor->ModActorBaseValue(av, delta);
            c.add(base->GetActorFloatValue(av));
            return;
        }
        auto mod = GetAVModifierForString(source.c_str());
        if (mod == kAVModifier_Invalid) return;
        if (write) {
            if (mod == kAVModifier_Max) actor->MagicModActorValue(av, delta, nullptr);
            if (mod == kAVModifier_Offset) actor->ScriptModActorValue(av, delta, nullptr);
            if (mod == kAVModifier_Damage) actor->GameModActorValue(av, delta, nullptr);
        }
        c.add(GetAVModifier(actor, mod, code));
    }
}

bool Execute(Actor* actor, const char* action, UInt32 code, const char* modifier, float value, double& result)
{
    if (!actor || !std::isfinite(value)) return false;
    return CallProviderHook("actor.value", {{"refId", double(actor->GetFormID())}, {"code", double(code)},
        {"action", action}, {"modifier", modifier}, {"value", double(value)}}, result);
}
}

namespace OBSEHooks {
bool ModifyCustomActorValue(Actor* actor, UInt32 code, const char* component, float amount)
{
    double result = 0;
    return ActorValueOperations::Execute(actor, "add", code, component, amount, result);
}
bool ReadCustomActorValue(Actor* actor, UInt32 code, bool calculatedBase, double& value)
{
    bool ok = ActorValueOperations::Execute(actor, calculatedBase ? "base" : "current",
                                       code, "", 0, value);
    if (calculatedBase && ok) value = std::floor(value); // the stock GetBaseAV API returns an integer
    return ok;
}
}
