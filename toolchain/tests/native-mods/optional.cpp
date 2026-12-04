#include "viblivion_mod.h"

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* h, VibCallbacks*)
{
    const void* world = h->find_service(h->context, "example.world-framework", "world", 1, 0, 1);
    h->log(h->context, world ? "using framework" : "using fallback");
    const char* label = h->get_config(h->context, "probe", "label");
    if (label) h->log(h->context, label);
    return 1;
}
