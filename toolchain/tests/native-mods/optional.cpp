#include "world_service.h"

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* h, VibCallbacks*)
{
    const void* world = h->import_service(h->context, EXAMPLE_WORLD_SERVICE_ID, 1, 0, 1);
    h->log(h->context, world ? "using framework" : "using fallback");
    if (h->find_service(h->context, "example.world-framework", "world", 1, 0, 1))
        h->log(h->context, "package-qualified lookup succeeded");
    const auto* v2 = static_cast<const ExampleWorldService*>(
        h->import_service(h->context, EXAMPLE_WORLD_SERVICE_ID, 2, 0, sizeof(ExampleWorldService)));
    if (v2 && v2->world_entries() == 202) h->log(h->context, "using second major");
    const char* label = h->get_config(h->context, "probe", "label");
    if (label) h->log(h->context, label);
    return 1;
}
