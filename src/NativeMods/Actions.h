#pragma once
#include "../../sdk/native/include/viblivion_actions.h"

namespace NativeMods {
#if defined(TES4_PTR64) && !defined(__SWITCH__)
bool HasActions(unsigned first, unsigned last);
void RunAction(const VibAction& event, VibActionResult& result);
#else
inline bool HasActions(unsigned, unsigned) { return false; }
inline void RunAction(const VibAction&, VibActionResult&) {}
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
    bool on() {
        if (interested) {
            ++event.hook;
            RunAction(event, result);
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
