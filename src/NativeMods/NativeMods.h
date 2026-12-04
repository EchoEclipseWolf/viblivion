#pragma once
#include "../../sdk/native/include/viblivion_mod.h"

namespace NativeMods
{
using Log = void (*)(const char*);
using LookupForm = decltype(VibHost::lookup_form);

#if defined(TES4_PTR64) && !defined(__SWITCH__)
void Start(Log log, LookupForm lookup);
void Dispatch(const VibEvent& event);
#else
inline void Start(Log, LookupForm) {}
inline void Dispatch(const VibEvent&) {}
#endif
}
