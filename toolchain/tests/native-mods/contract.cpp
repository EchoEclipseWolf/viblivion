#include "viblivion_mod.h"

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* h, VibCallbacks*)
{
    auto find = [h](const char* provider, uint32_t major, uint32_t minor, uint32_t size) {
        return h->find_service(h->context, provider, "world", major, minor, size);
    };
    VibForm form{};
    return find("example.world-framework", 1, 1, sizeof(void*) * 2)
        && !find("example.world-framework", 2, 0, 1)
        && !find("example.world-framework", 1, 2, 1)
        && !find("example.world-framework", 1, 0, 4096)
        && !find("another-provider", 1, 0, 1)
        && !h->lookup_form("Oblivion.esm", 0x14, &form);
}
