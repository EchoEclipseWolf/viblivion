#pragma once
#include <string>
#include <vector>
#include "../../sdk/native/include/viblivion_actions.h"

namespace NativeMods {
#if defined(VIBLIVION)
bool HasActions(unsigned first, unsigned last);
bool RunAction(const VibAction& event, VibActionResult& result, std::vector<VibEffectEdit>* changes = nullptr,
               std::string* replacement = nullptr);
#else
inline bool HasActions(unsigned, unsigned) { return false; }
inline bool RunAction(const VibAction&, VibActionResult&, std::vector<VibEffectEdit>* = nullptr, std::string* = nullptr)
{
    return true;
}
#endif

// Hold the last accepted edit until the UI has copied the text.
inline bool FilterMessage(const char*& text, std::string& replacement, bool notice, float seconds,
                          const char* setting = nullptr, unsigned source = 0, unsigned item = 0,
                          const char* argument = nullptr)
{
    if (!text || !HasActions(VIB_ON_MESSAGE, VIB_ON_MESSAGE))
        return true;
    VibAction event{};
    event.hook = VIB_ON_MESSAGE;
    event.is_notice = notice;
    event.setting = setting;
    event.source_id = source;
    event.item_id = item;
    event.argument = argument;
    VibActionResult result{};
    result.duration = seconds;
    result.text = text;
    RunAction(event, result, nullptr, &replacement);
    text = result.text;
    return !result.cancel;
}

struct Action {
    VibAction event{};
    VibActionResult result{};
    bool interested = false;

    explicit Action(unsigned first, bool enabled = true) {
        event.hook = first;
        interested = enabled && HasActions(first, first + 2);
    }
    bool before() {
        if (interested) RunAction(event, result);
        return !result.cancel;
    }
    bool on(std::vector<VibEffectEdit>* changes = nullptr) {
        if (interested) {
            ++event.hook;
            RunAction(event, result, changes);
        }
        return !result.cancel;
    }
    bool begin() { return before() && on(); }
    void committed() {
        if (interested) {
            ++event.hook;
            RunAction(event, result);
        }
    }
};
}
