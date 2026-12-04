#include "viblivion_mod.h"
#include <cstdio>

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* host, VibCallbacks* callbacks)
{
    static const uint32_t value = 42;
    if (host->publish(host->context, "partial", 1, 0, &value, sizeof(value)))
        host->log(host->context, "published before failure");
    callbacks->on_event = [](const VibEvent*) { std::puts("failed module received an event"); };
    return 0;
}
