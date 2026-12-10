#pragma once
#include <vector>
#include "../../sdk/native/include/viblivion_actions.h"

namespace NativeMods {
#if defined(TES4_PTR64)
bool HasActions(unsigned first, unsigned last);
bool RunAction(const VibAction& event, VibActionResult& result, std::vector<VibEffectEdit>* changes = nullptr);
#else
inline bool HasActions(unsigned, unsigned) { return false; }
inline bool RunAction(const VibAction&, VibActionResult&, std::vector<VibEffectEdit>* = nullptr) { return true; }
#endif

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
